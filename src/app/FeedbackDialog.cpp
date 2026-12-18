#include "FeedbackDialog.h"

#include "BuildInfo.h"
#include "Icons.h"
#include "Language.h"
#include "Theme.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QElapsedTimer>
#include <QFont>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QNetworkAccessManager>
#include <QNetworkProxyFactory>
#include <QNetworkReply>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QRegularExpression>
#include <QStackedWidget>
#include <QSysInfo>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>


namespace vek {

namespace feedback {

namespace {

QString buildNumber()
{
    // Baunummer aus BuildInfo (CMake: VEK_BUILD_NUMBER, Datei BUILD_NUMBER oder git); 0 = unbekannt
    const int n = vek::buildNumber();
    return n > 0 ? QString::number(n) : QStringLiteral("dev");
}

// Ab dieser Länge kürzt «E-Mail öffnen» den Text (lange mailto-Adressen scheitern in manchen Mailprogrammen)
constexpr int kMailtoLimit = 1500;

} // namespace

bool validEmail(const QString& email)
{
    static const QRegularExpression re(QStringLiteral(R"(^[^@\s,;<>"]+@[^@\s,;<>"]+\.[^@\s,;<>"]{2,}$)"));
    return email.size() <= 254 && re.match(email).hasMatch();
}

QUrl endpoint()
{
    const QString env = qEnvironmentVariable("VEK_FEEDBACK_URL");
    return QUrl(env.isEmpty() ? QString::fromLatin1(DefaultUrl) : env);
}

QUrl challengeUrl()
{
    QUrl url = endpoint();
    url.setQuery(QStringLiteral("challenge"));
    return url;
}

QString kindKey(Kind kind)
{
    switch (kind) {
    case Kind::Bug: return QStringLiteral("bug");
    case Kind::Wish: return QStringLiteral("wish");
    case Kind::Praise: return QStringLiteral("praise");
    case Kind::Question: return QStringLiteral("question");
    }
    return {};
}

QString kindName(Kind kind)
{
    switch (kind) {
    case Kind::Bug: return FeedbackDialog::tr("Fehler");
    case Kind::Wish: return FeedbackDialog::tr("Wunsch");
    case Kind::Praise: return FeedbackDialog::tr("Lob");
    case Kind::Question: return FeedbackDialog::tr("Frage");
    }
    return {};
}

SystemInfo SystemInfo::current(const QString& perspective)
{
    SystemInfo info;
    info.version = QCoreApplication::applicationVersion();
    if (info.version.isEmpty())
        info.version = QStringLiteral("?");
    info.build = buildNumber();
    info.os = QStringLiteral("%1 (%2, %3)").arg(QSysInfo::prettyProductName(), QSysInfo::kernelVersion(), QSysInfo::currentCpuArchitecture());
    info.language = activeLanguage();
    info.perspective = perspective;
    return info;
}

QList<QPair<QString, QString>> SystemInfo::lines() const
{
    return {{FeedbackDialog::tr("Version"), version},
            {FeedbackDialog::tr("Build"), build},
            {FeedbackDialog::tr("Betriebssystem"), os},
            {FeedbackDialog::tr("Sprache"), language},
            {FeedbackDialog::tr("Perspektive"), perspective}};
}

QJsonObject SystemInfo::toJson() const
{
    return {{QStringLiteral("version"), version},
            {QStringLiteral("build"), build},
            {QStringLiteral("os"), os},
            {QStringLiteral("language"), language},
            {QStringLiteral("perspective"), perspective}};
}

QString SystemInfo::text() const
{
    QStringList out;
    for (const auto& [label, value] : lines())
        out << label + QStringLiteral(": ") + value;
    return out.join(QLatin1Char('\n'));
}

std::optional<Challenge> Challenge::fromJson(const QByteArray& json)
{
    const QJsonObject o = QJsonDocument::fromJson(json).object();
    Challenge c;
    c.algorithm = o.value(QStringLiteral("algorithm")).toString();
    c.challenge = o.value(QStringLiteral("challenge")).toString().toLower();
    c.salt = o.value(QStringLiteral("salt")).toString();
    c.signature = o.value(QStringLiteral("signature")).toString();
    c.maxNumber = o.value(QStringLiteral("maxnumber")).toInteger(o.value(QStringLiteral("maxNumber")).toInteger(1000000));
    static const QRegularExpression hex(QStringLiteral("^[0-9a-f]{64}$"));
    // Obergrenze: ein fremder Server soll den Rechner nicht minutenlang rechnen lassen
    if (c.algorithm != QLatin1String("SHA-256") || !hex.match(c.challenge).hasMatch() || c.salt.isEmpty() || c.signature.isEmpty()
        || c.maxNumber <= 0 || c.maxNumber > 20000000)
        return std::nullopt;
    return c;
}

qint64 solve(const Challenge& c, const std::atomic_bool* cancel)
{
    const QByteArray target = QByteArray::fromHex(c.challenge.toLatin1());
    if (target.size() != 32)
        return -1;
    QByteArray buffer = c.salt.toUtf8();
    const qsizetype base = buffer.size();
    QCryptographicHash hash(QCryptographicHash::Sha256);
    for (qint64 n = 0; n <= c.maxNumber; ++n) {
        if (cancel && (n & 0x3ff) == 0 && cancel->load(std::memory_order_relaxed))
            return -1;
        buffer.truncate(base);
        buffer.append(QByteArray::number(n));
        hash.reset();
        hash.addData(buffer);
        if (hash.resultView() == target)
            return n;
    }
    return -1;
}

QByteArray solutionPayload(const Challenge& c, qint64 number, qint64 tookMs)
{
    const QJsonObject o{{QStringLiteral("algorithm"), c.algorithm},
                        {QStringLiteral("challenge"), c.challenge},
                        {QStringLiteral("number"), number},
                        {QStringLiteral("salt"), c.salt},
                        {QStringLiteral("signature"), c.signature},
                        {QStringLiteral("took"), tookMs}};
    return QJsonDocument(o).toJson(QJsonDocument::Compact).toBase64();
}

QString Message::subject() const
{
    return QStringLiteral("TANGENTA-Feedback: %1 (%2)").arg(kindName(kind), FeedbackDialog::tr("Programm"));
}

QString Message::plainText() const
{
    QString out = subject() + QStringLiteral("\n\n") + text.trimmed() + QLatin1Char('\n');
    if (!email.trimmed().isEmpty())
        out += QStringLiteral("\n%1: %2\n").arg(FeedbackDialog::tr("E-Mail"), email.trimmed());
    if (system)
        out += QLatin1Char('\n') + system->text() + QLatin1Char('\n');
    return out;
}

QJsonObject Message::toJson() const
{
    QJsonObject o{{QStringLiteral("kind"), kindKey(kind)},
                  {QStringLiteral("message"), text.trimmed()},
                  {QStringLiteral("source"), QStringLiteral("app")},
                  {QStringLiteral("lang"), activeLanguage()}};
    if (!email.trimmed().isEmpty())
        o.insert(QStringLiteral("email"), email.trimmed());
    if (system)
        o.insert(QStringLiteral("system"), system->toJson());
    return o;
}

bool Message::mailtoShortened() const
{
    return text.trimmed().size() > kMailtoLimit;
}

QUrl Message::mailto() const
{
    Message shortened = *this;
    if (mailtoShortened())
        shortened.text = text.trimmed().left(kMailtoLimit) + QStringLiteral(" […]\n\n")
                         + FeedbackDialog::tr("(Gekürzt; der ganze Text liegt in der Zwischenablage.)");
    QString body = shortened.plainText();
    body = body.mid(body.indexOf(QLatin1Char('\n')) + 1).trimmed() + QLatin1Char('\n'); // Betreff steht im Betreff
    body.replace(QLatin1Char('\n'), QStringLiteral("\r\n"));
    return QUrl::fromEncoded("mailto:" + QByteArray(MailAddress) + "?subject=" + QUrl::toPercentEncoding(subject())
                             + "&body=" + QUrl::toPercentEncoding(body));
}

QString Result::text() const
{
    if (ok)
        return FeedbackDialog::tr("Vielen Dank! Ihr Feedback ist angekommen.");
    if (offline)
        return FeedbackDialog::tr("Keine Verbindung zu tangenta.ch. Prüfen Sie die Internetverbindung, oder senden Sie den Text "
                                  "per E-Mail.");
    if (code == QLatin1String("rate_limited"))
        return FeedbackDialog::tr("Von Ihrem Anschluss kamen in der letzten Stunde schon mehrere Nachrichten. Bitte später noch "
                                  "einmal versuchen oder per E-Mail senden.");
    if (code == QLatin1String("invalid_email"))
        return FeedbackDialog::tr("Der Server hat die E-Mail-Adresse nicht angenommen. Bitte prüfen Sie sie.");
    if (code == QLatin1String("too_many_links"))
        return FeedbackDialog::tr("Bitte höchstens zwei Links in die Nachricht schreiben.");
    if (code == QLatin1String("message_empty") || code == QLatin1String("message_too_long"))
        return FeedbackDialog::tr("Die Nachricht ist leer oder länger als %1 Zeichen.").arg(MaxMessage);
    if (code.startsWith(QLatin1String("challenge")) || code == QLatin1String("unsolved"))
        return FeedbackDialog::tr("Die Sicherheitsprüfung ist fehlgeschlagen. Bitte noch einmal senden.");
    if (code == QLatin1String("not_configured") || httpStatus == 503)
        return FeedbackDialog::tr("Der Feedback-Dienst ist im Moment nicht verfügbar. Bitte senden Sie den Text per E-Mail.");
    return FeedbackDialog::tr("Der Server hat die Nachricht nicht angenommen (%1). Bitte senden Sie den Text per E-Mail.")
        .arg(code.isEmpty() ? QString::number(httpStatus) : code);
}

// --- Senden ---------------------------------------------------------------------------------------------------------

Sender::Sender(QObject* parent)
    : QObject(parent)
{
    QNetworkProxyFactory::setUseSystemConfiguration(true); // Proxy des Systems (Firmennetze)
    m_net = new QNetworkAccessManager(this);
}

Sender::~Sender()
{
    cancel();
    if (m_thread)
        m_thread->wait();
}

namespace {

QNetworkRequest request(const QUrl& url)
{
    QNetworkRequest r(url);
    r.setTransferTimeout(20000);
    r.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("TANGENTA/%1 (Feedback)").arg(QCoreApplication::applicationVersion()));
    r.setRawHeader("Accept", "application/json");
    return r;
}

} // namespace

void Sender::send(const Message& message)
{
    if (m_busy)
        return;
    m_busy = true;
    m_message = message;
    m_cancel = std::make_shared<std::atomic_bool>(false);
    emit progress(FeedbackDialog::tr("Verbindung zu tangenta.ch …"));
    QNetworkReply* reply = m_net->get(request(challengeUrl()));
    m_reply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (!m_busy || reply != m_reply)
            return;
        m_reply = nullptr;
        if (reply->error() != QNetworkReply::NoError) {
            finish(resultOf(reply));
            return;
        }
        const std::optional<Challenge> c = Challenge::fromJson(reply->readAll());
        if (!c) {
            Result r;
            r.httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            r.code = QStringLiteral("challenge_unreadable");
            finish(r);
            return;
        }
        emit progress(FeedbackDialog::tr("Sicherheitsprüfung …"));
        // Arbeitsnachweis im Arbeitsfaden, die Oberfläche bleibt bedienbar
        auto cancel = m_cancel;
        auto number = std::make_shared<qint64>(-1);
        QElapsedTimer timer;
        timer.start();
        const Challenge challenge = *c;
        QThread* thread = QThread::create([challenge, cancel, number] { *number = solve(challenge, cancel.get()); });
        m_thread = thread;
        connect(thread, &QThread::finished, thread, &QObject::deleteLater);
        connect(thread, &QThread::finished, this, [this, challenge, cancel, number, timer] {
            if (cancel->load() || !m_busy)
                return;
            if (*number < 0) {
                Result r;
                r.code = QStringLiteral("unsolved");
                finish(r);
                return;
            }
            post(challenge, *number, timer.elapsed());
        });
        thread->start();
    });
}

void Sender::post(const Challenge& c, qint64 number, qint64 tookMs)
{
    QJsonObject body = m_message.toJson();
    body.insert(QStringLiteral("altcha"), QString::fromLatin1(solutionPayload(c, number, tookMs)));
    QNetworkRequest r = request(endpoint());
    r.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    emit progress(FeedbackDialog::tr("Wird gesendet …"));
    QNetworkReply* reply = m_net->post(r, QJsonDocument(body).toJson(QJsonDocument::Compact));
    m_reply = reply;
    connect(reply, &QNetworkReply::finished, this, [this, reply] {
        reply->deleteLater();
        if (!m_busy || reply != m_reply)
            return;
        m_reply = nullptr;
        finish(resultOf(reply));
    });
}

Result Sender::resultOf(QNetworkReply* reply) const
{
    Result r;
    r.httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (r.httpStatus == 0) {
        r.offline = true; // keine Antwort: Name nicht gefunden, Verbindung abgelehnt, Zeitüberschreitung …
        r.code = QStringLiteral("network");
        return r;
    }
    const QJsonObject o = QJsonDocument::fromJson(reply->readAll()).object();
    r.code = o.value(QStringLiteral("code")).toString();
    r.ok = reply->error() == QNetworkReply::NoError && o.value(QStringLiteral("ok")).toBool();
    if (!r.ok && r.code.isEmpty())
        r.code = QStringLiteral("http_%1").arg(r.httpStatus);
    return r;
}

void Sender::finish(const Result& result)
{
    m_busy = false;
    emit finished(result);
}

void Sender::cancel()
{
    if (m_cancel)
        m_cancel->store(true);
    m_busy = false; // vor abort(): finished() kommt sofort und soll nichts mehr melden
    if (m_reply)
        m_reply->abort();
    m_reply = nullptr;
}

} // namespace feedback

// --- Dialog -----------------------------------------------------------------------------------------------------------

namespace {

// Grosses Häkchen im Kreis für die Dankesseite (Farbe aus dem Schema)
QPixmap doneMark(int side, qreal dpr)
{
    QPixmap pm(QSize(side, side) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    const QColor c = theme::color(theme::Ui::Success);
    QColor soft = c;
    soft.setAlphaF(0.14);
    p.setPen(Qt::NoPen);
    p.setBrush(soft);
    p.drawEllipse(QRectF(0, 0, side, side));
    p.setPen(QPen(c, side * 0.075, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(QRectF(side * 0.12, side * 0.12, side * 0.76, side * 0.76));
    QPainterPath tick;
    tick.moveTo(side * 0.32, side * 0.52);
    tick.lineTo(side * 0.45, side * 0.64);
    tick.lineTo(side * 0.69, side * 0.38);
    p.drawPath(tick);
    return pm;
}

QString privacyUrl()
{
    const QString lang = activeLanguage().left(2);
    if (lang == QLatin1String("de"))
        return QStringLiteral("https://tangenta.ch/datenschutz.html#feedback");
    if (lang == QLatin1String("fr") || lang == QLatin1String("it"))
        return QStringLiteral("https://tangenta.ch/%1/privacy.html#feedback").arg(lang);
    return QStringLiteral("https://tangenta.ch/en/privacy.html#feedback");
}

QLabel* fieldLabel(const QString& text, QWidget* buddy, QWidget* parent)
{
    auto* l = new QLabel(text, parent);
    l->setObjectName(QStringLiteral("feedbackFieldLabel"));
    l->setBuddy(buddy);
    return l;
}

} // namespace

FeedbackDialog::FeedbackDialog(const feedback::SystemInfo& info, QWidget* parent)
    : QDialog(parent)
    , m_info(info)
{
    using namespace feedback;
    setObjectName(QStringLiteral("feedbackDialog"));
    setWindowTitle(tr("Feedback senden"));
    setProperty("helpTopic", QStringLiteral("dlg-feedback"));
    m_sender = new Sender(this);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    m_pages = new QStackedWidget(this);
    outer->addWidget(m_pages);

    // --- Seite 1: Formular
    auto* form = new QWidget(m_pages);
    auto* column = new QVBoxLayout(form);
    column->setContentsMargins(22, 18, 22, 16);
    column->setSpacing(6);

    auto* head = new QHBoxLayout;
    head->setSpacing(14);
    auto* picture = new QLabel(form);
    picture->setPixmap(icon(QStringLiteral("help-feedback")).pixmap(40, 40));
    picture->setAlignment(Qt::AlignTop);
    head->addWidget(picture);
    auto* titles = new QVBoxLayout;
    titles->setSpacing(2);
    auto* title = new QLabel(tr("Feedback senden"), form);
    title->setObjectName(QStringLiteral("feedbackTitle"));
    QFont big = title->font();
    big.setPointSizeF(big.pointSizeF() + 4);
    big.setWeight(QFont::DemiBold);
    title->setFont(big);
    titles->addWidget(title);
    auto* lead = new QLabel(tr("Was klappt nicht, was fehlt, was gefällt Ihnen? Jede Nachricht wird gelesen."), form);
    lead->setObjectName(QStringLiteral("feedbackLead"));
    lead->setWordWrap(true);
    titles->addWidget(lead);
    head->addLayout(titles, 1);
    head->setContentsMargins(0, 0, 30, 0); // Platz für den «?»-Knopf
    column->addLayout(head);
    column->addSpacing(12);

    // Art: vier Knöpfe als Segmentleiste
    auto* kindsRow = new QHBoxLayout;
    kindsRow->setSpacing(0);
    m_kinds = new QButtonGroup(this);
    m_kinds->setExclusive(true);
    const QList<Kind> kinds{Kind::Bug, Kind::Wish, Kind::Praise, Kind::Question};
    QWidget* firstKind = nullptr;
    for (int i = 0; i < kinds.size(); ++i) {
        auto* b = new QPushButton(kindName(kinds[i]), form);
        b->setObjectName(QStringLiteral("feedbackKind-") + kindKey(kinds[i]));
        b->setCheckable(true);
        b->setAutoDefault(false);
        b->setProperty("feedbackKind", true);
        b->setProperty("segment", i == 0 ? QStringLiteral("first") : i == kinds.size() - 1 ? QStringLiteral("last") : QStringLiteral("middle"));
        b->setCursor(Qt::PointingHandCursor);
        m_kinds->addButton(b, int(kinds[i]));
        kindsRow->addWidget(b);
        if (!firstKind)
            firstKind = b;
    }
    kindsRow->addStretch(1);
    column->addWidget(fieldLabel(tr("Art"), firstKind, form));
    column->addLayout(kindsRow);
    m_kinds->button(int(Kind::Bug))->setChecked(true);
    column->addSpacing(8);

    // Nachricht
    m_text = new QPlainTextEdit(form);
    m_text->setObjectName(QStringLiteral("feedbackMessage"));
    m_text->setTabChangesFocus(true);
    m_text->setMinimumHeight(150);
    column->addWidget(fieldLabel(tr("Nachricht"), m_text, form));
    column->addWidget(m_text, 1);
    m_count = new QLabel(form);
    m_count->setObjectName(QStringLiteral("feedbackCount"));
    m_count->setAlignment(Qt::AlignRight);
    column->addWidget(m_count);

    // E-Mail
    m_email = new QLineEdit(form);
    m_email->setObjectName(QStringLiteral("feedbackEmail"));
    m_email->setPlaceholderText(tr("name@beispiel.ch"));
    m_email->setClearButtonEnabled(true);
    column->addWidget(fieldLabel(tr("E-Mail (freiwillig, für eine Antwort)"), m_email, form));
    column->addWidget(m_email);
    m_emailHint = new QLabel(tr("Bitte eine gültige E-Mail-Adresse eingeben oder das Feld leer lassen."), form);
    m_emailHint->setObjectName(QStringLiteral("feedbackEmailHint"));
    m_emailHint->setVisible(false);
    column->addWidget(m_emailHint);
    column->addSpacing(8);

    // Systemangaben: Haken und aufklappbar genau das, was gesendet wird
    auto* systemRow = new QHBoxLayout;
#ifdef Q_OS_WIN
    m_system = new QCheckBox(tr("Version, Build und Windows-Version mitsenden"), form);
#else
    m_system = new QCheckBox(tr("Version, Build und Betriebssystem mitsenden"), form);
#endif
    m_system->setObjectName(QStringLiteral("feedbackSystem"));
    m_system->setChecked(true);
    systemRow->addWidget(m_system);
    systemRow->addStretch(1);
    m_detailsToggle = new QToolButton(form);
    m_detailsToggle->setObjectName(QStringLiteral("feedbackDetailsToggle"));
    m_detailsToggle->setText(tr("Was gesendet wird"));
    m_detailsToggle->setCheckable(true);
    m_detailsToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    m_detailsToggle->setArrowType(Qt::RightArrow);
    m_detailsToggle->setAutoRaise(true);
    m_detailsToggle->setCursor(Qt::PointingHandCursor);
    systemRow->addWidget(m_detailsToggle);
    column->addLayout(systemRow);
    m_details = new QLabel(form);
    m_details->setObjectName(QStringLiteral("feedbackDetails"));
    m_details->setTextFormat(Qt::PlainText);
    m_details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_details->setWordWrap(true);
    m_details->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    m_details->setText(m_info.text());
    m_details->setVisible(false);
    column->addWidget(m_details);
    connect(m_detailsToggle, &QToolButton::toggled, this, [this](bool open) {
        m_detailsToggle->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
        m_details->setVisible(open);
        adjustSize();
    });

    // Datenschutz
    auto* privacy = new QLabel(form); // Text mit Linkfarbe des Schemas, siehe theme::bind unten
    privacy->setObjectName(QStringLiteral("feedbackPrivacy"));
    privacy->setTextFormat(Qt::RichText);
    privacy->setWordWrap(true);
    privacy->setOpenExternalLinks(true);
    column->addSpacing(4);
    column->addWidget(privacy);
    column->addSpacing(10);

    // Fortschritt und Meldung
    m_progress = new QProgressBar(form);
    m_progress->setObjectName(QStringLiteral("feedbackProgress"));
    m_progress->setRange(0, 0);
    m_progress->setTextVisible(false);
    m_progress->setFixedHeight(4);
    m_progress->setVisible(false);
    column->addWidget(m_progress);
    m_status = new QLabel(form);
    m_status->setObjectName(QStringLiteral("feedbackStatus"));
    m_status->setWordWrap(true);
    m_status->setVisible(false);
    column->addWidget(m_status);

    // Knöpfe: links die Auswege, rechts Abbrechen und Senden
    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(8);
    m_fallback = new QWidget(form);
    auto* fallbackRow = new QHBoxLayout(m_fallback);
    fallbackRow->setContentsMargins(0, 0, 0, 0);
    fallbackRow->setSpacing(8);
    m_copy = new QPushButton(tr("Text kopieren"), m_fallback);
    m_copy->setObjectName(QStringLiteral("feedbackCopy"));
    m_copy->setAutoDefault(false);
    m_mail = new QPushButton(tr("E-Mail öffnen"), m_fallback);
    m_mail->setObjectName(QStringLiteral("feedbackMail"));
    m_mail->setAutoDefault(false);
    m_mail->setToolTip(tr("Öffnet Ihr Mailprogramm mit einer Nachricht an %1").arg(QString::fromLatin1(MailAddress)));
    fallbackRow->addWidget(m_copy);
    fallbackRow->addWidget(m_mail);
    m_fallback->setVisible(false);
    buttons->addWidget(m_fallback);
    buttons->addStretch(1);
    m_cancel = new QPushButton(tr("Abbrechen"), form);
    m_cancel->setObjectName(QStringLiteral("feedbackCancel"));
    m_cancel->setAutoDefault(false);
    m_send = new QPushButton(tr("Senden"), form);
    m_send->setObjectName(QStringLiteral("feedbackSend"));
    m_send->setDefault(true);
    buttons->addWidget(m_cancel);
    buttons->addWidget(m_send);
    column->addSpacing(6);
    column->addLayout(buttons);
    m_pages->addWidget(form);

    // --- Seite 2: Dank
    auto* done = new QWidget(m_pages);
    done->setObjectName(QStringLiteral("feedbackDone"));
    auto* doneColumn = new QVBoxLayout(done);
    doneColumn->setContentsMargins(28, 34, 28, 18);
    doneColumn->setSpacing(10);
    doneColumn->addStretch(1);
    auto* mark = new QLabel(done);
    mark->setObjectName(QStringLiteral("feedbackDoneMark"));
    mark->setAlignment(Qt::AlignHCenter);
    doneColumn->addWidget(mark);
    auto* thanks = new QLabel(tr("Vielen Dank!"), done);
    thanks->setObjectName(QStringLiteral("feedbackTitle"));
    thanks->setFont(big);
    thanks->setAlignment(Qt::AlignHCenter);
    doneColumn->addWidget(thanks);
    m_doneText = new QLabel(done);
    m_doneText->setObjectName(QStringLiteral("feedbackLead"));
    m_doneText->setAlignment(Qt::AlignHCenter);
    m_doneText->setWordWrap(true);
    doneColumn->addWidget(m_doneText);
    doneColumn->addStretch(2);
    auto* doneButtons = new QHBoxLayout;
    doneButtons->addStretch(1);
    m_close = new QPushButton(tr("Schliessen"), done);
    m_close->setObjectName(QStringLiteral("feedbackClose"));
    m_close->setDefault(true);
    doneButtons->addWidget(m_close);
    doneColumn->addLayout(doneButtons);
    m_pages->addWidget(done);

    static const QString kSheet = QStringLiteral(R"(
        QLabel#feedbackTitle { color: @text; }
        QLabel#feedbackLead, QLabel#feedbackCount, QLabel#feedbackPrivacy { color: @mutedText; }
        QLabel#feedbackFieldLabel { color: @text; font-weight: 600; margin-top: 2px; }
        QLabel#feedbackEmailHint { color: @error; }
        QLabel#feedbackDetails { background: @panel; color: @text; border: 1px solid @fieldBorder; border-radius: 6px;
            padding: 8px 10px; }
        QPushButton[feedbackKind="true"] { background: @field; color: @text; border: 1px solid @fieldBorder; padding: 6px 16px;
            min-width: 64px; border-radius: 0px; margin-left: -1px; }
        QPushButton[feedbackKind="true"][segment="first"] { border-top-left-radius: 6px; border-bottom-left-radius: 6px; margin-left: 0px; }
        QPushButton[feedbackKind="true"][segment="last"] { border-top-right-radius: 6px; border-bottom-right-radius: 6px; }
        QPushButton[feedbackKind="true"]:hover { background: @hover; border-color: @hoverBorder; }
        QPushButton[feedbackKind="true"]:checked { background: @checked; border-color: @checkedBorder; font-weight: 600; }
        QPushButton[feedbackKind="true"]:focus { border-color: @accent; }
        QToolButton#feedbackDetailsToggle { color: @blue; border: none; background: transparent; }
        QProgressBar#feedbackProgress { border: none; border-radius: 2px; background: @panel; }
        QProgressBar#feedbackProgress::chunk { background: @blue; border-radius: 2px; }
    )");
    theme::bind(this, [this, mark, privacy] {
        setStyleSheet(theme::css(kSheet));
        privacy->setText(tr("Die Nachricht geht nur an das TANGENTA-Team und wird nach 12 Monaten gelöscht. %1")
                             .arg(QStringLiteral("<a href=\"%1\" style=\"color: %3\">%2</a>")
                                      .arg(privacyUrl(), tr("Datenschutz").toHtmlEscaped(), theme::hex(theme::Ui::Blue))));
        mark->setPixmap(doneMark(72, devicePixelRatioF()));
        updateState();
    });

    connect(m_kinds, &QButtonGroup::idToggled, this, [this](int, bool checked) {
        if (checked)
            updatePlaceholder();
    });
    connect(m_text, &QPlainTextEdit::textChanged, this, [this] {
        updateCount();
        updateState();
    });
    connect(m_email, &QLineEdit::textChanged, this, &FeedbackDialog::updateState);
    connect(m_send, &QPushButton::clicked, this, &FeedbackDialog::send);
    connect(m_cancel, &QPushButton::clicked, this, &FeedbackDialog::reject);
    connect(m_close, &QPushButton::clicked, this, &FeedbackDialog::accept);
    connect(m_copy, &QPushButton::clicked, this, [this] {
        QGuiApplication::clipboard()->setText(message().plainText());
        m_status->setText(tr("Text kopiert. Sie können ihn in eine E-Mail an %1 einfügen.").arg(QString::fromLatin1(MailAddress)));
    });
    connect(m_mail, &QPushButton::clicked, this, [this] {
        const Message m = message();
        if (m.mailtoShortened())
            QGuiApplication::clipboard()->setText(m.plainText());
        QDesktopServices::openUrl(m.mailto());
    });
    connect(m_sender, &Sender::progress, this, [this](const QString& text) { m_status->setText(text); });
    connect(m_sender, &Sender::finished, this, &FeedbackDialog::showResult);

    updatePlaceholder();
    updateCount();
    updateState();
    setMinimumWidth(540);
    m_text->setFocus();
}

void FeedbackDialog::setKind(feedback::Kind kind)
{
    if (QAbstractButton* b = m_kinds->button(int(kind)))
        b->setChecked(true);
}

feedback::Message FeedbackDialog::message() const
{
    feedback::Message m;
    m.kind = feedback::Kind(std::max(0, m_kinds->checkedId()));
    m.text = m_text->toPlainText();
    m.email = m_email->text().trimmed();
    if (m_system->isChecked())
        m.system = m_info;
    return m;
}

void FeedbackDialog::updatePlaceholder()
{
    using feedback::Kind;
    switch (feedback::Kind(std::max(0, m_kinds->checkedId()))) {
    case Kind::Bug: m_text->setPlaceholderText(tr("Was haben Sie getan, was ist passiert und was hätten Sie erwartet?")); break;
    case Kind::Wish: m_text->setPlaceholderText(tr("Welche Funktion fehlt Ihnen, und wofür würden Sie sie brauchen?")); break;
    case Kind::Praise: m_text->setPlaceholderText(tr("Was gefällt Ihnen an TANGENTA?")); break;
    case Kind::Question: m_text->setPlaceholderText(tr("Ihre Frage zu TANGENTA")); break;
    }
}

void FeedbackDialog::updateCount()
{
    const int n = int(m_text->toPlainText().trimmed().size());
    m_count->setText(QStringLiteral("%1 / %2").arg(n).arg(feedback::MaxMessage));
    m_count->setStyleSheet(n > feedback::MaxMessage ? QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Error)) : QString());
}

void FeedbackDialog::updateState()
{
    if (!m_send)
        return;
    const QString email = m_email->text().trimmed();
    const bool emailOk = email.isEmpty() || feedback::validEmail(email);
    m_emailHint->setVisible(!emailOk);
    const int n = int(m_text->toPlainText().trimmed().size());
    const bool busy = m_sender->busy();
    m_send->setEnabled(!busy && emailOk && n > 0 && n <= feedback::MaxMessage);
}

void FeedbackDialog::setSending(bool sending)
{
    for (QWidget* w : std::initializer_list<QWidget*>{m_text, m_email, m_system})
        w->setEnabled(!sending);
    for (QAbstractButton* b : m_kinds->buttons())
        b->setEnabled(!sending);
    m_progress->setVisible(sending);
    if (sending) {
        m_fallback->setVisible(false);
        m_status->setStyleSheet(theme::hintStyle());
        m_status->setVisible(true);
    }
    updateState();
}

void FeedbackDialog::send()
{
    if (m_sender->busy() || !m_send->isEnabled())
        return;
    setSending(true);
    m_sender->send(message());
    updateState();
}

void FeedbackDialog::showResult(const feedback::Result& result)
{
    setSending(false);
    if (result.ok) {
        const QString email = m_email->text().trimmed();
        m_doneText->setText(email.isEmpty() ? tr("Ihr Feedback ist angekommen.")
                                            : tr("Ihr Feedback ist angekommen. Eine Antwort kommt an %1.").arg(email));
        m_pages->setCurrentIndex(1);
        m_close->setFocus();
        return;
    }
    m_status->setText(result.text());
    m_status->setStyleSheet(QStringLiteral("color: %1").arg(theme::hex(theme::Ui::Error)));
    m_status->setVisible(true);
    m_fallback->setVisible(true);
    m_send->setText(tr("Erneut senden"));
}

void FeedbackDialog::reject()
{
    if (m_sender->busy()) {
        // Abbrechen während des Sendens: zurück zum Formular
        m_sender->cancel();
        setSending(false);
        m_status->setText(tr("Senden abgebrochen."));
        return;
    }
    QDialog::reject();
}

} // namespace vek

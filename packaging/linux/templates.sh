# Vorlagen-Pakete je Sprache (ROKA 07.12.2026), eingebunden von build-deb.sh, build-rpm.sh (im Container)
# und common.sh (Probeinstallation).
#
# tangenta-templates-<sprache> legt die Vorlagen nach /usr/share/tangenta/vorlagen/<sprache>/<Kategorie>;
# TANGENTA zeigt den Ordner der Oberflächensprache, sonst en, sonst de. Bis 0.94 gab es ein Paket
# tangenta-templates mit den deutschen Vorlagen ohne Sprachebene; ab TEMPLATES_SPLIT ersetzen es die
# Sprachpakete (deb: leeres Übergangspaket, rpm: Obsoletes in tangenta-templates-de).

TEMPLATE_LANGUAGES="de en fr it"
TEMPLATES_SPLIT=0.95

# Kurzbeschreibung in der Sprache und auf Englisch
template_summary() {
    case "$1" in
        de) echo "Vorlagen für TANGENTA auf Deutsch / German templates for TANGENTA" ;;
        en) echo "English templates for TANGENTA" ;;
        fr) echo "Modèles pour TANGENTA en français / French templates for TANGENTA" ;;
        it) echo "Modelli per TANGENTA in italiano / Italian templates for TANGENTA" ;;
    esac
}

# Lange Beschreibung: ein Absatz in der Sprache, dann einer auf Englisch (Zeilen, Leerzeile dazwischen)
template_description() {
    local english=English
    case "$1" in
        de) english=German
            printf '%s\n' "Deutsche Vorlagen für den Vektorgrafik-Editor TANGENTA: Broschüren, Büro," \
                "Einladungen, Etiketten, Flyer, Karten, Kalender, Plakate, Visitenkarten und mehr." "" ;;
        fr) english=French
            printf '%s\n' "Modèles en français pour l'éditeur de graphiques vectoriels TANGENTA :" \
                "brochures, bureau, invitations, étiquettes, flyers, cartes, calendriers, affiches," \
                "cartes de visite et plus encore." "" ;;
        it) english=Italian
            printf '%s\n' "Modelli in italiano per l'editor di grafica vettoriale TANGENTA: opuscoli," \
                "ufficio, inviti, etichette, volantini, biglietti, calendari, manifesti, biglietti" \
                "da visita e altro." "" ;;
    esac
    printf '%s\n' "$english templates for the vector graphics editor TANGENTA: brochures, office," \
        "invitations, labels, flyers, cards, calendars, posters, business cards and more."
}

# stage_templates <sprache> <stage>: Vorlagen aus /src/packaging/templates/<sprache> nach
# <stage>/usr/share/tangenta/vorlagen/<sprache> (nur .vte, die Vorschaubilder .png nicht)
stage_templates() {
    local lang=$1 stage=$2
    if [ -z "$(find "/src/packaging/templates/$lang" -name '*.vte' -print -quit 2>/dev/null)" ]; then
        echo "Fehlt: packaging/templates/$lang/<Kategorie>/*.vte"
        return 1
    fi
    rm -rf "$stage"
    mkdir -p "$stage/usr/share/tangenta/vorlagen/$lang"
    (cd "/src/packaging/templates/$lang" && find . -name '*.vte' -exec install -Dm644 {} "$stage/usr/share/tangenta/vorlagen/$lang/{}" \;)
    echo "$(find "$stage" -name '*.vte' | wc -l) Vorlagen ($lang)"
}

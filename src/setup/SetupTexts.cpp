#include "SetupTexts.h"

#include <QHash>
#include <QLocale>

namespace vek::setup {

namespace {

// Reihenfolge der Spalten
const char* const kLanguages[] = {"de", "en", "fr", "it", "es", "pt", "zh"};
constexpr int kCount = 7;

struct Row {
    const char* key;
    const char* t[kCount];
};

// clang-format off
const Row kRows[] = {
    {"caption", {"%1 – Installation", "%1 – Setup", "%1 – Installation", "%1 – Installazione", "%1 – Instalación", "%1 – Instalação", "%1 – 安装"}},
    {"version", {"Version %1", "Version %1", "Version %1", "Versione %1", "Versión %1", "Versão %1", "版本 %1"}},
    {"dryrun", {"Probelauf: es wird nichts installiert", "Dry run: nothing is installed", "Essai : rien n’est installé", "Prova: non viene installato nulla", "Prueba: no se instala nada", "Simulação: nada é instalado", "演示模式：不会安装任何内容"}},
    {"back", {"Zurück", "Back", "Précédent", "Indietro", "Atrás", "Voltar", "上一步"}},
    {"next", {"Weiter", "Next", "Suivant", "Avanti", "Siguiente", "Avançar", "下一步"}},
    {"install", {"Installieren", "Install", "Installer", "Installa", "Instalar", "Instalar", "安装"}},
    {"apply", {"Übernehmen", "Apply", "Appliquer", "Applica", "Aplicar", "Aplicar", "应用"}},
    {"cancel", {"Abbrechen", "Cancel", "Annuler", "Annulla", "Cancelar", "Cancelar", "取消"}},
    {"close", {"Schliessen", "Close", "Fermer", "Chiudi", "Cerrar", "Fechar", "关闭"}},
    {"finish", {"Fertig stellen", "Finish", "Terminer", "Fine", "Finalizar", "Concluir", "完成"}},
    {"browse", {"Durchsuchen …", "Browse …", "Parcourir …", "Sfoglia …", "Examinar …", "Procurar …", "浏览…"}},
    {"reset", {"Zurücksetzen", "Reset", "Réinitialiser", "Ripristina", "Restablecer", "Redefinir", "重置"}},
    {"all", {"Alle", "All", "Tout", "Tutti", "Todos", "Todos", "全选"}},
    {"none", {"Keine", "None", "Aucun", "Nessuno", "Ninguno", "Nenhum", "全不选"}},
    {"recommended", {"Empfohlen", "Recommended", "Recommandés", "Consigliati", "Recomendados", "Recomendados", "推荐"}},
    {"search", {"Suchen …", "Search …", "Rechercher …", "Cerca …", "Buscar …", "Pesquisar …", "搜索…"}},
    {"yes", {"Ja", "Yes", "Oui", "Sì", "Sí", "Sim", "是"}},
    {"no", {"Nein", "No", "Non", "No", "No", "Não", "否"}},
    {"retry", {"Wiederholen", "Retry", "Réessayer", "Riprova", "Reintentar", "Tentar novamente", "重试"}},

    {"license.title", {"Lizenz: GNU General Public License, Version 3", "License: GNU General Public License, version 3", "Licence : GNU General Public License, version 3", "Licenza: GNU General Public License, versione 3", "Licencia: GNU General Public License, versión 3", "Licença: GNU General Public License, versão 3", "许可证：GNU 通用公共许可证第 3 版"}},
    {"license.intro", {"TANGENTA ist freie Software. Sie dürfen das Programm für jeden Zweck nutzen, weitergeben und verändern. Verbindlich ist der englische Originaltext:",
                       "TANGENTA is free software. You may use it for any purpose, share it and change it. The English original below is the binding text:",
                       "TANGENTA est un logiciel libre. Vous pouvez l’utiliser à toutes fins, le redistribuer et le modifier. Seul le texte original anglais fait foi :",
                       "TANGENTA è software libero. Potete usarlo per qualsiasi scopo, distribuirlo e modificarlo. Fa fede il testo originale inglese:",
                       "TANGENTA es software libre. Puede usarlo para cualquier fin, compartirlo y modificarlo. El texto vinculante es el original en inglés:",
                       "O TANGENTA é software livre. Você pode usá-lo para qualquer finalidade, compartilhá-lo e alterá-lo. O texto vinculante é o original em inglês:",
                       "TANGENTA 是自由软件。您可以出于任何目的使用、分发和修改它。以下英文原文为具有约束力的文本："}},
    {"license.read", {"Ich habe die Lizenzbedingungen gelesen", "I have read the license terms", "J’ai lu les conditions de la licence", "Ho letto le condizioni di licenza", "He leído las condiciones de la licencia", "Li os termos da licença", "我已阅读许可条款"}},
    {"license.note", {"Für die Nutzung müssen Sie nichts annehmen: Die GPL regelt, unter welchen Bedingungen Sie TANGENTA weitergeben und verändern.",
                      "Using TANGENTA requires no acceptance: the GPL sets the conditions for sharing and changing it.",
                      "L’utilisation ne requiert aucune acceptation : la GPL fixe les conditions de redistribution et de modification.",
                      "L’uso non richiede alcuna accettazione: la GPL stabilisce le condizioni per distribuire e modificare il programma.",
                      "El uso no requiere ninguna aceptación: la GPL fija las condiciones para compartirlo y modificarlo.",
                      "O uso não exige aceitação: a GPL define as condições para compartilhar e alterar o programa.",
                      "使用本软件无需接受任何条款：GPL 规定的是分发和修改的条件。"}},

    {"type.title", {"Wie möchten Sie TANGENTA installieren?", "How would you like to install TANGENTA?", "Comment souhaitez-vous installer TANGENTA ?", "Come volete installare TANGENTA?", "¿Cómo desea instalar TANGENTA?", "Como você deseja instalar o TANGENTA?", "您希望如何安装 TANGENTA？"}},
    {"type.typical", {"Typische Installation", "Typical installation", "Installation standard", "Installazione tipica", "Instalación típica", "Instalação típica", "典型安装"}},
    {"type.typical.text", {"Empfohlen. TANGENTA mit allen KI-Modellen, allen mitgelieferten Schriften und den Vorlagen in Ihrer Sprache.",
                           "Recommended. TANGENTA with all AI models, all bundled fonts and the templates in your language.",
                           "Recommandé. TANGENTA avec tous les modèles d’IA, toutes les polices fournies et les gabarits dans votre langue.",
                           "Consigliata. TANGENTA con tutti i modelli IA, tutti i font forniti e i modelli nella vostra lingua.",
                           "Recomendada. TANGENTA con todos los modelos de IA, todas las fuentes incluidas y las plantillas en su idioma.",
                           "Recomendada. O TANGENTA com todos os modelos de IA, todas as fontes incluídas e os modelos no seu idioma.",
                           "推荐。安装 TANGENTA 及全部 AI 模型、全部附带字体和您所用语言的模板。"}},
    {"type.custom", {"Angepasste Installation …", "Custom installation …", "Installation personnalisée …", "Installazione personalizzata …", "Instalación personalizada …", "Instalação personalizada …", "自定义安装…"}},
    {"type.custom.text", {"Sie wählen selbst, welche KI-Modelle, Schriften und Vorlagen installiert werden und wohin.",
                          "Choose which AI models, fonts and templates are installed, and where.",
                          "Choisissez vous-même les modèles d’IA, les polices et les gabarits à installer, et l’emplacement.",
                          "Scegliete voi quali modelli IA, font e modelli installare e dove.",
                          "Elija qué modelos de IA, fuentes y plantillas se instalan y dónde.",
                          "Escolha quais modelos de IA, fontes e modelos serão instalados e onde.",
                          "自行选择要安装的 AI 模型、字体和模板以及安装位置。"}},
    {"part.program", {"Programm", "Program", "Programme", "Programma", "Programa", "Programa", "程序"}},
    {"part.models", {"KI-Modelle (%1)", "AI models (%1)", "Modèles d’IA (%1)", "Modelli IA (%1)", "Modelos de IA (%1)", "Modelos de IA (%1)", "AI 模型（%1 个）"}},
    {"part.models.download", {"%1 davon werden während der Installation geladen", "%1 of them downloaded during installation", "dont %1 téléchargés pendant l’installation", "di cui %1 scaricati durante l’installazione", "%1 se descargan durante la instalación", "%1 baixados durante a instalação", "其中 %1 在安装时下载"}},
    {"part.fonts", {"Schriften (%1 Familien, in Windows für alle Programme)", "Fonts (%1 families, in Windows for all programs)", "Polices (%1 familles, dans Windows pour tous les programmes)", "Font (%1 famiglie, in Windows per tutti i programmi)", "Fuentes (%1 familias, en Windows para todos los programas)", "Fontes (%1 famílias, no Windows para todos os programas)", "字体（%1 个字族，安装到 Windows，所有程序可用）"}},
    {"part.templates", {"Vorlagen (%1)", "Templates (%1)", "Gabarits (%1)", "Modelli (%1)", "Plantillas (%1)", "Modelos (%1)", "模板（%1）"}},
    // DirectML für die Grafikkarte (Microsoft, von nuget.org geladen; ROKA 16.12.2026)
    {"part.directml", {"DirectML für die Grafikkarte", "DirectML for the graphics card", "DirectML pour la carte graphique", "DirectML per la scheda grafica", "DirectML para la tarjeta gráfica", "DirectML para a placa de vídeo", "显卡用 DirectML"}},
    {"part.directml.offline", {"von Microsoft, im Setup enthalten", "from Microsoft, included in the setup", "de Microsoft, inclus dans l’installation", "di Microsoft, incluso nell’installazione", "de Microsoft, incluido en el instalador", "da Microsoft, incluído no instalador", "来自 Microsoft，已包含在安装程序中"}},
    {"part.directml.note", {"von Microsoft, wird von nuget.org geladen", "from Microsoft, downloaded from nuget.org", "de Microsoft, téléchargé depuis nuget.org", "di Microsoft, scaricato da nuget.org", "de Microsoft, se descarga de nuget.org", "da Microsoft, baixado de nuget.org", "来自 Microsoft，从 nuget.org 下载"}},
    {"part.total", {"Zusammen", "Total", "Total", "Totale", "Total", "Total", "合计"}},
    {"space.needed", {"%1 auf Laufwerk %2 benötigt (%3 frei)", "%1 needed on drive %2 (%3 free)", "%1 requis sur le lecteur %2 (%3 libres)", "%1 necessari sull’unità %2 (%3 liberi)", "%1 necesarios en la unidad %2 (%3 libres)", "%1 necessários na unidade %2 (%3 livres)", "驱动器 %2 需要 %1（可用 %3）"}},
    {"space.short", {"Auf Laufwerk %1 ist nicht genug Platz frei (%2 benötigt, %3 frei).", "Not enough free space on drive %1 (%2 needed, %3 free).", "Espace libre insuffisant sur le lecteur %1 (%2 requis, %3 libres).", "Spazio libero insufficiente sull’unità %1 (%2 necessari, %3 liberi).", "No hay suficiente espacio libre en la unidad %1 (%2 necesarios, %3 libres).", "Espaço livre insuficiente na unidade %1 (%2 necessários, %3 livres).", "驱动器 %1 可用空间不足（需要 %2，可用 %3）。"}},

    {"custom.title", {"Angepasste Installation", "Custom installation", "Installation personnalisée", "Installazione personalizzata", "Instalación personalizada", "Instalação personalizada", "自定义安装"}},
    {"tab.models", {"Modelle", "Models", "Modèles d’IA", "Modelli IA", "Modelos IA", "Modelos de IA", "AI 模型"}},
    {"tab.fonts", {"Fonts", "Fonts", "Polices", "Font", "Fuentes", "Fontes", "字体"}},
    {"tab.templates", {"Vorlagen", "Templates", "Gabarits", "Modelli", "Plantillas", "Modelos", "模板"}},
    {"tab.languages", {"Sprachen und Vorlagen", "Languages and templates", "Langues et gabarits", "Lingue e modelli", "Idiomas y plantillas", "Idiomas e modelos", "语言和模板"}},
    {"col.model", {"Modell", "Model", "Modèle", "Modello", "Modelo", "Modelo", "模型"}},
    {"col.description", {"Wofür", "Used for", "Usage", "Uso", "Uso", "Uso", "用途"}},
    {"col.license", {"Lizenz", "License", "Licence", "Licenza", "Licencia", "Licença", "许可证"}},
    {"col.size", {"Grösse", "Size", "Taille", "Dimensione", "Tamaño", "Tamanho", "大小"}},
    {"col.family", {"Schriftfamilie", "Font family", "Famille de polices", "Famiglia di font", "Familia tipográfica", "Família da fonte", "字族"}},
    {"col.styles", {"Schnitte", "Styles", "Styles", "Stili", "Estilos", "Estilos", "字形"}},
    {"col.category", {"Kategorie", "Category", "Catégorie", "Categoria", "Categoría", "Categoria", "类别"}},
    {"col.count", {"Anzahl", "Count", "Nombre", "Numero", "Cantidad", "Quantidade", "数量"}},
    {"models.intro", {"KI-Modelle laufen auf Ihrem Computer, ohne Daten zu senden.", "AI models run on your computer without sending any data.", "Les modèles d’IA s’exécutent sur votre ordinateur sans envoyer de données.", "I modelli IA funzionano sul vostro computer senza inviare dati.", "Los modelos de IA se ejecutan en su equipo sin enviar datos.", "Os modelos de IA rodam no seu computador sem enviar dados.", "AI 模型在您的电脑上本地运行，不会发送任何数据。"}},
    {"models.online", {"Sie werden während der Installation geladen (huggingface.co, github.com) und anhand ihrer Prüfsumme geprüft.",
                       "They are downloaded during installation (huggingface.co, github.com) and verified by their checksum.",
                       "Ils sont téléchargés pendant l’installation (huggingface.co, github.com) et vérifiés par leur somme de contrôle.",
                       "Vengono scaricati durante l’installazione (huggingface.co, github.com) e verificati tramite checksum.",
                       "Se descargan durante la instalación (huggingface.co, github.com) y se verifican con su suma de comprobación.",
                       "São baixados durante a instalação (huggingface.co, github.com) e verificados pela soma de verificação.",
                       "它们在安装时下载（huggingface.co、github.com）并通过校验和验证。"}},
    {"models.directml", {"Grafikkarte nutzen: DirectML von Microsoft laden (%1 von nuget.org)", "Use the graphics card: download DirectML from Microsoft (%1 from nuget.org)", "Utiliser la carte graphique : télécharger DirectML de Microsoft (%1 depuis nuget.org)", "Usare la scheda grafica: scaricare DirectML di Microsoft (%1 da nuget.org)", "Usar la tarjeta gráfica: descargar DirectML de Microsoft (%1 desde nuget.org)", "Usar a placa de vídeo: baixar o DirectML da Microsoft (%1 de nuget.org)", "使用显卡：下载 Microsoft 的 DirectML（%1，来自 nuget.org）"}},
    {"models.directml.offline", {"Grafikkarte nutzen: DirectML von Microsoft installieren (%1, im Setup enthalten)", "Use the graphics card: install DirectML from Microsoft (%1, included in the setup)",
                                 "Utiliser la carte graphique : installer DirectML de Microsoft (%1, inclus dans l’installation)", "Usare la scheda grafica: installare DirectML di Microsoft (%1, incluso nell’installazione)",
                                 "Usar la tarjeta gráfica: instalar DirectML de Microsoft (%1, incluido en el instalador)", "Usar a placa de vídeo: instalar o DirectML da Microsoft (%1, incluído no instalador)",
                                 "使用显卡：安装 Microsoft 的 DirectML（%1，已包含在安装程序中）"}},
    {"models.directml.note", {"Lizenz von Microsoft, nicht quelloffen; wird neben das Programm gelegt und anhand der Prüfsumme geprüft. Ohne DirectML rechnen die Modelle mit WebGPU oder dem Prozessor.",
                              "Microsoft licence, not open source; placed next to the program and checked by its checksum. Without DirectML the models run with WebGPU or on the processor.",
                              "Licence de Microsoft, non libre ; placé à côté du programme et vérifié par sa somme de contrôle. Sans DirectML, les modèles utilisent WebGPU ou le processeur.",
                              "Licenza di Microsoft, non open source; viene messo accanto al programma e verificato tramite checksum. Senza DirectML i modelli usano WebGPU o il processore.",
                              "Licencia de Microsoft, no es de código abierto; se coloca junto al programa y se comprueba con su suma de verificación. Sin DirectML, los modelos usan WebGPU o el procesador.",
                              "Licença da Microsoft, não é código aberto; é colocado junto ao programa e verificado pela soma de verificação. Sem o DirectML, os modelos usam WebGPU ou o processador.",
                              "Microsoft 许可，非开源；放在程序旁边并按校验和检查。没有 DirectML 时，模型使用 WebGPU 或处理器。"}},
    {"models.offline", {"Sie sind in diesem Setup enthalten.", "They are included in this setup.", "Ils sont inclus dans ce programme d’installation.", "Sono inclusi in questo setup.", "Están incluidos en este instalador.", "Estão incluídos nesta instalação.", "它们已包含在本安装程序中。"}},
    {"models.always", {"immer dabei", "always included", "toujours inclus", "sempre incluso", "siempre incluido", "sempre incluído", "始终包含"}},
    {"model.defaultModel", {"Hintergrund entfernen («Mit KI freistellen»)", "Remove backgrounds («Cut out with AI»)", "Supprimer l’arrière-plan (« Détourer avec l’IA »)", "Rimuovere lo sfondo («Scontorna con IA»)", "Quitar el fondo («Recortar con IA»)", "Remover o fundo («Recortar com IA»)", "移除背景（“AI 抠图”）"}},
    {"model.lineArtModel", {"Strichzeichnung aus Fotos", "Line art from photos", "Dessin au trait à partir de photos", "Disegno al tratto da foto", "Dibujo lineal a partir de fotos", "Desenho de traço a partir de fotos", "从照片生成线稿"}},
    {"model.sketchModel", {"Skizze aus Fotos (Skizzenblock, Kohle)", "Sketch from photos (sketch pad, charcoal)", "Esquisse à partir de photos (carnet, fusain)", "Schizzo da foto (album, carboncino)", "Boceto a partir de fotos (cuaderno, carboncillo)", "Esboço a partir de fotos (bloco, carvão)", "从照片生成素描（速写本、炭笔）"}},
    {"model.depthModel", {"Tiefenkarte für Wasserfarben und 3D-Wirkung", "Depth map for watercolour and 3D effects", "Carte de profondeur pour aquarelle et effets 3D", "Mappa di profondità per acquerello ed effetti 3D", "Mapa de profundidad para acuarela y efectos 3D", "Mapa de profundidade para aquarela e efeitos 3D", "用于水彩和 3D 效果的深度图"}},
    {"model.styleEncoderModel", {"Stiltransfer: Malstil eines Bildes übertragen", "Style transfer: apply the painting style of a picture", "Transfert de style : appliquer le style d’un tableau", "Trasferimento di stile: applicare lo stile di un dipinto", "Transferencia de estilo: aplicar el estilo de un cuadro", "Transferência de estilo: aplicar o estilo de uma pintura", "风格迁移：套用画作的绘画风格"}},
    {"model.styleDecoderModel", {"Stiltransfer (zweiter Teil)", "Style transfer (second part)", "Transfert de style (deuxième partie)", "Trasferimento di stile (seconda parte)", "Transferencia de estilo (segunda parte)", "Transferência de estilo (segunda parte)", "风格迁移（第二部分）"}},
    {"model.upscaleModel", {"Bilder hochrechnen, beste Qualität", "Upscale images, best quality", "Agrandir les images, meilleure qualité", "Ingrandire le immagini, qualità migliore", "Ampliar imágenes, máxima calidad", "Ampliar imagens, melhor qualidade", "放大图像（最佳质量）"}},
    {"model.upscaleFastModel", {"Bilder hochrechnen, schnell", "Upscale images, fast", "Agrandir les images, rapide", "Ingrandire le immagini, veloce", "Ampliar imágenes, rápido", "Ampliar imagens, rápido", "放大图像（快速）"}},
    {"fonts.intro", {"Gewählte Schriften werden in Windows installiert und stehen allen Programmen zur Verfügung.", "Selected fonts are installed in Windows and available to all programs.", "Les polices choisies sont installées dans Windows et disponibles pour tous les programmes.", "I font scelti vengono installati in Windows e sono disponibili per tutti i programmi.", "Las fuentes elegidas se instalan en Windows y están disponibles para todos los programas.", "As fontes escolhidas são instaladas no Windows e ficam disponíveis para todos os programas.", "所选字体将安装到 Windows，所有程序均可使用。"}},
    {"fonts.note", {"Nicht gewählte Schriften werden nicht installiert; in Vorlagen zeigt TANGENTA dafür eine ähnliche Schrift.", "Fonts not selected are not installed; in templates TANGENTA shows a similar font instead.", "Les polices non choisies ne sont pas installées ; dans les gabarits, TANGENTA affiche une police semblable.", "I font non scelti non vengono installati; nei modelli TANGENTA mostra un font simile.", "Las fuentes no elegidas no se instalan; en las plantillas TANGENTA muestra una fuente parecida.", "As fontes não escolhidas não são instaladas; nos modelos, o TANGENTA mostra uma fonte semelhante.", "未选字体不会安装；模板中 TANGENTA 会以相似字体代替显示。"}},
    {"fonts.count", {"%1 von %2 Familien gewählt · %3", "%1 of %2 families selected · %3", "%1 familles sur %2 choisies · %3", "%1 di %2 famiglie scelte · %3", "%1 de %2 familias elegidas · %3", "%1 de %2 famílias escolhidas · %3", "已选 %1/%2 个字族 · %3"}},
    {"fonts.tooltip", {"%1 · Lizenz %2 · %3 Schnitte · %4", "%1 · license %2 · %3 styles · %4", "%1 · licence %2 · %3 styles · %4", "%1 · licenza %2 · %3 stili · %4", "%1 · licencia %2 · %3 estilos · %4", "%1 · licença %2 · %3 estilos · %4", "%1 · 许可证 %2 · %3 种字形 · %4"}},
    {"fonts.empty", {"Dieses Setup enthält keine Schriften.", "This setup contains no fonts.", "Ce programme d’installation ne contient aucune police.", "Questo setup non contiene font.", "Este instalador no contiene fuentes.", "Esta instalação não contém fontes.", "本安装程序不包含字体。"}},
    {"cat.san", {"Serifenlose Schriften", "Sans serif", "Sans empattement", "Senza grazie", "Sin serifa", "Sem serifa", "无衬线体"}},
    {"cat.ser", {"Serifenschriften", "Serif", "Avec empattement", "Con grazie", "Con serifa", "Com serifa", "衬线体"}},
    {"cat.dis", {"Titel- und Plakatschriften", "Display", "Titres et affiches", "Titoli e manifesti", "Títulos y carteles", "Títulos e cartazes", "标题与海报字体"}},
    {"cat.hand", {"Handschriften und Pinsel", "Script and brush", "Manuscrites et pinceau", "Calligrafiche e pennello", "Manuscritas y pincel", "Manuscritas e pincel", "手写与笔刷体"}},
    {"cat.tech", {"Technisch und Schreibmaschine", "Monospace and technical", "Techniques et machine à écrire", "Tecnici e macchina da scrivere", "Técnicas y máquina de escribir", "Técnicas e máquina de escrever", "等宽与技术字体"}},
    {"cat.dek", {"Dekorative Schriften", "Decorative", "Décoratives", "Decorativi", "Decorativas", "Decorativas", "装饰字体"}},
    {"cat.hist", {"Historische Schriften", "Historic", "Historiques", "Storici", "Históricas", "Históricas", "历史字体"}},
    {"templates.intro", {"Vorlagen für Flyer, Karten, Kalender und mehr, für alle Benutzer im Vorlagenordner.", "Templates for flyers, cards, calendars and more, in the template folder for all users.", "Gabarits pour flyers, cartes, calendriers et plus, dans le dossier commun à tous les utilisateurs.", "Modelli per volantini, biglietti, calendari e altro, nella cartella comune a tutti gli utenti.", "Plantillas para folletos, tarjetas, calendarios y más, en la carpeta común para todos los usuarios.", "Modelos para panfletos, cartões, calendários e muito mais, na pasta compartilhada por todos os usuários.", "传单、卡片、日历等模板，放在所有用户共用的模板文件夹中。"}},
    {"languages.program", {"Sprachen des Programms", "Program languages", "Langues du programme", "Lingue del programma", "Idiomas del programa", "Idiomas do programa", "程序语言"}},
    {"languages.templates", {"Sprachen der Vorlagen", "Template languages", "Langues des gabarits", "Lingue dei modelli", "Idiomas de las plantillas", "Idiomas dos modelos", "模板语言"}},
    {"languages.always", {"Immer dabei: Ausgangssprache des Programms und Rückfall der Hilfe", "Always included: source language of the program and fallback for the help",
                          "Toujours incluse : langue source du programme et langue de secours de l’aide", "Sempre inclusa: lingua di origine del programma e riserva per la guida",
                          "Siempre incluido: idioma de origen del programa y respaldo de la ayuda", "Sempre incluído: idioma de origem do programa e alternativa da ajuda",
                          "始终包含：程序的源语言及帮助的备用语言"}},
    {"languages.hint", {"Unabhängig voneinander: zum Beispiel das Programm auf Französisch mit deutschen und französischen Vorlagen.",
                        "Independent of each other: for example the program in French with German and French templates.",
                        "Indépendantes l’une de l’autre : par exemple le programme en français avec des gabarits allemands et français.",
                        "Indipendenti tra loro: ad esempio il programma in francese con modelli tedeschi e francesi.",
                        "Independientes entre sí: por ejemplo, el programa en francés con plantillas en alemán y francés.",
                        "Independentes entre si: por exemplo, o programa em francês com modelos em alemão e francês.",
                        "两者相互独立：例如程序使用法语，模板使用德语和法语。"}},
    {"templates.categories", {"Kategorien", "Categories", "Catégories", "Categorie", "Categorías", "Categorias", "类别"}},
    {"templates.count", {"%1 Vorlagen", "%1 templates", "%1 gabarits", "%1 modelli", "%1 plantillas", "%1 modelos", "%1 个模板"}},
    {"lang.de", {"Deutsch", "Deutsch", "Deutsch", "Deutsch", "Deutsch", "Deutsch", "Deutsch"}},
    {"lang.en", {"English", "English", "English", "English", "English", "English", "English"}},
    {"lang.fr", {"Français", "Français", "Français", "Français", "Français", "Français", "Français"}},
    {"lang.it", {"Italiano", "Italiano", "Italiano", "Italiano", "Italiano", "Italiano", "Italiano"}},
    {"lang.es", {"Español", "Español", "Español", "Español", "Español", "Español", "Español"}},
    {"lang.pt", {"Português", "Português", "Português", "Português", "Português", "Português", "Português"}},
    {"lang.zh", {"简体中文", "简体中文", "简体中文", "简体中文", "简体中文", "简体中文", "简体中文"}},
    {"tcat.Brochures", {"Broschüren", "Brochures", "Brochures", "Opuscoli", "Folletos", "Brochuras", "宣传册"}},
    {"tcat.Business-Cards", {"Visitenkarten", "Business cards", "Cartes de visite", "Biglietti da visita", "Tarjetas de visita", "Cartões de visita", "名片"}},
    {"tcat.Calendars", {"Kalender", "Calendars", "Calendriers", "Calendari", "Calendarios", "Calendários", "日历"}},
    {"tcat.Cards", {"Karten", "Cards", "Cartes", "Biglietti", "Tarjetas", "Cartões", "卡片"}},
    {"tcat.Clubs", {"Verein", "Clubs", "Associations", "Associazioni", "Asociaciones", "Associações", "社团"}},
    {"tcat.Flyers", {"Flyer", "Flyers", "Flyers", "Volantini", "Folletos sueltos", "Panfletos", "传单"}},
    {"tcat.Household", {"Haushalt", "Household", "Maison", "Casa", "Hogar", "Casa", "家居"}},
    {"tcat.Invitations", {"Einladungen", "Invitations", "Invitations", "Inviti", "Invitaciones", "Convites", "邀请函"}},
    {"tcat.Job-Applications", {"Bewerbung", "Job applications", "Candidatures", "Candidature", "Candidaturas", "Candidaturas", "求职申请"}},
    {"tcat.Labels", {"Etiketten", "Labels", "Étiquettes", "Etichette", "Etiquetas", "Etiquetas", "标签"}},
    {"tcat.Logos", {"Logos", "Logos", "Logos", "Loghi", "Logotipos", "Logotipos", "标志"}},
    {"tcat.Menus", {"Speisekarten", "Menus", "Menus", "Menu", "Menús", "Cardápios", "菜单"}},
    {"tcat.Office", {"Büro", "Office", "Bureau", "Ufficio", "Oficina", "Escritório", "办公"}},
    {"tcat.Posters", {"Plakate", "Posters", "Affiches", "Manifesti", "Carteles", "Cartazes", "海报"}},
    {"tcat.Presentations", {"Präsentationen", "Presentations", "Présentations", "Presentazioni", "Presentaciones", "Apresentações", "演示文稿"}},
    {"tcat.School", {"Schule", "School", "École", "Scuola", "Escuela", "Escola", "学校"}},
    {"tcat.Social-Media", {"Social Media", "Social media", "Réseaux sociaux", "Social media", "Redes sociales", "Redes sociais", "社交媒体"}},
    {"tcat.Vouchers-and-Certificates", {"Gutscheine und Urkunden", "Vouchers and certificates", "Bons et diplômes", "Buoni e attestati", "Vales y diplomas", "Vales e certificados", "礼券与证书"}},

    {"folder.title", {"Zielordner und Optionen", "Destination folder and options", "Dossier de destination et options", "Cartella di destinazione e opzioni", "Carpeta de destino y opciones", "Pasta de destino e opções", "目标文件夹和选项"}},
    {"folder.label", {"Installieren in:", "Install to:", "Installer dans :", "Installa in:", "Instalar en:", "Instalar em:", "安装到："}},
    {"folder.desktop", {"Verknüpfung auf dem Desktop", "Desktop shortcut", "Raccourci sur le Bureau", "Collegamento sul desktop", "Acceso directo en el escritorio", "Atalho na área de trabalho", "桌面快捷方式"}},
    {"folder.associate", {"Zeichnungen (.vek) und Vorlagen (.vte) mit TANGENTA öffnen", "Open drawings (.vek) and templates (.vte) with TANGENTA", "Ouvrir les dessins (.vek) et gabarits (.vte) avec TANGENTA", "Aprire disegni (.vek) e modelli (.vte) con TANGENTA", "Abrir dibujos (.vek) y plantillas (.vte) con TANGENTA", "Abrir desenhos (.vek) e modelos (.vte) com o TANGENTA", "用 TANGENTA 打开绘图 (.vek) 和模板 (.vte)"}},
    // Automatisch nach neuen Versionen suchen (ROKA 16.12.2026; pt = pt-BR)
    {"folder.updatecheck", {"Automatisch nach neuen Versionen suchen", "Check for new versions automatically", "Rechercher automatiquement les nouvelles versions", "Cercare automaticamente nuove versioni", "Buscar nuevas versiones automáticamente", "Procurar novas versões automaticamente", "自动检查新版本"}},
    {"folder.updatecheck.note", {"Dabei geht nur die Programmversion an api.github.com. Später änderbar in den Optionen von TANGENTA.",
                                 "Only the program version is sent to api.github.com. You can change this later in the TANGENTA options.",
                                 "Seule la version du programme est envoyée à api.github.com. Modifiable plus tard dans les options de TANGENTA.",
                                 "Viene inviata solo la versione del programma ad api.github.com. Modificabile in seguito nelle opzioni di TANGENTA.",
                                 "Solo se envía la versión del programa a api.github.com. Puede cambiarlo más tarde en las opciones de TANGENTA.",
                                 "Apenas a versão do programa é enviada para api.github.com. Você pode mudar isso depois nas opções do TANGENTA.",
                                 "仅向 api.github.com 发送程序版本号。以后可在 TANGENTA 的选项中更改。"}},
    {"folder.invalid", {"Bitte einen vollständigen Ordner auf einem lokalen Laufwerk angeben.", "Please enter a full folder path on a local drive.", "Veuillez indiquer un chemin complet sur un lecteur local.", "Indicate un percorso completo su un’unità locale.", "Indique una ruta completa en una unidad local.", "Informe um caminho completo em uma unidade local.", "请输入本地驱动器上的完整文件夹路径。"}},
    {"folder.note", {"Die Schriften installiert das Setup in Windows (C:\\Windows\\Fonts), die Vorlagen für alle Benutzer nach C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "The setup installs the fonts in Windows (C:\\Windows\\Fonts) and the templates for all users in C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "Le programme d’installation installe les polices dans Windows (C:\\Windows\\Fonts) et les gabarits pour tous les utilisateurs dans C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "Il setup installa i font in Windows (C:\\Windows\\Fonts) e i modelli per tutti gli utenti in C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "El instalador instala las fuentes en Windows (C:\\Windows\\Fonts) y las plantillas para todos los usuarios en C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "A instalação instala as fontes no Windows (C:\\Windows\\Fonts) e os modelos para todos os usuários em C:\\ProgramData\\Tangenta\\Vorlagen.",
                     "安装程序会将字体安装到 Windows（C:\\Windows\\Fonts），并将模板安装到所有用户共用的 C:\\ProgramData\\Tangenta\\Vorlagen。"}},
    {"folder.keepsetup", {"Setup-Dateien für spätere Änderungen behalten (%1)", "Keep setup files for later changes (%1)", "Conserver les fichiers d’installation pour des modifications ultérieures (%1)", "Conserva i file di installazione per modifiche successive (%1)", "Conservar los archivos de instalación para cambios posteriores (%1)", "Manter os arquivos de instalação para alterações posteriores (%1)", "保留安装文件以便日后更改（%1）"}},
    {"folder.keepsetup.note", {"Ohne sie fragen «Ändern» und «Reparieren» nach dem Setup dieser Version oder laden es herunter. Entfernen geht immer.", "Without them, “Change” and “Repair” ask for the setup of this version or download it. Removing always works.", "Sans eux, « Modifier » et « Réparer » demandent le programme d’installation de cette version ou le téléchargent. La suppression fonctionne toujours.", "Senza di essi, «Modifica» e «Ripara» chiedono il programma di installazione di questa versione o lo scaricano. La rimozione funziona sempre.", "Sin ellos, «Cambiar» y «Reparar» piden el instalador de esta versión o lo descargan. Quitar funciona siempre.", "Sem eles, «Alterar» e «Reparar» pedem o instalador desta versão ou o baixam. «Remover» sempre funciona.", "如果不保留，“更改”和“修复”会要求提供此版本的安装程序或将其下载。移除始终可用。"}},
    {"folder.choose", {"Zielordner wählen", "Choose destination folder", "Choisir le dossier de destination", "Scegli la cartella di destinazione", "Elegir carpeta de destino", "Escolher pasta de destino", "选择目标文件夹"}},

    {"progress.install", {"Installation läuft, bitte warten …", "Installing, please wait …", "Installation en cours, veuillez patienter …", "Installazione in corso, attendere …", "Instalando, espere por favor …", "Instalando, aguarde …", "正在安装，请稍候…"}},
    {"progress.upgrade", {"TANGENTA wird aktualisiert …", "Updating TANGENTA …", "Mise à jour de TANGENTA …", "Aggiornamento di TANGENTA …", "Actualizando TANGENTA …", "Atualizando o TANGENTA …", "正在更新 TANGENTA…"}},
    {"progress.modify", {"Änderungen werden übernommen …", "Applying changes …", "Application des modifications …", "Applicazione delle modifiche …", "Aplicando los cambios …", "Aplicando as alterações …", "正在应用更改…"}},
    {"progress.repair", {"TANGENTA wird repariert …", "Repairing TANGENTA …", "Réparation de TANGENTA …", "Riparazione di TANGENTA …", "Reparando TANGENTA …", "Reparando o TANGENTA …", "正在修复 TANGENTA…"}},
    {"progress.uninstall", {"TANGENTA wird entfernt …", "Removing TANGENTA …", "Suppression de TANGENTA …", "Rimozione di TANGENTA …", "Quitando TANGENTA …", "Removendo o TANGENTA …", "正在移除 TANGENTA…"}},
    {"progress.percent", {"%1 % abgeschlossen", "%1 % complete", "%1 % terminé", "%1 % completato", "%1 % completado", "%1 % concluído", "已完成 %1%"}},
    {"status.prepare", {"Wird vorbereitet …", "Preparing …", "Préparation …", "Preparazione …", "Preparando …", "Preparando …", "正在准备…"}},
    {"status.elevate", {"Bitte bestätigen Sie die Abfrage von Windows (Administratorrechte).", "Please confirm the Windows prompt (administrator rights).", "Veuillez confirmer la demande de Windows (droits d’administrateur).", "Confermate la richiesta di Windows (diritti di amministratore).", "Confirme la solicitud de Windows (derechos de administrador).", "Confirme a solicitação do Windows (direitos de administrador).", "请确认 Windows 提示（管理员权限）。"}},
    {"status.install", {"Wird installiert: %1", "Installing: %1", "Installation : %1", "Installazione: %1", "Instalando: %1", "Instalando: %1", "正在安装：%1"}},
    {"status.remove", {"Wird entfernt: %1", "Removing: %1", "Suppression : %1", "Rimozione: %1", "Quitando: %1", "Removendo: %1", "正在移除：%1"}},
    {"status.font", {"Schrift wird installiert: %1", "Installing font: %1", "Installation de la police : %1", "Installazione del font: %1", "Instalando fuente: %1", "Instalando a fonte: %1", "正在安装字体：%1"}},
    {"status.download", {"Wird geladen: %1 (%2 von %3)", "Downloading: %1 (%2 of %3)", "Téléchargement : %1 (%2 sur %3)", "Download: %1 (%2 di %3)", "Descargando: %1 (%2 de %3)", "Baixando: %1 (%2 de %3)", "正在下载：%1（%2 / %3）"}},
    {"status.model", {"KI-Modell wird abgelegt: %1", "Placing AI model: %1", "Mise en place du modèle d’IA : %1", "Copia del modello IA: %1", "Colocando el modelo de IA: %1", "Instalando o modelo de IA: %1", "正在放置 AI 模型：%1"}},
    {"status.finish", {"Wird abgeschlossen …", "Finishing …", "Finalisation …", "Completamento …", "Finalizando …", "Concluindo …", "正在完成…"}},
    {"status.cancelling", {"Wird abgebrochen, Änderungen werden rückgängig gemacht …", "Cancelling, undoing changes …", "Annulation, les modifications sont annulées …", "Annullamento, le modifiche vengono ripristinate …", "Cancelando, deshaciendo los cambios …", "Cancelando e desfazendo as alterações …", "正在取消并撤销更改…"}},

    {"done.install", {"TANGENTA ist installiert", "TANGENTA is installed", "TANGENTA est installé", "TANGENTA è installato", "TANGENTA está instalado", "O TANGENTA está instalado", "TANGENTA 已安装"}},
    {"done.upgrade", {"TANGENTA ist aktualisiert", "TANGENTA is up to date", "TANGENTA est à jour", "TANGENTA è aggiornato", "TANGENTA está actualizado", "O TANGENTA está atualizado", "TANGENTA 已更新"}},
    {"done.modify", {"Die Änderungen sind übernommen", "The changes have been applied", "Les modifications sont appliquées", "Le modifiche sono state applicate", "Los cambios se han aplicado", "As alterações foram aplicadas", "更改已应用"}},
    {"done.repair", {"TANGENTA wurde repariert", "TANGENTA has been repaired", "TANGENTA a été réparé", "TANGENTA è stato riparato", "TANGENTA se ha reparado", "O TANGENTA foi reparado", "TANGENTA 已修复"}},
    {"done.uninstall", {"TANGENTA wurde entfernt", "TANGENTA has been removed", "TANGENTA a été supprimé", "TANGENTA è stato rimosso", "TANGENTA se ha quitado", "O TANGENTA foi removido", "TANGENTA 已移除"}},
    {"done.text", {"Viel Freude beim Gestalten! Hilfe und Video-Anleitungen finden Sie im Programm unter «Hilfe» und auf tangenta.ch.", "Enjoy designing! Help and video tutorials are in the program under «Help» and on tangenta.ch.", "Bonne création ! L’aide et les tutoriels vidéo se trouvent dans le programme sous « Aide » et sur tangenta.ch.", "Buon lavoro creativo! Guida e video tutorial si trovano nel programma sotto «Aiuto» e su tangenta.ch.", "¡Disfrute diseñando! La ayuda y los vídeos tutoriales están en el programa en «Ayuda» y en tangenta.ch.", "Divirta-se criando! A ajuda e os tutoriais em vídeo estão no programa em «Ajuda» e em tangenta.ch.", "祝您创作愉快！帮助和视频教程可在程序的“帮助”菜单及 tangenta.ch 找到。"}},
    {"done.uninstall.text", {"Ihre Zeichnungen und Einstellungen bleiben erhalten.", "Your drawings and settings are kept.", "Vos dessins et paramètres sont conservés.", "I vostri disegni e le impostazioni vengono conservati.", "Sus dibujos y ajustes se conservan.", "Seus desenhos e configurações são mantidos.", "您的绘图和设置将保留。"}},
    {"done.launch", {"TANGENTA starten", "Start TANGENTA", "Démarrer TANGENTA", "Avvia TANGENTA", "Iniciar TANGENTA", "Iniciar o TANGENTA", "启动 TANGENTA"}},
    {"done.videos", {"Video-Anleitungen ansehen", "Watch the video tutorials", "Voir les tutoriels vidéo", "Guarda i video tutorial", "Ver los vídeos tutoriales", "Ver os tutoriais em vídeo", "观看视频教程"}},
    {"done.restart", {"Bitte starten Sie den Computer neu, bevor Sie TANGENTA verwenden.", "Please restart the computer before using TANGENTA.", "Veuillez redémarrer l’ordinateur avant d’utiliser TANGENTA.", "Riavviate il computer prima di usare TANGENTA.", "Reinicie el equipo antes de usar TANGENTA.", "Reinicie o computador antes de usar o TANGENTA.", "使用 TANGENTA 之前请重新启动计算机。"}},
    {"done.modelsMissing", {"Nicht geladen: %1. TANGENTA lädt fehlende KI-Modelle bei Bedarf nach.", "Not downloaded: %1. TANGENTA downloads missing AI models when needed.", "Non téléchargé : %1. TANGENTA télécharge les modèles d’IA manquants au besoin.", "Non scaricato: %1. TANGENTA scarica i modelli IA mancanti quando servono.", "No descargado: %1. TANGENTA descarga los modelos de IA que falten cuando se necesiten.", "Não baixado: %1. O TANGENTA baixa os modelos de IA que faltarem quando for necessário.", "未下载：%1。TANGENTA 会在需要时下载缺少的 AI 模型。"}},
    {"failed.title", {"Installation fehlgeschlagen", "Installation failed", "Échec de l’installation", "Installazione non riuscita", "Error en la instalación", "A instalação falhou", "安装失败"}},
    {"failed.text", {"Die Installation konnte nicht abgeschlossen werden. Es wurde nichts verändert.", "The installation could not be completed. Nothing was changed.", "L’installation n’a pas pu aboutir. Rien n’a été modifié.", "Non è stato possibile completare l’installazione. Non è stato modificato nulla.", "No se pudo completar la instalación. No se ha modificado nada.", "Não foi possível concluir a instalação. Nada foi alterado.", "安装未能完成。系统未做任何更改。"}},
    {"failed.log", {"Protokoll: %1", "Log file: %1", "Journal : %1", "Registro: %1", "Registro: %1", "Registro: %1", "日志：%1"}},
    {"cancelled.title", {"Installation abgebrochen", "Installation cancelled", "Installation annulée", "Installazione annullata", "Instalación cancelada", "Instalação cancelada", "安装已取消"}},
    {"cancelled.text", {"Es wurde nichts verändert.", "Nothing was changed.", "Rien n’a été modifié.", "Non è stato modificato nulla.", "No se ha modificado nada.", "Nada foi alterado.", "系统未做任何更改。"}},

    {"maint.title", {"TANGENTA %1 ist installiert", "TANGENTA %1 is installed", "TANGENTA %1 est installé", "TANGENTA %1 è installato", "TANGENTA %1 está instalado", "O TANGENTA %1 está instalado", "已安装 TANGENTA %1"}},
    {"maint.question", {"Was möchten Sie tun?", "What would you like to do?", "Que souhaitez-vous faire ?", "Cosa volete fare?", "¿Qué desea hacer?", "O que você deseja fazer?", "您想执行什么操作？"}},
    {"maint.upgrade", {"Auf Version %1 aktualisieren", "Update to version %1", "Mettre à jour vers la version %1", "Aggiorna alla versione %1", "Actualizar a la versión %1", "Atualizar para a versão %1", "更新到版本 %1"}},
    {"maint.upgrade.text", {"Installiert die neue Version mit Ihrer bisherigen Auswahl.", "Installs the new version with your current selection.", "Installe la nouvelle version avec votre sélection actuelle.", "Installa la nuova versione con la selezione attuale.", "Instala la nueva versión con su selección actual.", "Instala a nova versão com a sua seleção atual.", "以当前选择安装新版本。"}},
    {"maint.modify", {"Ändern", "Change", "Modifier", "Modifica", "Cambiar", "Alterar", "更改"}},
    {"maint.modify.text", {"KI-Modelle, Schriften und Vorlagen hinzufügen oder entfernen.", "Add or remove AI models, fonts and templates.", "Ajouter ou supprimer des modèles d’IA, des polices et des gabarits.", "Aggiungere o rimuovere modelli IA, font e modelli.", "Añadir o quitar modelos de IA, fuentes y plantillas.", "Adicionar ou remover modelos de IA, fontes e modelos.", "添加或移除 AI 模型、字体和模板。"}},
    {"maint.repair", {"Reparieren", "Repair", "Réparer", "Ripara", "Reparar", "Reparar", "修复"}},
    {"maint.repair.text", {"Stellt fehlende oder beschädigte Dateien wieder her.", "Restores missing or damaged files.", "Rétablit les fichiers manquants ou endommagés.", "Ripristina i file mancanti o danneggiati.", "Restaura los archivos que faltan o están dañados.", "Restaura arquivos ausentes ou danificados.", "恢复丢失或损坏的文件。"}},
    {"maint.remove", {"Entfernen", "Remove", "Supprimer", "Rimuovi", "Quitar", "Remover", "移除"}},
    {"maint.remove.text", {"Entfernt TANGENTA vom Computer. Ihre Zeichnungen und Einstellungen bleiben erhalten.", "Removes TANGENTA from the computer. Your drawings and settings are kept.", "Supprime TANGENTA de l’ordinateur. Vos dessins et paramètres sont conservés.", "Rimuove TANGENTA dal computer. I vostri disegni e le impostazioni vengono conservati.", "Quita TANGENTA del equipo. Sus dibujos y ajustes se conservan.", "Remove o TANGENTA do computador. Seus desenhos e configurações são mantidos.", "从计算机中移除 TANGENTA。您的绘图和设置将保留。"}},
    {"maint.newer", {"Eine neuere Version von TANGENTA (%1) ist bereits installiert.", "A newer version of TANGENTA (%1) is already installed.", "Une version plus récente de TANGENTA (%1) est déjà installée.", "È già installata una versione più recente di TANGENTA (%1).", "Ya está instalada una versión más reciente de TANGENTA (%1).", "Já está instalada uma versão mais recente do TANGENTA (%1).", "已安装更新版本的 TANGENTA（%1）。"}},

    {"confirm.cancel", {"Möchten Sie die Installation wirklich abbrechen?", "Do you really want to cancel the installation?", "Voulez-vous vraiment annuler l’installation ?", "Volete davvero annullare l’installazione?", "¿Desea realmente cancelar la instalación?", "Deseja mesmo cancelar a instalação?", "确定要取消安装吗？"}},
    {"running.text", {"TANGENTA ist geöffnet. Bitte schliessen Sie das Programm, damit das Setup weitermachen kann.", "TANGENTA is open. Please close it so the setup can continue.", "TANGENTA est ouvert. Veuillez le fermer pour poursuivre l’installation.", "TANGENTA è aperto. Chiudetelo per continuare l’installazione.", "TANGENTA está abierto. Ciérrelo para que la instalación pueda continuar.", "O TANGENTA está aberto. Feche-o para que a instalação possa continuar.", "TANGENTA 正在运行。请关闭程序以便继续安装。"}},
    {"error.elevation", {"Ohne Administratorrechte kann TANGENTA nicht installiert werden.", "TANGENTA cannot be installed without administrator rights.", "TANGENTA ne peut pas être installé sans droits d’administrateur.", "TANGENTA non può essere installato senza diritti di amministratore.", "TANGENTA no puede instalarse sin derechos de administrador.", "O TANGENTA não pode ser instalado sem direitos de administrador.", "没有管理员权限无法安装 TANGENTA。"}},
    {"error.busy", {"Gerade läuft eine andere Installation. Bitte warten Sie, bis sie fertig ist, und versuchen Sie es dann noch einmal.", "Another installation is in progress. Please wait until it has finished and try again.", "Une autre installation est en cours. Attendez qu’elle soit terminée, puis réessayez.", "È in corso un’altra installazione. Attendete che termini e riprovate.", "Hay otra instalación en curso. Espere a que termine e inténtelo de nuevo.", "Outra instalação está em andamento. Aguarde até que ela termine e tente novamente.", "另一个安装正在进行。请等待其完成后重试。"}},
    {"error.msi", {"Windows Installer meldet Fehler %1.", "Windows Installer reported error %1.", "Windows Installer signale l’erreur %1.", "Windows Installer segnala l’errore %1.", "Windows Installer ha notificado el error %1.", "O Windows Installer informou o erro %1.", "Windows Installer 报告错误 %1。"}},
    {"error.package", {"Das Setup ist unvollständig oder beschädigt: %1", "The setup is incomplete or damaged: %1", "Le programme d’installation est incomplet ou endommagé : %1", "Il setup è incompleto o danneggiato: %1", "El instalador está incompleto o dañado: %1", "A instalação está incompleta ou danificada: %1", "安装程序不完整或已损坏：%1"}},

    {"slide.main", {"Vektorgrafik, Seitenlayout und Bildbearbeitung in einem Programm", "Vector graphics, page layout and photo editing in one program", "Dessin vectoriel, mise en page et retouche photo dans un seul programme", "Grafica vettoriale, impaginazione e fotoritocco in un unico programma", "Gráficos vectoriales, maquetación y edición de fotos en un solo programa", "Gráficos vetoriais, paginação e edição de fotos em um só programa", "矢量图形、页面排版和照片编辑，一个程序全搞定"}},
    {"slide.einfach", {"Perspektive «Einfach»: Flyer und Plakate in wenigen Klicks", "“Simple” perspective: flyers and posters in a few clicks", "Perspective « Simple » : flyers et affiches en quelques clics", "Prospettiva «Semplice»: volantini e manifesti in pochi clic", "Perspectiva «Sencilla»: folletos y carteles en pocos clics", "Perspectiva «Simples»: panfletos e cartazes em poucos cliques", "“简单”视图：几下点击即可完成传单和海报"}},
    {"slide.elements", {"Elemente: Symbole, Sticker und Fotorahmen zum Einfügen", "Elements: icons, stickers and photo frames ready to insert", "Éléments : icônes, autocollants et cadres photo prêts à insérer", "Elementi: icone, adesivi e cornici pronti da inserire", "Elementos: iconos, pegatinas y marcos de fotos listos para insertar", "Elementos: ícones, adesivos e molduras prontos para inserir", "元素：图标、贴纸和相框，随取随用"}},
    {"slide.charts", {"Diagramme: Säulen, Linien und Kreise, Daten direkt bearbeiten", "Charts: columns, lines and pies, edit the data directly", "Graphiques : colonnes, courbes et secteurs, données modifiables directement", "Grafici: colonne, linee e torte, dati modificabili direttamente", "Gráficos: columnas, líneas y sectores, datos editables directamente", "Gráficos: colunas, linhas e pizza, com dados editáveis diretamente", "图表：柱形图、折线图和饼图，可直接编辑数据"}},
    {"slide.upscale", {"Auflösung mit KI erhöhen: schärfere Fotos für den Druck", "Increase resolution with AI: sharper photos for print", "Augmenter la résolution avec l’IA : des photos plus nettes pour l’impression", "Aumentare la risoluzione con l’IA: foto più nitide per la stampa", "Aumentar la resolución con IA: fotos más nítidas para imprimir", "Aumentar a resolução com IA: fotos mais nítidas para impressão", "用 AI 提高分辨率：打印的照片更清晰"}},
    {"slide.aigpu", {"KI auf diesem Rechner: freistellen, zeichnen, Auflösung erhöhen, mit Grafikkarte schneller", "AI on this computer: cut out, draw, increase resolution, faster with a graphics card", "L’IA sur cet ordinateur : détourer, dessiner, augmenter la résolution, plus vite avec une carte graphique", "IA su questo computer: scontornare, disegnare, aumentare la risoluzione, più veloce con la scheda grafica", "IA en este equipo: recortar, dibujar, aumentar la resolución, más rápido con tarjeta gráfica", "IA neste computador: recortar, desenhar, aumentar a resolução, mais rápido com placa gráfica", "本机 AI：抠图、绘画、提高分辨率，有显卡时更快"}},
    {"slide.ai", {"Der KI-Assistent zeichnet und ändert auf Zuruf", "The AI assistant draws and edits on request", "L’assistant IA dessine et modifie sur simple demande", "L’assistente IA disegna e modifica su richiesta", "El asistente de IA dibuja y modifica a petición", "O assistente de IA desenha e faz alterações quando você pede", "AI 助手按您的要求绘制和修改"}},
    {"slide.trace", {"SuperTrace verwandelt Bitmaps in saubere Vektoren", "SuperTrace turns bitmaps into clean vectors", "SuperTrace transforme les images matricielles en vecteurs nets", "SuperTrace trasforma le bitmap in vettori puliti", "SuperTrace convierte mapas de bits en vectores limpios", "O SuperTrace transforma bitmaps em vetores limpos", "SuperTrace 将位图转换为干净的矢量"}},
    {"slide.images", {"Freie Fotos suchen und direkt einfügen", "Find free photos and insert them directly", "Trouver des photos libres et les insérer directement", "Cercare foto libere e inserirle subito", "Buscar fotos libres e insertarlas directamente", "Pesquisar fotos livres e inseri-las diretamente", "搜索免费照片并直接插入"}},
    {"slide.docks", {"Andockfenster für Objekte, Ebenen und Eigenschaften", "Dockers for objects, layers and properties", "Fenêtres ancrables pour objets, calques et propriétés", "Pannelli agganciabili per oggetti, livelli e proprietà", "Paneles acoplables para objetos, capas y propiedades", "Janelas de encaixe para objetos, camadas e propriedades", "对象、图层和属性的停靠窗口"}},
    {"slide.imposition", {"Ausschiessen und druckfertige PDF-Dateien", "Imposition and print-ready PDF files", "Imposition et fichiers PDF prêts à imprimer", "Imposizione e file PDF pronti per la stampa", "Imposición y archivos PDF listos para imprimir", "Imposição e arquivos PDF prontos para impressão", "拼版和可直接印刷的 PDF 文件"}},
    {"slide.effects", {"Bitmap-Effekte: Kunststriche, 3D, Unschärfe und mehr", "Bitmap effects: art strokes, 3D, blur and more", "Effets bitmap : traits artistiques, 3D, flou et plus", "Effetti bitmap: tratti artistici, 3D, sfocatura e altro", "Efectos de mapa de bits: trazos artísticos, 3D, desenfoque y más", "Efeitos de bitmap: traços artísticos, 3D, desfoque e mais", "位图效果：艺术笔触、3D、模糊等"}},
    {"slide.text", {"Text an Pfaden und in Formen", "Text on paths and inside shapes", "Texte sur des tracés et dans des formes", "Testo su tracciati e dentro le forme", "Texto en trazados y dentro de formas", "Texto em caminhos e dentro de formas", "沿路径和在形状内排列文字"}},
    {"slide.templates", {"Vorlagen für Flyer, Karten, Kalender und vieles mehr", "Templates for flyers, cards, calendars and much more", "Gabarits pour flyers, cartes, calendriers et bien plus", "Modelli per volantini, biglietti, calendari e molto altro", "Plantillas para folletos, tarjetas, calendarios y mucho más", "Modelos para folhetos, cartões, calendários e muito mais", "传单、卡片、日历等丰富模板"}},
    {"slide.fonts", {"Über 200 freie Schriftfamilien für alle Programme", "More than 200 free font families for all programs", "Plus de 200 familles de polices libres pour tous les programmes", "Oltre 200 famiglie di font liberi per tutti i programmi", "Más de 200 familias de fuentes libres para todos los programas", "Mais de 200 famílias de fontes livres para todos os programas", "200 多个免费字族，供所有程序使用"}},
};
// clang-format on

int& currentIndex()
{
    static int index = 1; // Englisch
    return index;
}

const QHash<QString, const Row*>& table()
{
    static const QHash<QString, const Row*> rows = [] {
        QHash<QString, const Row*> h;
        for (const Row& r : kRows)
            h.insert(QString::fromLatin1(r.key), &r);
        return h;
    }();
    return rows;
}

int indexOf(const QString& language)
{
    for (int i = 0; i < kCount; ++i)
        if (language == QLatin1String(kLanguages[i]))
            return i;
    return -1;
}

} // namespace

QStringList languages()
{
    QStringList out;
    for (const char* l : kLanguages)
        out << QString::fromLatin1(l);
    return out;
}

QString pickLanguage(const QStringList& uiLanguages)
{
    for (const QString& ui : uiLanguages) {
        const QString code = ui.left(2).toLower();
        if (indexOf(code) >= 0)
            return code;
    }
    return QStringLiteral("en");
}

void setLanguage(const QString& language)
{
    const int i = indexOf(language);
    currentIndex() = i >= 0 ? i : 1;
}

QString language() { return QString::fromLatin1(kLanguages[currentIndex()]); }

QString textIn(const QString& key, const QString& language)
{
    const Row* row = table().value(key);
    if (!row)
        return key;
    const int i = indexOf(language);
    for (int candidate : {i, 1, 0})
        if (candidate >= 0 && row->t[candidate] && *row->t[candidate])
            return QString::fromUtf8(row->t[candidate]);
    return key;
}

QString text(const QString& key) { return textIn(key, language()); }

QString text(const char* key) { return text(QString::fromLatin1(key)); }

bool hasText(const QString& key) { return table().contains(key); }

QStringList keys()
{
    QStringList out;
    for (const Row& r : kRows)
        out << QString::fromLatin1(r.key);
    return out;
}

QLocale locale()
{
    // Zahlen wie in der Sprache des Setups: Deutsch mit Dezimalkomma (de-DE, nicht de-CH mit Punkt), Französisch,
    // Italienisch, Spanisch, Portugiesisch (Brasilien wie die pt.ts) ebenfalls mit Komma, Englisch und Chinesisch mit Punkt
    static const QHash<QString, QLocale> locales = {
        {QStringLiteral("de"), QLocale(QLocale::German, QLocale::Germany)}, {QStringLiteral("en"), QLocale(QLocale::English, QLocale::UnitedStates)},
        {QStringLiteral("fr"), QLocale(QLocale::French, QLocale::France)},   {QStringLiteral("it"), QLocale(QLocale::Italian, QLocale::Italy)},
        {QStringLiteral("es"), QLocale(QLocale::Spanish, QLocale::Spain)},   {QStringLiteral("pt"), QLocale(QLocale::Portuguese, QLocale::Brazil)},
        {QStringLiteral("zh"), QLocale(QLocale::Chinese, QLocale::China)}};
    return locales.value(language(), QLocale(QLocale::English, QLocale::UnitedStates));
}

QString formatBytes(qint64 bytes)
{
    // Ohne Tausendertrennzeichen: ab 1000 einer Einheit gilt die nächste (1000 KB → 1,0 MB); Französisch Ko/Mo/Go/To
    const QLocale l = locale();
    const bool french = language() == QLatin1String("fr");
    const QString kb = french ? QStringLiteral(" Ko") : QStringLiteral(" KB"), mb = french ? QStringLiteral(" Mo") : QStringLiteral(" MB"),
                  gb = french ? QStringLiteral(" Go") : QStringLiteral(" GB"), tb = french ? QStringLiteral(" To") : QStringLiteral(" TB");
    const double k = double(bytes) / 1024.0;
    const double m = k / 1024.0;
    const double g = m / 1024.0;
    if (g >= 1000.0)
        return l.toString(g / 1024.0, 'f', 2) + tb;
    if (g >= 10.0)
        return l.toString(g, 'f', 1) + gb;
    if (m >= 1000.0)
        return l.toString(g, 'f', 2) + gb;
    if (m >= 10.0)
        return l.toString(qRound64(m)) + mb;
    if (k >= 1000.0)
        return l.toString(m, 'f', 1) + mb;
    return l.toString(qMax<qint64>(1, qRound64(k))) + kb;
}

} // namespace vek::setup

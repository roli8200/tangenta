# Arquivos, importação, exportação e impressão

Este capítulo descreve quais formatos de arquivo o TANGENTA lê e grava, e como salvar, exportar, gerar PDF, imprimir e impor documentos para impressão.

## Formatos de arquivo {#formats}

| Formato | Abrir / importar | Exportar |
|---|---|---|
| VEK (documento TANGENTA) | sim | Salvar |
| CDR, CMX | sim | CDR (versão 16/X6 e 13/X3) |
| PDF | sim | sim |
| AI (Adobe Illustrator) | sim | sim |
| SVG | sim | sim |
| EPS, PS | sim (via Ghostscript) | EPS |
| DXF | sim | sim |
| PNG, JPEG, TIFF, WebP, BMP, GIF | sim | sim |
| PSD, PCX | sim | sim |
| ICO | sim | sim |
| Dados raw de câmera (NEF, CR2, CR3, ARW, DNG, RAF, ORF …) | sim | |
| HTML | | sim |
| TTF (glifos de fonte) | | sim |

### Abrindo e importando {#import}

- **Arquivo > Abrir …** (`Ctrl+O`) abre um arquivo como documento separado. Arquivos vetoriais (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) recebem um novo documento no tamanho de página deles; cada página do arquivo se torna uma página do documento. Imagens são abertas em um novo documento A4.
- Se o TANGENTA já estiver em execução, um clique duplo em um arquivo no Explorer o abre no programa em execução e traz a sua janela para a frente; nenhum segundo programa é iniciado. Se um diálogo estiver aberto, o arquivo é aberto assim que ele for fechado. Com `tangenta --new-instance`, você inicia deliberadamente um segundo programa.
- **Arquivo > Importar …** (`Ctrl+I`) coloca um ou mais arquivos no documento atual. Um arquivo vetorial chega como grupo na página atual. Se ele tiver várias páginas (por exemplo, um PDF), o diálogo **Importar páginas** pergunta quais: **Todas as páginas**, **Somente a página:** ou **Páginas de:** … **até** …. Uma única página vai para a página atual; várias, como novas páginas depois dela; o que já existe permanece inalterado (veja [Importar páginas](#dlg-import-pages)).

Se um arquivo TANGENTA contiver o mesmo número de objeto mais de uma vez (por exemplo, vindo de um script que gera arquivos), o TANGENTA torna os números únicos ao abri-lo. Referências como texto no caminho, clones e conectores passam então a apontar para o objeto na mesma página. Uma mensagem informa quantos números e referências foram ajustados; verifique o documento e salve-o. O texto no caminho só segue um caminho na mesma página ou na página mestre.

Arquivos vetoriais são lidos como curvas e texto editáveis. Se faltarem fontes usadas no arquivo, o TANGENTA pergunta se deve substituí-las ou convertê-las em curvas (veja [Substituição de fontes ao abrir](06-text.md#dlg-font-match)).

| Formato | Observações |
|---|---|
| PDF, AI | O TANGENTA lê diretamente arquivos PDF e arquivos AI compatíveis com PDF; arquivos AI mais antigos via Ghostscript. |
| EPS, PS | são convertidos em PDF via Ghostscript e depois lidos |
| SVG | inclusive arquivos do Inkscape |
| DXF | desenhos de programas de CAD |
| Imagens | veja [Bitmaps](08-bitmaps.md) |

### Importar páginas {#dlg-import-pages}

Se você importar com **Arquivo > Importar …** um arquivo com várias páginas (PDF, AI, CDR …), a caixa de diálogo **Importar páginas** pergunta: "‹arquivo› tem n páginas. Quais devem ser importadas?"

| Opção | Efeito |
|---|---|
| **Todas as páginas** | cada página do arquivo vira uma nova página depois da atual |
| **Somente a página:** | uma página; ela vai como grupo para a página atual |
| **Páginas de:** … **até** … | um intervalo; várias páginas vão como novas páginas depois da atual |

Se o arquivo tiver de virar um documento próprio, abra-o com **Arquivo > Abrir …** em vez de importá-lo.

### Arquivos CDR e CMX {#cdr}

O TANGENTA abre arquivos CDR e CMX diretamente, sem nenhum programa adicional. Ele importa curvas, preenchimentos (inclusive preenchimentos gradientes e preenchimentos de malha), contornos, transparência, conteúdos de quadros (como SuperClip no TANGENTA), texto, camadas e todas as páginas.

Ao exportar, escolha entre **CDR – desenho vetorial (versão 16, X6)** e **CDR – desenho vetorial (versão 13, X3)** como tipo de arquivo. São gravados curvas, preenchimentos, contornos, camadas e páginas.

## Colocar página {#dlg-place-page}

Com **Inserir > Colocar página …** (também em **Editar**), você coloca uma página deste ou de outro documento do TANGENTA como **objeto vinculado** na página atual, de forma parecida com um arquivo colocado em um programa de diagramação. O objeto mostra a página com todos os objetos como vetores e a acompanha automaticamente: quando você altera a página de origem, o objeto muda junto.

1. Escolha **Este documento** ou **Outro arquivo:** e, com **Procurar …**, um documento (.vek).
2. Escolha a página na lista com as imagens de visualização. Páginas que mostrariam a si mesmas (por exemplo a página atual) ficam bloqueadas.
3. **Colocar** coloca a página em tamanho original no centro da página atual.

O objeto pode ser movido, dimensionado, girado e inclinado como qualquer outro; o conteúdo é distorcido junto. No [Gerenciador de objetos](11-seiten-ebenen.md#docker-objects), ele se chama, por exemplo, "Página 3 de flyer.vek".

**Barra de propriedades** (objeto selecionado):

| Elemento | Efeito |
|---|---|
| Origem | nome do arquivo ou "Este documento"; em vermelho quando a origem está faltando (a dica de ferramenta mostra o caminho completo) |
| Lista de páginas | mostra outra página da mesma origem (um passo de desfazer) |
| Recortar na página | ativado: a moldura é a página de origem; desativado: a moldura é o retângulo delimitador do conteúdo |
| Incluir os objetos da página mestre | mostra também os objetos da página mestre da origem (padrão: ativado) |
| **Editar origem** | este documento: vai para a página de origem; outro arquivo: abre-o no TANGENTA. Um clique duplo no objeto tem o mesmo efeito |
| **Atualizar** | recarrega o arquivo de origem |
| **Desvincular** | substitui o objeto por um grupo de cópias editáveis dos objetos de origem, no mesmo lugar e no mesmo tamanho; se o conteúdo ultrapassar a moldura, um SuperClip o recorta como antes. Um passo de desfazer |

O preenchimento e o contorno do objeto funcionam como fundo e linha de moldura da página colocada; um objeto novo não tem nenhum dos dois.

**Outros arquivos:** é salvo o caminho relativo ao documento (e, como reserva, também o absoluto); se você mover os dois arquivos juntos, o vínculo continua valendo. O TANGENTA observa o arquivo: quando você o salva (também a partir do TANGENTA), o TANGENTA recarrega a página colocada; se o documento não estiver em primeiro plano no momento, isso acontece no mais tardar quando você voltar a ele. O documento guarda o último estado visto da origem. **Se o arquivo estiver faltando**, o objeto mostra esse estado com um sinal de aviso laranja "Arquivo ausente"; a barra de status informa isso ao abrir, e a comprovação em **Compartilhar como PDF** também. Se a página estiver faltando na origem, aparece uma cruz vermelha.

**Autorreferência:** uma página não pode mostrar a si mesma, nem diretamente nem por meio de outras páginas ou arquivos (A mostra B, B mostra A). O TANGENTA recusa isso ao colocar; se um círculo assim já existir em um arquivo, o objeto fica vazio e leva o sinal de aviso "A página mostra a si mesma".

**Idiomas:** se a página de origem tiver versões de idioma (veja [Documentos multilíngues](11-seiten-ebenen.md#languages)), o objeto mostra a versão no idioma que o documento está mostrando ou gerando no momento; se ela não existir, o original. Números de página e variáveis de texto na página de origem mostram os valores do seu próprio documento.

**Saída:** PDF, SVG, impressão e as demais exportações geram a página colocada como vetores, e o texto continua sendo texto (como no restante do documento). **Reunir para saída** copia junto os documentos vinculados.

## Salvando

- **Arquivo > Salvar** (`Ctrl+S`) salva no formato TANGENTA `.vek`.
- **Arquivo > Salvar como …** (`Ctrl+Shift+S`) salva com um novo nome.

Arquivos TANGENTA (`.vek`) são arquivos ZIP; as imagens inseridas são armazenadas neles sem alteração. Em **Ferramentas > Opções > Área de trabalho > Salvar**, ative **Criar cópia de backup ao salvar**.

No Windows, você pode definir em **Ferramentas > Opções > Global > Filtros > Associar** que arquivos `.vek` sejam abertos no TANGENTA com um clique duplo.

## Modelos {#templates}

> **Procedimento:** Passo a passo em [Criar e distribuir um modelo](18-ablaeufe.md#workflow-template).

Um modelo (extensão **.vte**) é um documento a partir do qual você cria novos documentos repetidamente: papel timbrado, um calendário, um folheto com layout fixo. Ele se comporta como um modelo do Word:

- **Arquivo > Salvar como modelo …** armazena uma cópia do documento como modelo na sua **própria pasta de modelos** (padrão "TANGENTA-Vorlagen" em Documentos), com uma imagem de visualização da primeira página. Uma subpasta se torna uma categoria no diálogo de modelos. O documento aberto mantém seu nome.
- **Arquivo > Novo a partir de modelo …** (também na página inicial) abre o [diálogo de modelos](#dlg-templates). Ele cria a partir do modelo escolhido um **documento novo, sem título**; o próprio modelo permanece inalterado. Um clique duplo em um arquivo .vte no Explorer também gera um novo documento.

### O diálogo de modelos {#dlg-templates}

O diálogo **Novo a partir de modelo** (título "Escolher um modelo"):

| Parte | Efeito |
|---|---|
| Categorias à esquerda | **Todos os modelos**, as categorias (subpastas das pastas de modelos, por exemplo Folhetos, Convites, Cartões de visita) e **Meus modelos** |
| **Procurar …** no canto superior direito | filtra os modelos pelo texto de pesquisa |
| Blocos | os modelos com imagem de visualização; os modelos próprios estão marcados com "modelo próprio". Um clique duplo abre o modelo como novo documento |
| Linha inferior | de quais pastas vêm os modelos (para todos os usuários e próprios, como links) e onde as pastas são configuradas (**Ferramentas > Opções … > Global > Modelos**) |
| **Procurar …** | escolhe um modelo (.vte) ou um desenho (.vek) de outra pasta |
| **Novo documento** | abre o modelo marcado como novo documento |

Se ainda não houver modelos, aparece uma dica de como criar os seus próprios com **Arquivo > Salvar como modelo …**.

### Modelos em vários idiomas

Os modelos incluídos existem em alemão, inglês, francês e italiano; quais idiomas são instalados você escolhe na instalação (veja [Instalação](01-erste-schritte.md)). Para isso, a pasta de modelos tem uma subpasta por idioma, com o código do idioma (`de`, `en`, `fr`, `it` e também `es`, `pt`, `zh`), e dentro dela as categorias. O diálogo de modelos mostra apenas os modelos no idioma da interface; se não houver, os em inglês; caso contrário, os em alemão. Subpastas com outro nome são categorias comuns; portanto, os seus próprios modelos sempre aparecem.

Um documento criado a partir de um modelo memoriza o idioma dele: os campos de data escrevem meses e dias da semana nesse idioma, a hifenização o segue (em documentos sem [versões de idioma](11-seiten-ebenen.md#languages) próprias), e a parte de pagamento da [fatura QR](07-effekte.md#dlg-qrbill), com o recibo, fica nesse idioma.

### Pastas de modelos {#template-folders}

O TANGENTA lê modelos de duas pastas, ambas definidas em **Ferramentas > Opções … > Global > Modelos**:

| Pasta | Padrão | Conteúdo |
|---|---|---|
| **Global** (para todos os usuários) | `C:\ProgramData\Tangenta\Vorlagen` | os modelos incluídos (instalados pelo Setup) e os modelos da empresa fornecidos pela TI; somente administradores podem gravar |
| **Própria** (local, por usuário) | `Documents\TANGENTA-Vorlagen` | seus próprios modelos |

A TI também pode definir as pastas pelo registro do Windows ou por políticas de grupo, por exemplo uma unidade de rede com modelos da empresa:

| Chave | Valor | Significado |
|---|---|---|
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolder` | pasta global para todos os usuários (o Setup grava o padrão) |
| `HKLM\Software\TANGENTA` | `GlobalTemplateFolderHasPriority` | `1`: esta pasta sempre vale, o campo nas opções fica bloqueado; `0` (padrão): a escolha do usuário vem primeiro |
| `HKCU\Software\TANGENTA` | `GlobalTemplateFolder` | pasta global escolhida pelo usuário (o TANGENTA a grava quando ela é alterada nas opções) |
| `HKCU\Software\TANGENTA` | `LocalTemplateFolder` | a pasta de modelos própria do usuário |

Ordem para a pasta global: configuração da TI com prioridade; caso contrário, a escolha do usuário (opções ou HKCU); caso contrário, a configuração da TI sem prioridade; caso contrário, `C:\ProgramData\Tangenta\Vorlagen`. Uma atualização do TANGENTA substitui apenas os modelos incluídos; os adicionados são mantidos.

#### Linux e macOS {#template-folders-linux-mac}

| Sistema | Pasta global (padrão) | Configuração da TI |
|---|---|---|
| Linux (.deb, .rpm) | `/usr/share/tangenta/vorlagen` (pacote **tangenta-templates**) | arquivo `/etc/tangenta/tangenta.ini` |
| Linux (Flatpak) | `/app/share/tangenta/vorlagen` (incluída no pacote) | o mesmo arquivo `/etc/tangenta/tangenta.ini` do computador |
| macOS | `/Library/Application Support/Tangenta/Vorlagen` (parte "Templates" do pacote de instalação) | perfil ou arquivo `ch.tangenta.Tangenta.plist` |

No Linux, os pacotes criam apenas a pasta vazia `/etc/tangenta`; **sem** `tangenta.ini`, cada usuário pode escolher a pasta global nas opções. Se a TI quiser defini-la, ela cria (como root) este arquivo:

```ini
# /etc/tangenta/tangenta.ini
[Templates]
GlobalTemplateFolder=/srv/company/tangenta-templates
# 1 (default): this folder always applies, the field in the options is locked
# 0: only a suggestion, the user's choice comes first
GlobalTemplateFolderHasPriority=1
```

- Se `GlobalTemplateFolderHasPriority` estiver faltando, vale `1`: quem cria o arquivo define a pasta. `0` ou `false` a transforma em mera sugestão.
- Se `GlobalTemplateFolder` estiver vazio ou o arquivo estiver faltando, vale a escolha do usuário ou o padrão da tabela.
- O Flatpak lê o arquivo do computador somente para leitura (dentro da sandbox, em `/run/host/etc/tangenta/tangenta.ini`). A pasta precisa estar visível para o Flatpak, ou seja, estar na pasta pessoal, em `/media` ou em `/run/media`; caso contrário, conceda acesso com `flatpak override --filesystem=<folder>:ro ch.tangenta.Tangenta`.
- O TANGENTA lê o arquivo quando as opções ou o diálogo de modelos são abertos; não é necessário reiniciar.

No macOS, as mesmas chaves `GlobalTemplateFolder` (texto) e `GlobalTemplateFolderHasPriority` (número ou sim/não, padrão 1) valem no nível superior das configurações de `ch.tangenta.Tangenta`. O TANGENTA lê primeiro um perfil de configuração distribuído (`/Library/Managed Preferences/ch.tangenta.Tangenta.plist`, MDM); caso contrário, `/Library/Preferences/ch.tangenta.Tangenta.plist`, criado por exemplo com:

```sh
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolder "/Volumes/Company/TANGENTA-Templates"
sudo defaults write /Library/Preferences/ch.tangenta.Tangenta GlobalTemplateFolderHasPriority -int 1
```

No Linux e no macOS, o TANGENTA memoriza a escolha do usuário apenas nas próprias configurações (sem registro do Windows).

#### Trabalhando com modelos

- **Salvar** pede um nome na primeira vez (sugestão: o nome do modelo) e grava um documento comum. O próprio modelo permanece inalterado.
- **Campos de data:** escreva campos entre colchetes no modelo, e o TANGENTA preenche a data de hoje quando você o abre: **[YYYY]** ano (2027), **[YY]** (27), **[YYYY+1]** ano seguinte ou **[YYYY-1]** ano anterior (p. ex. para cartões de Ano-Novo em dezembro), **[MM]** mês (03), **[M]** (3), **[MMM]** nome do mês (março), **[DD]** dia (06), **[D]** (6), **[DDDD]** dia da semana (sábado), **[HH]** hora (09), **[H]** (9), **[mm]** minuto, **[ss]** segundo. Maiúsculas e minúsculas fazem diferença (**[MM]** mês, **[mm]** minuto). Os nomes de meses e dias da semana ficam no idioma da página. Exemplo: "Londres, [D] de [MMM] de [YYYY]". No próprio modelo, os campos permanecem como estão.
- Para alterar um modelo, crie um documento a partir dele, ajuste-o e armazene-o com **Salvar como modelo …** com o mesmo nome.

Em **Ferramentas > Opções … > Área de trabalho > Geral**, **Ao iniciar o TANGENTA: Novo documento a partir de modelo** começa imediatamente com a escolha de um modelo.

## Exportando {#dlg-export}

> **Procedimento:** Passo a passo em [Exportar para a web e para redes sociais](18-ablaeufe.md#workflow-web).

**Arquivo > Exportar …** (`Ctrl+E`) grava o documento ou a seleção em outro formato.

1. No diálogo de arquivo, escolha o **tipo de arquivo** e o nome. Se você não digitar uma extensão, o TANGENTA acrescenta a do tipo selecionado. O TANGENTA memoriza a pasta e o formato.
2. Dependendo do formato, segue um diálogo **Exportar – …** com configurações.
3. Clique em **Exportar**.

![Diálogo Exportar – PNG com resolução, largura e altura](img/dlg-export.png)

**Somente objetos selecionados** gera apenas a seleção (um retângulo em torno dos objetos selecionados). Se algo estiver selecionado, a caixa de seleção já vem marcada. O tamanho da área em mm é mostrado abaixo dela.

### Formatos vetoriais

| Formato | Observações |
|---|---|
| **SVG – Scalable Vector Graphics** | para sites e outros programas vetoriais |
| **AI – Adobe Illustrator** | |
| **EPS – Encapsulated PostScript** | O formato não consegue representar transparência, sombras, desfoque nem lentes. Essas áreas são inseridas, junto com o que está abaixo delas, como imagem exatamente na sua forma; tudo o que é opaco continua vetorial. Você escolhe a resolução para isso em **Rasterizar transparências com:**. |
| **DXF – AutoCAD** | para CAD, lasers e plotters; transparência como no EPS |
| **CDR – desenho vetorial** | versão 16 (X6) ou 13 (X3), veja [CDR](#cdr) |
| **TTF – fonte TrueType (seleção como glifo)** | veja [Exportar como caractere de fonte](#dlg-export-glyph) |

### Exportar como caractere de fonte {#dlg-export-glyph}

Com o tipo de arquivo **TTF – fonte TrueType (seleção como glifo)**, os objetos selecionados se tornam um caractere de uma fonte, por exemplo um logotipo ou um símbolo que você pode depois digitar em qualquer programa. Selecione primeiro os objetos que formam o caractere. No diálogo **Exportar como caractere de fonte**, informe:

| Campo | Efeito |
|---|---|
| **Nome da fonte:** | nome da fonte; uma fonte TANGENTA existente (o mesmo arquivo) recebe o caractere adicional |
| **Caractere:** | a tecla ou o caractere em que o objeto fica |
| **Altura do objeto:** | em unidades de fonte; um em tem 1000 unidades, as maiúsculas têm cerca de 700 de altura |
| **Borda inferior (linha de base = 0):** | a que distância acima (positivo) ou abaixo (negativo) da linha de base o objeto começa |
| **Espaçamento à esquerda e à direita:** | espaço livre ao lado do caractere |

### Formatos de imagem

PNG, JPEG, TIFF, WebP, BMP, GIF, ICO, PSD e PCX:

| Configuração | Efeito |
|---|---|
| **Resolução** | em dpi; o tamanho em pixels resulta da área e da resolução |
| **Largura**, **Altura** | em pixels; alterá-las altera a resolução, e a proporção é mantida |
| **Modo de cor:** | **Cor RGB (24 bits)**, **Tons de cinza (8 bits)** ou **Preto e branco (1 bit)** |
| **Fundo transparente** | apenas para formatos com transparência (PNG, TIFF, WebP, GIF, ICO, PSD) |
| **Qualidade:** | para JPEG e WebP, 1–100% (padrão 90%) |

### HTML

**HTML – todas as páginas** como tipo de arquivo, ou **Arquivo > Publicar na web: HTML …**, grava todas as páginas do documento como página web.

## PDF {#dlg-pdf}

> **Procedimento:** Passo a passo em [PDF pronto para impressão na gráfica](18-ablaeufe.md#workflow-print-pdf).

Você pode criar um PDF de duas maneiras:

- **Arquivo > Compartilhar como PDF …**: no diálogo de salvamento, escolha uma predefinição em **Predefinição de PDF:**; **Configurações …** abre todas as configurações.
- **Arquivo > Exportar …** com o tipo de arquivo PDF abre diretamente o diálogo **Configurações de PDF**. Se algo estiver selecionado, o intervalo de exportação é definido como **Seleção**.

As predefinições incluídas são **Pré-impressão**, **Web**, **Distribuição de documentos**, **Edição**, **PDF/X-1a**, **PDF/X-3**, **Arquivamento (CMYK)** e **Arquivamento (RGB)**. Use **+** para salvar as configurações atuais como predefinição própria e **−** para excluir uma predefinição própria. O TANGENTA memoriza a última predefinição usada.

![Configurações de PDF, guia Geral](img/dlg-pdf.png)

| Guia | Principais configurações |
|---|---|
| **Geral** | **Intervalo de exportação** (**Documento atual**, **Seleção**, **Página atual**, **Páginas:** p. ex. `1-3, 5`), **Tamanho da página** (**Como definido no TANGENTA** ou **Determinado pelos objetos selecionados**), **Predefinição de PDF:**, **Compatibilidade:** (Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Cor** | **Exportar cores como:** **Nativo** (como no documento, RGB), **RGB**, **CMYK** ou **Tons de cinza**; **Incorporar perfil de cor: sRGB IEC61966-2.1**; **Preservar sobreimpressões do documento** |
| **Documento** | **Autor:**, **Palavras-chave:**, **Assunto:**, **Otimizar para exibição rápida na web**, **Incluir hiperlinks** ([links](04-objekte.md#links) clicáveis; desativado em PDF/X), **Gerar marcadores** (um por página, com o nome dela), **Gerar miniaturas**, **Ao abrir, exibir:**, **Codificação** ASCII 85 ou binária, **Acessibilidade**: **Avisar sobre imagens sem texto alternativo** (comprovação) |
| **Objetos** | **Compactação de bitmap** (nenhuma, ZIP, JPEG com qualidade JPEG), **Redução da resolução de bitmaps** para cor, tons de cinza e monocromático, **Compactar texto e arte de linha**, **Exportar todo o texto como curvas**, **Incorporar fontes no documento**, **Incorporar fontes Base 14**, **Subconjuntos de fontes**, **Renderizar preenchimentos complexos como bitmaps** (para fotocompositoras mais antigas) |
| **Pré-impressão** | **Limite de sangria:** em mm, **Marcas de impressão**: **Marcas de corte**, **Marcas de registro**, **Informações do arquivo**, **Escalas densitométricas**. Com sangria ou marcas, a página do PDF fica maior; o formato final (TrimBox) e a sangria (BleedBox) são armazenados no PDF. |
| **Segurança** | **Senha para abrir o documento**, **Senha de permissões**, **Impressão permitida:**, **Alterações permitidas:**, **Permitir a cópia de texto, imagens e outros conteúdos** |
| **Nenhum problema** / **Problemas** | Comprovação (preflight): lista possíveis problemas com uma explicação. **Não verificar novamente** a desativa. Se ela informar erros, o TANGENTA pergunta antes de gravar o arquivo. Para bitmaps com menos de 150 dpi (CMYK e PDF/X), ela informa a resolução mais baixa e indica como solução [Aumentar resolução com IA](08-bitmaps.md#dlg-ai-upscale). |

Algumas configurações exigem o Ghostscript: saída em CMYK e em tons de cinza, PDF/X, PDF/A-2b, proteção por senha, autor e palavras-chave, marcadores, miniaturas e exibição rápida na web. Se o Ghostscript estiver faltando, o TANGENTA grava o PDF mesmo assim e informa o que está faltando. A comprovação avisa você antes.

## Imprimindo {#dlg-print}

> **Procedimento:** Passo a passo em [Imprimir na sua própria impressora](18-ablaeufe.md#workflow-print).

**Arquivo > Imprimir …** (`Ctrl+P`) abre o diálogo de impressão. À esquerda, em quatro abas, você define o que e como imprimir; à direita, uma **Visualização** mostra a folha: papel na proporção e na orientação corretas, nele a página e, tracejada, a margem não imprimível da impressora. A linha abaixo indica papel, orientação, escala e folha, por exemplo "A4 paisagem · 100 % · Folha 1 de 8". Com ◀ e ▶, você percorre as folhas. Se a página for reduzida ou cortada, a moldura e a linha ficam vermelhas. A visualização acompanha cada alteração.

**O papel acompanha a página.** Com **Página: Ajustar orientação** (padrão), o papel gira por folha: páginas em paisagem vão para papel em paisagem, páginas em retrato para papel em retrato, mesmo que se alternem no mesmo trabalho. Se um driver de impressora não aceitar a mudança no meio do trabalho, o TANGENTA gira o conteúdo em 90° em vez de reduzi-lo. O mesmo vale para a visualização de impressão e a impressão em série.

### Geral

| Área | Configuração |
|---|---|
| **Destino** | **Impressora:** (a impressora padrão vem selecionada, a última usada é lembrada) com **Configurações da impressora …** (abre o diálogo do sistema com as configurações do driver; o que ele devolver vale). **Página:** **Ajustar orientação** (a orientação efetiva aparece entre parênteses), **Retrato** ou **Paisagem**. Além disso, **Status**, **Local** e **Comentário** da impressora. **Imprimir em arquivo (PDF)** pergunta um nome de arquivo ao imprimir. |
| **Intervalo de impressão** | **Todas as páginas**, **Página atual**, **Seleção** (somente os objetos selecionados) ou **Páginas:** com entrada como `1-3, 5`. Além disso, **Pares e ímpares**, **Somente ímpares** ou **Somente pares** (para Todas as páginas e Páginas, por exemplo para impressão frente e verso manual). Uma entrada inválida fica vermelha. |
| **Cópias** | **Número de cópias:** e **Agrupar** (1-2-3, 1-2-3 em vez de 1-1, 2-2, 3-3); o esboço mostra as pilhas. |
| **Imprimir como imagem** | Envia cada página à impressora como imagem, com a resolução escolhida (**dpi**); isso ajuda em impressoras que reproduzem linhas, degradês ou fontes de forma errada. |

Abaixo das abas, você define o **Estilo de impressão**: configurações salvas de papel, orientação, tamanho, frente e verso e cor. **Padrão do TANGENTA** é o padrão. Se as suas configurações diferirem de todos os estilos, aparece **Modificado (não salvo)**; **Salvar como …** cria um estilo próprio, **Excluir** o remove. Os estilos valem para todos os documentos.

### Cor

**Cor**, **Tons de cinza** ou **Preto e branco**. Tons de cinza e preto e branco são convertidos pelo próprio TANGENTA (a página é impressa como imagem para isso, a visualização já a mostra assim; a resolução é definida em **Imprimir como imagem** na aba Geral).

### Layout

| Área | Configuração |
|---|---|
| **Papel e tamanho** | **Papel:** **Como o documento** ou um dos tamanhos que a impressora conhece. Se a impressora não tiver o papel da página, aparece um aviso na aba Problemas e a página vai para o papel padrão. **Tamanho:** **Tamanho real (100 %)** (padrão), **Ajustar ao papel** ou **Tamanho personalizado** em porcentagem. A página fica centralizada no papel. |
| **Frente e verso** | **Desativado**, **Borda longa** ou **Borda curta**, somente se a impressora suportar. |
| **Imposição** | Mostra como as páginas vão para a folha: o layout (**Página inteira**, **Livro**, **Livreto** …) ou a folha de etiquetas, o tamanho da folha e o número de folhas. **Imposição …** abre a [Imposição](#dlg-imposition); ali você também define marcas de corte, sangria e marcas de dobra. |

### Problemas

A aba se chama **Nenhum problema** ou **n problemas**, com um sinal de aviso. Ela verifica o intervalo de impressão escolhido como a [Verificação antes da impressão](21-einfach.md#simple-print-check) (texto na borda, fonte pequena, contraste fraco, imagens de baixa resolução, marcadores esquecidos, CI) e também as configurações: página e papel com orientações diferentes quando a orientação é fixa, página maior que o papel a 100 % (será cortada) e redução. Um clique em um resultado mostra o local no documento.

### Botões

**Visualizar impressão** abre a visualização grande com as mesmas configurações, o botão **»** ao lado mostra ou oculta a visualização à direita (o TANGENTA lembra isso), **Imprimir** imprime, **Cancelar** fecha, **Aplicar** lembra as configurações sem imprimir, **Ajuda** (`F1`) abre esta seção. O TANGENTA lembra intervalo, cópias, orientação e tamanho no documento (**Documento** em **Ferramentas > Opções**), e a última impressora usada para todos os documentos.

Em **Ferramentas > Opções > Global > Imprimir**, você define se, por padrão, apenas a página atual é impressa, qual estilo de impressão vale e como o papel se orienta por padrão (**Orientação do papel ao imprimir**, vale para impressão em série e impressão sem diálogo). Em **Compatibilidade de driver**, **A impressora pode ajustar os tamanhos de página do documento** determina se o papel recebe o tamanho da folha; sem essa opção, o papel da impressora permanece, a folha é centralizada nele e reduzida, se necessário. O texto é sempre impresso como curvas.

Etiquetas e layouts como "Livro" das opções do documento são distribuídos pelas folhas na impressão (nas etiquetas com posição inicial, preenchimento e margens, veja [Etiquetas](#label-printing)).

### Visualizar impressão {#dlg-print-preview}

**Arquivo > Visualizar impressão …** mostra as páginas como serão impressas (todas as páginas, ou só a atual se **Imprimir somente a página atual por padrão** estiver ativado em **Ferramentas > Opções … > Global > Imprimir**). A barra no alto é a visualização de impressão do sistema: ajustar à página ou à largura, zoom, retrato e paisagem, navegação pelas páginas, configuração de página e impressão. Etiquetas e layouts como "Livro" aparecem nas suas folhas, como na impressão.

Objetos 3D são calculados para impressão e exportação na resolução da saída e recortados com nitidez pelo seu contorno como caminho vetorial; veja [3D na impressão e na exportação](07-effekte.md#print-3d).

## Configurar folha de etiquetas {#dlg-label-stock}

O diálogo para etiquetas próprias e medidas de folha: veja [Etiquetas](#labels).

## Etiquetas {#labels}

> **Procedimento:** Passo a passo em [Cartões de visita e etiquetas em uma folha](18-ablaeufe.md#workflow-step-repeat).

Para folhas de etiquetas (etiquetas de endereço, crachás, adesivos, etiquetas de CD), mude para **Etiquetas** em **Ferramentas > Opções … > Documento > Etiqueta** e escolha a folha na árvore **Tipos de etiqueta**. O catálogo reúne cerca de 1500 folhas de mais de 30 fabricantes (Avery, Avery Zweckform, Herma, Endisch, Rayfilm, Online Labels, Dymo, Brother e outros) com etiquetas retangulares, redondas e ovais e discos de CD/DVD em A4, Letter e outros tamanhos de folha. Os dados dos modelos vêm do banco de modelos do gLabels (licença MIT).

- **Campo de busca** acima da árvore: digite fabricante, número de artigo ou tamanho, por exemplo "L7160", "Zweckform", "70 x 37", "redonda" ou "CD". Várias palavras precisam combinar todas. A árvore mostra apenas os resultados; em **Etiquetas próprias** ficam as suas folhas salvas.
- Cada entrada se chama "Número – largura × altura mm, n por folha". À direita, a visualização mostra a folha com todas as etiquetas no seu formato (cantos arredondados, círculos, furo de CD); abaixo há uma linha como "63,5 × 38,1 mm · 3 × 7 = 21 por folha · A4".
- Com **OK**, cada página do documento fica do tamanho de uma etiqueta. Crie uma página por etiqueta.
- **Personalizar etiqueta …** permite informar as medidas, veja abaixo.
- **Papel normal** volta ao modo anterior: cada página é novamente impressa como uma folha inteira; árvore e botões ficam então esmaecidos.
- Em etiquetas redondas, ovais e de cantos arredondados, a área de desenho mostra o formato como linha-guia tracejada (somente com **Mostrar borda da página**). O que está fora fica escurecido e é omitido na impressão.

### Ao imprimir {#label-printing}

Em **Ao imprimir**, na página **Etiqueta**, você define como as páginas vão para a folha:

| Configuração | Efeito |
|---|---|
| **Começar na etiqueta n.º:** | para folhas já iniciadas: a primeira etiqueta a ser impressa; as posições anteriores ficam vazias. A visualização as mostra em cinza. |
| **Cada página:** **ocupa uma etiqueta** | cada página vai para a próxima etiqueta livre; quando a folha está cheia, começa uma nova |
| **Cada página:** **preenche a folha inteira** | a mesma etiqueta em todas as posições; cada página gera uma folha própria (a primeira a partir da posição inicial) |
| **Cada página:** **é impressa várias vezes** | cada página vai n vezes seguidas para a folha |
| **Imprimir também as bordas das etiquetas** | desenha as bordas de todas as etiquetas; para uma impressão de teste em papel comum |

**Arquivo > Imprimir …** e a visualização de impressão distribuem as páginas pelas folhas assim. Isso vale também ao **Exportar** como PDF (**Arquivo > Exportar …**, formato PDF): em **Etiquetas**, escolha **Folhas de etiquetas (para impressão)** (padrão, uma página de PDF por folha) ou **Etiquetas individuais** (uma página de PDF por etiqueta). Num documento de etiquetas, **Arquivo > Compartilhar como PDF …** também grava as folhas, uma página PDF por folha.

Em "Simples", isso é feito com a aba **Etiquetas** na barra lateral: **Importar …** (a importação ajusta a etiqueta às colunas da lista), as colunas ficam como {marcadores} na etiqueta, e cada etiqueta pode ser alterada individualmente (veja [Etiquetas](21-einfach.md#simple-labels)); a atribuição é então uma impressão em série comum, com os nomes das colunas como {marcadores}.

### Etiquetas nos menus e a janela de encaixe {#labels-dock}

O assistente **Para que você precisa de etiquetas?** (finalidade, depois folha) é iniciado nas duas perspectivas com **Arquivo > Novas etiquetas …** (em **Novo a partir de modelo …**), também sem documento aberto, e com o bloco **Etiquetas** na página inicial. O menu **Ferramentas > Etiquetas** contém:

- **Novas etiquetas …**: como no menu Arquivo.
- **Importar lista …**: carrega a lista de endereços (CSV, Excel, Calc). Antes de aceitar, no diálogo [Importar lista](21-einfach.md#simple-labels-import) você verifica os cabeçalhos das colunas e os nomes dos campos.
- **Nova etiqueta** (`Ctrl+Enter`): cria mais uma etiqueta.
- **Trocar folha de etiquetas …**: escolhe outra folha; o tamanho de todos os designs da folha muda junto.
- **Janela de encaixe Etiquetas**: mostra ou oculta a janela de encaixe.
- **Impressão de teste** e **Imprimir etiquetas …**.

O que um documento de etiquetas exige fica esmaecido sem um; a barra de status informa o motivo.

Em todas as perspectivas, exceto "Simples" (também Illustrator e InDesign), a janela de encaixe **Etiquetas** abre à direita assim que um documento de etiquetas fica ativo (também após abrir um arquivo); em outros documentos ela fica oculta. Em "Simples", as mesmas seções ficam na aba **Etiquetas** da barra lateral (veja [Etiquetas](21-einfach.md#simple-labels)). Ela segue o fluxo de trabalho de cima para baixo: **escolher a folha, carregar a lista, criar o design da etiqueta, imprimir**. Quatro seções numeradas ficam uma sob a outra; o seu cabeçalho (seta, número, título, à direita um resumo discreto) abre e fecha a seção, o TANGENTA lembra isso, e a janela de encaixe inteira rola quando o espaço não basta. Os comandos ficam como ícones planos em uma linha de ferramentas cada (o nome está na dica), as escolhas como linhas com o rótulo à esquerda; botões com moldura existem apenas para **Impressão de teste** e **Imprimir …**. Cada comando aparece exatamente uma vez:

1. **Folha:** o nome da folha ("Avery 7160") e, à direita, o link **Trocar folha …**; tamanho e número por folha ("64 × 38,1 mm · 21 por folha") ficam no cabeçalho.
2. **Lista:** uma linha de ferramentas com os ícones **Importar …** (com a lista vazia, com texto e azul), **Nova etiqueta**, **Excluir linha** e **Colunas** (menu, nele também **Gerar números …**), à direita a navegação **‹ 4 de 7 ›**. Abaixo, a tabela; a linha escolhida é a etiqueta atual na área de desenho. Quantas vezes uma etiqueta é impressa fica na coluna **Quantidade** da tabela. **Nova etiqueta** (também `Ctrl+Enter`) cria uma nova etiqueta depois da escolhida; os campos da lista (endereços) ficam vazios, textos fixos do design são aproveitados.
3. **Design:** no alto **Inserir campo** (menu) e **Como as outras**; abaixo as linhas **Exibição** (**Dados** ou **Marcadores**: os valores da lista ou os campos como {Nome}; novos {campos} você digita nas duas visualizações), **Vale para** (**Todas** ou **Somente esta**) e **Design** (escolha). Se houver algo a dizer ("A etiqueta 4 mantém sua própria cor · **Alterar também lá**"), a linha de aviso fica abaixo.
4. **Imprimir:** no alto uma linha de ferramentas com **Posições usadas** e o botão de lápis ao lado, à direita "Folha 1 de 2" com **‹ ›** para navegar (também com a roda do mouse sobre o papel); abaixo, a folha inteira como visualização (um clique em uma etiqueta leva até ela), embaixo à direita **Impressão de teste** e **Imprimir …** (azul). O lápis (ou um clique em **Posições usadas**) liga a marcação: o botão permanece azul e pressionado, uma barra de informação azul estreita mostra a instrução e **Concluído**, a área em volta da folha ganha uma borda azul, e **Impressão de teste** e **Imprimir …** esperam até você clicar em **Concluído**. Se já houver posições marcadas, aparece ali, por exemplo, "Posições usadas: 9".

Na área de desenho, você edita a etiqueta atual com todas as ferramentas; `Page Up` e `Page Down` navegam. O que **Exibição** e **Vale para** fazem está em [Seção 3 "Design"](21-einfach.md#simple-labels-strip). Se você fechar a janela de encaixe, ela permanece fechada para este documento; com **Ferramentas > Etiquetas > Janela de encaixe Etiquetas** ou **Janela > Janelas de encaixe**, você a traz de volta. Como qualquer janela de encaixe, ela pode ser movida e destacada; mesmo como janela flutuante, continua utilizável.

A [impressão em série](#dlg-print-merge) coloca cada registro na próxima etiqueta: registros vezes páginas do documento resultam nas etiquetas, com posição inicial e margens como acima. **Preenche a folha inteira** e **várias vezes** não valem nesse caso.

### Personalizar etiqueta {#dlg-label-custom}

Se a sua folha não estiver no catálogo ou se a impressora imprimir deslocado, informe as medidas em **Ferramentas > Opções … > Documento > Etiqueta** com **Personalizar etiqueta …** (preenchidas com a folha escolhida). A visualização no diálogo acompanha cada entrada.

| Campo | Efeito |
|---|---|
| **Folha:** | A4, Letter, Legal, A5, A6, A3 ou **Tamanho personalizado …** com **Largura da folha** e **Altura da folha** |
| **Forma:** | **Retângulo** (com **Raio dos cantos**), **Redondo** (um **Diâmetro**), **Oval** ou **CD/DVD** (diâmetro e **Diâmetro do furo**) |
| **Largura da etiqueta**, **Altura da etiqueta** | tamanho de uma etiqueta; cada página fica desse tamanho |
| **Colunas**, **Linhas** | quantas etiquetas lado a lado e uma embaixo da outra em uma folha |
| **Margem esquerda**, **Margem direita**, **Margem superior**, **Margem inferior** | distância da grade até as bordas da folha; com isso, você compensa uma impressora que imprime deslocado |
| **Espaçamento horizontal**, **Espaçamento vertical** | espaço entre as etiquetas |

Três modos de operação andam juntos: sem a marcação, você informa **Margem esquerda**, **Margem superior** e os espaçamentos; o TANGENTA calcula as margens direita e inferior. **Margens automáticas (grade centralizada)** calcula todas as margens a partir dos espaçamentos. **Espaçamento automático** calcula os espaçamentos a partir das margens; com **Margens iguais**, vale à direita a mesma margem da esquerda e embaixo a mesma de cima.

Se as etiquetas não couberem na folha, aparece um aviso vermelho no diálogo e **OK** fica bloqueado.

**Salvar como etiqueta própria …** guarda a folha com um nome; depois ela fica disponível para todos os documentos em **Etiquetas próprias**. **Excluir** remove uma folha salva.

Se o mesmo motivo tiver de sair várias vezes em papel normal ou cartão, sem criar uma página para cada peça, use na [Imposição](#dlg-imposition) a disposição **Repetir o layout (por ex., cartões de visita)**.

## Impressão em série {#dlg-print-merge}

> **Procedimento:** Passo a passo em [Impressão em série](18-ablaeufe.md#workflow-print-merge).

A impressão em série imprime um documento várias vezes com dados variáveis, por exemplo crachás, convites ou vales.

1. Escreva marcadores nos seus textos, por exemplo "Prezado {Nome} {Sobrenome}". Os nomes de campo ficam entre chaves { }. Marcadores entre as aspas « » de documentos mais antigos continuam funcionando.
2. Crie uma tabela de dados como arquivo CSV, por exemplo em uma planilha. A primeira linha contém os nomes dos campos (Nome, Sobrenome …), cada linha seguinte um registro. O TANGENTA reconhece o separador (ponto e vírgula, vírgula, tabulação) sozinho.
3. Escolha **Arquivo > Impressão em série …** e **Abrir tabela de dados …**.
4. Com **Pré-visualizar registro:** ou um clique na tabela, a área de desenho mostra como fica um registro. **Mostrar marcadores** volta a mostrar os campos.
5. Se necessário, limite a saída em **Registros:**, por exemplo "1-3, 7". Vazio significa todos.
6. **Salvar como PDF …** grava todos os registros em um único PDF (cada registro com todas as páginas), **Imprimir …** os envia para a impressora.

Se uma [folha de etiquetas](#labels) estiver escolhida em **Documento > Etiqueta**, cada registro vai para a próxima etiqueta; as folhas são preenchidas, com a posição inicial **Começar na etiqueta n.º** para folhas já iniciadas.

O diálogo mostra quais marcadores o documento contém e quais deles não têm coluna na tabela. Marcadores sem coluna permanecem inalterados.

## Reunir para saída {#collect-output}

> **Procedimento:** Passo a passo em [Reunir arquivos para envio](18-ablaeufe.md#workflow-collect).

**Arquivo > Reunir para saída …** coloca tudo o que uma gráfica ou outro computador precisa em uma nova pasta "‹Nome› – Saída" na pasta de destino escolhida:

- uma cópia do documento (.vek) e um PDF de todas as páginas,
- na pasta "Fontes", os arquivos de fonte de todas as fontes usadas no documento,
- na pasta "Imagens", as imagens em sua forma original,
- na pasta "Documentos vinculados", os documentos de onde vêm as [páginas colocadas](#dlg-place-page); a cópia do documento aponta para esses arquivos,
- o relatório "Info-saida.txt" com tamanhos de página, fontes, imagens e sua resolução efetiva.

Fontes sem arquivo de fonte e imagens abaixo de 200 dpi são informadas no final e no relatório. Para imagens pequenas demais, a mensagem indica **Bitmaps > Aumentar resolução com IA …** como solução (veja [Aumentar resolução com IA](08-bitmaps.md#dlg-ai-upscale)).

> **Atenção:** Verifique a licença de uma fonte antes de repassar arquivos de fonte.

## Imposição {#dlg-imposition}

> **Procedimentos:** Passo a passo em [Qual disposição para quê](18-ablaeufe.md#workflow-imposition), [Livreto com grampeamento a cavalo](18-ablaeufe.md#workflow-booklet), [Caderno](18-ablaeufe.md#workflow-signature) e [Cartões de visita e etiquetas em uma folha](18-ablaeufe.md#workflow-step-repeat).

**Arquivo > Imposição …** organiza as páginas em folhas maiores para impressão, por exemplo para um livreto ou para vários cartões de visita em uma folha. À direita, você vê uma visualização de cada folha com frente e verso.

<!-- Image: Imposition with a booklet on landscape A4 and crop marks -->

| Configuração | Significado |
|---|---|
| **Disposição:** | **Preparar para impressão (formato final + sangria)**, **Livreto – grampeamento a cavalo (2 páginas por lado da folha)**, **Caderno de 8 páginas – dobra cruzada (4 páginas por lado da folha)**, **Várias por folha (páginas em sequência)**, **Repetir o layout (por ex., cartões de visita)**, **Páginas individuais (com sangria e marcas)** |
| **Papel:** | A4, A3, SRA3, A5, SRA4, A2, Letter, Tabloid ou **Personalizado** com largura e altura próprias |
| **Páginas:** | quais páginas do documento (de … **até** …) |
| **Virar frente e verso:** | **na borda curta** ou **na borda longa**, conforme a impressora vira a folha na impressão frente e verso (somente livreto e caderno). Para um livreto em A4 paisagem: borda curta. |
| **Cadernos:** | **aninhadas (grampo a cavalo)** ou **empilhadas (lombada colada)** (somente caderno de 8 páginas) |
| **Colunas / linhas:** | número de cópias por folha; **auto** encaixa o máximo possível (várias por folha, repetir o layout) |
| **Espaçamento:** | entre as cópias; nos cadernos, o refile da cabeça |
| **Sangria:** | margem impressa além do formato final |
| **Completar a sangria em falta (espelhar a borda da página)** | Onde nada ultrapassa a borda da página, a borda mais externa da página é espelhada na sangria. Assim não sobra nenhuma borda branca após o refile, mesmo que imagens e áreas terminem exatamente na borda da página. O que realmente ultrapassa a borda tem prioridade. |
| **Deslocamento (creep):** | As páginas das folhas internas se deslocam em direção à lombada para que não fiquem deslocadas para fora após a dobra (somente livreto e caderno). |
| **Marcas:** | **Marcas de corte**, **Marcas de dobra**, **Informações do arquivo** |

Abaixo da visualização, o TANGENTA descreve o resultado e, para livretos e cadernos, como reunir, dobrar e grampear as folhas após a impressão.

**Imprimir …** imprime as folhas impostas; **Salvar como PDF …** as grava em um arquivo PDF. Como em **Compartilhar como PDF**, a janela de salvar oferece uma **Predefinição de PDF:**; **Configurações …** abre as configurações de PDF, por exemplo para CMYK, PDF/X ou **Exportar todo o texto como curvas** (guia **Objetos**). A imposição define o intervalo de exportação, a sangria e as marcas; por isso **Intervalo de exportação**, **Tamanho da página** e a guia **Pré-impressão** não aparecem.

### Preparar para impressão {#print-ready}

> **Procedimento:** Passo a passo em [PDF pronto para impressão na gráfica](18-ablaeufe.md#workflow-print-pdf).

As gráficas geralmente querem os dados como PDF no **formato final mais sangria**: para um calendário A3 com 2 mm de sangria, cada página do PDF tem 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Após a impressão, ela é refilada no formato final.

1. Abra **Arquivo > Imposição …** e escolha **Preparar para impressão (formato final + sangria)** em **Disposição**.
2. Defina a **Sangria**, por exemplo **2 mm** (o TANGENTA sugere 2 mm). O TANGENTA desativa as marcas de corte e as informações do arquivo, porque as gráficas geralmente não as querem.
3. **Tamanho:** **Tamanho original (100 %)** se o documento já tiver o formato final; caso contrário, por exemplo, **Para A3** para ampliar páginas A4 para A3.
4. Deixe **Completar a sangria em falta (espelhar a borda da página)** ativado se fotos ou áreas terminarem exatamente na borda da página.
5. **Salvar como PDF …** – o nome sugerido é "… – pronto-para-impressao.pdf".

O PDF contém o formato final (TrimBox) e a sangria (BleedBox) de cada página, para que a gráfica refile corretamente. O formato do papel não importa aqui: cada página se torna sua própria folha PDF.

> **Dica:** Na perspectiva "Simples", **Arquivo > Baixar … > PDF para a gráfica** faz o mesmo em um só passo: sangria da barra contextual (caso contrário, 3 mm), sangria em falta espelhada, predefinição Pré-impressão. Veja [Baixar](21-einfach.md#simple-download).

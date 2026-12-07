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

### Abrindo e importando

- **Arquivo > Abrir …** (`Ctrl+O`) abre um arquivo como documento separado. Arquivos vetoriais (CDR, CMX, PDF, AI, SVG, EPS, PS, DXF) recebem um novo documento no tamanho de página deles; cada página do arquivo se torna uma página do documento. Imagens são abertas em um novo documento A4.
- **Arquivo > Importar …** (`Ctrl+I`) coloca um ou mais arquivos no documento atual. Um arquivo vetorial chega como grupo na página atual.

Se um arquivo TANGENTA contiver o mesmo número de objeto mais de uma vez (por exemplo, vindo de um script que gera arquivos), o TANGENTA torna os números únicos ao abri-lo. Referências como texto no caminho, clones e conectores passam então a apontar para o objeto na mesma página. Uma mensagem informa quantos números e referências foram ajustados; verifique o documento e salve-o. O texto no caminho só segue um caminho na mesma página ou na página mestre.

Arquivos vetoriais são lidos como curvas e texto editáveis. Se faltarem fontes usadas no arquivo, o TANGENTA pergunta se deve substituí-las ou convertê-las em curvas (veja [Substituição de fontes ao abrir](06-text.md#dlg-font-match)).

| Formato | Observações |
|---|---|
| PDF, AI | O TANGENTA lê diretamente arquivos PDF e arquivos AI compatíveis com PDF; arquivos AI mais antigos via Ghostscript. |
| EPS, PS | são convertidos em PDF via Ghostscript e depois lidos |
| SVG | inclusive arquivos do Inkscape |
| DXF | desenhos de programas de CAD |
| Imagens | veja [Bitmaps](08-bitmaps.md) |

### Arquivos do CorelDRAW (CDR, CMX) {#cdr}

O TANGENTA abre arquivos CDR e CMX diretamente, sem nenhum programa adicional. Ele importa curvas, preenchimentos (inclusive preenchimentos gradientes e preenchimentos de malha), contornos, transparência, conteúdos de PowerClip (como SuperClip no TANGENTA), texto, camadas e todas as páginas.

Ao exportar, escolha entre **CDR – desenho vetorial (versão 16, X6)** e **CDR – desenho vetorial (versão 13, X3)** como tipo de arquivo. São gravados curvas, preenchimentos, contornos, camadas e páginas.

## Salvando

- **Arquivo > Salvar** (`Ctrl+S`) salva no formato TANGENTA `.vek`.
- **Arquivo > Salvar como …** (`Ctrl+Shift+S`) salva com um novo nome.

Arquivos TANGENTA (`.vek`) são arquivos ZIP; as imagens inseridas são armazenadas neles sem alteração. Em **Ferramentas > Opções > Área de trabalho > Salvar**, ative **Criar cópia de backup ao salvar**.

No Windows, você pode definir em **Ferramentas > Opções > Global > Filtros > Associar** que arquivos `.vek` sejam abertos no TANGENTA com um clique duplo.

## Modelos {#templates}

Um modelo (extensão **.vte**) é um documento a partir do qual você cria novos documentos repetidamente: papel timbrado, um calendário, um folheto com layout fixo. Ele se comporta como um modelo do Word:

- **Arquivo > Salvar como modelo …** armazena uma cópia do documento como modelo na sua **própria pasta de modelos** (padrão "TANGENTA-Vorlagen" em Documentos), com uma imagem de visualização da primeira página. Uma subpasta se torna uma categoria no diálogo de modelos. O documento aberto mantém seu nome.
- **Arquivo > Novo a partir de modelo …** (também na página inicial) abre o **diálogo de modelos**: categorias à esquerda (Folhetos, Convites, Cartões de visita …, além de "Todos os modelos" e "Meus modelos"), os modelos como blocos com imagens de visualização à direita, um campo de pesquisa no alto. Um clique duplo ou **Novo documento** abre um **documento novo, sem título** com o conteúdo do modelo; o próprio modelo permanece inalterado. **Procurar …** escolhe um modelo ou desenho de outra pasta. Um clique duplo em um arquivo .vte no Explorer também gera um novo documento.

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
| **TTF – fonte TrueType (seleção como glifo)** | Os objetos selecionados se tornam um glifo de uma fonte. Você informa **Nome da fonte:**, **Caractere:**, **Altura do objeto:**, **Borda inferior (linha de base = 0):** e **Espaçamento à esquerda e à direita:** em unidades de fonte (um em = 1000 unidades). Uma fonte TANGENTA existente é ampliada. |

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

Você pode criar um PDF de duas maneiras:

- **Arquivo > Compartilhar como PDF …**: no diálogo de salvamento, escolha uma predefinição em **Predefinição de PDF:**; **Configurações …** abre todas as configurações.
- **Arquivo > Exportar …** com o tipo de arquivo PDF abre diretamente o diálogo **Configurações de PDF**. Se algo estiver selecionado, o intervalo de exportação é definido como **Seleção**.

As predefinições incluídas são **Pré-impressão**, **Web**, **Distribuição de documentos**, **Edição**, **PDF/X-1a**, **PDF/X-3**, **Arquivamento (CMYK)** e **Arquivamento (RGB)**. Use **+** para salvar as configurações atuais como predefinição própria e **−** para excluir uma predefinição própria. O TANGENTA memoriza a última predefinição usada.

![Configurações de PDF, guia Geral](img/dlg-pdf.png)

| Guia | Principais configurações |
|---|---|
| **Geral** | **Intervalo de exportação** (**Documento atual**, **Seleção**, **Página atual**, **Páginas:** p. ex. `1-3, 5`), **Tamanho da página** (**Como definido no TANGENTA** ou **Determinado pelos objetos selecionados**), **Predefinição de PDF:**, **Compatibilidade:** (Acrobat 4.0 a 9.0, PDF/X-1a, PDF/X-3, PDF/A-1b, PDF/A-2b) |
| **Cor** | **Exportar cores como:** **Nativo** (como no documento, RGB), **RGB**, **CMYK** ou **Tons de cinza**; **Incorporar perfil de cor: sRGB IEC61966-2.1**; **Preservar sobreimpressões do documento** |
| **Documento** | **Autor:**, **Palavras-chave:**, **Assunto:**, **Otimizar para exibição rápida na web**, **Gerar marcadores** (um por página, com o nome dela), **Gerar miniaturas**, **Ao abrir, exibir:**, **Codificação** ASCII 85 ou binária |
| **Objetos** | **Compactação de bitmap** (nenhuma, ZIP, JPEG com qualidade JPEG), **Redução da resolução de bitmaps** para cor, tons de cinza e monocromático, **Compactar texto e arte de linha**, **Exportar todo o texto como curvas**, **Incorporar fontes no documento**, **Incorporar fontes Base 14**, **Subconjuntos de fontes**, **Renderizar preenchimentos complexos como bitmaps** (para fotocompositoras mais antigas) |
| **Pré-impressão** | **Limite de sangria:** em mm, **Marcas de impressão**: **Marcas de corte**, **Marcas de registro**, **Informações do arquivo**, **Escalas densitométricas**. Com sangria ou marcas, a página do PDF fica maior; o formato final (TrimBox) e a sangria (BleedBox) são armazenados no PDF. |
| **Segurança** | **Senha para abrir o documento**, **Senha de permissões**, **Impressão permitida:**, **Alterações permitidas:**, **Permitir a cópia de texto, imagens e outros conteúdos** |
| **Nenhum problema** / **Problemas** | Comprovação (preflight): lista possíveis problemas com uma explicação. **Não verificar novamente** a desativa. Se ela informar erros, o TANGENTA pergunta antes de gravar o arquivo. |

Algumas configurações exigem o Ghostscript: saída em CMYK e em tons de cinza, PDF/X, PDF/A-2b, proteção por senha, autor e palavras-chave, marcadores, miniaturas e exibição rápida na web. Se o Ghostscript estiver faltando, o TANGENTA grava o PDF mesmo assim e informa o que está faltando. A comprovação avisa você antes.

## Imprimindo {#dlg-print}

- **Arquivo > Imprimir …** (`Ctrl+P`) abre o diálogo de impressão do sistema. Você pode imprimir todas as páginas, a página atual ou um intervalo de páginas.
- **Arquivo > Visualizar impressão …** mostra as páginas antes da impressão.

Em **Ferramentas > Opções > Global > Imprimir**, você define se, por padrão, apenas a página atual é impressa. Em **Compatibilidade de driver**, **A impressora pode ajustar os tamanhos de página do documento** determina como a página é colocada no papel: sem essa opção, a folha é centralizada no papel e reduzida, se necessário. O texto é sempre impresso como curvas.

Etiquetas e layouts como "Livro" das opções do documento são distribuídos pelas folhas na impressão.

## Impressão em série {#dlg-print-merge}

A impressão em série imprime um documento várias vezes com dados variáveis, por exemplo crachás, convites ou vales.

1. Escreva marcadores nos seus textos, por exemplo "Prezado(a) {Nome} {Sobrenome}". Os nomes de campo ficam entre chaves { }. Marcadores entre as aspas « » de documentos mais antigos continuam funcionando.
2. Crie uma tabela de dados como arquivo CSV, por exemplo em uma planilha. A primeira linha contém os nomes dos campos (Nome, Sobrenome …), cada linha seguinte um registro. O TANGENTA reconhece o separador (ponto e vírgula, vírgula, tabulação) sozinho.
3. Escolha **Arquivo > Impressão em série …** e **Abrir tabela de dados …**.
4. Com **Pré-visualizar registro:** ou um clique na tabela, a área de desenho mostra como fica um registro. **Mostrar marcadores** volta a mostrar os campos.
5. Se necessário, limite a saída em **Registros:**, por exemplo "1-3, 7". Vazio significa todos.
6. **Salvar como PDF …** grava todos os registros em um único PDF (cada registro com todas as páginas), **Imprimir …** os envia para a impressora.

O diálogo mostra quais marcadores o documento contém e quais deles não têm coluna na tabela. Marcadores sem coluna permanecem inalterados.

## Reunir para saída {#collect-output}

**Arquivo > Reunir para saída …** coloca tudo o que uma gráfica ou outro computador precisa em uma nova pasta "‹Nome› – Saída" na pasta de destino escolhida:

- uma cópia do documento (.tng) e um PDF de todas as páginas,
- na pasta "Fontes", os arquivos de fonte de todas as fontes usadas no documento,
- na pasta "Imagens", as imagens em sua forma original,
- o relatório "Info-saida.txt" com tamanhos de página, fontes, imagens e sua resolução efetiva.

Fontes sem arquivo de fonte e imagens abaixo de 200 dpi são informadas no final e no relatório.

> **Atenção:** Verifique a licença de uma fonte antes de repassar arquivos de fonte.

## Imposição {#dlg-imposition}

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

**Imprimir …** imprime as folhas impostas; **Salvar como PDF …** as grava em um arquivo PDF.

### Preparar para impressão {#print-ready}

As gráficas geralmente querem os dados como PDF no **formato final mais sangria**: para um calendário A3 com 2 mm de sangria, cada página do PDF tem 301 x 424 mm (297 + 2 x 2 mm, 420 + 2 x 2 mm). Após a impressão, ela é refilada no formato final.

1. Abra **Arquivo > Imposição …** e escolha **Preparar para impressão (formato final + sangria)** em **Disposição**.
2. Defina a **Sangria**, por exemplo **2 mm** (o TANGENTA sugere 2 mm). O TANGENTA desativa as marcas de corte e as informações do arquivo, porque as gráficas geralmente não as querem.
3. **Tamanho:** **Tamanho original (100 %)** se o documento já tiver o formato final; caso contrário, por exemplo, **Para A3** para ampliar páginas A4 para A3.
4. Deixe **Completar a sangria em falta (espelhar a borda da página)** ativado se fotos ou áreas terminarem exatamente na borda da página.
5. **Salvar como PDF …** – o nome sugerido é "… – pronto-para-impressao.pdf".

O PDF contém o formato final (TrimBox) e a sangria (BleedBox) de cada página, para que a gráfica refile corretamente. O formato do papel não importa aqui: cada página se torna sua própria folha PDF.

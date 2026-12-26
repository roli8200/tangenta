# Trabalhar na perspectiva Simples

O TANGENTA tem duas formas de trabalhar. Em "Simples", você cria folhetos, cartazes, cartões e publicações para redes sociais com poucos cliques: modelos, formas, textos e fotos ficam em uma barra à esquerda; basta clicar neles ou arrastá-los para a página. "Avançado" é a interface completa, com todas as ferramentas, menus e janelas de encaixe. Este capítulo explica "Simples" passo a passo.

> **Procedimento:** Um folheto, da página inicial até o PDF para a gráfica, é mostrado em [Criar um folheto na perspectiva "Simples"](18-ablaeufe.md#workflow-flyer-simple).

## Duas formas de trabalhar: Simples e Avançado {#simple-perspectives}

Uma **perspectiva** é um ambiente de trabalho salvo. Ela determina apenas o que você vê na janela: barras, menus e janelas de encaixe. Ela nunca altera o documento.

| Perspectiva | Para quem | O que você vê |
|---|---|---|
| **Simples** | iniciantes, escolas, associações, criações rápidas | barra lateral com modelos, elementos, texto e fotos, uma barra contextual enxuta, a faixa de páginas e **Arquivo > Baixar …**; menus curtos |
| **Avançado** | todos que trabalham com gráficos vetoriais clássicos | todas as ferramentas, menus, janelas de encaixe e a paleta de cores, como antes |

As duas perspectivas trabalham no mesmo documento. A seleção, as etapas de desfazer e as opções são mantidas ao alternar. Assim, você pode alternar no meio do trabalho, por exemplo para um único comando, e depois voltar.

Para quem está mudando de programa, há ainda as perspectivas **Adobe® Illustrator®** e **Adobe® InDesign®**: todos os comandos de "Avançado", organizados e com atalhos de teclado como no programa a que você está acostumado (veja [Para quem está mudando](#perspective-adobe)).

### Alternar

- **No canto superior direito, ao lado dos menus**, um botão mostra a perspectiva em que você está no momento, por exemplo **Avançado**. Um clique abre a lista de todas as perspectivas: **Simples**, **Avançado**, em **Para quem está mudando** as perspectivas [Adobe® Illustrator® e Adobe® InDesign®](#perspective-adobe), as suas perspectivas personalizadas e os comandos para salvar, redefinir e excluir. Um clique em uma perspectiva alterna para ela.
- **Janela > Perspectiva** contém a mesma lista.
- Na perspectiva "Simples", cada menu termina com **Todos os comandos: mudar para “Avançado”**.

Cada perspectiva memoriza a sua própria disposição das barras e das janelas de encaixe. O que você organiza em "Avançado" fica lá, mesmo que você trabalhe em "Simples" nesse meio-tempo.

### A pergunta ao criar e abrir

Ao criar ou abrir um documento, o TANGENTA pergunta na janela **Escolher perspectiva**: "Como você quer trabalhar em “Nome”?". Isso vale para **Arquivo > Novo**, **Novo a partir de modelo …**, **Abrir …**, os arquivos abertos recentemente, a página inicial e os arquivos que você arrasta para a janela.

1. Clique em **Simples** ou **Avançado**. A perspectiva em que você está no momento vem pré-selecionada; `Enter` a confirma.
2. Se não quiser mais ver a pergunta, marque antes a caixa **Não perguntar novamente**. O TANGENTA passa então a abrir sempre na perspectiva atual.

Abaixo dos dois botões fica o link **Você vem do Adobe Illustrator ou do InDesign? …**. Ele expande mais dois botões: **Adobe® Illustrator®** e **Adobe® InDesign®**. Se uma dessas for a perspectiva atual, eles já aparecem expandidos.

A pergunta não aparece ao importar para um documento aberto, na impressão em série e ao recuperar documentos após uma falha do programa.

Em **Ferramentas > Opções > Área de trabalho > Geral**, grupo **Perspectiva**:

| Campo | Efeito | Padrão |
|---|---|---|
| **Perspectiva ao iniciar:** | **Simples**, **Avançado**, **Última usada**, **Adobe® Illustrator®** ou **Adobe® InDesign®** | Última usada |
| **Perguntar pela perspectiva ao criar e abrir** | reativa a pergunta depois que você escolheu "Não perguntar novamente" | ativado |

Quem inicia o TANGENTA pela primeira vez ou vem de uma versão mais antiga começa em "Avançado", a menos que o padrão do computador diga outra coisa (veja abaixo).

### Perspectivas personalizadas

Você pode salvar a disposição das barras e das janelas de encaixe com um nome próprio, por exemplo "Avançado" com o Gerenciador de objetos aberto, com o nome "Fotos".

| Comando em **Janela > Perspectiva** | Efeito |
|---|---|
| **Salvar perspectiva como …** | salva a disposição atual com um nome; ela se baseia na perspectiva atual (Simples, Avançado, Adobe® Illustrator® ou Adobe® InDesign®) |
| Nome de uma perspectiva personalizada | alterna para ela |
| **Redefinir perspectiva** | restaura as barras e as janelas de encaixe da perspectiva atual como vêm de fábrica |
| **Excluir perspectiva personalizada …** | exclui uma perspectiva personalizada |

As perspectivas personalizadas aparecem na lista do botão no canto superior direito e em **Janela > Perspectiva**. Se uma perspectiva personalizada estiver escolhida, o botão mostra o nome dela (nomes muito longos aparecem abreviados); a dica de ferramenta do botão indica a perspectiva em que ela se baseia.

### Padrão para todos os usuários de um computador

Escolas, associações e empresas podem definir em qual perspectiva o TANGENTA inicia para novos usuários e se ele pergunta ao criar e abrir.

| Valor | Significado |
|---|---|
| `DefaultPerspective` | `Simple` (Simples), `Advanced` (Avançado), `Illustrator` (Adobe® Illustrator®) ou `InDesign` (Adobe® InDesign®): vale para cada usuário que ainda não tenha usado nenhuma perspectiva (com "Perspectiva ao iniciar: Última usada", o padrão) |
| `AskPerspective` | `1` ou `0`: padrão para "Perguntar pela perspectiva ao criar e abrir"; cada usuário pode alterá-lo nas opções |

- **Windows:** na instalação, com `PERSPECTIVE=Simple` e `ASKPERSPECTIVE=0`, por exemplo `TANGENTA-0.95-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0`. O setup grava os valores em `HKLM\Software\TANGENTA` (veja [Instalação silenciosa para administradores](01-erste-schritte.md#setup-silent)).
- **Linux:** no arquivo `/etc/tangenta/tangenta.ini`, na seção `[Perspective]`; o Flatpak lê o mesmo arquivo do computador.
- **macOS:** com as mesmas chaves em `/Library/Preferences/ch.tangenta.Tangenta.plist` ou em um perfil de configuração.

```ini
# /etc/tangenta/tangenta.ini
[Perspective]
DefaultPerspective=Simple
AskPerspective=0
```

## Para quem está mudando: Adobe® Illustrator® e Adobe® InDesign® {#perspective-adobe}

Quem trabalhava até agora com o Adobe Illustrator ou o Adobe InDesign se orienta de imediato nas perspectivas **Adobe® Illustrator®** e **Adobe® InDesign®**: barras e janelas de encaixe ficam onde estão no programa a que você está acostumado, e valem os atalhos de teclado habituais. As duas perspectivas têm todos os comandos e menus de "Avançado"; só a disposição e os atalhos de teclado são diferentes.

| Perspectiva | Para quem | O que muda em relação a "Avançado" |
|---|---|---|
| **Adobe® Illustrator®** | quem criava ilustrações, logotipos e artes gráficas no Illustrator | ferramentas à esquerda, em uma coluna; a barra de propriedades em cima, como painel de controle; painéis à direita; atalhos de teclado como no Illustrator |
| **Adobe® InDesign®** | quem diagramava brochuras, revistas e documentos de várias páginas no InDesign | páginas e camadas no canto superior direito, estilos e propriedades do texto abaixo delas, atalhos de teclado como no InDesign |

### Alternar {#perspective-adobe-switch}

- **No canto superior direito, ao lado dos menus:** o botão com a perspectiva atual abre a lista de perspectivas; em **Para quem está mudando** ficam **Adobe® Illustrator®** e **Adobe® InDesign®**. Se uma delas estiver escolhida, o botão mostra o nome dela.
- **Janela > Perspectiva** contém a mesma lista.
- Na pergunta ao criar e abrir, o link **Você vem do Adobe Illustrator ou do InDesign? …** expande as duas perspectivas como mais dois botões.
- Em **Ferramentas > Opções > Área de trabalho > Geral**, você também pode escolher **Adobe® Illustrator®** ou **Adobe® InDesign®** em **Perspectiva ao iniciar:**.

O documento, a seleção e as etapas de desfazer são mantidos ao alternar. Cada perspectiva memoriza a sua própria disposição das barras e das janelas de encaixe; **Janela > Perspectiva > Redefinir perspectiva** restaura a disposição de fábrica. **Salvar perspectiva como …** cria uma perspectiva personalizada com base no Illustrator ou no InDesign; ela tem os mesmos atalhos de teclado.

### Atalhos de teclado {#perspective-adobe-keys}

Valem os atalhos de teclado predefinidos para Windows do programa a que você está acostumado, desde que o TANGENTA tenha um comando que faça o mesmo. As tabelas completas estão em [Atalhos de teclado para quem está mudando](15-tastenkuerzel.md#keys-switchers).

- Se o programa habitual usa uma tecla que o TANGENTA normalmente usa para outra coisa, vale a tecla do programa habitual, mas somente nessa perspectiva. Exemplo: em "Avançado", `F6` escolhe o retângulo; em "Adobe® Illustrator®", abre a cor do preenchimento, e o retângulo é obtido com `M`.
- Todos os demais atalhos de teclado do TANGENTA continuam valendo, por exemplo `F10` para a ferramenta Forma.
- Os menus e as dicas de ferramenta das ferramentas mostram os atalhos que valem no momento.
- Letras isoladas como `V`, `A`, `P`, `T` ou `M` nunca funcionam enquanto você digita texto ou enquanto um campo de entrada está com o cursor.
- Os atalhos seguem a lista da Adobe para Windows com teclado americano. Caracteres como `[`, `]`, `;` ou `'` ficam em outro lugar em teclados de outros idiomas, como o ABNT2 brasileiro; se um atalho não puder ser alcançado, escolha o comando no menu.

### Adobe® Illustrator® {#perspective-illustrator}

| Área | Localização | Corresponde no Illustrator |
|---|---|---|
| Barra de menus | em cima | todos os menus de "Avançado" |
| Barra de propriedades | abaixo dos menus, na largura toda | Painel de controle |
| Caixa de ferramentas | à esquerda, em uma coluna | Barra de ferramentas |
| Janelas de encaixe no canto superior direito | **Propriedades do objeto**, **Gerenciador de objetos**, **Páginas** | Propriedades, Camadas, Pranchetas |
| Janelas de encaixe no canto inferior direito | **Transformações**, **Modelagem**, **Gerenciador de símbolos** | Transformar, Pathfinder, Símbolos |
| Paleta de cores | totalmente à direita | Amostras |
| Páginas e barra de status | embaixo | Barra de status |

A barra padrão e a paleta do documento ficam ocultas, como no programa habitual. A paleta do documento é exibida com **Janela > Paleta do documento**; a barra padrão, com um clique com o botão direito em uma barra.

É assim que os comandos habituais se chamam no TANGENTA:

| No Illustrator | No TANGENTA |
|---|---|
| Criar máscara de corte (`Ctrl+7`) | **Efeitos > SuperClip > Colocar dentro do quadro …**: depois clique no quadro |
| Demarcador composto (`Ctrl+8`) | **Organizar > Combinar** |
| Criar contornos (`Ctrl+Shift+O`) | **Organizar > Converter em curvas** |
| Transformar novamente (`Ctrl+D`) | **Editar > Repetir** |
| Modo Contorno (`Ctrl+Y`) | **Exibir > Aramado**, ativar e desativar de novo |
| Pranchetas | páginas (janela de encaixe **Páginas**) |
| Alinhar (`Shift+F7`) | caixa de diálogo **Organizar > Alinhar e distribuir > Alinhar e distribuir …** |
| Inserir (`Ctrl+Shift+P`) | **Arquivo > Importar …** |
| Empacotar | **Arquivo > Reunir para saída …** |

### Adobe® InDesign® {#perspective-indesign}

| Área | Localização | Corresponde no InDesign |
|---|---|---|
| Barra de menus | em cima | todos os menus de "Avançado" |
| Barra de propriedades | abaixo dos menus, na largura toda | Painel de controle |
| Caixa de ferramentas | à esquerda, em uma coluna | Barra de ferramentas |
| Janelas de encaixe no canto superior direito | **Páginas**, **Gerenciador de objetos** (com a página mestre no topo) | Páginas com páginas-mestre, Camadas |
| Janelas de encaixe no canto inferior direito | **Estilos**, **Propriedades do texto**, **Propriedades do objeto** | estilos de parágrafo e de caractere; Caractere, Parágrafo e Disposição do texto; Traçado e Cor |
| Réguas e linhas-guia | na borda da área de desenho | réguas e guias (`Ctrl+R`, `Ctrl+;`) |
| Paleta de cores | totalmente à direita | Amostras |
| Páginas e barra de status | embaixo | navegação de páginas |

Réguas e linhas-guia vêm ativadas de fábrica; **Exibir > Réguas** e **Exibir > Linhas-guia** valem da mesma forma em todas as perspectivas.

| No InDesign | No TANGENTA |
|---|---|
| Inserir (`Ctrl+D`) | **Arquivo > Importar …** |
| Etapa e repetição (`Ctrl+Alt+U`) | **Editar > Etapa e repetição …** |
| Estilos de parágrafo e de caractere (`F11`, `Shift+F11`) | janela de encaixe **Estilos** |
| Disposição do texto (`Ctrl+Alt+W`) | janela de encaixe **Propriedades do texto**, grupo **Contorno de texto** |
| Adicionar página (`Ctrl+Shift+P`) | **Layout > Inserir página** |
| Páginas-mestre | a página mestre, no topo da janela de encaixe **Gerenciador de objetos**; **Organizar > Mover para a página mestre** |
| Empacotar (`Ctrl+Shift+Alt+P`) | **Arquivo > Reunir para saída …** |

### Aviso sobre marcas {#perspective-adobe-trademarks}

Adobe, Illustrator e InDesign são marcas da Adobe Inc. O TANGENTA não tem nenhuma relação com a Adobe.

## A janela na perspectiva "Simples" {#simple-window}

| Área | Localização | Finalidade |
|---|---|---|
| Barra de menus | em cima | menus curtos com os comandos mais importantes; à direita, a troca de perspectiva |
| [Barra superior](#simple-topbar) | abaixo dela | Início, Desfazer, nome e formato do documento, **Redimensionar …**, **Pesquisar**, **Opções** (engrenagem) |
| [Barra contextual](#simple-context) | logo abaixo | cor, fonte, tamanho e mais para o que estiver selecionado; além disso, o [menu de contexto](#simple-contextmenu) curto, com o botão direito do mouse |
| [Barra lateral](#simple-sidebar) | à esquerda | Modelos, Marca, Layouts, Elementos, Texto, Fotos, Pesquisa de imagens, IA, Etiquetas e Camadas |
| Área de desenho | no centro | a página |
| [Faixa de páginas](#simple-pages) | à direita (ou embaixo) | todas as páginas como miniaturas, novas páginas, zoom |
| Barra de status | totalmente embaixo | posição do mouse, informações sobre a seleção, mensagens |

### Menus e atalhos de teclado {#simple-menus}

Os menus na perspectiva "Simples" mostram apenas os comandos mais importantes:

| Menu | Comandos |
|---|---|
| **Arquivo** | Novo, Novo a partir de modelo, Abrir, Abertos recentemente, Salvar, Salvar como, Salvar como modelo, **Redimensionar …**, **Baixar …**, **Verificar antes de imprimir …**, Compartilhar como PDF, Exportar, Imprimir, Sair |
| **Editar** | Desfazer, Repetir, Recortar, Copiar, Colar, Duplicar, Excluir, Selecionar tudo, **Link …** (`Ctrl+H`), **Texto alternativo …** |
| **Inserir** | Imagem de arquivo, Imagem da pesquisa, Gerar imagem com IA, Criar nova tabela, Gráfico, Código QR, Código de barras, Fatura QR suíça, Etiquetas, Mockup |
| **Exibir** | Ampliar, Reduzir, Ajustar à página, Visualização de livro, **Páginas à direita** ou **Páginas embaixo**, **Mostrar margem de segurança**, Linhas-guia, **Colunas e margens …**, Idioma |
| **Organizar** | para a frente e para trás, Agrupar, Desagrupar |
| **Janela** | Perspectiva, **Opções …** (`Ctrl+J`) |
| **Ajuda** | como em "Avançado" (no topo, a **Pesquisa de comandos …**), mais **Mostrar dicas novamente** |

Todos os atalhos de teclado valem nas duas perspectivas, inclusive os dos comandos que faltam nos menus curtos: `Ctrl+Z` desfaz, `F6` escolhe a ferramenta Retângulo, `Ctrl+Q` converte em curvas. Na perspectiva "Simples", somam-se a eles as [letras T, R, C e L](#simple-letters).

O que os menus curtos não mostram, você encontra com a [Pesquisa de comandos](#simple-command-search): pressione `/` ou `Ctrl+F` e digite o que deseja fazer.

## A página inicial {#simple-start}

A página inicial ajuda a começar: ela pergunta "O que você quer criar?" e mostra formatos e modelos para clicar. Ela aparece nas duas perspectivas quando nenhum documento está aberto (por exemplo, depois de fechar o último documento ou ao iniciar com **Tela de boas-vindas**). Na perspectiva "Simples", o botão **Início** na barra superior a abre a qualquer momento sobre o documento; um segundo clique volta.

**Pesquisar:** digite no campo de pesquisa o que você quer criar, por exemplo "cartaz festa de verão", "vale" ou "cartão de visita". A pesquisa encontra formatos e modelos por nome, categoria e palavra-chave, também sem acentos ("cartao" encontra "cartão"). Os resultados aparecem já durante a digitação. `Enter` abre o primeiro resultado; a seta para baixo vai para os resultados.

**Formatos:** um clique cria um documento vazio nesse tamanho. Nos formatos em pixels, as réguas mostram pixels.

| Formato | Tamanho |
|---|---|
| Cartaz A3 | 297 × 420 mm |
| Panfleto A5 | 148 × 210 mm |
| Cartão de visita | 85 × 55 mm |
| Convite A6 | 105 × 148 mm |
| Calendário A3 paisagem | 420 × 297 mm |
| Post do Instagram | 1080 × 1350 px |
| Apresentação 16:9 | 1920 × 1080 px |
| Etiquetas | folha com etiquetas, veja [Etiquetas](#simple-labels) |

**Página vazia:** A linha mais discreta abaixo cria um documento vazio em um formato de papel: **A3**, **A4**, **A5** e **A6**; se o Windows estiver configurado para os EUA ou o Canadá, também **Letter** e **Legal**. A chave **Retrato | Paisagem** gira a visualização dos blocos e a nova página (A4 paisagem = 297 × 210 mm); o TANGENTA lembra a sua escolha. **Tamanho personalizado …** no fim da linha abre a caixa de diálogo [Criar um novo documento](01-erste-schritte.md#dlg-new-document). A pesquisa também encontra esses formatos ("A4", "vazia").

**À esquerda** ficam **Novo documento …**, **Novo a partir de modelo …** e **Abrir …**; abaixo deles, os arquivos abertos recentemente e a ajuda (**Primeiros passos**, **Vídeos tutoriais**). Você também pode simplesmente arrastar arquivos para a página inicial.

**Os modelos** ficam à direita, com a quantidade:

- Os botões das categorias (**Todos**, Panfletos, Cartões, Calendários … e **Meus modelos**) mostram apenas essa categoria.
- Em **Cor:**, você escolhe uma cor principal (Vermelho, Laranja, Amarelo, Verde, Azul, Violeta, Escuro, Claro). Ficam os modelos cuja miniatura tem principalmente essa cor. Um segundo clique remove o filtro.
- Um clique em um modelo o abre como um documento novo, sem título. O próprio modelo não é alterado.
- Modelos de várias páginas folheiam as suas páginas quando você passa o mouse sobre eles ("2 de 4").
- A estrela no canto superior direito de um modelo o adiciona aos favoritos; o botão **Favoritos** ao lado de **Todos** mostra somente esses (os mesmos favoritos da aba [Modelos](#simple-vorlagen)).
- Se não houver modelos instalados, aparece aqui onde o TANGENTA procurou, com **Escolher pasta …** e **Instalar modelos com o instalador …**.

> **Dica:** Onde ficam os seus modelos e como criar os seus próprios está explicado em [Modelos](12-dateien.md#templates).

## A barra superior {#simple-topbar}

A barra superior existe somente na perspectiva "Simples". Da esquerda para a direita:

| Parte | Efeito |
|---|---|
| **Início** | mostra a [página inicial](#simple-start) sobre o documento; um segundo clique volta |
| Desfazer, Repetir | como `Ctrl+Z` e `Ctrl+Shift+Z` |
| **Selecionar**, **Editar caminho** | as duas ferramentas: **Selecionar** (seta) marca, move, redimensiona, gira e estica; **Editar caminho** altera os pontos e as curvas de uma forma ou linha (como a ferramenta Forma `F10` em "Avançado"). Depois de escrever, um clique ao lado do texto ou `Esc` volta para Selecionar |
| Nome e formato | nome do documento e formato da página atual, por exemplo "A3 Retrato · 297 × 420 mm" |
| **Redimensionar …** | o mesmo documento em outro formato, veja [Redimensionar](#simple-resize) |
| **Redimensionar …** | em um [documento de etiquetas](#simple-labels), também o tamanho de todas as etiquetas; a folha você troca na aba **Etiquetas** em **1 Folha** (**Trocar folha …**), **Inserir campo** fica em **3 Design** |
| **Pesquisar** | abre a [Pesquisa de comandos](#simple-command-search): encontrar qualquer comando e a ajuda, também com `/` |
| **Opções** (engrenagem, no extremo direito) | abre as [Opções](20-optionen.md): configurações do programa e do documento. **Janela > Opções …** (`Ctrl+J`) faz o mesmo; a pesquisa de comandos também encontra "Opções" |

## A barra lateral {#simple-sidebar}

A barra lateral à esquerda contém tudo o que você coloca na página. Ela consiste em uma fileira estreita com dez abas e na área ao lado, que mostra a aba escolhida. Se a janela for baixa, os botões da fileira ficam menores e, por fim, mostram somente o ícone; o nome aparece então na dica de ferramenta.

| Aba | Conteúdo |
|---|---|
| [Modelos](#simple-vorlagen) | criações prontas para a página, como nova página ou como novo documento |
| [Marca](#simple-marke) | cores da marca, fontes, logotipos e estilos de parágrafo do pacote de CI; [brandings, cores e fontes](#simple-marke-styles) para o documento inteiro |
| [Layouts](#simple-layouts) | layouts básicos com campos de foto, textos e blocos de cor para a página atual |
| [Elementos](#simple-elemente) | formas, linhas, ícones, adesivos, molduras de foto, grades, gráficos, fundos, tabela, código QR |
| [Texto](#simple-text) | título, subtítulo, texto corrido, os estilos de parágrafo do documento e [combinações de fontes](#simple-text-combos) prontas |
| [Fotos](#simple-fotos) | imagens próprias e as imagens que já estão no documento |
| [Pesquisa de imagens](#simple-bildersuche) | fotos e ícones gratuitos da internet, com autor e licença |
| [IA](#simple-ki) | desenhar, melhorar e expandir imagens com IA, remover o fundo, traduzir textos |
| [Etiquetas](#simple-labels) | folha, lista, design e impressão de um documento de etiquetas; caso contrário, **Criar etiquetas …** |
| [Camadas](#simple-ebenen) | os objetos da página como lista: selecionar, ordenar, ocultar, bloquear |

Assim você trabalha com a barra lateral:

- **Clicar** insere um elemento no centro da página visível e o seleciona.
- **Arrastar** o coloca exatamente no lugar em que você soltar o botão do mouse.
- Um clique na aba que já está aberta recolhe a área. A página ganha então mais espaço.
- O botão **?** no topo da área abre a ajuda para essa aba.

Cada inserção é uma única etapa de desfazer. Cor, fonte e tamanho são alterados depois em cima, na [barra contextual](#simple-context).

## Modelos {#simple-vorlagen}

A aba **Modelos** mostra os modelos das pastas de modelos como miniaturas.

- **Pesquisar modelos**: o campo de pesquisa encontra os mesmos modelos que a pesquisa da página inicial.
- Os botões das categorias limitam a lista; **Todos** mostra tudo novamente.
- Em cima, em **Adequados para …**, ficam os modelos no formato da página atual; abaixo, em **Mais modelos**, os demais.
- **Favoritos:** passe o mouse sobre um modelo e clique na estrela no canto superior direito. O modelo passa a aparecer no topo, em **Favoritos**; um segundo clique na estrela o retira de novo.
- **Usados recentemente** mostra os modelos que você aplicou, inseriu ou abriu por último.
- Se um modelo tiver várias páginas, ele folheia as suas páginas enquanto o mouse estiver sobre ele; no canto inferior esquerdo aparece, por exemplo, "2 de 4".

Um clique em um modelo abre um menu:

| Comando | Efeito |
|---|---|
| **Aplicar a esta página** | substitui os objetos da página atual por uma página do modelo. Se houver várias páginas, escolha a página (por exemplo, o verso de um folheto) no submenu. Se o modelo tiver outro tamanho, ele é ajustado e centralizado |
| **Inserir como nova página** | insere uma página escolhida ou **Todas as … páginas** do modelo depois da página atual, no tamanho de página do seu documento |
| **Substituir todas as páginas por estas … …** | somente em modelos de várias páginas: o documento recebe todas as páginas do modelo, e as páginas anteriores são removidas. O TANGENTA pergunta antes (com **Não perguntar novamente**) |
| **Abrir como novo documento** | abre o modelo como um documento novo, sem título |
| **Todas as páginas e modelos semelhantes …** | abre a [visualização detalhada](#simple-vorlagen-details) |
| **Adicionar aos favoritos** | como a estrela na miniatura |

Aplicar, inserir e substituir são, cada um, uma etapa de desfazer.

**Nenhum modelo encontrado:** se ainda não houver modelos instalados, a aba mostra, em vez de uma lista vazia, em qual pasta o TANGENTA procurou. **Escolher pasta …** define a pasta de modelos como em **Ferramentas > Opções > Global > Modelos** (veja [Pastas de modelos](12-dateien.md#template-folders)); no Windows, **Instalar modelos com o instalador …** abre o setup instalado com **Alterar**, onde você acrescenta os modelos; nos outros sistemas, abre a página de download em tangenta.ch. O mesmo aparece na [página inicial](#simple-start).

### Páginas e modelos semelhantes {#simple-vorlagen-details}

A visualização detalhada mostra um modelo em tamanho grande, com todas as suas páginas:

1. Em **Páginas**, clique na página de que você precisa. A visualização grande a mostra.
2. Escolha o comando: **Aplicar a página … a esta página**, **Inserir a página … como nova página**, **Inserir todas as … páginas**, **Substituir todas as páginas por estas … …** ou **Abrir como novo documento**.
3. A estrela no canto superior direito adiciona o modelo aos favoritos.

Em **Modelos semelhantes** aparecem modelos da mesma categoria, com a mesma cor principal ou no mesmo formato; um clique mostra os detalhes deles. **‹ Modelos** volta à lista.

> **Dica:** Já na lista você vê o que um modelo de várias páginas contém: deixe o ponteiro do mouse parado sobre a miniatura, e ela folheia as páginas ("2 de 8").

## Layouts {#simple-layouts}

A aba **Layouts** configura a página atual com um layout básico: campos de foto, textos e blocos de cor, adequados ao formato retrato, paisagem ou quadrado da página. As miniaturas mostram cada layout no formato da sua página e nas cores e fontes do documento; os campos cinza com gradiente representam fotos.

- **Clicar** configura a página atual; **arrastar** para a página também. Isso é uma única etapa de desfazer.
- Se já houver algo na página, o TANGENTA pergunta: **Adicionar layout** mantém os objetos existentes, **Substituir página** os remove (um [fundo](#simple-elemente-backgrounds) bloqueado permanece), **Cancelar** não altera nada. Com **Não perguntar novamente**, a resposta passa a valer daí em diante; **Perguntar novamente**, embaixo na aba, reativa a pergunta.
- **Inserir fotos:** arraste uma foto de [Fotos](#simple-fotos), da [Pesquisa de imagens](#simple-bildersuche) ou do Explorador de Arquivos para um campo com "Arraste uma foto para cá". Um clique duplo move a foto dentro do campo.
- **Alterar textos:** os textos são textos de exemplo nas fontes do documento (com pacote de CI, nos estilos de parágrafo dele). Um clique duplo seleciona o texto; depois é só começar a digitar.
- **Pesquisar:** o campo em cima encontra layouts por nome, tipo e ocasião, por exemplo "3 fotos", "sangrado", "citação", "cartão de visita" ou "fatura QR".
- A estrela em uma miniatura adiciona um layout aos **Favoritos**; **Usados recentemente** mostra os últimos layouts aplicados.

Cada grupo mostra os layouts mais importantes; **Ver tudo ›** abre o grupo inteiro, **‹ Layouts** volta. "Sangrado" significa: a foto vai até a borda da folha (até a sangria); assim, depois do corte, não sobra margem branca.

### Layouts em «Avançado» {#dlg-insert-layout}

Em «Avançado» e nas perspectivas para quem muda de programa, **Inserir > Layout …** abre os mesmos layouts na caixa de diálogo **Inserir layout**: pesquisa, grupos, favoritos e «Usados recentemente» como na aba. Um clique coloca o layout na página atual e fecha a caixa de diálogo; se a página já contiver algo, o TANGENTA pergunta como descrito acima. **Fechar** termina sem alterações. Para preencher um campo de foto: selecione-o e escolha **Inserir > Imagem de arquivo …**. O layout coloca também linhas-guia verdes nas bordas dos seus campos: fotos, textos e objetos próprios se ajustam a elas com **Ajustar a > Linhas-guia**, mesmo depois de mover ou excluir um campo. As linhas pertencem ao layout: se um novo layout substituir a página, elas saem junto, e **Desfazer** retira o layout e as linhas de uma vez. As linhas-guia próprias permanecem.

### Colagem de fotos e grade {#simple-layouts-photos}

De um a dezesseis campos de foto: uma foto grande, duas lado a lado ou uma acima da outra, uma grande à esquerda ou à direita com duas ao lado, três colunas, uma foto grande com uma faixa ou com fotos pequenas ao redor, um mosaico, um cata-vento de cinco campos, uma escada de três fotos, dois formatos retrato deslocados, três fotos redondas, grades de quatro a dezesseis campos e três ou quatro Polaroids inclinados. Muitos existem também sem margens. O espaço entre os campos é o mesmo em toda parte.

### Foto e texto {#simple-layouts-phototext}

Uma foto com título e texto: foto no alto e texto abaixo, foto à esquerda e texto à direita, foto em página inteira com uma caixa de título, foto com legenda, duas fotos com título, três fotos com um texto cada uma, uma foto redonda com texto, uma página de revista com duas colunas de texto, uma grade suíça com coluna lateral, um retrato com foto redonda, um Polaroid com texto, uma foto de galeria com muito espaço em branco, uma faixa de fotos, uma caixa de título deslocada sobre a foto e texto entre duas fotos. Além disso, uma foto larga com duas colunas de texto, duas fotos lado a lado com texto embaixo, uma foto sangrada à direita, três fotos uma sob a outra, uma foto redonda com texto centralizado, duas fotos com legenda, uma foto sangrada embaixo, uma foto com citação, uma foto com lista de marcadores e duas fotos na diagonal com textos.

### Texto {#simple-layouts-text}

Páginas só com texto: título e subtítulo, título e texto, título com duas ou três colunas, uma citação, uma lista e uma programação com horários (tabulação entre o horário e o item da programação). Além disso, páginas assimétricas com coluna lateral, letras grandes, perguntas e respostas, três passos numerados, dois artigos um acima do outro, duas listas comparadas e um título embaixo com muito espaço em branco. São novidade um título com quatro colunas, um cartaz com data e local, um início de capítulo com inicial grande, uma folha de avisos com caixa, perguntas à esquerda e respostas à direita, um poema em coluna estreita, um sumário, três seções com subtítulos, um plano semanal e uma ficha de contato com quatro campos.

### Com bloco de cor {#simple-layouts-color}

Layouts com uma área na cor principal do documento (com um pacote de CI, a cor da marca): faixa de cor no alto, foto com faixa de cor embaixo, metade foto e metade cor, área de cor à esquerda, um cartão de convite sobre fundo levemente tingido, uma foto sobre uma área de cor, uma citação entre duas fotos, uma foto sobre uma área de cor deslocada, uma faixa de cor estreita, uma caixa de título no meio da foto, uma moldura colorida, um canto colorido, um tabuleiro de fotos e áreas de cor, três cartões coloridos, uma etiqueta colorida e uma faixa de cor atravessando a foto. Além disso, uma escada de áreas de cor sobre a foto, uma grade de fotos e cor, uma coluna de cor entre duas fotos, uma moldura de barras de cor, três faixas de cor no alto, uma área escura com foto, duas fotos sobre uma área de cor, duas áreas de cor ao lado da foto, uma foto pequena sobre uma grande área de cor, uma caixa de título no alto à esquerda sobre a foto, uma foto entre duas áreas de cor, três fotos sobre uma tira de cor, uma citação sobre cor, quatro tiras de cor na borda e uma área escura com duas colunas de texto. Os textos sobre a área de cor são claros. Você muda a cor como em qualquer objeto na [barra contextual](#simple-context).

### Layouts por ocasião {#simple-layouts-occasions}

Outras categorias preparam uma página para uma finalidade específica: **Folheto**, **Cartaz**, **Convite**, **Cartão de felicitações**, **Cartão de visita**, **Carta**, **Fatura e orçamento**, **Cardápio**, **Redes sociais** e **Apresentação**. São arranjos de espaços reservados, não modelos prontos: campos de foto, textos de exemplo, linhas e áreas de cor dentro da mancha gráfica, com distância da borda. Cada categoria oferece de 18 a 31 disposições diferentes, por exemplo grade suíça, título de revista, páginas divididas, molduras coloridas, Polaroids e fotos redondas, listas de preços, programações com horários, vale, fatura por horas trabalhadas, lembrete de pagamento, nota de entrega, menu festivo, slides de equipe e de cronograma, cartões dobrados, cartões com bolso para foto, cartões de visita com foto ou canto colorido, cartas com campo de logotipo ou coluna lateral, slides de indicadores, marcos e pacotes.

- Cada layout é pensado para determinados formatos, como "Cartão de visita 85 × 55 mm" ou "Slide 16:9 ou 4:3"; a dica de ferramenta da miniatura os indica. Os layouts para a orientação da sua página (retrato, paisagem, quadrado) aparecem primeiro em cada categoria. Em outros formatos eles se adaptam mesmo assim.
- **Carta** e **Fatura e orçamento** posicionam o endereço conforme a norma suíça (SN 010130) à direita, na janela do envelope C5/C6: a 118 mm da borda esquerda e a 50 mm da borda superior. **Fatura com fatura QR** traz embaixo a parte de pagamento com o recibo (210 × 105 mm), com beneficiário, moeda e idioma de **Ferramentas › Opções › Global › Fatura QR**; os demais campos terminam acima dela. Em uma página menor que A4 retrato, a parte de pagamento não aparece.
- Cores e fontes seguem o estilo do documento (funções das cores na aba **Marca**) ou o pacote de CI.
- Todos os textos são marcados como texto de exemplo: [Verificar antes de imprimir](#simple-print-check) os aponta até que você os altere.

## Elementos {#simple-elemente}

A aba **Elementos** contém tudo o que você precisa para criar. Em cima fica um campo de pesquisa e, abaixo dele, vêm as seções **Formas**, **Linhas**, **Traços e destaques**, **Ilustrações**, **Imagens IA** (veja [Gerar imagem com IA](#simple-elemente-ai)), **Ícones**, **Selos e adesivos**, **Molduras e grades**, **Tabelas**, **Gráficos**, **Fundos**, **Mockups** e **Mais**. Cada seção mostra os elementos mais importantes; **Ver tudo ›** abre a seção inteira, **‹ Elementos** volta à visão geral.

Ao clicar em um elemento, ele vai para o centro da página visível; ao arrastá-lo, ele vai para o lugar onde você o soltar. As cores seguem o documento: se houver um pacote de CI vinculado, o TANGENTA usa a cor principal dele. Depois, altere a cor na [barra contextual](#simple-context).

**Favoritos e usados recentemente:** a estrela que aparece no canto superior direito de uma miniatura quando você passa o mouse adiciona o elemento aos **Favoritos**; eles ficam no topo da aba. Abaixo, **Usados recentemente** mostra os elementos que você inseriu por último.

**Pesquisar:** digite no campo **Pesquisar formas, ícones, adesivos …**. Os resultados aparecem ordenados por tipo, os melhores primeiro. A pesquisa usa os nomes em português e em inglês, também sem acentos: "telefone", "phone", "seta", "coração" ou "sale". Em uma seção aberta, o campo **Pesquisar em “…”** pesquisa somente nela. Se a pesquisa não encontrar nada, a aba sugere **Gerar imagem com IA: “…”**: um clique abre a caixa de diálogo com o termo pesquisado como descrição (veja [Gerar imagem com IA](#simple-elemente-ai)).

### Formas {#simple-elemente-shapes}

Cerca de 290 formas em 16 grupos: **Formas básicas**, **Polígonos** (pentágono a dodecágono, também arredondados), **Estrelas e selos** (4 a 24 pontas, explosões, selos com arcos e com ondas, rosetas), **Setas** (setas de bloco, angulares, curvas, circulares e de retorno), **Fluxograma**, **Balões de fala**, **Nuvens**, **Corações**, **Faixas e fitas**, **Gotas**, **Engrenagens**, **Asteriscos**, **Flores e formas orgânicas**, **Formas abstratas**, **Cruzes e sinais de mais** e **Formas de contorno**.

**Ver tudo ›** mostra cada grupo em uma fileira; **Todos (…) ›** ao lado do nome do grupo abre o grupo inteiro, **‹ Formas** volta a todos os grupos. A pesquisa encontra formas em português e em inglês, também pelo nome do grupo: "engrenagem", "gear", "nuvem", "selo", "fluxograma".

As formas continuam editáveis. Polígonos e estrelas mantêm os seus cantos e pontas, retângulos os seus cantos (**Cantos** na barra contextual), balões de fala e setas das formas perfeitas a sua alça; todas as demais são curvas. Cada forma vem na cor principal do documento; a cor é alterada na barra contextual em **Preenchimento**, e todas as demais propriedades em **Mais …**. As [formas perfeitas](03-werkzeuge.md#tool-shapes) também estão disponíveis como ferramenta.

### Linhas {#simple-elemente-lines}

| Grupo | Elementos |
|---|---|
| **Linhas** | contínua, tracejada (curta, longa), pontilhada, traço e ponto, grossa, linha fina, linha dupla |
| **Linhas com seta** | pontas preenchidas e abertas, ponta fina, farpa, ponta dupla, meia ponta, setas tracejadas e pontilhadas |
| **Pontas da linha** | pontos, anéis, quadrados e losangos (preenchidos e abertos), linha de cota, ponto e seta |
| **Curvas e angulares** | linha curva e seta curva, arco, seta angular e seta em degraus, linha ondulada e em zigue-zague, seta em laço |
| **Linhas desenhadas à mão** | sublinhados de pincel, linhas bem finas, traços de lápis e de giz, linhas de laçadas, traços ascendentes, traços escalonados, floreios, divisores e linhas decorativas (também com uma laçada no meio) |

As linhas desenhadas à mão são as mesmas de [Traços e destaques](#simple-elemente-strokes); a visão geral das linhas mostra quatro delas na segunda fileira.

Se uma linha estiver selecionada, a [barra contextual](#simple-context) mostra, além de **Cor** e **Espessura**, os botões **Tipo de traço** (contínuo, tracejado, pontilhado) e **Pontas da linha**. Este último oferece em cima a escolha rápida (sem seta, seta no fim, no início, nas duas pontas) e, abaixo, todas as pontas separadamente para **Início** e **Fim**: setas abertas e preenchidas, círculo, anel, quadrado, losango (preenchido e aberto), traço transversal e ponto. Isso vale para qualquer linha, também para uma que você mesmo desenhou.

### Traços e destaques {#simple-elemente-strokes}

Cerca de 135 traços que parecem feitos à mão: **Sublinhados** (entre eles linhas bem finas, linhas de laçadas, traços ascendentes e traços escalonados), **Pinceladas e floreios**, **Divisores e linhas decorativas**, **Setas desenhadas à mão**, **Círculos e marcações** (circulado, visto, ponto de exclamação, faíscas) e **Chaves e molduras**. Além disso, as pinceladas com traço artístico: Pincelada, Sublinhado, Floreio, Circulado, Marca-texto e Onda de pincel.

Um traço é uma área preenchida: ele é recolorido na barra contextual em **Preenchimento** e cresce junto ao ser ampliado.

> **Dica:** "Circulado" e "Marca-texto" destacam uma palavra em um cartaz: arraste o traço sobre a palavra e coloque-o atrás do texto com **Posição > Recuar** (ou com o botão direito do mouse: **Camada > Recuar**).

### Ilustrações {#simple-elemente-graphics}

Mais de 9000 ilustrações coloridas de três coleções gratuitas: carinhas, corações, pessoas e gestos, animais, plantas, comidas e bebidas, veículos, música, escritório e tecnologia, símbolos, bandeiras e os logotipos de marcas conhecidas. **Ver tudo ›** os mostra organizados por tema, cada tema com uma fileira de exemplos e o seu próprio **Ver tudo ›**. Além disso, há temas para ocasiões: **Festas e comemorações**, **Natal e inverno**, **Páscoa e primavera**, **Carnaval e festa**, **Suíça e 1º de agosto** e **Escola e aprendizado**.

Em um tema, escolha o estilo em cima:

| Estilo | Aparência | Coleção |
|---|---|---|
| **Em relevo** | gradientes suaves, luz e sombra | Microsoft Fluent Emoji (licença MIT) |
| **Desenhado** | cores nítidas com contorno preto, como desenhado | OpenMoji (CC BY-SA 4.0) |
| **Plano** | cores nítidas sem contorno | Microsoft Fluent Emoji (licença MIT) |
| **Logotipos** | logotipos de redes sociais e de marcas, na cor da marca | Simple Icons (CC0) |

Pesquise em inglês ou em alemão pelo que a ilustração mostra: "heart", "cat", "pizza", "gift", "christmas tree", "dog" ou "switzerland" para a bandeira suíça. Os logotipos são encontrados pelo nome da marca, como "Instagram", "WhatsApp" ou "YouTube".

Uma ilustração vai para a página como objetos vetoriais com as suas próprias cores: ela continua nítida ao ser ampliada e sai limpa na impressão. Contornos e brilhos suaves crescem junto ao inserir. Um logotipo é uma única forma na cor da marca; altere-a como em qualquer forma, com **Preenchimento**.

#### Alterar cores {#simple-graphics-colors}

Se você selecionar uma ilustração multicolorida, a barra contextual mostra, em vez de **Preenchimento**, o botão **Alterar cores**, com as cores principais da ilustração. Um clique abre as cores separadamente; clique em uma delas e escolha a nova cor. Tons mais claros e mais escuros da mesma cor (sombreados e gradientes) mudam junto; as demais cores permanecem. Cada alteração pode ser revertida com **Desfazer**. Isso também vale para outros grupos de várias cores.

> **Nota sobre as licenças:** Você pode usar as ilustrações livremente, também em impressos para venda. Quem repassa uma ilustração do OpenMoji cita a fonte, por exemplo "Ilustração: OpenMoji, CC BY-SA 4.0". Os logotipos são marcas de seus titulares: use-os somente onde a marca é mencionada (como em "Siga-nos no Instagram") e respeite as diretrizes da marca. Os textos das licenças acompanham o programa (LICENSE-FluentEmoji.txt, LICENSE-OpenMoji.txt, LICENSE-SimpleIcons.txt).

As ilustrações ficam em um arquivo próprio junto ao programa (graphics/graphics.pack, cerca de 11 MB). Se ele estiver faltando, a seção mostra um aviso; nesse caso, repare a instalação.

### Gerar imagem com IA {#simple-elemente-ai}

Se não houver nenhuma foto nem ilustração adequada, uma IA cria uma imagem a partir da sua descrição: uma foto, uma ilustração, uma aquarela ou um gráfico plano.

Assim você abre a caixa de diálogo **Gerar imagem com IA**:

| Onde | O quê |
|---|---|
| Aba **Elementos**, seção **Imagens IA** (depois das ilustrações) | o botão grande **Gerar imagem com IA …**; os dois exemplos abaixo dele abrem a caixa de diálogo com essa frase |
| Pesquisa na aba **Elementos** ou [Pesquisa de imagens](#simple-bildersuche) sem resultados | **Gerar imagem com IA: “…”**, com o termo pesquisado como descrição |
| Aba [IA](#simple-ki) | **Gerar imagem com IA** |
| [Barra contextual](#simple-context) de uma moldura de foto vazia | **Imagem IA …**: a imagem já é criada na proporção da moldura |

1. Descreva o que a imagem deve mostrar, por exemplo "lago de montanha com panorama dos Alpes no outono". Pode escrever em português.
2. Clique em um **Estilo**: **Foto**, **Ilustração**, **Aquarela**, **Plano**, **3D**, **Desenho**, **Pintura a óleo** ou **Quadrinhos**.
3. A **Proporção** já vem escolhida de forma adequada: como a moldura de foto selecionada, como a imagem selecionada ou, caso contrário, como a página. Em **Variantes**, escolha 1, 2, 3 ou 4 imagens.
4. Clique em **Gerar imagens** e depois na melhor variante.
5. **Inserir** a coloca no centro da página (na proporção da página, ocupando a página inteira), **Colocar na moldura**, na moldura de foto selecionada, e **Substituir imagem**, no lugar da imagem selecionada. Isso é uma etapa de desfazer.

Acima do botão aparece para qual provedor vai a sua descrição; a cobrança é feita lá, conforme o uso, e cada variante é uma imagem própria. Para isso é preciso um acesso de IA ao OpenAI ou ao Google Gemini com chave de API; se ele faltar, **Configurar IA …** leva às opções.

> **Para impressão:** Uma imagem da IA tem cerca de 1000 a 1500 pixels; em um panfleto A4, isso dá cerca de 125 dpi. Deixe marcada a opção **Depois, aumentar a resolução para impressão**: depois da inserção, abre-se [Aumentar resolução](08-bitmaps.md#dlg-ai-upscale) com a nova imagem, que aumenta a resolução para 300 dpi no seu computador e sem custos.

A origem e a descrição ficam depois no nome da imagem (aba **Camadas**), e a descrição também como texto alternativo. Todas as configurações em detalhe: [Gerar imagem com IA](08-bitmaps.md#dlg-ai-generate).

### Ícones {#simple-elemente-icons}

Mais de 5000 ícones da coleção gratuita **Tabler Icons** (licença MIT): telefone, e-mail, local, relógio, calendário, pessoa, casa, carro, coração, setas e muitos outros. Em **Ver tudo ›**, escolha em cima **Contorno** (linhas) ou **Preenchido** e, em **Todas as categorias**, uma categoria.

Um ícone vai para a página como curvas vetoriais, na cor do texto do documento ou na cor do CI. Se você ampliar um ícone de contorno, a espessura do traço cresce junto, e o ícone mantém a sua aparência.

> **Dica:** Pesquise pelo que o ícone mostra, não pela finalidade: "telefone" em vez de "contato", "local" ou "mapa" para um endereço.

### Selos e adesivos {#simple-elemente-stickers}

Cerca de 90 destaques prontos para cartazes e folhetos, ordenados em grupos: **Selos e qualidade** ("Novo", "Garantia", "Testado", "Premium", "Orgânico"), **Faixas e cantos** (fita com corte em V, fita arqueada, flâmula, marcador de página), **Etiquetas e pendentes** (etiqueta de preço, etiqueta de presente, crachá com nome, ingresso), **Avisos e placas**, **Carimbos** ("Pago", "Concluído", "Original", "Amostra", "Rascunho"), **Preços e promoções** ("Liquidação", "−30%", "2 por 1", "Black Week", "Frete grátis"), **Balões de fala e redes sociais** ("Olá!", "Curtir", "Ao vivo", "Inscrever-se"), **Ocasiões e estações** (aniversário de 10, 25 e 50 anos, Ano Novo, Páscoa, outono, inverno, Natal, "Recém-inaugurado") e **Avaliação e distinções** (5 estrelas, medalhas para o 1º ao 3º lugar, troféu, "Vencedor", "Vencedor do teste").

Um adesivo é um grupo de formas e texto. O texto é alterado com um clique duplo; a cor, na barra contextual. Os textos aparecem no idioma da interface.

### Molduras e grades {#simple-elemente-frames}

As **molduras de foto** são molduras vazias para uma foto, cerca de 340 em onze grupos:

| Grupo | Molduras |
|---|---|
| **Formas básicas** | círculo, quadrado, arredondada, oval, arco, hexágono, estrela, coração, triângulo, losango, cápsula, gota, nuvem, balão de fala, selo, brasão, ingresso; além disso squircle, formas suaves, arco e arco duplo com borda, flâmula, inclinado, onda no alto, seixo e feijão … |
| **Filme e foto** | Polaroid, foto instantânea horizontal e empilhada, tira de filme, negativo, slide, tira de cabine de fotos, foto impressa com borda branca, cantoneiras, selo postal, folha de contato, passe-partout, moldura de madeira, cartão de identificação, foto numa presilha |
| **Dispositivos** | celular (também na horizontal e com botão), tablet, laptop, tela, monitor tudo em um, relógio, janela do navegador, TV: a tela é a moldura, console portátil, câmera digital, tablet com teclado, tela sobre tripé |
| **Papel** | papel rasgado, tira de papel, foto com fita adesiva, canto ondulado, orelha, bilhete com alfinete, pilha de papel, borda de papel artesanal, papel com borda ondulada e em zigue-zague, foto com percevejo, foto num envelope |
| **Flores**, **Manchas de tinta** | flores, trevo de quatro folhas, quadrifólio; formas orgânicas com uma mancha de tinta atrás, na cor principal ou na secundária |
| **Retrô** | molduras ornamentadas ovais e recortadas, art déco, moldura dupla, cártula, janela em arco, coroa de pontos, etiqueta vintage, raios, borda ondulada, arco-íris, listras, tabuleiro de xadrez, televisor, câmera e fita cassete |
| **Festas e ocasiões** | bola de Natal, estrela pontiaguda, coração com borda, coração duplo, ovo de Páscoa, etiqueta de presente, coroa, balão, varal de bandeirinhas, árvore de Natal, laço |
| **Colagens** | várias molduras de foto numa forma: divididas na diagonal, círculos, favo de mel, fileira de arcos, mistura de formas, triângulos, revista e escada |
| **Letras**, **Números** | A a Z e 0 a 9 em uma fonte grossa: a foto preenche o caractere |

Ornamentos, manchas de tinta e as cores dos dispositivos fazem parte da moldura: selecione-a e altere a cor na barra contextual. Uma moldura vazia mostra "Arraste uma foto para cá".

As **grades e colagens** dividem a página em 2 a 25 campos, em cerca de 165 disposições ordenadas pelo número de campos: grades uniformes, um campo grande com pequenos ao lado, mosaicos e cata-ventos, por exemplo "Grade: 2 × 2" ou "Grade: 5 células, variante 3". A grade preenche a página dentro das margens, com um pequeno espaço entre os campos. Cada campo é uma moldura de foto. Páginas inteiras com texto e imagem estão em [Modelos](#simple-vorlagen).

Assim uma foto vai para a moldura:

- Arraste uma foto da aba **Fotos**, do Explorador de Arquivos ou da área de trabalho para a moldura.
- Ou selecione a moldura e depois clique em uma foto na aba **Fotos**.

A foto preenche a moldura e fica centralizada. Um clique duplo na moldura seleciona a foto dentro dela: agora mova-a ou amplie-a até aparecer o enquadramento certo. Tecnicamente, a moldura é um [SuperClip](07-effekte.md#superclip).

### Tabelas {#simple-elemente-tables}

Quase 60 tabelas já formatadas, ordenadas por finalidade. Cada uma tem um cabeçalho colorido, muitas têm ainda faixas, etiquetas coloridas, células mescladas em várias linhas ou colunas, um cabeçalho em dois níveis ou uma linha de total destacada. Basta substituir os textos de exemplo pelos seus.

| Grupo | Tabelas |
|---|---|
| **Para começar** | tabelas vazias em seis estilos: Cabeçalho e linhas, Faixas, Simples, Título e cabeçalho, Arredondado, Com borda |
| **Acompanhamento** | Inventário (com imagens), Lista de contatos, Leads, Pedidos, Lista de membros |
| **Cálculo** | Orçamento, Tabela de custos, Itens da fatura (com IVA), Plano de poupança, Relatório de despesas, Orçamento com desconto, Relatório trimestral, Orçamento anual, Caixa da associação, Inventário com valor, Indicadores com ano anterior, Diário de bordo, Mensalidades, Registro de tempo, Folha de horas, Holerite, Comparação meta-realizado |
| **Tarefas** | Controle de tarefas, Lista de verificação, Plano do projeto, Planejar um evento |
| **Planejamento** | Plano semanal, Agenda do dia, Horário, Cardápio semanal, Escala de turnos, Calendário mensal, Escala com blocos, Cronograma com barras, Programa do congresso, Horário com aulas duplas |
| **Educação** | Lista de presença, Lista de notas, Lição de casa, Boletim com média |
| **Preços** | Lista de preços, Comparar planos, Cardápio de bebidas, Pacotes, Lista de preços com grupos, Comparação com marcas de verificação |
| **Com estilo** | Classificação, Informação nutricional, Custos do projeto por fase, Cartões de indicadores, Utilização (escala de cores), Noite de jogos |

- **Alterar o texto:** clique duas vezes em uma célula e digite, como em qualquer [tabela](03-werkzeuge.md#tool-table).
- **Células mescladas:** Relatório trimestral, Folha de horas e Comparação meta-realizado têm um cabeçalho em dois níveis; Orçamento anual, Boletim e Custos do projeto agrupam linhas; Horário, Escala e Cronograma mostram aulas duplas, turnos e barras como uma única célula. Outras células você mescla como em qualquer [tabela](03-werkzeuge.md#tool-table) com **Mesclar células** no menu **Tabela**.
- **Os totais se calculam sozinhos:** Orçamento, Tabela de custos, Itens da fatura, Orçamento com desconto (desconto, IVA de 8,1% e total), Relatório trimestral, Inventário, Indicadores, Registro de tempo, Holerite, Classificação, Plano de poupança, Relatório de despesas e Lista de notas contêm fórmulas como `=SUMME(B3:B7)` ou `=MITTELWERT(B3:D3)` (os nomes alemães de SOMA e MÉDIA). Se você alterar um número, o total fica correto na hora. Os valores aparecem como moeda, por exemplo "CHF 2’000.00". Números e moeda seguem as configurações regionais do Windows, não o idioma da interface: com a região Alemanha, o mesmo valor aparece como "2.000,00 €". A moeda é o euro ou o dólar americano onde a região os usa; caso contrário, o franco suíço.
- **Etiquetas:** status como "Concluído", "Em andamento" ou "Em aberto" e categorias ficam sobre uma etiqueta colorida. Você digita o texto normalmente; a cor da etiqueta é a cor de preenchimento da célula.
- **Células de imagem:** no Inventário, a coluna **Imagem** mostra campos de imagem vazios. Arraste uma foto para eles ou selecione a tabela e clique em uma foto na aba **Fotos**: ela preenche o próximo campo vazio.

**Alterar o estilo:** se uma tabela estiver selecionada, a [barra contextual](#simple-context) mostra **Estilo**, **Cor** e **Linhas**.

| Botão | Efeito |
|---|---|
| **Estilo** | **Linhas**, **Faixas**, **Faixas e linhas**, **Arredondado**, **Moldura**, **Grade**, **Só linha do cabeçalho** ou **Simples (sem cor)**; abaixo, ativar e desativar **Linha de título**, **Linha de cabeçalho**, **Linhas em faixas**, **Linha de total**, **Destacar a primeira coluna** e **Arredondar cantos**; **Cor de destaque …** |
| **Cor** | a cor de destaque: título e cabeçalho em tom forte, faixas e linha de total em tom claro |
| **Linhas** | cor das linhas divisórias entre as linhas da tabela |

Outro estilo altera somente a aparência; título, cabeçalho e linha de total permanecem. As novas linhas adotam o estilo imediatamente. Uma cor própria que você der a uma célula tem prioridade sobre o estilo. Se houver um pacote de CI vinculado, as novas tabelas vêm na cor principal do CI. Em "Avançado", o mesmo menu está em **Estilo de tabela**, na barra de propriedades.

### Gráficos {#simple-elemente-charts}

Uma galeria de modelos em seis grupos. Cada modelo é um gráfico real com dados de exemplo adequados:

| Grupo | Modelos |
|---|---|
| **Colunas e barras** | Colunas, Barras, Colunas agrupadas, Barras agrupadas, Colunas empilhadas, Barras empilhadas, Colunas 100%, Barras 100% |
| **Linhas** | Linhas, Linha com pontos, Várias linhas, Linhas suavizadas |
| **Pizza e rosca** | Pizza, Rosca, Meia rosca, Semicírculo |
| **Áreas** | Áreas, Áreas empilhadas, Área suavizada |
| **Progresso** | Progresso, Barra de progresso, Medidor |
| **3D** | 31 modelos: Colunas 3D (simples, agrupadas, empilhadas, 100%), Cilindros (simples, agrupados, empilhados), Cones e pirâmides (simples, empilhados), Barras 3D (simples, agrupadas, empilhadas, 100%), Barras como cilindros, cones ou pirâmides, Pizza 3D (também com fatias destacadas e realçada), Rosca 3D (também com fatias destacadas), Meia rosca 3D, Semicírculo 3D, Áreas 3D (uma atrás da outra, empilhadas, 100%, suavizadas), Linhas 3D (também suavizadas) |

- Um clique insere o gráfico no centro da página visível; arrastar o coloca no lugar onde você o soltar.
- **Adicionar dados** (em cima, em **Ver tudo ›**) abre [Dados do gráfico](04-objekte.md#dlg-chart): escolha o tipo e digite os seus próprios números ou cole-os do Excel ou do Calc.
- Os números de um gráfico inserido são alterados com **Editar dados …** na barra contextual ou com um clique duplo no gráfico.
- **100%** mostra as participações de cada categoria: cada coluna vai até 100 %. **Meia rosca**, **Semicírculo** e **Medidor** desenham o círculo só pela metade, da esquerda, passando por cima, até a direita.
- **3D** mostra colunas e barras como sólidos diante de um piso e de uma parede de fundo, pizza e rosca inclinadas com uma parede lateral, áreas e linhas como fitas uma atrás da outra. Os rótulos permanecem planos e bem legíveis. Qualquer gráfico (exceto progresso) também pode ser mostrado em 3D depois, com **3D** na barra contextual: ali você escolhe ainda a forma do sólido (paralelepípedo, cilindro, cone, pirâmide), a inclinação e, em pizza e rosca, **Destacar fatias**.

Todo o resto está em [Gráficos](04-objekte.md#charts) e [Dados do gráfico](04-objekte.md#dlg-chart).

### Fundos {#simple-elemente-backgrounds}

Um clique coloca um fundo na página atual: **Cores** (primeiro as cores do documento ou do CI, depois 66 tons básicos claros, médios e escuros), **Gradientes** (entre eles "Gradiente na cor principal" e "Gradiente cor principal e secundária", além de mais de 70 gradientes e halos de luz combinados) e 36 **Padrões** como pontos, listras, xadrez, losangos e ondas: uns suaves na cor principal do documento, outros em paletas fixas como Areia, Sálvia, Céu, Rosé, Noite ou Giz.

- O fundo cobre a página inteira, inclusive a sangria.
- Ele fica bem embaixo, na camada "Fundo", e está bloqueado. Assim você não o move sem querer ao clicar na página.
- Outro fundo substitui o anterior. O bloco do fundo atual fica marcado enquanto você não o alterar.
- **Remover fundo** (primeiro item) o retira novamente.

**Ajustar o fundo:** clique em um ponto da página onde só há fundo. Ele fica então selecionado: uma moldura colorida em volta da página mostra isso. Ele continua bloqueado: as teclas de seta não o movem, e arrastar desenha, como de costume, uma moldura de seleção. A [barra de contexto](#simple-context) mostra agora o grupo **Fundo**:

| Botão | Efeito |
|---|---|
| **Cor** | em uma cor: a cor do fundo; em **Gradientes** também um gradiente |
| **Cor 1**, **Cor 2**, **Direção** | em um gradiente: as suas duas cores e a direção (**De cima**, **Diagonal**, **Da esquerda**, **Radial**); em **Gradientes** outro gradiente |
| **Padrão**, **Base**, **Tamanho** | em um padrão: a cor do padrão, a cor de base atrás dele e o tamanho do bloco |
| **Transparência** | como nos outros objetos, 0 % = opaco |
| **Alterar …** | abre **Elementos › Fundos**; um clique em um bloco o substitui, e ele continua selecionado |
| **Desvincular** | transforma-o em um objeto comum no mesmo lugar, na parte mais baixa da página. Depois ele pode ser movido, dimensionado e girado |
| **Remover** | tira-o (também com `Del`) |

Cada alteração é uma etapa de desfazer. `Esc` ou um clique em outro objeto cancela a seleção. O [menu de contexto](#simple-contextmenu) de um ponto vazio também oferece **Editar fundo** e **Remover fundo**. Recolorir pela [Marca](#simple-marke-styles) continua funcionando.

### Mockups {#simple-elemente-mockups}

Um **mockup** mostra o seu design em uma foto: o folheto em duas mãos, o cartão de visita entre os dedos, o cartaz emoldurado na parede, o site no laptop, o rótulo na caneca. Assim você e os seus clientes veem como o resultado impresso vai ficar antes de ele ir para a gráfica.

As fotos estão organizadas em grupos:

| Grupo | Fotos |
|---|---|
| **Impressos** (27) | folheto nas mãos, diante de uma parede clara, sobre a mesa, no centro histórico, em pilha e no mural; folha A4; cartões-postais; cartões de visita entre os dedos, na vertical, em pilha e frente e verso; cartão de felicitações; convite com envelope; livro; revista; brochura; caderno; cardápio; papel de carta com envelope; calendário de parede; adesivos redondos e retangulares; ingresso; foto instantânea |
| **Dispositivos** (17) | laptop, smartphone (na mão, com o polegar, na horizontal, sobre a mesa, dois lado a lado), tablet, monitor, TV, smartwatch, laptop e smartphone juntos |
| **Roupas e bolsas** (12) | camiseta (branca, preta, no cabide, vestida), moletom com capuz, moletom, sacola de tecido, sacola de papel, avental |
| **Embalagens** (15) | caneca, caneca nas mãos, pote de mel, garrafa de vinho, frasco de cosmético, lata, vela em pote, copo de café (o design acompanha a curvatura); embalagem de café, caixa de envio, caixa de produto (face frontal e lateral), caixa de pizza, caixa de presente, rótulo na tampa, bisnaga |
| **Paredes e molduras** (16) | cartaz em moldura, com fita adesiva, em parede de tijolos e com ripas de madeira; porta-retrato; tela de pintura; três molduras; outdoor; ponto de ônibus; vitrine; banner roll-up; cavalete de calçada; placa de porta |

**Inserir:** clique em uma foto. O TANGENTA cria, depois da página atual, uma nova página "Mockup" no tamanho da foto e coloca a foto nela. Na área da foto fica a sua página, distorcida em perspectiva e com a luz da foto: sombras e reflexos permanecem, dedos e fitas adesivas ficam sobre o design. Se a foto tiver várias áreas (por exemplo, frente e verso de dois cartões de visita), a segunda área mostra a página seguinte.

- Se houver objetos selecionados ao clicar, o mockup mostra somente esses objetos, por exemplo um logotipo.
- Se você arrastar uma foto para a página, ela vai para esse lugar da página atual, em vez de para uma nova página.
- Se um mockup estiver selecionado, um clique em outra foto troca somente a foto; o que ela mostra permanece. Se o mockup estiver sozinho na página, a página assume as proporções da nova foto (mesmo lado maior); caso contrário, a nova foto cabe na área da anterior.

**Ele acompanha as mudanças:** se você alterar a sua página, o mockup muda junto na hora. Um mockup é salvo com o documento e vai junto, em resolução total, ao baixar como PDF ou imagem. A forma mais rápida de obter uma imagem do mockup é baixar a página "Mockup" como PNG ou JPG.

Na barra contextual de um mockup:

| Botão | Efeito |
|---|---|
| **Mostra: página …** | qual página fica na área (com várias áreas, na primeira; nas demais, as páginas seguintes) |
| **Preencher** / **Mostrar inteiro** | Preencher cobre a área inteira e corta o que sobra; Mostrar inteiro mostra a página toda, com margem branca |
| **Trocar foto** | outra foto, mesma página |
| **Converter em imagem** | o mockup vira uma foto comum e não muda mais com o design |

> **Dica:** Se o formato da página combinar com a foto (A5 retrato para o folheto, 85 × 55 mm para o cartão de visita), o design aparece sem margem e sem sangria. Caso contrário, escolha **Mostrar inteiro**.

As fotos foram geradas para o TANGENTA com uma IA de imagens; elas não mostram pessoas reais nem marcas. Elas ficam no arquivo "mockups.tgm", junto ao programa. Se ele estiver faltando, a seção mostra um aviso; os mockups já inseridos são mantidos, porque a foto e as áreas ficam no documento.

#### Inserir mockup (Avançado) {#dlg-mockup}

Em "Avançado", **Inserir > Mockup …** abre o mesmo catálogo como caixa de diálogo: em cima, o grupo e um campo de pesquisa; abaixo, as fotos. Em **O mockup mostra:**, escolha uma página ou os objetos selecionados; com **Em uma nova página após a atual (no tamanho da foto)**, você decide se o mockup recebe uma página própria ou vai para o centro da página atual. Um clique duplo em uma foto a insere imediatamente.

Na barra de propriedades de um mockup ficam as mesmas configurações da barra contextual de "Simples": qual página cada área mostra, **Preencher** ou **Mostrar inteiro**, **Trocar foto …** e **Converter em imagem**. Como qualquer objeto, um mockup pode ser movido, dimensionado, girado e receber transparência ou sombra.

### Mais {#simple-elemente-more}

Os quatro elementos aparecem como miniaturas com uma prévia real e o nome embaixo. Um clique funciona assim:

| Elemento | Efeito |
|---|---|
| **Tabela** | 3 × 3 células no centro da página, veja [Tabela](03-werkzeuge.md#tool-table) |
| **Código QR** | endereço web, contato ou texto como código QR, veja [Código QR](07-effekte.md#dlg-qrcode) |
| **Fatura QR** | boleto de pagamento suíço com código QR, veja [Fatura QR suíça](07-effekte.md#dlg-qrbill) |
| **Código de barras** | EAN-13 e outros; o conteúdo é alterado na barra contextual, veja [Código de barras](07-effekte.md#barcode) |

## Texto {#simple-text}

| Botão | Efeito |
|---|---|
| **Adicionar título** | título grande |
| **Adicionar subtítulo** | tamanho médio |
| **Adicionar texto** | texto normal para mais informações |

O novo texto vai como **caixa de texto** para o centro da página e fica selecionado. Clique duas vezes no texto para alterá-lo. Fonte, tamanho, cor e alinhamento são alterados na [barra contextual](#simple-context).

### A caixa de texto {#simple-textfeld}

Uma caixa de texto quebra o texto na sua largura, como um parágrafo em uma carta:

- **Digitar:** se uma linha ficar longa demais, o texto quebra e a caixa fica mais alta. Se você excluir texto, ela volta a ficar mais baixa.
- **Alterar a largura:** arraste a alça da esquerda ou da direita. O texto quebra de novo; as letras continuam como estão.
- **Maior ou menor:** arraste uma alça de canto. A caixa cresce junto com a fonte, sem ser distorcida.
- **Girar:** arraste a [alça de rotação](#simple-handles) redonda abaixo da caixa.

Uma nova caixa de texto tem a largura do seu texto de exemplo; com a tecla `T`, pelo menos metade da largura da página. Se o seu texto ficar mais longo, arraste a alça lateral para deixar a caixa mais larga.

Textos de documentos mais antigos e de alguns modelos não têm quebra (texto artístico): cada linha tem o comprimento do seu texto. Se você arrastar uma alça lateral, o texto vira uma caixa de texto com essa largura, com a mesma fonte e o mesmo tamanho. Um clique duplo edita os dois tipos da mesma forma.

Outros modelos têm quadros de texto com altura fixa. Se você alterar o texto deles em "Simples", o quadro vira uma caixa de texto e cresce junto; assim nenhum texto desaparece embaixo do quadro. Quadros com várias colunas e quadros vinculados mantêm a sua altura fixa.

> **Dica:** Em "Avançado", uma caixa de texto é um quadro de texto de parágrafo cuja altura acompanha o texto, veja [Caixas de texto com altura automática](06-text.md#text-autoheight).

Se o documento tiver um pacote de CI, os textos usam os estilos de parágrafo dele (título, subtítulo, texto base). Em **Estilos de parágrafo do documento** aparecem todos os estilos de parágrafo como amostras: um clique aplica esse estilo ao texto selecionado; se nenhum texto estiver selecionado, ele insere um novo texto com esse estilo.

> **Dica:** A tecla `T` insere um texto na hora, veja [Letras T, R, C e L](#simple-letters).

### Combinações de fontes {#simple-text-combos}

Em **Combinações de fontes** há cerca de 100 composições de texto prontas. Cada uma é um grupo de textos em duas ou três fontes combinadas, às vezes com uma linha, uma moldura, uma etiqueta ou uma faixa colorida. Elas estão organizadas por seções; cada seção mostra quatro composições, **Ver tudo ›** mostra a seção inteira e **‹ Todas as combinações** volta.

| Seção | Exemplos |
|---|---|
| **Títulos e subtítulos** | Manchete com subtítulo, Título com barra, etiqueta ou marca-texto, Capítulo, número grande |
| **Liquidações e descontos** | Sale triplo, Porcentagem grande, Botão sale, Faixa de liquidação, Black Week, Liquidação, Etiqueta de desconto |
| **Preços e ofertas** | Preço, Etiqueta de preço, Preço no círculo, 2 por 1, Nova coleção, Frete grátis, Vale |
| **Ocasiões e eventos** | Festa de verão, Festival, Inauguração, Show, Feira semanal, Festa na piscina, Noite de jogos, Sarau |
| **Convites e Save the Date** | Convite, Você está convidado, Save the Date com moldura ou com data, jantar, aniversário, Casamento |
| **Citações e avisos** | Citação, Citação emoldurada, Frase, Você sabia?, Fato em números, Aviso importante, Bilhete à mão |
| **Cardápios** | Menu do dia, Cardápio de cafés, Pratos com preço, Menu do almoço, Brunch, Happy Hour, Pizza, Sobremesas |
| **Horários e informações** | Horários (também como tabela), Aberto, Férias coletivas, Contato, Endereço, Reserva, Wi-Fi, Estamos contratando |
| **Etiquetas** | Caseiro, Etiqueta de pote, Selo natural, Feito à mão, Novo, Etiqueta artesanal, Limitado, Etiqueta de presente, Vegano |
| **Felicitações e festas** | Bem-vindos, Obrigado, Feliz Natal, Feliz Ano Novo |

Todos os textos são textos de exemplo: enquanto você não alterar um deles, [Verificar antes de imprimir](#simple-print-check) o aponta.

- **Clicar** insere a composição no centro da página, com no máximo três quintos da largura da página. **Arrastar** a coloca no lugar em que você soltar o botão do mouse. As duas ações são uma etapa de desfazer.
- **Alterar o texto:** clique duas vezes em um texto do grupo e digite o seu.
- **Cores:** as composições vêm nas cores do documento (pacote de CI ou [paleta de cores](#simple-marke-styles)); depois, altere-as com **Alterar cores** na barra contextual.
- **Fontes:** de fábrica, cada composição usa fontes livres que acompanham o TANGENTA. Se o documento tiver um pacote de CI ou um [branding](#simple-marke-brandings), aparece acima delas a opção **Nas fontes do CI** ou **Nas fontes do documento**: ativada, os títulos vêm na fonte de título e os demais textos na fonte de texto. Se o CI não permitir fontes externas, a opção fica sempre ativada.

Se uma das fontes previstas faltar no seu computador, o TANGENTA usa uma parecida que esteja instalada. Em **Ferramentas > Instalar fontes …** você instala as fontes que acompanham o programa.

## Fotos {#simple-fotos}

A aba **Fotos** é para as suas próprias imagens:

- **Inserir imagem …** escolhe um arquivo de imagem no seu computador. Se uma moldura de foto estiver selecionada, a imagem vai para essa moldura; se nada estiver selecionado e a página tiver exatamente uma moldura de foto vazia, ela vai para lá.
- Arraste imagens do Explorador de Arquivos para o campo **Arraste suas imagens para cá ou diretamente para a página**, ou diretamente para a página ou para uma moldura de foto.
- **Imagens no documento** mostra as imagens que já estão no documento (primeiro as da página atual). Um clique insere uma imagem mais uma vez; arrastar a coloca no lugar desejado ou em uma moldura de foto. Se uma moldura de foto estiver selecionada, a imagem vai para a moldura.
- **Pesquisar imagens na internet ›** abre a aba [Pesquisa de imagens](#simple-bildersuche).

## Pesquisa de imagens {#simple-bildersuche}

A aba **Pesquisa de imagens** contém toda a [Pesquisa de imagens](10-bildersuche.md#dlg-image-search): fotos e ícones gratuitos do Wikimedia Commons, do Openverse e de outros bancos, com autor e licença.

1. Digite no campo de pesquisa o que deve aparecer na foto, por exemplo "girassol", e clique em **Pesquisar**.
2. Clique em uma foto: ela vai para o centro da página. Ou arraste-a para o lugar desejado ou para uma moldura de foto.
3. Se uma moldura de foto estiver selecionada, a foto clicada vai para a moldura. Um clique duplo mostra a foto em tamanho grande.

Se a pesquisa não encontrar nada, aparece abaixo da observação **Gerar imagem com IA: “…”**: a IA cria o que você procurou (veja [Gerar imagem com IA](#simple-elemente-ai)).

Em **Fotos e ícones**, escolha o que será pesquisado; **Fontes e licenças** mostra os bancos, a opção **somente de uso livre** e as chaves. **Mostrar:** oculta resultados de bancos individuais, **Carregar mais** busca mais resultados, **Resolução:** define qual versão é inserida. Depois, o autor e a licença aparecem no nome da imagem (aba **Camadas** ou Gerenciador de objetos) e brevemente na barra de status. Alguns bancos exigem uma chave; como informá-la está explicado em [Pesquisa de imagens](10-bildersuche.md#dlg-image-search).

> **Atenção:** Muitas licenças livres exigem a atribuição de autoria. Escreva o crédito no seu trabalho pronto, como a licença exige.

## Marca {#simple-marke}

A aba **Marca** mostra a identidade visual da sua empresa ou associação a partir do [pacote de CI](17-ci-projekte.md#ci-overview) ao qual o documento está vinculado:

| Parte | Efeito |
|---|---|
| **Cores da marca** | Um clique colore o objeto selecionado. A cor continua vinculada ao CI: se a cor da marca mudar no CI, ela acompanha no documento. |
| **Fontes** | as fontes permitidas; um clique as aplica ao texto selecionado |
| **Logotipos** | um clique insere o logotipo |
| **Estilos de parágrafo** | os estilos do CI, como na aba Texto |

Sem pacote de CI, a aba começa com o cartão **Estilo atual** (veja abaixo). Abaixo aparecem as cores **usadas no documento**: um clique em uma cor abre a escolha de cor, e a cor escolhida a substitui no documento inteiro, em todas as páginas, em uma única etapa de desfazer (como [Alterar a cor em todo lugar](#simple-color-replace)). Depois vêm os brandings e, bem embaixo, a linha **Vincular pacote de CI …** (veja [Vincular um documento a um CI](17-ci-projekte.md#dlg-ci-link)). Com pacote de CI, o cartão dele fica no alto e o cartão **Estilo atual** abaixo.

### Estilo do documento {#simple-marke-styles}

O cartão **Estilo atual** mostra de relance o que vale no documento: no alto, o nome do branding (ou **Estilo próprio**, com **(modificado)** se você alterou depois uma cor ou fonte), abaixo as cinco funções de cor e a fonte de título e de texto, por último uma pequena visualização. Com o cartão, você altera cores e fontes do documento inteiro de uma só vez: todas as páginas, um clique, uma etapa de desfazer. Assim você adapta um modelo em segundos às cores da sua associação ou empresa, também sem pacote de CI.

O estilo é um estado do documento e é salvo com ele, mesmo que o documento ainda esteja vazio: se você escolher um branding, uma cor ou uma fonte, novos elementos, layouts e textos já vêm nesse estilo. Documentos mais antigos sem estilo salvo mostram as cores e fontes que o TANGENTA encontra nos seus objetos.

#### Funções das cores {#simple-marke-roles}

O estilo tem cinco funções de cor, como campos redondos com o nome embaixo (o valor da cor está na dica):

| Função | Embaixo do campo | O que faz parte dela |
|---|---|---|
| **Cor principal** | Principal | a cor viva com a maior área, por exemplo uma faixa de cor ou o título |
| **Cor secundária** | Segunda | a próxima cor viva |
| **Destaque** | Destaque | a cor restante mais forte, muitas vezes pequenos chamarizes |
| **Fundo** | Fundo | a cor de fundo das páginas ou o [fundo](#simple-elemente-backgrounds) |
| **Texto** | Texto | a cor da maior parte do texto |

Um clique em um campo abre a escolha de cor (com **Mais cores …**); a nova cor substitui a função no documento inteiro. Tons mais claros e mais escuros da mesma cor acompanham: um tom suave da cor principal vira um tom suave da nova cor. Mesmo que não haja objetos nessa função no documento, a cor vale imediatamente: no fundo, ela define a cor de fundo das páginas; nas outras funções, novos elementos, layouts e textos passam a vir nessa cor. Um documento sem estilo mostra, para as funções ausentes, uma cor básica discreta.

#### Fontes do documento {#simple-marke-fonts}

Abaixo das funções de cor ficam a **fonte de título** (a maior fonte do documento) e a **fonte de texto** (a fonte com mais caracteres), cada uma escrita na sua própria fonte; sem texto no documento, vale a fonte salva do estilo. Um clique abre uma lista com campo de busca; a fonte escolhida vale para todos os títulos ou para todo o restante do texto, os estilos de parágrafo mudam junto, em uma única etapa de desfazer. Contam como títulos os textos claramente maiores que o texto corrido (pelo menos um quarto), os parágrafos com estilo de título e os textos «Título» e «Subtítulo» da aba Texto.

#### Brandings {#simple-marke-brandings}

Um **branding** é um conjunto de cores e fontes: uma paleta de cinco cores, uma para cada função, e um par de fontes formado pela fonte de título e pela fonte de texto. Há cerca de 100 brandings, organizados por categorias: **Profissional**, **Moderno**, **Elegante**, **Brochura**, **Quente**, **Frio**, **Natureza**, **Divertido**, **Primavera**, **Verão**, **Outono**, **Inverno**, **Retrô** e **Festivo**. Cada categoria mostra uma fileira de três exemplos; **Mostrar tudo ›** mostra a categoria inteira, **‹ Todos os brandings** volta. Os blocos mostram uma página pequena nas cores do branding, com um título na fonte de título.

Se você deixar o mouse por um instante sobre um branding, aparece ao lado da faixa de páginas uma página de exemplo grande: título e subtítulo na fonte de título, um parágrafo na fonte de texto, as áreas coloridas na cor principal, secundária e de destaque, a cor de fundo como página e um campo de foto como espaço reservado. Assim você vê cores e fontes com exatidão, sem alterar nada. A pré-visualização desaparece assim que o mouse sai do bloco.

Um clique aplica o branding ao documento inteiro, em uma única etapa de desfazer. As cores recolorem o documento: preenchimentos, gradientes, padrões, contornos, texto, sombras em bloco, tabelas e gráficos, além dos estilos de parágrafo, da [paleta do documento](05-fuellung-kontur.md) e da cor de fundo das páginas. Se o documento ainda não tiver fundo e o fundo da paleta não for branco, as páginas o recebem como cor de fundo, para que, por exemplo, o texto claro de uma paleta escura continue legível. Se, por outro lado, o fundo for escuro ou de cor intensa (por exemplo, um cartaz vermelho com texto branco) e a paleta for clara, claro e escuro permanecem como estão: o fundo recebe a cor principal da paleta (ou a sua cor de texto escura), o texto recebe o seu fundo claro. As fontes: todos os títulos vêm na fonte de título, o restante do texto na fonte de texto. O que é título é decidido pelo tamanho da fonte em cada página separadamente: um cardápio com longas listas de preços em letra pequena não transforma em título o texto corrido de um folheto em outra página.

O texto continua legível: se, depois da troca de cores, um texto quase não se destacar do fundo (por exemplo, um título numa cor secundária clara sobre papel branco), ele mantém o tom e fica mais escuro ou mais claro até ser bem legível; texto neutro recebe a cor de texto ou de fundo da paleta. Num degradê, conta a cor no lugar do texto. Texto claro continua claro e texto escuro continua escuro; ele só muda de lado se nem o branco ou o preto bastar do seu lado e o outro lado for claramente mais legível. Caso contrário, fica como está, assim como texto sobre fotos e as cores da marca de uma CI. Fora isso, **Verificar antes de imprimir …** não aponta contraste fraco depois de um branding.

O branding escolhido passa então a valer como estilo do documento e é salvo com ele: novas formas, adesivos, layouts, textos e combinações de fontes vêm nas suas cores e fontes. O branding escolhido fica contornado enquanto você não o tiver alterado. Um bloco exibido em cinza precisa de uma fonte que falta no seu computador; a dica da ferramenta e o aviso acima levam a **Instalar fontes …**.

#### O que permanece {#simple-marke-keep}

Objetos e camadas bloqueados mantêm cores e fontes (o fundo bloqueado na camada "Fundo" muda de cor junto), assim como fotos e mockups. Cores vinculadas a uma cor da marca do CI continuam ligadas ao CI.

Com um pacote de CI, aparece primeiro o **CI** como branding (cores da marca e fontes do CI). Se o CI não permitir cores e fontes externas, só há esse; se permitir apenas uma das duas coisas, os brandings alteram só a parte permitida.

### Cores das fotos {#simple-photo-colors}

Se o documento tiver fotos, a seção **Cores das fotos** mostra as cores principais delas (primeiro as fotos da página atual). Um clique em uma cor colore o objeto selecionado. **Aplicar como paleta de cores** transforma essas cores em uma paleta: as cores mais fortes viram a cor principal e a secundária, a mais clara (clareada) vira o fundo, e a mais escura, a cor do texto. As mesmas cores de fotos aparecem na escolha de cor da barra contextual, em **Cores de fotos**. As cores de uma única foto você aplica com o botão direito do mouse sobre a foto: **Usar as cores da foto**.

### Alterar a cor em todo lugar {#simple-color-replace}

Para substituir uma cor do documento por outra em todas as páginas:

1. Na aba **Marca**, clique em **Alterar a cor em todo lugar …**.
2. Em **Qual cor substituir?**, escolha uma cor do documento.
3. Escolha a nova cor.

É substituída exatamente essa cor, em todos os lugares onde ela aparece: preenchimentos, paradas de cor dos gradientes, padrões, contornos, texto, efeitos e estilos. A opacidade permanece. Objetos bloqueados e fotos ficam como estão. Tudo isso é uma etapa de desfazer.

Pela barra contextual é mais rápido: com um objeto selecionado, abra a escolha de cor, ative embaixo **Alterar em todo lugar** e clique na nova cor. Então não só o objeto recebe a nova cor, mas todos os lugares do documento que tinham a cor anterior.

Se houver objetos com essa cor como cor da marca vinculada ao CI, o TANGENTA pergunta na janela **Alterar a cor em todo lugar**: esses objetos continuam ligados ao CI e mantêm a sua cor; **Alterar os demais** substitui a cor em todos os outros lugares.

## IA {#simple-ki}

A aba **IA** reúne as funções de IA em botões grandes. Um botão fica acinzentado enquanto nada adequado estiver selecionado; a dica de ferramenta dele indica o motivo.

| Botão | Efeito | Requer |
|---|---|---|
| **Gerar imagem com IA** | uma nova imagem a partir da sua descrição, de 1 a 4 variantes (veja [Gerar imagem com IA](#simple-elemente-ai)) | acesso de IA com modelo de imagem |
| **Desenhar com IA** | um modelo de imagem desenha a foto a lápis, a carvão ou em aquarela | acesso de IA com modelo de imagem |
| **Melhorar imagem** | otimizar cores e luz com IA | acesso de IA com modelo de imagem |
| **Expandir imagem** | completa a imagem que falta até a borda da página com sangria | acesso de IA com modelo de imagem |
| **Aumentar resolução** | mais pixels para a impressão; o tamanho na página não muda | somente este computador |
| **Remover fundo** | remove o fundo, neste computador, sem upload | somente este computador |
| **Traços artísticos** | lápis, carvão, aquarela e estilos de pintura como Monet ou Van Gogh, sem nuvem | somente este computador |
| **Traduzir texto** | traduz as páginas de um documento multilíngue (veja [Documentos multilíngues](11-seiten-ebenen.md#languages)) | acesso de IA |
| **Assistente de IA** | trabalhar com a IA no documento: perguntar, alterar, criar (veja [Assistente de IA](09-ki.md#docker-ai)) | acesso de IA |

Os botões de imagem abrem as versões simples das ferramentas de imagem, veja [Editar imagens](#simple-image). Se ainda não houver um acesso de IA configurado, **Configurar IA …** leva a **Ferramentas > Opções > Global > IA** (veja [Acessos de IA](09-ki.md#dlg-ai-accounts)). Para imagens, é preciso um acesso ao OpenAI ou ao Google Gemini com chave de API; o provedor cobra conforme o uso. Remover fundo, Aumentar resolução e Traços artísticos calculam no seu computador e não custam nada.

## Camadas {#simple-ebenen}

A aba **Camadas** lista os objetos da página atual. O de cima fica na frente.

- Um **clique** em uma entrada seleciona o objeto.
- **Arrastar** na lista muda a ordem: o que você arrastar para cima fica, depois, na frente dos outros objetos.
- O **olho** oculta e mostra um objeto. Objetos ocultos não aparecem nem na tela, nem na impressão, nem em PDFs e imagens.
- O **cadeado** bloqueia um objeto: ele não pode mais ser movido nem alterado. Assim você protege, por exemplo, um fundo.

Se ainda não houver nada na página, a aba informa isso. O [Gerenciador de objetos](11-seiten-ebenen.md#docker-objects) em "Avançado" oferece mais possibilidades.

## Letras T, R, C e L {#simple-letters}

Na perspectiva "Simples", uma única letra insere imediatamente um objeto no centro da página visível e o seleciona:

| Tecla | Insere |
|---|---|
| `T` | uma [caixa de texto](#simple-textfeld); você já pode começar a digitar |
| `R` | um retângulo |
| `C` | um círculo |
| `L` | uma linha |

As letras só funcionam quando você não está editando texto e nenhum campo de entrada está com o cursor. Ao digitar em um texto ou em um campo, elas escrevem normalmente. Em "Avançado", essas letras não têm esse efeito.

## Pesquisa de comandos {#simple-command-search}

A **Pesquisa de comandos** encontra qualquer comando do TANGENTA, também os que faltam nos menus curtos da perspectiva "Simples", e, além disso, os trechos da ajuda que correspondem. Assim você chega, por exemplo, a "texto no caminho", "impressão em série" ou "imposição" sem mudar para "Avançado".

Para abri-la:

- pressione `/` (somente na perspectiva "Simples", não ao digitar em um texto ou em um campo),
- pressione `Ctrl+F` (em qualquer perspectiva, exceto "Adobe® InDesign®": lá, `Ctrl+F` pesquisa texto, como de costume),
- clique em **Pesquisar** na [barra superior](#simple-topbar) ou
- escolha **Ajuda > Pesquisa de comandos …**.

Digite o que deseja fazer, por exemplo "curvas", "sangria" ou "inserir página". Os resultados aparecem já durante a digitação, também sem acentos ("pagina" encontra "página") e com palavras em inglês ("export").

| Parte da lista | Significado |
|---|---|
| **Comandos** | o nome do comando, abaixo dele o seu menu (por exemplo **Bitmaps**), à direita o atalho de teclado; as opções mostram **ligado** ou **desligado** |
| comandos em cinza | indisponíveis no momento; abaixo aparece o motivo, por exemplo "Primeiro selecione uma imagem." |
| **Ajuda** | seções da ajuda; um clique abre a ajuda nesse ponto |
| **Pesquisar em toda a ajuda: “…”** | abre a ajuda com todas as páginas que contêm estas palavras |

Sem termo de pesquisa, a lista mostra **Usados recentemente** e **Sugestões** de acordo com a seleção; com uma imagem, por exemplo, **Aumentar resolução com IA …**.

Com `↑` e `↓` você escolhe um resultado, `Enter` o executa, `Esc` fecha a pesquisa; um clique em um resultado equivale a `Enter`. O comando funciona exatamente como no menu, com a sua própria etapa de desfazer. Em "Avançado", a Pesquisa de comandos também existe (`Ctrl+F`, **Ajuda > Pesquisa de comandos …**).

## A barra contextual {#simple-context}

A barra contextual em cima mostra apenas o essencial para o que você selecionou. É a barra de propriedades do "Avançado" em uma forma curta, com botões grandes.

| Selecionado | Botões |
|---|---|
| nada | **Formato da página** (com **Tamanho personalizado**), largura e altura, **Retrato** e **Paisagem**, **Fundo** (cor das páginas), **Sangria:** |
| Texto | **Fonte**, **Menor**, tamanho da fonte, **Maior**, **Cor**, **Negrito**, **Itálico**, **Alinhamento** (à esquerda, centralizado, à direita, justificado), **Sublinhado**, **Tachado**, **Maiúsculas e minúsculas**, **Lista**, **Espaçamentos**, **Efeitos**, **Transparência**, veja [Formatar texto](#simple-context-text) e [Efeitos de texto](#simple-text-effects) |
| Forma, grupo, moldura de foto | **Preenchimento**, **Contorno** (espessura e cor, **Sem contorno**), **Cantos** (em retângulos), **Transparência**, **Espelhar**; em uma moldura de foto vazia, primeiro **Imagem IA …** (veja [Gerar imagem com IA](#simple-elemente-ai)) |
| Ilustração multicolorida | **Alterar cores** em vez de **Preenchimento**, veja [Alterar cores](#simple-graphics-colors), além de **Contorno**, **Transparência** e **Espelhar** |
| Linha | **Cor**, **Espessura**, **Tipo de traço**, **Pontas da linha** (também **Início** e **Fim** separadamente, veja [Linhas](#simple-elemente-lines)), **Transparência**, **Espelhar** |
| Imagem | as ferramentas de imagem, veja [Editar imagens](#simple-image); além de **Borda**, **Transparência** e **Espelhar** |
| Gráfico (diagrama) | **Tipo**, **Editar dados …**, **Cores**, **Legenda**, Mostrar valores, Empilhado, **3D**, **Transparência** |
| Tabela | **Estilo**, **Cor**, **Linhas**, **Transparência**, veja [Tabelas](#simple-elemente-tables) |
| Fundo da página | **Cor** ou **Cor 1**, **Cor 2** e **Direção** ou **Padrão**, **Base** e **Tamanho**, além de **Transparência**, **Alterar …**, **Desvincular** e **Remover**, veja [Fundos](#simple-elemente-backgrounds) |

Em qualquer seleção (exceto o fundo), há também: **Posição** (para a frente e para trás, alinhar à página, veja [Posição](#simple-position)), **Pincel de Formatação** (veja [Pincel de Formatação](#simple-format-painter)), **Duplicar** (`Ctrl+D`), **Excluir** (`Del`), **Bloquear** ou **Desbloquear** e **Mais …**.

Se a janela for estreita, os botões mostram somente o ícone (o nome aparece então na dica de ferramenta), e o campo da fonte fica mais estreito.

**Mais …** abre as caixas de diálogo completas, como em "Avançado"; conforme a seleção, por exemplo **Caractere e parágrafo …**, **Estilos …**, **Preenchimento …**, **Preenchimento gradiente …**, **Caneta de contorno …**, **Cantos …**, **Transformar …** e **Propriedades do objeto …**. Se nada estiver selecionado, ele oferece **Configurar página …**, **Fundo …** e **Gerenciar páginas …**; com uma imagem, todos os comandos do menu **Bitmaps**.

**Escolher cores:** um botão de cor abre uma seleção com as **Cores da marca** do CI, as **Cores do documento**, as **Cores de fotos** (cores principais das fotos do documento, veja [Cores das fotos](#simple-photo-colors)) e as **Cores básicas** (40 cores: tons de cinza e depois um tom por coluna nos níveis claro, forte, profundo e escuro); **Nenhuma** remove a cor, **Mais cores …** abre a caixa de diálogo de cores completa. Uma cor da marca continua vinculada ao CI. Em um **preenchimento** (não em contorno e texto), seguem os **Gradientes** como em [Fundos](#simple-elemente-backgrounds), os dois primeiros com as cores do documento; **Mostrar tudo** mostra todos. Um clique preenche os objetos selecionados com o gradiente; a sua direção depende do objeto. O gradiente atual fica marcado. Se a cor atual também aparecer em outros lugares do documento, embaixo há a opção **Alterar em todo lugar**: ativada, a cor escolhida a substitui em todas as páginas, veja [Alterar a cor em todo lugar](#simple-color-replace).

**Sangria:** até onde fundos e imagens podem ultrapassar a borda da página. As gráficas geralmente pedem 3 mm. O valor também vale para **PDF para a gráfica**.

### Formatar texto {#simple-context-text}

Se você estiver editando um texto, os botões valem para a seleção ou para o parágrafo em que está o cursor; se o texto estiver apenas selecionado, valem para o texto inteiro.

| Botão | Efeito |
|---|---|
| **Sublinhado**, **Tachado** | traço embaixo ou no meio do texto; um segundo clique o remove |
| **Maiúsculas e minúsculas** (aA) | **Como digitado**, **MAIÚSCULAS**, **minúsculas** ou **Versalete**. Só a exibição muda: se você escolher de novo **Como digitado**, o texto aparece como você o digitou |
| **Lista** | **Sem lista**, **Marcadores** (•) ou **Numeração** (1., 2., 3. …). Os números contam ao longo dos parágrafos numerados consecutivos; cada parágrafo (`Enter`) é um item da lista |
| **Espaçamentos** | **Espaçamento de caracteres** (em milésimos do tamanho da fonte, −200 a 800; 0 = normal) e **Espaçamento entre linhas** (50 a 300 %; 100 % = normal), cada um com um controle deslizante. Enquanto você arrasta, vê o efeito; tudo junto é uma etapa de desfazer |
| **Transparência** | como nas formas, 0 % = opaco |

### Efeitos de texto {#simple-text-effects}

**Efeitos** na barra contextual abre, com um texto selecionado, uma seleção com miniaturas: cada miniatura mostra os primeiros caracteres do seu texto, na fonte e na cor dele, com o efeito. Um clique aplica o efeito a todos os textos selecionados; abaixo, com o controle deslizante **Intensidade**, você ajusta a força do efeito.

| Grupo | Efeito | Resultado |
|---|---|---|
| **Estilo** | **Nenhum** | remove o efeito de estilo; um texto vazado volta a ser preenchido |
| | **Sombra** | sombra inclinada sob o texto; Intensidade = distância e suavidade |
| | **Elevar** | sombra suave logo abaixo: o texto flutua sobre a página |
| | **Vazado** | só o contorno das letras, na cor do texto; Intensidade = espessura do traço |
| | **Contorno** | borda colorida em volta das letras, o preenchimento permanece; Intensidade = largura da borda |
| | **Brilho** | brilho suave na cor do texto (com texto preto ou cinza, na cor principal do documento) |
| | **Deslocado** | letras vazadas sobre um bloco de cor deslocado |
| | **Fundo** | bloco de cor atrás do texto para destacá-lo; Intensidade = quanto ele ultrapassa o texto |
| | **Paralelepípedo** | sombra sólida, como recortada de um bloco |
| **Forma** | **Reto** | remove a deformação |
| | **Arco** | texto em arco; controle para a direita = por cima, para a esquerda = por baixo |
| | **Onda** | texto em onda |
| | **Abaulamento** | texto mais alto no meio |
| | **Perspectiva** | o texto se afasta para o fundo |

- Um estilo e uma forma podem ser combinados, por exemplo **Sombra** com **Arco**. O controle deslizante age sobre o efeito em que você clicou por último; o rótulo à esquerda dele o indica.
- Cada clique é uma etapa de desfazer, assim como cada movimento do controle deslizante.
- Contorno, Fundo, Deslocado e Bloco usam uma cor do documento que se destaca bem do texto (geralmente a cor secundária).
- O texto continua sendo texto: você continua a alterá-lo com um clique duplo. Se depois você alterar muito o texto ou a largura, clique na forma mais uma vez para que ela volte a se ajustar.
- Os efeitos são os do "Avançado": [Sombreamento e sombra em bloco](07-effekte.md), contorno do texto e [Envelope](07-effekte.md#docker-envelope). Lá você ajusta com precisão a cor, a direção e todo o resto. No PDF e na impressão, eles aparecem como na página.

### Linhas, borda e espelhar {#simple-context-lines}

| Botão | Efeito |
|---|---|
| **Tipo de traço** (em linhas) | contínuo, tracejado, pontilhado e outros estilos de linha |
| **Pontas da linha** (em linhas) | **Sem seta**, **Seta no fim**, **Seta no início**, **Setas nas duas pontas** |
| **Borda** (em imagens) | uma moldura em volta da imagem: **Sem borda**, uma espessura (uma imagem sem borda recebe então uma borda cinza-escura) e **Cor da borda …** |
| **Espelhar** | **Espelhar horizontalmente** (troca esquerda e direita) ou **Espelhar verticalmente** (troca em cima e embaixo) |

### Posição {#simple-position}

**Posição** abre um painel suspenso com duas partes. Ele fica aberto até você clicar fora dele; assim você experimenta várias posições em sequência.

| Parte | Botões |
|---|---|
| **Camada** | **Trazer para a frente**, **Avançar**, **Recuar**, **Enviar para trás**. Um fundo bloqueado sempre permanece embaixo de tudo |
| **Alinhar à página** | **Esquerda**, **Centro**, **Direita**, **Topo**, **Meio**, **Base**: move a seleção para a borda da página ou para o centro dela |

Se houver vários objetos selecionados, **Alinhar à página** os move como um todo; a posição de um em relação ao outro permanece. Cada clique é uma etapa de desfazer. Se quiser alinhar objetos entre si ou posicioná-los com precisão em milímetros, mude para "Avançado" nessa etapa (**Organizar > Alinhar e distribuir**) ou use **Mais … > Transformar …**.

### Pincel de Formatação {#simple-format-painter}

O **Pincel de Formatação** (o rolo de pintura) dá a um objeto a aparência de outro:

1. Selecione o objeto que já tem a aparência desejada.
2. Clique em **Pincel de Formatação** na barra contextual (ou no [menu de contexto](#simple-contextmenu)). O ponteiro do mouse vira um rolo de pintura.
3. Clique no objeto que deve receber essa formatação. `Esc` cancela.

| De → para | O que é transferido |
|---|---|
| Texto → texto | fonte, tamanho, cor, negrito, itálico e os demais formatos de caractere, o formato de parágrafo (alinhamento, espaçamentos), contorno e transparência; o próprio texto permanece |
| Forma → forma | preenchimento, contorno (cor, espessura, tipo de traço, pontas da linha) e transparência |
| Texto → forma, forma → texto | a cor (a cor do texto vira preenchimento e vice-versa), contorno e transparência |
| de uma imagem ou para uma imagem | borda e transparência |

A transferência é uma etapa de desfazer; depois, o destino fica selecionado.

## Alças: redimensionar e girar {#simple-handles}

Um objeto selecionado mostra alças redondas nos cantos, barras nas laterais e, abaixo dele, a **alça de rotação**, um botão redondo com uma seta.

| Alça | Efeito |
|---|---|
| Canto | altera o tamanho proporcionalmente, nada é distorcido; um texto cresce junto com a fonte |
| Lateral | altera somente a largura ou a altura de uma forma ou de uma imagem. Um texto só tem as alças da esquerda e da direita: elas alteram a largura da [caixa de texto](#simple-textfeld), as letras permanecem. Um quadro de texto com altura fixa tem, além disso, as alças de cima e de baixo para a sua altura; um texto girado só tem os cantos |
| Alça de rotação | gira em torno do centro da seleção. Ela se encaixa em 0°, 45°, 90° …; com `Shift` ou `Ctrl`, gira em passos de [Restringir ângulo](20-optionen.md#opt-ws-edit) (padrão 15°). O ângulo aparece ao lado do ponteiro do mouse, contado no sentido horário (um quarto de volta para a direita mostra 90°) |

- Se houver vários objetos selecionados ou se um grupo contiver texto, só há os cantos e a alça de rotação; assim nenhuma fonte é distorcida.
- `Shift` ao arrastar uma alça altera o tamanho a partir do centro.
- Se a alça de rotação ficar fora da janela, embaixo, ela aparece acima do objeto.

Em "Avançado" valem as alças habituais: um segundo clique na seleção mostra as alças para girar e inclinar.

## O menu de contexto {#simple-contextmenu}

Um clique com o botão direito do mouse em um objeto abre, na perspectiva "Simples", um menu curto:

| Item | Efeito |
|---|---|
| **Editar dados do gráfico …** | só em um gráfico, no topo: abre a caixa de diálogo [Dados do gráfico](04-objekte.md#dlg-chart) |
| **Copiar**, **Colar**, **Duplicar**, **Excluir** | como `Ctrl+C`, `Ctrl+V`, `Ctrl+D` e `Del` |
| **Pincel de Formatação** | veja [Pincel de Formatação](#simple-format-painter) |
| **Alinhar à página ›** | **Esquerda**, **Centro**, **Direita**, **Topo**, **Meio**, **Base**, como em [Posição](#simple-position) |
| **Camada ›** | **Trazer para a frente**, **Avançar**, **Recuar**, **Enviar para trás** |
| **Link …**, **Texto alternativo …** | um link ou uma descrição para leitores de tela no objeto |
| **Usar as cores da foto** | só em uma foto: as cores principais dela como paleta de cores para o documento inteiro, veja [Cores das fotos](#simple-photo-colors) |
| **Bloquear objeto** ou **Desbloquear objeto** | um objeto bloqueado não pode mais ser movido nem alterado |
| **Agrupar** ou **Desagrupar** | reúne vários objetos selecionados em um grupo ou o desfaz |
| **Todos os comandos …** | abre, no mesmo lugar, o menu de contexto completo, como em "Avançado" |

Um clique com o botão direito em um lugar vazio oferece **Colar**, **Selecionar tudo** e **Todos os comandos …**; se a página tiver um [fundo](#simple-elemente-backgrounds), também **Editar fundo** (seleciona-o, a barra de contexto mostra os seus botões) e **Remover fundo**.

## Editar imagens {#simple-image}

Ao selecionar uma imagem, a barra contextual mostra as ferramentas de imagem. Elas oferecem as funções de imagem do "Avançado" de forma simples: um clique ou poucas sugestões com visualização, no máximo um controle deslizante **Intensidade** e depois **Aplicar**. **Mais …** abre sempre a caixa de diálogo completa, com todas as configurações. Cada **Aplicar** é uma etapa de desfazer.

| Botão | Efeito |
|---|---|
| **Melhorar** | otimizar imagem com IA: cores, luz e nitidez |
| **Expandir** | expandir a imagem com IA, por exemplo até a borda da página com sangria |
| **Remover fundo** | remover o fundo com um clique; a seta ao lado abre o **Assistente de recorte …** |
| **Efeitos** | traços artísticos, filtros de foto, criativos e 3D com miniaturas |
| **Cortar** | desenhar uma moldura em volta da imagem e cortar |
| **Endireitar** | endireitar um horizonte torto com um controle deslizante |
| **Traçar** | converter em vetores (SuperTrace) |
| **Aumentar resolução** | mais pixels com IA para a impressão; o tamanho na página não muda |

Se um botão estiver acinzentado, a dica de ferramenta dele indica o motivo, por exemplo "A imagem está bloqueada. Desbloqueie-a primeiro para editá-la.".

### Melhorar {#simple-image-improve}

A caixa de diálogo **Melhorar imagem** oferece as sugestões **Natural**, **Vivo**, **Quente**, **Frio** e **Luminoso**.

- **Melhorar com IA** envia a imagem ao provedor de IA configurado. A IA costuma levar de meio minuto a dois minutos. Cada solicitação gera uma variante; **Aplicar** a adota, **Outra variante** pergunta novamente.
- **Ajustar automaticamente sem IA** equilibra tons e cores aqui mesmo no TANGENTA, sem IA e sem custos.

Se faltar um acesso de IA com modelo de imagem, **Configurar IA …** leva às opções. Saiba mais: [Otimizar imagem com IA](08-bitmaps.md#dlg-ai-image).

### Expandir {#simple-image-expand}

A caixa de diálogo **Expandir imagem** deixa a IA pintar a imagem que falta nas bordas. Sugestões:

| Sugestão | Efeito |
|---|---|
| **Até a borda da página com sangria** | depois, a imagem ultrapassa a borda da página |
| **Proporção …** | completa a imagem para outra proporção |
| **Preencher a moldura** | preenche totalmente a moldura de foto |
| **Livre (mm por lado) …** | medidas próprias por lado |

A visualização mostra o novo tamanho em pixels e a borda quadriculada que a IA pinta. **Expandir com IA** inicia. Saiba mais: [Expandir a imagem com IA](08-bitmaps.md#dlg-ai-expand).

### Remover fundo

**Remover fundo** remove o fundo com um clique. O modelo de IA calcula neste computador; nenhuma imagem é enviada. Uma janela mostra as etapas **Carregar modelo**, **A IA procura o motivo** e **Calcular bordas**. Para imagens difíceis (cabelos, vidro, cores parecidas), a seta ao lado do botão abre o [Assistente de recorte](08-bitmaps.md#dlg-cutout-assistant).

### Efeitos {#simple-image-effects}

A caixa de diálogo **Efeitos** mostra à esquerda miniaturas da sua foto, organizadas por grupo:

| Grupo | Efeitos |
|---|---|
| **Traços artísticos** | Lápis, Carvão, Aquarela, Pintura a óleo e os estilos de pintura Monet, Renoir, Van Gogh, Seurat e Cézanne |
| **Filtros de foto** | Automático, Mais quente, Mais frio, Mais claro, Mais vivo, Preto e branco, Duotônico, Desfoque, Mais nítido |
| **Criativo** | Vinheta, Moldura, Mosaico, Cristais, Bloco de vidro, Meio-tom, Pôster, Solarizar, Vidro fumê |
| **3D** | Relevo, Esfera, Inflar, Comprimir, Girar, Perspectiva, Cilindro, Curvatura de página |

1. Clique em uma miniatura. À direita aparece a visualização grande.
2. Defina com **Intensidade:** a força do efeito.
3. **Comparar antes e depois** mostra o original para comparação.
4. Clique em **Aplicar**.

**Mais …** abre a caixa de diálogo completa desse efeito, veja [Efeitos de bitmap](08-bitmaps.md#dlg-bitmap-effects).

### Cortar

**Cortar** coloca sobre a imagem uma moldura com alças. Arraste as alças até que só o enquadramento desejado fique dentro da moldura e clique duas vezes dentro dela ou pressione `Enter`.

### Endireitar {#simple-image-straighten}

Arraste o controle deslizante **Girar:** até que o horizonte ou as bordas fiquem paralelos às linhas-guia. Depois, a borda é cortada de forma que não sobrem cantos vazios. **0°** redefine o controle deslizante. Saiba mais: [Endireitar imagem](08-bitmaps.md#dlg-straighten).

### Traçar {#simple-image-trace}

O traçado transforma a imagem em áreas vetoriais que podem ser ampliadas e recoloridas sem perda de qualidade. Escolha uma sugestão:

| Sugestão | Para |
|---|---|
| **Logotipo** | poucas áreas de cor nítidas com bordas suaves |
| **Foto detalhada** | muitas cores e detalhes finos |
| **Desenho de linhas** | linhas escuras sobre fundo claro, por exemplo um esboço |

Saiba mais: [SuperTrace](08-bitmaps.md#dlg-trace).

### Aumentar resolução

**Aumentar resolução** abre a caixa de diálogo [Aumentar resolução com IA](08-bitmaps.md#dlg-ai-upscale). Ela aumenta a resolução de fotos pequenas demais para a impressão e, se você quiser, de todas as imagens do documento de uma só vez.

### Desenhar com IA {#simple-image-draw}

Escolha um estilo (**Lápis**, **Carvão**, **Nanquim**, **Aquarela**, **Impressionismo**) e, se quiser, escreva o que deseja, por exemplo "traço suave" ou "mais cor". **Desenhar** envia a imagem ao modelo de imagem. Saiba mais: [Desenhar com IA](08-bitmaps.md#dlg-ai-art).

## Páginas: a faixa de páginas {#simple-pages}

A faixa de páginas à direita da página mostra todas as páginas como pequenas miniaturas, uma abaixo da outra. A página atual fica destacada.

| Parte | Efeito |
|---|---|
| Clique em uma miniatura | vai para essa página |
| Clique duplo em uma miniatura | muda para essa página e a ajusta à janela |
| Teclas de seta | para a página seguinte ou anterior |
| Arrastar uma miniatura | reorganiza as páginas (uma etapa de desfazer) |
| Clique com o botão direito em uma miniatura | **Duplicar** ou **Excluir** a página, além de **Páginas à direita** e **Páginas embaixo** |
| Clique com o botão direito ao lado | **Páginas à direita** e **Páginas embaixo** |
| **+** | insere, depois da página atual, uma página do mesmo tamanho |
| **Exibição em grade** | mostra todas as páginas lado a lado (exibição de várias páginas); ali você também pode editá-las |
| Zoom | **Ajustar à página** ou um nível fixo de 25 % a 400 % |

### À direita ou embaixo {#simple-pages-placement}

Telas largas (16:9) têm pouca altura, e formatos retrato como folhetos, pôsteres e cartas dependem da altura. Por isso a faixa fica desde o início à direita: a página fica maior. Quem trabalha principalmente em paisagem talvez prefira a faixa abaixo da página.

- **Exibir › Páginas embaixo**: a faixa fica na horizontal abaixo da página, com as miniaturas lado a lado.
- **Exibir › Páginas à direita**: de novo na vertical, à direita.

Os mesmos dois comandos estão no menu de contexto da faixa. O TANGENTA lembra a sua escolha na próxima inicialização. Se você abrir, com **Mais …**, uma janela de encaixe como **Propriedades do objeto**, ela fica à esquerda da faixa; a faixa mantém a sua largura.

### Tamanho da faixa {#simple-pages-size}

Arraste a faixa pela borda em direção à página para torná-la mais larga ou mais estreita (embaixo: mais alta ou mais baixa): as miniaturas crescem e diminuem junto e continuam nítidas. Com uma faixa muito estreita, o número da página aparece na miniatura. O TANGENTA lembra o tamanho separadamente para a direita e para baixo.

Em uma janela pequena, a faixa fica mais compacta: as miniaturas diminuem e trazem o próprio número. À direita isso acontece em uma janela estreita (menos de 1400 pixels de largura), embaixo em uma janela baixa (menos de 900 pixels de altura). Assim sobra mais espaço para a página.

## Redimensionar {#simple-resize}

**Redimensionar …** na barra superior ou no menu **Arquivo** transforma o seu documento no mesmo documento em outro formato, por exemplo um cartaz A4 em um post do Instagram.

1. Escolha um formato da lista:
    - **Papel**: A0 a A6, Letter, Legal, Cartão de visita
    - **Tela e redes sociais**: Post do Instagram, Instagram quadrado, Story do Instagram, Post do Facebook, Miniatura do YouTube, Apresentação 16:9 (em pixels)
    - **Tamanho personalizado …**: largura e altura em mm ou px
2. Nos formatos de papel, escolha a **Orientação:** **Retrato** ou **Paisagem**. Abaixo da lista aparece o novo tamanho da página. Com **Tamanho personalizado …** a orientação troca largura e altura (Paisagem: a largura é o lado mais comprido).
3. Decida se será criada uma cópia ou se este documento será alterado (veja abaixo).
4. Clique em **Criar cópia** ou em **Redimensionar**.

| Configuração | Efeito |
|---|---|
| **Alterar este documento** desativado (padrão) | O TANGENTA cria uma cópia no novo formato, por exemplo "Cartaz (A4 Retrato)". O seu documento continua como está. |
| **Alterar este documento** ativado | altera o formato deste documento; uma etapa de desfazer |

O conteúdo é dimensionado proporcionalmente e centralizado; nada é distorcido. Se a proporção não corresponder, sobra espaço na borda. Em uma foto, **Expandir** (Expandir a imagem com IA) completa esse espaço até a borda. Se o formato da página estiver bloqueado pelo CI, o TANGENTA informa isso e não altera nada.

> **Dica:** O TANGENTA converte formatos em pixels para mm com 96 dpi. Ao baixar como imagem, a imagem é gerada exatamente com esses pixels.

## Etiquetas {#simple-labels}

Para remetentes, endereços, rótulos, potes, lombadas de pasta, crachás e etiquetas redondas, há na [página inicial](#simple-start) o bloco **Etiquetas**. A pesquisa também o encontra com "adesivo", "etiqueta de endereço" ou "label". Você inicia o mesmo a qualquer momento com **Arquivo > Novas etiquetas …**, em "Simples" como em "Avançado"; nesta há também o menu **Ferramentas > Etiquetas** (veja [Etiquetas](12-dateien.md#labels)).

**Dois passos:** primeiro o diálogo pergunta **Para que você precisa de etiquetas?** Cada bloco mostra um pequeno exemplo: **Remetente**, **Endereços**, **Rótulos** (caixinhas, compartimentos, arquivo), **Potes e presentes**, **Lombadas de pasta**, **Crachás**, **Inventário** (números), **Redondas e CD/DVD** e **Personalizada** (vazia). Depois ele pergunta **Qual folha?** Digite o número da embalagem no campo de busca (por exemplo "3474" ou "L7160") ou escolha um dos blocos. No alto ficam as folhas usadas recentemente, abaixo as adequadas à sua finalidade. **Todos os fabricantes** abre a lista inteira com cerca de 1500 folhas. **Criar** cria o documento: a página é uma etiqueta, já com design, nas cores e fontes do documento.

Em um documento de etiquetas, a barra superior mostra o tamanho como "Etiqueta 70 × 37 mm (Avery Zweckform 3474)" e, ao lado, **Redimensionar …**. Você escolhe outra folha na aba **Etiquetas**, em **1 Folha**, com o link **Trocar folha …** (ele abre só o segundo passo). Ambos alteram o tamanho de todas as etiquetas da folha ao mesmo tempo.

**A aba "Etiquetas":** ao abrir um documento de etiquetas, a aba **Etiquetas** se abre à esquerda na barra lateral (um segundo clique na aba a fecha, como nas outras). Ela é mais larga que as outras e segue o fluxo de trabalho de cima para baixo: **1 Folha**, **2 Lista**, **3 Design**, **4 Imprimir**. Em um documento comum, mostra "Este documento não tem etiquetas" e o cartão **Criar etiquetas …** (o mesmo que **Arquivo > Novas etiquetas …**).

**Cada etiqueta individualmente:** com a seção **3 Design**, você edita cada etiqueta por si, sem perder o design comum. Ela aparece em todo documento de etiquetas com uma página, também nos mais antigos; você não precisa ativar nada. Documentos antigos com várias páginas não a têm. Veja [Seção 3 "Design"](#simple-labels-strip).

**2 Lista:** a lista é uma tabela com as colunas da finalidade (por exemplo Nome, Sobrenome, Rua, CEP, Cidade) e a coluna **Quantidade** (padrão 1; **folha inteira** preenche todas as posições livres). Você edita as células diretamente; abaixo da última linha, a lista cresce sozinha. A linha escolhida é a etiqueta atual. Acima da tabela fica uma linha de ferramentas com ícones (o nome está na dica), à direita a navegação **‹ 4 de 7 ›**:

- **Importar …** (folha com seta; enquanto a lista estiver vazia, com texto e azul) carrega uma lista do Excel, Calc ou de um arquivo CSV (com várias planilhas, o TANGENTA pergunta qual). Depois você verifica no diálogo [Importar lista](#simple-labels-import) se a primeira linha são cabeçalhos de coluna e como as colunas se chamam. Se a lista já tiver linhas, ele pergunta: substituir ou anexar.
- **Nova etiqueta** (linhas com mais, `Ctrl+Enter`) cria uma nova etiqueta depois da escolhida. Células copiadas do Excel ou uma lista de linhas, você cola com `Ctrl+V`; elas criam linhas.
- **Excluir linha** (linhas com cruz, ou `Del`) exclui as linhas escolhidas; com o mouse, você escolhe várias. **Desfazer** as traz de volta.
- **Colunas** (menu) adiciona colunas, renomeia (também com clique duplo no cabeçalho da coluna) ou exclui; no mesmo menu fica **Gerar números …**. Ao renomear, os marcadores na etiqueta acompanham; se você excluir uma coluna de que a etiqueta ainda precisa, a lista avisa abaixo da tabela.
- Linhas cujo texto não cabe na etiqueta, nem reduzido, aparecem em laranja na lista.

**Marcadores na etiqueta:** as colunas aparecem visíveis como **{Nome}**, **{Sobrenome}** e assim por diante na etiqueta, com um fundo discreto (somente na tela, não na impressão). Você escreve o seu próprio texto simplesmente ao lado, por exemplo "Remetente: {Nome} {Sobrenome}". Uma faixa de aviso após a importação explica isso uma vez. Você insere outros campos assim:

- clique em um **cabeçalho de coluna** da lista, ou
- **Inserir campo** (em **3 Design**): coloca o campo no cursor de texto; sem cursor, como nova linha na etiqueta.

Campos vazios não geram linha vazia: uma linha que consiste só de campos vazios é omitida. A etiqueta mostra os valores da etiqueta escolhida; como um campo se chama, uma dica mostra quando você pousa o mouse sobre ele. Se, em vez dos valores, você quiser ver os nomes para reformar o modelo, escolha em **3 Design**, em **Exibição**, a opção **Marcadores**; com **Dados**, você volta a ver os valores.

**4 Imprimir:** a seção mostra a folha atual inteira com os dados reais como papel (Folha 1, Folha 2 …). Um clique em uma etiqueta na folha leva a essa etiqueta: a etiqueta grande salta para lá. A moldura na folha mostra a etiqueta atual, um ponto laranja uma etiqueta com valores próprios. Um clique em uma posição livre cria uma nova etiqueta; a dica "Clique: editar etiqueta · posição livre: nova etiqueta" diz isso. Acima fica uma linha de ferramentas: à esquerda **Posições usadas** com o botão de lápis ao lado, à direita "Folha 1 de 2" com **‹ ›** para navegar (também com a roda do mouse sobre o papel). Um clique no lápis (ou em **Posições usadas**) liga a marcação: o botão permanece azul e pressionado, uma barra de informação azul estreita mostra "Clique nas posições que já têm etiqueta colada.", a área em volta da folha ganha uma borda azul, e um clique em uma posição na primeira folha a marca como **já usada** (um segundo clique a libera de novo). **Concluído** na barra de informação ou um segundo clique no lápis termina; depois aparece ali, por exemplo, "Posições usadas: 9". Assim você continua imprimindo uma folha já iniciada. Embaixo à direita, **Impressão de teste** imprime em papel comum com as bordas de todas as etiquetas e **Imprimir …** (azul) imprime as folhas; durante a marcação, ambos esperam.

### Seção 3 "Design" {#simple-labels-strip}

A seção **3 Design** fica na aba **Etiquetas**, nas outras perspectivas na janela de encaixe **Etiquetas** ([Etiquetas](12-dateien.md#labels-dock)). Ela contém apenas o que diz respeito à aparência da etiqueta: no alto uma linha de ferramentas, abaixo três linhas com o rótulo à esquerda e a escolha à direita:

- **Inserir campo** (menu): coloca um campo da lista na etiqueta, por exemplo {Nome}.
- **Como as outras:** desfaz todos os valores próprios que a etiqueta atual recebeu com **Somente esta**: cor, fonte, tamanho e posição próprios, objetos adicionados ou excluídos, um design próprio e um texto próprio (em negrito na lista). Depois a etiqueta fica exatamente como as outras. Os dados da lista permanecem sempre como estão (endereço, nome, também um valor corrigido ali), assim como a quantidade e o **Design** escolhido. O botão só fica ativo se a etiqueta tiver valores próprios; **Desfazer** traz tudo de volta em uma etapa.
- **Exibição:** **Dados** mostra na etiqueta os valores da lista (padrão), **Marcadores** os campos como {Nome}, com fundo discreto (somente na tela). Em **Marcadores**, a ferramenta de texto edita o modelo diretamente. A escolha vale para o documento e é mantida ao salvar.
- **Vale para:** **Todas** ou **Somente esta**, veja abaixo.
- **Design:** a escolha para uma folha mista, veja abaixo.

A navegação pertence à lista: **‹ 4 de 12 ›** fica à direita na linha de ferramentas, logo acima da tabela. Você também pode digitar o número para saltar direto para lá. `Page Up` e `Page Down` também navegam; clicar em uma linha da lista ou em uma etiqueta na folha leva ao mesmo lugar. Quantas vezes uma etiqueta é impressa está na coluna **Quantidade** da tabela (**folha inteira** preenche todas as posições livres). **Nova etiqueta** acima da tabela (`Ctrl+Enter`, também ao escrever) cria uma nova etiqueta depois da atual e muda para **Somente esta**: os campos da lista (endereço, nome) ficam vazios, a primeira célula já fica aberta para escrever; textos fixos do design são aproveitados. O mesmo faz um clique em uma posição livre na folha. Um documento sem lista (por exemplo Remetente) mostra a linha **Quantidade** e recebe a lista com o link **Criar lista**. Depois de `Ctrl+Enter` o foco permanece na lista: você continua digitando na linha seguinte. Enquanto o foco estiver em um campo ou controle da área de etiquetas, letras isoladas não acionam atalhos de ferramentas.

**A lista se preenche sozinha:** se, com **Somente esta**, você escrever um texto próprio em uma etiqueta, a lista ganha por conta própria uma coluna, com o nome do campo de texto (por exemplo "Título"), e o texto na linha dessa etiqueta. Inversamente, uma célula da lista altera a etiqueta dessa linha. Na lista, um valor próprio da etiqueta aparece em **negrito**, um texto herdado do design ("como todas") em **cinza**. Várias linhas do Excel, de um e-mail ou de anotações, você cola com `Ctrl+V` na lista: cada linha vira uma etiqueta e, como em **Nova etiqueta**, aproveita as demais colunas da linha de cima (por exemplo o ano das lombadas de pasta). Um arquivo CSV você carrega como antes com **Importar …**.

**Valores de campo na etiqueta:** a etiqueta mostra os valores em vez dos marcadores. Se você escrever dentro de um valor, altera o valor dessa etiqueta, por exemplo um erro de digitação em um endereço; o marcador permanece para todas as outras. Letras e dígitos no fim de um valor pertencem ao valor. Texto que você insere no início de um valor ou termina com espaço ou sinal de pontuação vira texto fixo, não parte do valor. Se uma seleção que cobre dois campos for substituída, os dois campos permanecem, e o novo texto é texto fixo. Se você apagar um valor por inteiro (ou uma seleção que o cubra por inteiro), retira o campo da etiqueta: com **Todas**, do design; com **Somente esta**, do modelo dessa etiqueta. Os dados na lista permanecem, em todas as linhas; a linha de aviso diz isso ("Campo {Rua} removido da etiqueta (para todas). Os dados da lista permanecem."). O mesmo vale para um {marcador} apagado na exibição **Marcadores**. Esvaziar uma célula e excluir uma coluna só é possível na lista (**Colunas › Excluir coluna**, também clique direito no cabeçalho da coluna; se a coluna tiver dados, o TANGENTA pergunta).

**Digitar novos marcadores:** se, na exibição **Dados** ou **Marcadores**, você simplesmente escrever {Rua} em um texto (texto de campo, texto vinculado ou texto fixo), ele vira um marcador; maiúsculas e minúsculas não importam. Se a coluna existir, **Dados** mostra os valores imediatamente. Se não existir, o TANGENTA cria a coluna vazia na lista quando a lista estiver vazia ou tiver sido digitada à mão ("Nova coluna «Rua» na lista: preencha ali os valores.", com o link **Desfazer**); se você errou a digitação e corrige o marcador, o TANGENTA remove a coluna vazia sozinho. Colunas com dados ou de uma importação, o TANGENTA nunca remove sozinho. Em uma lista importada (CSV ou Excel), não surge coluna nova: o marcador permanece como campo desconhecido (cor de aviso na tela) na etiqueta e é impresso vazio; a linha de aviso cita as colunas existentes. Nenhum marcador se perde em silêncio.

**Vale para:** **Todas** ou **Somente esta** define para o que vale uma alteração:

| Você altera | **Todas** | **Somente esta** |
|---|---|---|
| Escrever texto | vale para todas que não têm texto próprio nesse lugar | vale somente aqui |
| Cor, fonte, tamanho, posição | todas sem cor ou fonte etc. próprias | somente aqui; a etiqueta ganha um ponto na folha |
| Trocar imagem ou símbolo, adicionar, mover, excluir, mostrar e ocultar objeto | todas | somente aqui (por exemplo uma estrela só em "Importante") |
| Campo da lista ({Nome}) | o marcador vale para todas | corrigir o valor dessa linha |

Se, com **Todas**, algumas etiquetas tiverem um valor próprio, elas o mantêm, e sob a seção aparece, por exemplo, "As etiquetas 4 e 7 mantêm sua própria cor · **Alterar também lá**". O link aplica a alteração também ali (uma etapa de desfazer). O aviso desaparece após alguns segundos ou na próxima troca. Com mais de três etiquetas o aviso indica apenas o número ("12 etiquetas mantêm sua própria cor"). A etiqueta a partir da qual você altera sempre acompanha a alteração e perde por isso o seu valor próprio dessa propriedade, o mesmo vale para fonte, tamanho, posição e texto. **Como as outras** desfaz tudo o que é próprio de uma etiqueta; um clique direito em um objeto com valores próprios oferece **Como em todas** somente para esse objeto.

**Padrão de "Vale para":** depende da finalidade. Em **Rótulos**, **Lombadas de pasta**, **Potes e presentes**, **Redondas e CD/DVD** e **Personalizada**, está **Somente esta**, pois ali cada etiqueta é diferente. Em **Remetente**, **Endereços**, **Crachás** e **Inventário**, está **Todas**, pois ali a diferença vem da lista. A sua escolha fica salva no documento.

**Desfazer:** uma troca de etiqueta e a alteração seguinte formam juntas uma etapa de desfazer; uma troca isolada é a etapa **Trocar de etiqueta**.

**Designs (folha mista):** todas as etiquetas de uma folha têm o mesmo tamanho, mas nem sempre o mesmo design: por exemplo, um remetente e várias caixinhas na mesma folha. A escolha **Design** abre o menu: você escolhe um design (o menu salta para a sua primeira etiqueta), cria um novo com **+ Novo design (cópia do atual)** ou **+ Novo design (vazio)** (com uma primeira etiqueta depois), renomeia com **Renomear design …** ou exclui com **Excluir design**. Só se pode excluir se nenhuma etiqueta ainda precisar do design. **Todas** vale então para as etiquetas do design da etiqueta atual. Impressão, PDF e visualização da folha misturam os designs na ordem da lista. Se você alterar o tamanho da etiqueta (**Redimensionar …** ou **Trocar folha …**), ele vale para todos os designs ao mesmo tempo, em uma etapa de desfazer.

### A lista e as folhas {#simple-labels-list}

A aba **Etiquetas** segue o fluxo **1 Folha, 2 Lista, 3 Design, 4 Imprimir**; as seções ficam uma sob a outra, e a aba rola quando o espaço não basta. Cada cabeçalho mostra à direita, discretamente, um resumo (tamanho e número por folha, linhas e arquivo, etiquetas e folhas). Os comandos ficam como ícones planos em uma linha de ferramentas cada, as escolhas como linhas com rótulo; botões com moldura existem apenas para **Impressão de teste** e **Imprimir …**. Cada comando aparece exatamente uma vez. Em "Avançado", a mesma coluna fica na janela de encaixe **Etiquetas** com barra de título (pode ser fechada, movida, também flutuante); ali as seções podem ser abertas e fechadas; veja [Etiquetas](12-dateien.md#labels-dock).

### Importar lista {#simple-labels-import}

Depois de escolher o arquivo, o diálogo **Importar lista** mostra as primeiras linhas da tabela antes de qualquer coisa ser aceita:

- **A primeira linha contém os cabeçalhos das colunas:** o TANGENTA sugere a marcação; você pode alterná-la. A visualização mostra na hora se a primeira linha é um cabeçalho ou já um endereço. O que você escolheu para uma coluna (também **(não importar)**) permanece ao alternar a marcação; o TANGENTA só reatribui as colunas que você não tocou.
- **Campo:** acima de cada coluna fica o nome do campo. Ele vem do cabeçalho; sem cabeçalho, o TANGENTA o deduz do conteúdo (quatro ou cinco dígitos viram **CEP**, o texto depois **Cidade**, texto com número da casa **Rua**, com @ **E-mail**), caso contrário a coluna se chama "Coluna A", "Coluna B" e assim por diante. Você escolhe um nome conhecido (Nome, Sobrenome, Empresa, Rua, CEP, Cidade, País …) ou digita um próprio. **(não importar)** omite a coluna.
- Os nomes viram as colunas da lista e, com isso, os marcadores na etiqueta, por exemplo {CEP}.
- Se o arquivo tiver mais colunas do que cabem na janela, role a visualização na horizontal. A janela abre larga o bastante para cerca de oito colunas (nunca mais larga que a tela) e a largura das colunas acompanha o conteúdo.
- Abaixo da visualização ficam o arquivo, em CSV o separador reconhecido e a codificação, além do número de endereços.

**Importar** aceita a lista e ajusta a etiqueta às suas colunas: um bloco de endereço inalterado é refeito a partir das colunas da lista (uma linha por coluna; nome e sobrenome ou CEP e cidade em uma linha); em um texto editado por você, os marcadores são ajustados às colunas e marcadores sem coluna são retirados da etiqueta; um aviso acima da etiqueta diz o que foi removido ou ainda falta. Tudo isso pode ser desfeito em uma única etapa. **Cancelar** deixa tudo como estava. Quem clicou em **Mais tarde** ao criar as etiquetas carrega a lista com **Importar …** na aba **Etiquetas** (em "Avançado", na janela de encaixe) ou em **Ferramentas > Etiquetas > Importar lista …**.

### Meu endereço para etiquetas de remetente {#simple-labels-address}

Na primeira etiqueta de remetente, o TANGENTA pergunta uma vez nome, rua, CEP e cidade. Com **Lembrar**, eles valem para todas as etiquetas seguintes; você pode alterá-los em **Opções > Global > Meu endereço**.

### Gerar números {#simple-labels-numbers}

**Gerar números …** cria números sequenciais na lista: prefixo (por exemplo "INV-"), de, até e dígitos.

### Os três casos frequentes {#simple-labels-cases}

**Uma folha de etiquetas de remetente:** finalidade **Remetente**, escolher a folha, **Criar**. O seu endereço já está na etiqueta: vindo de **Opções > Global > Meu endereço**, ou então do beneficiário da fatura QR; se nada estiver registrado, o TANGENTA pergunta uma vez. A mesma etiqueta fica em todas as posições da folha; a **Quantidade** define quantas vezes ela é impressa. **Imprimir** emite a folha.

**Etiquetas de destinatário a partir de uma lista de endereços:** finalidade **Endereços**, escolher a folha, **Criar**, depois **Importar …** e escolher o arquivo CSV ou Excel. A etiqueta contém as colunas como marcadores e mostra os valores da etiqueta atual; se na etiqueta já houver um endereço de exemplo da sua lista, o TANGENTA o transforma em marcadores. Com **‹ ›** acima da lista, você percorre as etiquetas. Linhas de que você não precisa, você exclui. Se a folha já tiver sido iniciada, ligue a marcação com o lápis ao lado de **Posições usadas** e clique nas posições usadas na folha. **Imprimir …** emite todas as folhas.

**Nomes para caixinhas de arquivo a partir de uma lista digitada:** finalidade **Rótulos**, escolher a folha, **Criar**. Digite os nomes na coluna **Texto** da lista, um por linha. O texto na etiqueta fica menor em nomes longos e permanece grande em nomes curtos. Para números sequenciais (por exemplo INV-001 a INV-120), há na finalidade **Inventário** o botão **Gerar números …**: prefixo, de, até e dígitos.

**Dez lombadas de pasta, cada uma diferente:** finalidade **Lombadas de pasta**, escolher a folha, **Criar**. **Vale para** já está em **Somente esta**. Digite na etiqueta 1 "Faturas" e "2027"; para o ano, escolha **Todas**, e ele vale para todas as pastas. Com `Ctrl+Enter`, você cria a próxima etiqueta e digita "Comprovantes" por cima. Assim por diante até a etiqueta 10. Em "Impostos", escolha vermelho e digite "2026" (somente esta etiqueta). **Imprimir …** emite 2 folhas (7 e 3 etiquetas); o resto fica livre.

**Potes de geleia:** finalidade **Potes e presentes**, escolher a folha. Etiqueta 1: "Morango" e a imagem de um morango. `Ctrl+Enter`, "Damasco", trocar a imagem, a cor da faixa laranja (somente esta). Com **Todas**, você coloca "Julho de 2027" na data; vale para todos os sabores. Ajuste a **Quantidade** por sabor para 6 e imprima.

**Caixinhas de arquivo:** finalidade **Rótulos**, escolher a folha. Copie os nomes das suas anotações e cole-os na lista: cada linha vira uma etiqueta. Em "Pilhas", coloque o símbolo de raio (somente esta etiqueta). Se a folha já tiver sido iniciada, clique em **4 Imprimir** no lápis ao lado de **Posições usadas**, clique nas posições usadas e termine com **Concluído**. Depois imprima.

**Baixar:** em um documento de etiquetas, **PDF para a gráfica** e **PDF para enviar** geram as folhas de etiquetas para impressão, com todas as linhas vezes a quantidade e sem as posições usadas. Imagens (PNG, JPG) e SVG continuam sendo um arquivo por etiqueta.

> **Dica:** Imprima primeiro com **Impressão de teste** em papel comum e coloque-o contra a luz sobre a folha de etiquetas. Mais sobre isso em "Avançado": [Etiquetas](12-dateien.md#labels).

## Baixar {#simple-download}

**Arquivo > Baixar …** não pergunta por formatos de arquivo, e sim pela finalidade:

| Finalidade | Resultado |
|---|---|
| **PDF para a gráfica** | formato final com sangria (valor da barra contextual; caso contrário, 3 mm), sangria em falta espelhada, predefinição Pré-impressão (CMYK); cada página é uma folha própria, com formato final (TrimBox) e sangria (BleedBox) |
| **PDF para enviar** | PDF pequeno, fontes incorporadas, texto pesquisável, [links](04-objekte.md#links) clicáveis |
| **Imagem PNG** | para tela e web, uma imagem por página |
| **Imagem JPG** | para fotos e e-mail, arquivos pequenos, uma imagem por página |
| **SVG** | gráfico vetorial para a web, um arquivo por página |

1. Escolha **Arquivo > Baixar …** e depois a finalidade.
2. Em **Páginas:**, escolha **Todas** ou **Somente** e digite as páginas, por exemplo `1-3, 5`.
3. Clique em **Baixar** e escolha a pasta e o nome do arquivo. Para a gráfica, o TANGENTA sugere "Nome – pronto-para-impressao.pdf".

Depois, a barra de status informa onde o arquivo está. As imagens de várias páginas recebem um número no nome, por exemplo `Cartaz-1.png`, `Cartaz-2.png`. Os formatos de papel são gravados como imagem com 150 dpi; os formatos de tela, exatamente com os seus pixels.

Antes de um **PDF para a gráfica**, o TANGENTA verifica as páginas escolhidas, veja [Verificar antes de imprimir](#simple-print-check); isso inclui as regras de um CI vinculado. Antes de um **PDF para enviar**, ele verifica apenas as regras do CI, como em **Compartilhar como PDF**. CMYK exige o Ghostscript; se ele estiver faltando, o PDF é gerado mesmo assim, e a barra de status indica o que falta.

> **Atenção:** Para a impressão, as fotos precisam de cerca de 300 dpi no tamanho impresso. Como encontrar fotos pequenas demais e aumentar a resolução delas é mostrado em [Aumentar a resolução de imagens para impressão](18-ablaeufe.md#workflow-upscale).

Saiba mais: [Preparar para impressão](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf), [Exportando](12-dateien.md#dlg-export).

### Verificar antes de imprimir {#simple-print-check}

Antes de gerar um **PDF para a gráfica**, o TANGENTA verifica as páginas escolhidas quanto aos erros de impressão mais comuns. Se não encontrar nada, baixa o arquivo imediatamente. Caso contrário, mostra a lista **Verificar antes de imprimir**:

- Cada item indica o problema, a página e o que fazer.
- **Ir para** mostra a página e seleciona o objeto. Nesse caso, o download não acontece; corrija o objeto e depois clique de novo em **Baixar**.
- **Corrigir** resolve o problema com um clique, quando possível; depois, o TANGENTA verifica de novo. Cada **Corrigir** é uma etapa de desfazer.
- **Baixar mesmo assim** gera o PDF como está; **Cancelar** não gera nada.

Você também abre a lista sem baixar: **Verificar antes de imprimir …** no painel suspenso de **Arquivo > Baixar …**, em **PDF para a gráfica**, ou **Arquivo > Verificar antes de imprimir …**. Ali, **Baixar PDF para a gráfica …** baixa em seguida, sem nova verificação.

| O que é verificado | Por quê | **Corrigir** |
|---|---|---|
| Texto, código QR, código de barras, tabela ou gráfico na [margem de segurança](#simple-guides) (4 mm do corte) | a gráfica corta com precisão de cerca de 1 mm; o que fica tão perto da borda parece torto ou é cortado | move para a área segura, se couber |
| Texto que ultrapassa a borda da página | uma parte se perde no corte | move o texto para a área segura |
| Formas e imagens pequenas rente à borda | como no texto | move para dentro |
| Áreas, fotos e molduras que chegam à borda, mas não totalmente à sangria, ou que terminam pouco antes dela | depois do corte fica um filete branco, ou a sangria espelhada fica visível | estende até a borda da sangria: áreas esticadas; fotos, molduras e grupos ampliados proporcionalmente |
| Imagens abaixo de 300 dpi no tamanho impresso | ficam borradas na impressão | abre [Aumentar resolução com IA](08-bitmaps.md#dlg-ai-upscale) para essa imagem (se quiser, para todas as imagens) |
| Molduras de foto vazias ("Arraste uma foto para cá") e células de imagem vazias de tabelas | ficam vazias na impressão | remove a moldura de foto vazia |
| Texto de exemplo dos layouts e da aba **Texto**, por exemplo "Título", "Seu texto aqui …" ou "Lorem ipsum" | iria assim para a impressão | exclui o texto de exemplo |
| Fonte abaixo de 6 pt | quase ilegível na impressão | aumenta os trechos pequenos para 6 pt |
| Contraste fraco entre o texto e o fundo (abaixo de 3 : 1) | impresso, o texto parece ainda mais pálido | deixa o texto preto ou branco, o que for mais legível |
| Cores e fontes que não pertencem ao CI vinculado | a identidade visual não confere | – (escolha uma cor da marca ou uma fonte na aba [Marca](#simple-marke)) |
| Outros itens da verificação prévia do PDF: fontes ausentes, fatura QR inválida, linhas finas, cores RGB … | veja [PDF](12-dateien.md#dlg-pdf) | – |

Os itens vermelhos são erros, os laranja são avisos. Itens com um **i** azul são observações e não impedem o download. Por exemplo, em uma área de cor única que chega exatamente até a borda, o TANGENTA completa a sangria por espelhamento ao baixar; isso não se nota.

> **Dica:** Marque, no topo da lista, a opção **Mostrar a margem de segurança na página**. Assim você vê, já ao criar, a linha dentro da qual devem ficar o texto e os elementos importantes.

## Margem de segurança, linhas-guia e colunas {#simple-guides}

No menu **Exibir** da perspectiva "Simples" há três ajudas para alinhar com precisão. Elas aparecem só na tela, nunca na impressão, no PDF ou em imagens.

| Comando | Efeito |
|---|---|
| **Mostrar margem de segurança** | uma linha tracejada laranja 4 mm para dentro da borda da página. Texto, logotipos e tudo o que é importante devem ficar dentro dessa linha; o que passar dela pode ser cortado no refile. Um segundo clique a oculta |
| **Linhas-guia** | mostra e oculta as linhas-guia |
| **Colunas e margens …** | cria linhas-guia para uma margem em toda a volta e colunas de largura igual, veja [Colunas e margens](#simple-columns) |

A linha tracejada vermelha fora da página é a sangria: até ali devem ir as fotos e as áreas sangradas. Você a define na [barra contextual](#simple-context), em **Sangria:**.

### Colunas e margens {#simple-columns}

1. Escolha **Exibir > Colunas e margens …**.
2. Ajuste **Margem:**, **Colunas:** e **Espaço entre as colunas:**. A visualização à direita mostra a página com as colunas.
3. Com **Em todas as páginas**, as linhas vão para cada página; caso contrário, só para a atual.
4. Clique em **Criar linhas-guia**.

As linhas aparecem na cor padrão das opções (verde). Um novo **Criar linhas-guia** as substitui, e **Remover colunas e margens** as remove; as linhas-guia que você mesmo arrastou permanecem. As duas ações são uma etapa de desfazer. Mais possibilidades (grade, linhas individuais, cores) são oferecidas pelas [Linhas-guia](11-seiten-ebenen.md#guides) em "Avançado".

## Dicas na primeira vez {#simple-hinweise}

Na primeira vez que você trabalha na perspectiva "Simples", o TANGENTA mostra três dicas curtas com uma seta:

1. **Tudo para inserir** aponta para a barra lateral.
2. **Editar** aponta para a barra contextual.
3. **Pronto?** aponta para a barra de menus e cita **Arquivo > Baixar …**.

**Avançar** leva à próxima dica, **Concluído** fecha a última, **Pular** fecha todas. As dicas só aparecem quando um documento está aberto, nunca sobre a página inicial e nunca junto com a pergunta sobre a perspectiva. Elas não bloqueiam nada: você pode continuar trabalhando ao lado delas.

O TANGENTA mostra as dicas somente uma vez. **Ajuda > Mostrar dicas novamente** (somente na perspectiva "Simples") as mostra mais uma vez.

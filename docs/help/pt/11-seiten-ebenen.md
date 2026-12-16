# Páginas, camadas e guias

Um documento pode ter muitas páginas, além de uma página mestre para tudo o que deve aparecer em todas as páginas. Este capítulo mostra como adicionar, organizar e redimensionar páginas, como trabalhar com camadas e com o Gerenciador de objetos, e como linhas-guia, grades e réguas ajudam você a posicionar objetos com precisão.

## Páginas {#pages}

### Alternando entre páginas

- Clique na aba de uma página na parte inferior da janela do documento.
- Pressione `Page Up` / `Page Down` ou escolha **Layout > Página anterior** / **Layout > Próxima página**.
- Dê um clique duplo em uma miniatura na janela de encaixe [Páginas](#docker-pages).

### Inserindo, excluindo e organizando páginas

Você encontra os comandos de página no menu **Layout**, no menu de contexto de uma aba de página (clique com o botão direito) e na janela de encaixe **Páginas**:

| Comando | Efeito |
|---|---|
| **Inserir página** | abre o diálogo **Inserir páginas**: **Número de páginas:**, **Inserir:** **Antes** ou **Depois**, em relação a **Página:** |
| **Inserir página antes** / **Inserir página depois** | uma página vazia diretamente ao lado da atual (menu de contexto) |
| **Duplicar página …** | copia a página; você escolhe **Antes da página selecionada** ou **Depois da página selecionada** e **Copiar somente as camadas** (página vazia com as mesmas camadas) ou **Copiar camadas e conteúdo** |
| **Renomear página …** | um **Nome da página:** próprio; se o campo continuar como "Página n", a página mantém seu nome automático |
| **Mover página …** | move a página para uma **Nova posição:** |
| **Excluir página** | remove a página atual, incluindo seu conteúdo |
| **Alternar orientação da página** | alterna entre retrato e paisagem |

A maneira mais rápida de reordenar páginas é arrastar uma aba de página para uma nova posição.

### Inserir páginas {#dlg-insert-pages}

**Layout > Inserir página** (também **Inserir páginas …** no menu de contexto de uma aba de página ou na janela de encaixe Páginas):

| Campo | Efeito | Padrão |
|---|---|---|
| **Número de páginas:** | quantas páginas vazias (1 a 999) | 1 |
| **Inserir:** | **Antes** ou **Depois** | Depois |
| **Página:** | antes ou depois de qual página | a atual |

Em um documento multilíngue, as novas páginas são criadas em todos os idiomas.

### Duplicar página {#dlg-duplicate-page}

**Layout > Duplicar página …** copia a página atual:

| Campo | Efeito | Padrão |
|---|---|---|
| **Inserir nova página:** | **Antes da página selecionada** ou **Depois da página selecionada** | Depois |
| **Copiar somente as camadas** | uma página vazia com as mesmas camadas | |
| **Copiar camadas e conteúdo** | uma cópia completa com todos os objetos | ativado |

### Mover página {#dlg-move-page}

**Layout > Mover página …** coloca uma página em outra posição:

| Campo | Efeito | Padrão |
|---|---|---|
| **Página:** | qual página (número) | a atual |
| **Nova posição:** | para qual posição ela vai; as demais avançam ou recuam | a atual |

É mais rápido arrastar a aba de página ou a miniatura na janela de encaixe Páginas para a nova posição.

> **Dica:** Se você excluiu uma página por engano, **Editar > Desfazer** a traz de volta.

### Tamanho da página

Quando nada está selecionado, a barra de propriedades da ferramenta Seleção mostra as configurações da página:

| Campo | Efeito |
|---|---|
| **Tamanho do papel** | um tamanho padrão como A4, ou **Personalizado** |
| **Largura da página**, **Altura da página** | dimensões personalizadas; a página cresce ou diminui igualmente em todos os lados e o conteúdo fica no centro |
| **Retrato**, **Paisagem** | orientação |
| **Todas as páginas** / **Página atual** | se o tamanho vale para todas as páginas ou apenas para a atual |
| **Unidades:** | unidade de medida das réguas e de todos os campos numéricos |
| **Distância de deslocamento (teclas de seta)** | quanto um toque em uma tecla de seta move um objeto |
| **Distância de duplicação horizontal** / **Distância de duplicação vertical** | deslocamento ao duplicar |

Para mais opções, vá em **Ferramentas > Opções … > Documento > Tamanho da página** (`Ctrl+J`), incluindo **Aplicar o tamanho somente à página atual**, **Mostrar borda da página** e **Sangria:**.

Na exibição de várias páginas, você também pode redimensionar uma página com o mouse (veja abaixo).

[Vídeo: Gerenciando várias páginas – janela de encaixe Páginas e exibição de várias páginas](https://www.youtube.com/watch?v=snarzYb2rqY)

## Janela de encaixe Páginas {#docker-pages}

A janela de encaixe **Páginas** (**Janela > Janelas de encaixe > Páginas**) mostra todas as páginas como miniaturas.

- **Pesquisar**: filtra as páginas pelo nome.
- **Adicionar página**: insere uma página vazia depois da página atual.
- **Excluir página**: exclui a página atual.
- **Exibição de várias páginas**: ativa e desativa a exibição de várias páginas.
- **Configurações da exibição de várias páginas** (ícone de engrenagem): **Disposição:** **Grade**, **Horizontal** ou **Vertical**, além de **Colunas:** e **Espaçamento:**.
- **Opções**: todos os comandos de página como menu.
- Na parte inferior, escolha **Exibição em lista** ou **Exibição em grade** e use o controle deslizante para definir o **Tamanho das miniaturas**.

Arraste uma miniatura para outra posição para mover a página; uma linha azul mostra o ponto de inserção. Dê um clique duplo em uma miniatura para exibir a página.

![Janela de encaixe Páginas na exibição em grade com seis miniaturas](img/docker-pages.png)

## Exibição de várias páginas

**Exibir > Exibição de várias páginas** mostra todas as páginas lado a lado; todas continuam editáveis. **Exibir > Ajustar a todas as páginas** aplica um zoom que deixa todas as páginas visíveis.

- Clique dentro de uma página para torná-la a página atual.
- Arraste objetos de uma página para outra.
- Clique no nome de uma página para selecionar a página; clique nele com o botão direito para mostrar os comandos de página.
- Quando uma página está selecionada, arraste as alças dela para aumentá-la ou diminuí-la. Mantenha `Shift` pressionado para mantê-la centralizada.

Você define a disposição na janela de encaixe **Páginas**, no ícone de engrenagem.

<!-- Image: Multi-page view with four pages in a grid, one page selected -->

## Visualização de livro {#book-view}

> **Procedimentos:** Passo a passo em [Livros e documentos longos](18-ablaeufe.md#workflow-book) e [Livreto com grampeamento a cavalo](18-ablaeufe.md#workflow-booklet).

**Exibir > Visualização de livro** mostra o documento como um livreto sobre a mesa à sua frente. No início, você vê apenas a capa; a borda à direita mostra as páginas que ainda vêm. Depois disso, há sempre duas páginas abertas lado a lado: 2 e 3, 4 e 5 … A última página (contracapa) fica sozinha à esquerda.

- **Virar as páginas:** clique na orelha no canto inferior direito; ela se levanta quando o mouse está sobre ela. A folha gira em torno da lombada e, em seguida, a próxima página dupla fica à sua frente. A orelha no canto inferior esquerdo volta as páginas. `Page Down` e `Page Up` também viram as páginas.
- **Criar o layout:** as duas páginas da página dupla podem ser editadas; um clique na outra página atua ali imediatamente. Objetos podem atravessar a lombada (o meio), por exemplo uma imagem sobre as duas páginas: ela aparece nas duas páginas, também no PDF e na impressão.
- **Lombada:** a sombra no meio e as bordas das páginas são mostradas apenas na tela.
- **Outras visualizações:** um objeto pertence à página em que você o criou. Se você desativar a visualização de livro, o documento continua sendo um livro: o que atravessa a lombada também é mostrado na página vizinha, e o PDF e a impressão o reproduzem nas duas páginas – cada página individual com sua parte, cortada na lombada. Você edita o objeto na própria página dele. Você pode desativar isso em **Ferramentas > Opções … > Documento > Layout** (com a visualização de livro desativada) com **Livro: imprimir nas duas páginas os objetos que atravessam a lombada**.
- **Texto sobre a lombada:** uma manchete pode passar pelas duas páginas; deixe um pequeno espaço no meio para que nenhuma letra desapareça na dobra.
- **Idiomas:** as abas de idioma alternam o idioma do livro inteiro; **Lado a lado** coloca a página dupla do segundo idioma embaixo (veja [Documentos multilíngues](#languages)).

Para criar um novo livro, use **Novo documento …** na página inicial ou **Arquivo > Novo** com a visualização **Visualização de livro (livro, livreto)**. Se **Arquivo > Novo** criar um documento imediatamente sem perguntar, ative "Mostrar a caixa de diálogo 'Novo documento'" em **Ferramentas > Opções … > Área de trabalho > Geral**. Para livretos grampeados, escolha um número de páginas divisível por 4. A visualização de livro é salva com o documento.

## Página mestre

A página mestre contém tudo o que deve aparecer em **todas** as páginas, como um logotipo, um cabeçalho, um fundo ou uma borda de página.

- **Organizar > Mover para a página mestre** move os objetos selecionados para a página mestre. Eles passam então a aparecer em todas as páginas.
- **Organizar > Mover para a página atual** os move de volta para a página atual.

Quando um objeto da página mestre está selecionado, a barra de status mostra o sufixo "(página mestre)". No [Gerenciador de objetos](#docker-objects), a página mestre fica no topo.

Uma página deste ou de outro documento também pode ser colocada como objeto vinculado em outra página, por exemplo um anúncio em uma revista ou um folheto reduzido em uma visão geral: veja [Colocar página](12-dateien.md#dlg-place-page).

## Documentos multilíngues {#languages}

> **Procedimento:** Passo a passo em [Documentos multilíngues](18-ablaeufe.md#workflow-languages).

Um documento pode existir em vários idiomas, por exemplo um folheto em alemão, inglês e francês. Cada página existe então em cada idioma como uma página própria: textos, imagens e layout podem ser alterados livremente por idioma, e a estrutura de páginas permanece compartilhada.

### Adicionando um idioma {#dlg-new-language}

1. Escolha **Layout > Idiomas > Novo idioma …** (ou "+" na barra de idiomas). A caixa de diálogo **Novo idioma** explica no alto: cada página é criada como cópia no novo idioma; depois é possível alterar livremente textos, imagens e disposição por idioma, e as novas páginas existem automaticamente em todos os idiomas.
2. **Idioma do documento:** Na primeira vez, escolha o idioma em que o documento está escrito (por exemplo "Deutsch (Schweiz)"); depois, ele só é exibido. **Novo idioma:** escolha o idioma de destino; a lista sugere um idioma que ainda não existe no documento.
3. Com **Traduzir agora todas as páginas com IA**, o TANGENTA traduz todas as páginas usando o acesso à IA de **Ferramentas > Opções > Global > IA** (veja [IA](09-ki.md)). Sem essa opção, cada página é criada como cópia; você traduz depois página por página ou à mão.

### Alternando idiomas

- **Barra de idiomas acima da régua:** uma aba por idioma. O ponto na aba mostra o estado da página atual: verde traduzida, cinza ainda não traduzida (cópia do original), laranja desatualizada. "+" adiciona outro idioma.
- **Seletor rápido ao lado das abas de página:** o código do idioma ativo, por exemplo "EN"; um clique mostra todos os idiomas e os comandos.
- A página continua a mesma quando você alterna. Em um idioma traduzido, as abas de página trazem o mesmo ponto colorido.

### Traduzindo

- **Traduzir página** (à direita da barra de idiomas) traduz a página atual a partir do original. A formatação dentro de um parágrafo (negrito, itálico, cor) é mantida, assim como os números de página; células de tabela com texto também são traduzidas.
- **Traduzir todas as páginas** (menu "⋯" ou **Layout > Idiomas**) percorre todas as páginas que não estão traduzidas ou estão desatualizadas. Enquanto isso, você pode continuar trabalhando; **Cancelar** interrompe.
- Se depois você alterar a página original, a tradução é marcada como **desatualizada**. Na visualização traduzida, cada ponto alterado fica **emoldurado**: laranja "texto alterado" ou "alterado" (posição, tamanho, formato, imagem), verde tracejado "novo no original", vermelho tracejado "eliminado no original". Aponte o mouse para uma moldura para ver a comparação palavra por palavra: palavras removidas em vermelho e riscadas, palavras novas em verde.
- **Traduzir alterações** assume do original apenas esses pontos e traduz somente os textos alterados e novos. Todo o resto da página, inclusive suas próprias correções, permanece. Um único Desfazer reverte as duas coisas.
- **Traduzir de novo a página inteira** (menu "⋯") substitui a página por uma nova tradução do original. Em documentos de versões mais antigas, que ainda não memorizavam o estado no momento da tradução, o botão se chama **Traduzir novamente** e faz isso.
- **Copiar novamente a página do original** redefine a página para o original sem traduzir.

Cada uma dessas etapas pode ser desfeita com `Ctrl+Z`.

### Idiomas lado a lado {#languages-compare}

**Lado a lado** na barra de idiomas mostra a mesma página em um segundo idioma ao lado; a seta escolhe o idioma. Com **Páginas lado a lado**, a página dupla do segundo idioma fica embaixo, linha por linha. Um clique no segundo idioma alterna para ele.

### O que vale por idioma

- **Páginas:** páginas novas, excluídas, movidas e duplicadas valem para todos os idiomas. O tamanho da página é o mesmo em todos os idiomas.
- **Quadros de texto vinculados** fluem pela mesma cadeia em cada idioma separadamente; o excesso de texto aparece apenas no idioma afetado.
- A **Hifenização** segue o idioma da página (alemão, inglês, francês, italiano, espanhol, português).
- A **Verificação ortográfica** alterna com o idioma exibido (dicionários para alemão, inglês, francês, italiano, espanhol e português estão incluídos).
- **Página mestre:** é compartilhada por todos os idiomas.
- **Compartilhar como PDF** pergunta, em documentos multilíngues: **Todos os idiomas (um PDF cada)** grava, por exemplo, `brochure-de-CH.pdf` e `brochure-en-US.pdf`. A impressão e a exportação usam o idioma exibido.
- **Remover idioma** (menu "⋯") exclui um idioma com todas as suas páginas; o idioma original sempre permanece.

## Camadas {#layers}

Cada página contém objetos em camadas. Em um documento novo, cada página tem a camada "Camada 1", e a página mestre tem a camada "Camada mestre 1". Arquivos de outros programas, como arquivos CDR, trazem suas próprias camadas.

Você gerencia as camadas no [Gerenciador de objetos](#docker-objects):

- **Camada ativa**: clique no nome de uma camada para torná-la a camada ativa (em negrito). Os novos objetos vão para essa camada.
- **Nova camada** cria uma camada acima da ativa; **Nova camada mestre (em todas as páginas)** cria uma camada da página mestre cujo conteúdo aparece em todas as páginas.
- **Renomear**: dê um clique duplo no nome. Isso também funciona para objetos.
- Os três ícones à direita alternam a camada entre **visível/oculta**, **impressa/não impressa** e **bloqueada/editável**. Objetos em camadas ocultas ou bloqueadas não podem ser selecionados; camadas não imprimíveis são deixadas de fora na impressão e na exportação.
- **Subir camada** / **Descer camada** alteram a ordem das camadas.
- **Mover a seleção para a camada ativa** coloca os objetos selecionados na camada ativa (ou na camada clicada).
- **Excluir camada** remove a camada junto com seu conteúdo. A última camada de uma página permanece.

Os mesmos comandos estão disponíveis no menu de contexto (clique com o botão direito) do Gerenciador de objetos.

Dentro de uma camada, você organiza os objetos com **Organizar > Ordem**:

| Comando | Atalho |
|---|---|
| **Para a frente da página** | `Ctrl+Home` |
| **Para trás da página** | `Ctrl+End` |
| **Para a frente da camada** | `Shift+Page Up` |
| **Para trás da camada** | `Shift+Page Down` |
| **Avançar um** | `Ctrl+Page Up` |
| **Recuar um** | `Ctrl+Page Down` |

## Gerenciador de objetos {#docker-objects}

O **Gerenciador de objetos** (**Janela > Janelas de encaixe > Gerenciador de objetos**) mostra a estrutura do documento como uma árvore: a **Página mestre** no topo, depois as páginas, as camadas dentro de cada página e os objetos dentro das camadas. O objeto mais à frente fica sempre no topo.

- A página atual é mostrada em negrito e expandida.
- Grupos podem ser expandidos ("Grupo de 3 objetos").
- Objetos com nome próprio aparecem com esse nome. Você atribui o nome na janela de encaixe [Propriedades do objeto](05-fuellung-kontur.md#docker-properties).
- Camadas ocultas aparecem acinzentadas, e a camada ativa em negrito.
- A barra acima da árvore contém os comandos para [camadas](#layers):

| Botão | Efeito |
|---|---|
| **Nova camada** | cria uma nova camada acima da camada ativa |
| **Nova camada mestre (em todas as páginas)** | cria uma camada da página mestre; o conteúdo dela aparece em todas as páginas |
| **Excluir camada** | remove a camada com o seu conteúdo (a última camada de uma página permanece) |
| **Subir camada**, **Descer camada** | alteram a ordem das camadas |
| **Mover a seleção para a camada ativa** | coloca os objetos selecionados na camada ativa |

À direita de cada camada, três símbolos alternam entre **Visível**/**Oculto**, **É impresso e exportado**/**Não é impresso** e **Editável**/**Bloqueado**. Um clique no nome torna uma camada a camada ativa (os novos objetos vão para ela); um clique duplo renomeia camadas e objetos.

Clique em uma entrada para selecionar o objeto; use `Ctrl`+clique ou `Shift`+clique para selecionar vários. Se o objeto estiver em outra página, o TANGENTA muda para essa página. Inversamente, o Gerenciador de objetos sempre destaca o que você seleciona na área de desenho – útil para encontrar um objeto escondido.

![Gerenciador de objetos com página mestre, duas páginas e um grupo expandido](img/docker-objects.png)

## Números de página {#page-numbers}

**Layout > Inserir número de página** adiciona números de página numerados automaticamente:

- **Em todas as páginas** coloca o número de página na parte inferior central, na camada mestre "Números de página". Cada página mostra seu próprio número.
- **Na camada ativa** o coloca apenas na página atual.
- **Número de página como campo de texto** e **Total de páginas como campo de texto** inserem um campo no cursor enquanto você edita um texto, por exemplo "Página # de #".

Durante a edição, um campo aparece como "#"; caso contrário, mostra o número de página. Os campos podem ser formatados como qualquer outro texto e ficam corretos na impressão, na exportação e na exibição de várias páginas.

## Variáveis de texto {#text-variables}

**Texto > Inserir** (ou **clique com o botão direito > Inserir** enquanto você digita) insere uma variável cujo valor o TANGENTA preenche por página: no
cursor enquanto você digita, caso contrário no fim do texto selecionado; sem nada selecionado, número de página, "Página x de y",
data, nome do arquivo e cabeçalho criam um novo texto na parte inferior central da página. **Número de página em todas as páginas** e
**Índice …** também estão aqui:

| Variável | Valor |
|---|---|
| **«Página x de y»** | insere "Página # de #" com os dois campos de número de página |
| **Cabeçalho (parágrafo de um estilo)** | o texto do primeiro ou do último parágrafo da página com o estilo de parágrafo escolhido, p. ex. o título do capítulo. Se a página não tiver nenhum, é usado o último anterior a ela. |
| **Data (hoje)** | a data de hoje ao exibir, imprimir e exportar |
| **Nome do arquivo** | o nome do arquivo sem a extensão |
| **Nota de rodapé …** | uma nota de rodapé: um número sobrescrito no texto (numerado ao longo de todo o documento) e, na parte inferior do quadro de texto de parágrafo, um fio curto e o texto da nota em tamanho menor; o texto acima sobe de acordo. Para alterá-la, exclua a nota de rodapé e insira-a novamente. |
| **Referência cruzada …** | uma referência a um parágrafo com um estilo de parágrafo (p. ex. um título), veja [Referência cruzada](#dlg-cross-reference) |

Durante a edição, uma variável aparece como etiqueta, p. ex. "‹Cabeçalho: Título 1›"; caso contrário, aparece seu valor. Um cabeçalho
normalmente pertence à página mestre (cabeçalho de página): cada página mostra então o capítulo em que está, e ele acompanha imediatamente quando
você altera um título. Ao contrário dos campos de data nos modelos ([DD], [MMM] …), que são preenchidos uma única vez quando o modelo é
aberto, as variáveis de texto permanecem dinâmicas. Elas são mantidas quando uma página é traduzida.

### Referência cruzada {#dlg-cross-reference}

**Texto > Inserir > Referência cruzada …** (ao digitar, também no menu de contexto) insere no cursor uma referência a outro parágrafo. A caixa de diálogo **Referência cruzada** lista os destinos possíveis: todos os parágrafos com um estilo de parágrafo, como títulos, cada um no formato "p. 3 · Título 1 · Como chegar" (página, estilo, texto).

| Campo | Efeito |
|---|---|
| Lista | o destino; um clique duplo o adota imediatamente |
| **Forma:** | **ver página 12**, **Número de página: 12** (só o número), **Texto do destino** ou **«Texto», página 12** |

A página e o texto permanecem atualizados mesmo que o destino seja movido ou renomeado; se o destino estiver faltando, aparece "??". Se não houver nenhum parágrafo com estilo de parágrafo, **OK** fica cinza: crie primeiro títulos com um [estilo de parágrafo](06-text.md#docker-styles).

## Índice {#toc}

**Layout > Índice …** cria um índice a partir de todos os parágrafos com determinados estilos de parágrafo
(Janela > Janelas de encaixe > Estilos), p. ex. "Título 1" e "Título 2":

1. No diálogo, marque os estilos de parágrafo e escolha para cada um o nível em **Nível** (o nível 2 e os mais profundos ficam recuados, o nível 1
   em negrito). Estilos com "Heading", "Título" ou "Capítulo" no nome já vêm sugeridos.
2. **Título:** título do índice (vazio = nenhum).
3. **Caractere de preenchimento:** pontos, linha, traços ou nada entre a entrada e o número de página; **Números de página alinhados à direita** coloca o número
   de página na margem direita.

O índice é criado como texto de parágrafo na página atual e pode ser movido, redimensionado, vinculado e formatado como qualquer
texto. **Os números de página se mantêm atualizados sozinhos**, mesmo quando páginas são adicionadas. Se você alterar o texto de um
título, **Layout > Atualizar índices** busca as novas entradas. Com um índice selecionado, **Layout > Índice …** abre as configurações dele para alteração.

## Linhas-guia {#guides}

Linhas-guia são linhas que você usa para alinhar objetos. Elas não são impressas nem exportadas.

### Criando e alterando linhas-guia

1. Mostre as réguas (**Exibir > Réguas**).
2. Arraste uma linha-guia horizontal da régua superior ou uma linha-guia vertical da régua esquerda para a página.

- **Mover**: clique na linha-guia e arraste-a.
- **Excluir**: arraste-a de volta para a régua ou selecione-a e pressione `Del`.
- **Girar**: clique duas vezes na linha-guia. Alças de rotação aparecem nas extremidades; você pode mover livremente o centro de rotação ⊙, até mesmo para fora da linha.

Quando uma linha-guia está selecionada, a barra de propriedades mostra:

| Campo | Efeito |
|---|---|
| **Ponto de ancoragem x** / **Ponto de ancoragem y** | posição da linha-guia |
| **Ângulo da linha-guia (sentido anti-horário)** | linhas-guia inclinadas |
| **Tornar horizontal** / **Tornar vertical** | define o ângulo como 0° ou 90° |
| **Linha-guia em todas as páginas** / **Linha-guia só nesta página** | se a linha-guia vale para todas as páginas (padrão) ou apenas para a atual |

### Exibição e ajuste

- **Exibir > Linhas-guia** mostra e oculta as linhas-guia.
- **Exibir > Ajustar a > Linhas-guia** faz os objetos se ajustarem às linhas-guia quando você os move.
- **Exibir > Ajustar a > Guias dinâmicas** (`Alt+Shift+D`) mostra linhas-guia temporárias derivadas dos pontos de outros objetos enquanto você desenha e move.
- **Exibir > Ajustar a > Guias de alinhamento** (`Alt+Shift+A`) mostra linhas assim que as bordas ou os centros de dois objetos se alinham.

### Inserindo linhas-guia com precisão

Em **Ferramentas > Opções … > Documento > Linhas-guia**, você cria linhas-guia com números:

- **Horizontal** e **Vertical**: digite uma posição e clique em **Adicionar**; **Mover** ou **Excluir** as entradas selecionadas, ou **Excluir tudo**. **Somente nesta página** restringe uma nova linha-guia à página atual.
- **Linhas-guia**: linhas-guia inclinadas com um ponto e um **Ângulo:**.
- **Predefinições**: conjuntos prontos como **Margens de um centímetro**, **Área de sangria**, **Bordas da página**, **Área imprimível**, **Boletim de três colunas** ou **Grade básica**. Em **Predefinições do usuário**, você mesmo define **Margens:**, **Colunas:**, **Largura da medianiz:** e a grade. **Aplicar predefinição** cria as linhas-guia.

Na página **Linhas-guia** de nível superior, você define **Mostrar linhas-guia**, **Ajustar às linhas-guia** e as cores.

<!-- Image: Page with guidelines from the "Three-column newsletter" preset -->

[Vídeo: Criando a capa de um livro com uma forma de gota – Preenchimento inteligente e linhas-guia](https://www.youtube.com/watch?v=mnA88k2pVYM)

## Grade {#grid}

A grade do documento é uma grade regular sobre a página.

- **Exibir > Grade** a mostra e oculta.
- **Exibir > Ajustar a > Grade** (`Ctrl+Y`) faz os objetos se ajustarem à grade.

Configurações em **Ferramentas > Opções … > Documento > Grade**:

| Configuração | Efeito |
|---|---|
| **Especificar:** | **Linhas de grade por milímetro** ou **Espaçamento em milímetros** |
| **Horizontal:** / **Vertical:** | densidade ou espaçamento nas duas direções |
| **Ajustar à grade**, **Mostrar grade** | igual ao menu **Exibir** |
| **Como linhas** / **Como pontos** | como a grade é exibida |

Na mesma página, você define a [grade de linha de base](06-text.md#baseline-grid) para o texto de parágrafo e a **Grade de pixels**. A grade de pixels só aparece a partir de 800% de ampliação; **Ajustar aos pixels** faz os objetos se ajustarem a pixels inteiros.

## Réguas {#rulers}

**Exibir > Réguas** mostra e oculta as réguas na parte superior e à esquerda. Elas mostram as medidas na unidade do documento e a posição do mouse.

- **Mover a origem**: arraste do canto entre as duas réguas para a área de desenho. A origem passa a ficar ali.
- **Opções da régua**: dê um clique duplo no canto entre as réguas.
- **Alterar a unidade**: sem nada selecionado, escolha a unidade na barra de propriedades em **Unidades:**. Você também pode digitar outra unidade nos campos numéricos, como `10 pt` ou `3 cm`; o TANGENTA faz a conversão.

Em **Ferramentas > Opções … > Documento > Réguas**:

| Configuração | Efeito |
|---|---|
| **Distância de deslocamento:** | movimento a cada toque em uma tecla de seta |
| **Superdeslocamento (Shift): ×** / **Microdeslocamento (Ctrl): ÷** | fator para as teclas de seta com `Shift` ou `Ctrl` |
| **Unidades** – **Horizontal:** / **Vertical:** | unidades de medida das réguas |
| **Origem** – **Horizontal:** / **Vertical:** | posição da origem |
| **Divisões da escala por unidade:** | marcas de divisão nas réguas |
| **Mostrar réguas** | igual a **Exibir > Réguas** |
| **Escala do desenho** – **1 mm na página equivale a (mm):** | para desenhos em escala: com 100, as réguas e a barra de status mostram as dimensões reais para 1:100 |

Ao editar texto de parágrafo, você define tabulações na régua superior; veja [Texto](06-text.md).

### Calibrar as réguas {#dlg-calibrate-rulers}

Para que o zoom de 100 % corresponda ao tamanho real, compare uma vez a régua da tela com uma régua de verdade: **Ferramentas > Opções … > Área de trabalho > Caixa de ferramentas > Zoom/Panorâmica**, botão **Calibrar réguas …**. Encoste uma régua na tela e ajuste o tamanho em porcentagem até que os centímetros da régua desenhada coincidam com os da régua real. **OK** aplica o valor; ele vale para todos os documentos.

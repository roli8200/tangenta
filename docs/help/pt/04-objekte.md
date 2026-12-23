# Editar objetos

Este capítulo mostra como selecionar, mover, dimensionar, girar e ordenar objetos, como alinhá-los, agrupá-los e combiná-los em novas formas e como editar curvas nó a nó.

## Selecionar

A maioria dos comandos age sobre a seleção. Você seleciona com a ferramenta [Seleção](03-werkzeuge.md#tool-pick).

| Ação | Efeito |
|---|---|
| clicar em um objeto | seleciona-o |
| `Shift`+clique | adiciona um objeto à seleção ou o remove dela |
| arrastar em uma área vazia | moldura de seleção: seleciona os objetos que ficam completamente dentro dela |
| `Shift`+arrastar em uma área vazia | adiciona à seleção com a moldura |
| `Ctrl+A` | **Editar > Selecionar tudo > Selecionar tudo** |
| `Esc` ou clique em uma área vazia | limpa a seleção |

Em **Editar > Selecionar tudo**, há também **Texto** (todos os objetos de texto) e **Nós** (todos os nós da curva que está sendo editada com Forma). **Editar > Pesquisar e substituir > Pesquisar objetos …** seleciona objetos pelas suas propriedades.

A barra de status mostra o que está selecionado. Objetos bloqueados mostram pequenos cadeados em vez de alças.

### Pesquisar objetos {#dlg-find-objects}

**Editar > Pesquisar e substituir > Pesquisar objetos …** seleciona todos os objetos da página que correspondem aos critérios:

| Campo | Efeito |
|---|---|
| **Tipo:** | **Todos os tipos**, **Retângulos**, **Elipses**, **Polígonos e estrelas**, **Curvas**, **Texto**, **Imagens**, **Grupos**, **Tabelas** ou **Clones e símbolos** |
| **O nome contém:** | somente objetos cujo nome (Gerenciador de objetos) contém esse texto; maiúsculas e minúsculas não fazem diferença |
| **Mesmo preenchimento do objeto selecionado** | somente objetos com exatamente o mesmo preenchimento do primeiro objeto selecionado |
| **Mesmo contorno do objeto selecionado** | o mesmo para cor e largura do contorno |

**Selecionar** substitui a seleção pelos objetos encontrados; a barra de status informa quantos objetos foram encontrados. Para as duas condições "Mesmo …", selecione antes um objeto de referência.

## Transformar

<!-- Image: selection in scale mode and in rotate/skew mode -->

### Mover

- Arraste o objeto. `Ctrl` restringe o movimento à horizontal ou à vertical.
- Enquanto você arrasta, o original fica no lugar e a nova posição aparece como um contorno azul. Um passo de desfazer só é criado quando você solta.
- Ao mover, a seleção se ajusta a nós, centros, bordas, linhas-guia e à página (veja [Ajuste](#snapping)).
- Digite valores exatos em **Posição x (centro)** e **Posição y (centro)** na barra de propriedades.

### Deslocar com as teclas de seta

| Tecla | Efeito |
|---|---|
| tecla de seta | desloca pela distância de deslocamento da página (padrão 0,1 mm) |
| `Shift`+tecla de seta | superdeslocamento: um múltiplo da distância |
| `Ctrl`+tecla de seta | microdeslocamento: uma fração da distância |

Defina a distância na barra de propriedades quando nada estiver selecionado: **Distância de deslocamento (teclas de seta)**. Defina os fatores de superdeslocamento e microdeslocamento (padrão ×2 e ÷2) em **Ferramentas > Opções …**, página **Réguas**, em **Superdeslocamento (Shift)** e **Microdeslocamento (Ctrl)**. As teclas de seta só funcionam quando a área de desenho tem o foco.

### Dimensionar e esticar

- Arraste uma **alça de canto**: dimensiona proporcionalmente.
- Arraste uma **alça lateral**: apenas mais largo/estreito ou mais alto/baixo.
- `Shift`: a partir do centro. `Ctrl`: em passos de 100 %.
- Valores exatos: **Largura**, **Altura**, **Escala horizontal**, **Escala vertical** na barra de propriedades. Com **Manter proporção**, as duas direções mudam juntas. Uma escala em porcentagem é relativa ao tamanho atual; depois, o campo volta a 100 %.

### Girar e inclinar

1. Clique uma segunda vez no objeto selecionado. As alças viram setas duplas, e o centro de rotação ⊙ aparece no meio.
2. Arraste uma **alça de canto** para girar (`Ctrl`: passos de 15°) ou uma **alça lateral** para inclinar.
3. Antes disso, você pode arrastar o centro de rotação ⊙ para outra posição.

Outro clique volta para o dimensionamento. Você também pode digitar o ângulo diretamente em **Ângulo de rotação (sentido anti-horário)**. Para girar, espelhar, dimensionar e inclinar livremente em torno de qualquer ponto, use a ferramenta [Transformação livre](03-werkzeuge.md#tool-transform).

### Espelhar

- Botões **Espelhar horizontalmente** e **Espelhar verticalmente** na barra de propriedades ou no menu **Organizar**.
- Ou arraste uma alça com `Ctrl` além do lado oposto (−100 %).

**Organizar > Limpar transformações** remove novamente a rotação, a inclinação e o espelhamento.

### Copiar ao arrastar

| Ação | Efeito |
|---|---|
| clique direito ao arrastar (mover, dimensionar, girar, inclinar) | o original fica, uma cópia é criada na nova posição ao soltar (um passo de desfazer) |
| `Space` ao arrastar | carimba imediatamente uma cópia na posição atual, e você continua arrastando |
| arrastar com o botão direito do mouse | ao soltar, um menu pergunta: **Mover para cá**, **Copiar para cá**, **Copiar preenchimento para cá**, **Copiar contorno para cá**, **Copiar todas as propriedades para cá**, **SuperClip dentro** |

### Duplicar {#dlg-duplicate}

| Comando | Tecla | Efeito |
|---|---|---|
| **Editar > Duplicar** | `Ctrl+D` | cópia deslocada pela distância de duplicação |
| **Editar > Duplicar no lugar** | teclado numérico `+` | cópia sem deslocamento |
| **Editar > Etapa e repetição …** | `Ctrl+Shift+D` | número de cópias com deslocamento horizontal e vertical |
| **Editar > Repetir** | `Ctrl+R` | repete o último comando na seleção atual |

Defina a distância de duplicação na barra de propriedades quando nada estiver selecionado (**Distância de duplicação horizontal**, **Distância de duplicação vertical**).

Na caixa de diálogo **Etapa e repetição**, informe **Número de cópias:**, **Deslocamento horizontal:** e **Deslocamento vertical:**; cada cópia fica deslocada desse valor em relação à anterior. Para grades com muitas cópias (ladrilhos, padrões), também servem os [Clones em mosaico](07-effekte.md#dlg-tiled-clones); para cartões de visita em uma folha de impressão, a [Imposição](12-dateien.md#dlg-imposition).

[Vídeo: A ferramenta Seleção – dimensionar, espelhar, girar, inclinar, duplicar](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Janela de encaixe Transformações {#docker-transform}

A janela de encaixe **Transformações** transforma a seleção com valores exatos. Abra-a por **Organizar > Transformações** ou diretamente com um atalho:

| Página | Tecla | Campos |
|---|---|---|
| Posição | `Alt+F7` | H, V em mm; **Posição relativa** desloca por esses valores em vez de para essa posição |
| Girar | `Alt+F8` | ângulo em graus (sentido anti-horário) |
| Dimensionar e espelhar | `Alt+F9` | H, V em %; **Espelhar horizontalmente**, **Espelhar verticalmente**, **Proporcional** |
| Tamanho | `Alt+F10` | L, A em mm; **Proporcional** |
| Inclinação | – | H, V em graus |

<!-- Image: Transformations docker, Rotate page with reference point -->

1. Escolha a página no topo e digite os valores.
2. Na grade 3×3, escolha o **Ponto de referência** na caixa delimitadora da seleção (por exemplo, o canto em torno do qual girar).
3. Digite um número em **Cópias** se quiser que sejam criadas cópias. Cada cópia é transformada em relação à anterior; assim surgem, por exemplo, fileiras ou rosáceas.
4. Clique em **Aplicar**.

## Ordem

Altere a ordem de empilhamento em **Organizar > Ordem** ou no menu de contexto:

| Comando | Tecla |
|---|---|
| Para a frente da página | `Ctrl+Home` |
| Para trás da página | `Ctrl+End` |
| Para a frente da camada | `Shift+Page Up` |
| Para trás da camada | `Shift+Page Down` |
| Avançar um | `Ctrl+Page Up` |
| Recuar um | `Ctrl+Page Down` |
| Na frente de … / Atrás de … | depois clique no objeto na frente do qual ou atrás do qual a seleção é colocada (`Esc` cancela) |
| Inverter ordem | – |

**Para a frente da camada** e **Para trás da camada** também estão disponíveis como botões na barra de propriedades. O capítulo [Páginas e camadas](11-seiten-ebenen.md) descreve as camadas e as páginas.

## Alinhar e distribuir {#docker-align}

### Alinhamento rápido

Para os casos mais comuns, há comandos em **Organizar > Alinhar e distribuir** com uma única tecla:

| Comando | Tecla |
|---|---|
| Alinhar à esquerda / Alinhar à direita | `L` / `R` |
| Alinhar ao topo / Alinhar à base | `T` / `B` |
| Centralizar horizontalmente / Centralizar verticalmente | `E` / `C` |
| Centralizar na página | `P` |
| Centralizar horizontalmente na página / Centralizar verticalmente na página | – |

A referência é o **objeto selecionado por último** (na ordem em que você clicou). Se você selecionou com uma moldura, é o objeto mais acima à esquerda. Um único objeto se alinha à página.

### Caixa de diálogo Alinhar e distribuir {#dlg-align}

**Organizar > Alinhar e distribuir > Alinhar e distribuir …** (`Ctrl+Shift+A`, também como botão na barra de propriedades quando vários objetos estão selecionados) abre uma janela com duas abas. Ela permanece aberta; **Aplicar** sempre age sobre a seleção atual.

![Caixa de diálogo Alinhar e distribuir, aba Alinhar](img/dlg-align.png)

- Aba **Alinhar**: **Esquerda**, **Centro** ou **Direita** e **Topo**, **Meio** ou **Base**. Em **Alinhar objetos a:**, escolha a referência: **Objetos ativos**, **Borda da página**, **Centro da página**, **Grade** ou **Ponto especificado** (com x e y em mm). **Para texto:** está em **Caixa delimitadora**: o texto é alinhado pela sua caixa delimitadora.
- Aba **Distribuir**: na horizontal **Esquerda**, **Centro**, **Espaçamento**, **Direita**, na vertical **Topo**, **Meio**, **Espaçamento**, **Base**. **Espaçamento** cria intervalos iguais entre os objetos. Em **Distribuir para**, escolha **Extensão da seleção** (entre os objetos mais externos) ou **Extensão da página** (por toda a página).

## Agrupar e combinar

| Comando (menu Organizar) | Tecla | Efeito |
|---|---|---|
| Agrupar | `Ctrl+G` | reúne a seleção em um grupo; os objetos continuam independentes |
| Desagrupar | `Ctrl+U` | desfaz o grupo selecionado |
| Desagrupar tudo | – | desfaz também os grupos aninhados |
| Combinar | `Ctrl+L` | transforma vários objetos em uma curva com vários subcaminhos |
| Separar | `Ctrl+K` | divide uma curva em seus subcaminhos |

`Ctrl+K` também separa mistura, contorno, extrusão e sombra em bloco do objeto de origem. O texto artístico se divide em linhas, uma única linha em palavras, uma única palavra em caracteres; o texto continua sendo texto e permanece no lugar.

## Bloquear

- **Organizar > Bloquear objeto**: o objeto pode ser selecionado, mas não pode mais ser movido nem alterado. Ele mostra pequenos cadeados em vez de alças.
- **Organizar > Desbloquear objeto** remove o bloqueio da seleção, **Desbloquear todos os objetos** de todos os objetos.

O menu de contexto sempre mostra o item adequado dos dois.

## Links e texto alternativo {#links}

Um **link** torna um objeto ou um trecho de texto clicável no PDF: um site, um endereço de e-mail, um número de telefone ou outra página do documento. Assim, um convite leva diretamente à inscrição, e uma oferta, à loja. Um **texto alternativo** descreve em uma frase uma imagem ou um gráfico para pessoas que não conseguem ver o que ele mostra; os leitores de tela o leem em voz alta.

| Onde | Link | Texto alternativo |
|---|---|---|
| Menu | **Editar > Link …** | **Editar > Texto alternativo …** |
| Menu de contexto (clique com o botão direito no objeto) | **Link …** | **Texto alternativo …** |
| Ao digitar (clique com o botão direito no texto) | **Link …** para o trecho selecionado | – |
| Teclado | `Ctrl+H` ("H" de hyperlink), nas duas perspectivas; ao digitar, para o trecho selecionado | – |
| Janela de encaixe [Propriedades do objeto](05-fuellung-kontur.md#docker-properties) | campo **Link:** | campo **Texto alternativo:** |

Ao passar o mouse sobre um objeto com link, a dica de ferramenta mostra o endereço. Durante a digitação, os trechos de texto com link aparecem com um fino sublinhado pontilhado azul; essa linha aparece somente na tela, não na impressão.

### Inserir link {#dlg-link}

1. Selecione o objeto ou, ao digitar, selecione o texto. Sem seleção, o TANGENTA usa o link sob o cursor ou a palavra em que está o cursor.
2. Escolha **Link …** (ou `Ctrl+H`).
3. Escolha o tipo, digite o endereço e clique em **OK**.

| Tipo | Entrada | Salvo como |
|---|---|---|
| **Site** | `www.exemplo.com` ou um endereço completo | `https://www.exemplo.com` (se faltar `https://`, o TANGENTA o acrescenta) |
| **E-mail** | `nome@exemplo.com` | `mailto:nome@exemplo.com` |
| **Telefone** | `+41 71 123 45 67` (espaços, `-`, `/` e parênteses são permitidos) | `tel:+41711234567` |
| **Página do documento** | a página da lista | salto para essa página |

Abaixo do campo aparece o que será salvo ou, em vermelho, por que a entrada não é válida; **OK** só funciona com um endereço válido. Se você digitar um endereço de e-mail ou um número de telefone em **Site**, o TANGENTA reconhece sozinho o tipo certo. Outros tipos de endereço (como `javascript:` ou `file:`) o TANGENTA nunca aceita.

Em textos, **Sublinhar o texto com link** vem marcado, para que se veja no PDF onde é possível clicar. Se você continuar digitando no fim de um link, o novo texto não faz mais parte dele.

**Remover link** aparece quando já existe um link; em textos, o sublinhado dele também desaparece. Cada alteração é uma etapa de **Desfazer**.

Com a opção **Criar hiperlinks automaticamente** da [Correção rápida](20-optionen.md#opt-text-quickcorrect), endereços web (`www.…`, `https://…`) e endereços de e-mail viram links já durante a digitação, assim que vier um espaço ou o fim do parágrafo.

### Texto alternativo {#dlg-alt-text}

1. Selecione a imagem ou o gráfico.
2. Escolha **Texto alternativo …**.
3. Descreva em uma frase o que se vê e clique em **OK**.

À esquerda, na caixa de diálogo, você vê uma visualização da seleção. O contador abaixo recomenda no máximo cerca de 150 caracteres; as quebras de linha viram espaços. Elementos puramente decorativos (linhas, fundos) não precisam de texto alternativo. Um texto alternativo em um grupo ou em uma moldura de imagem vale também para a imagem dentro dele.

### O que chega à saída {#links-output}

| Saída | Links | Texto alternativo |
|---|---|---|
| **Compartilhar como PDF**, **PDF para enviar** | áreas clicáveis sobre o objeto ou, por linha, sobre o trecho de texto, também giradas e em todas as páginas; podem ser desativadas com **Incluir hiperlinks** | como descrição do link, se o objeto tiver um link |
| **Arquivo > Exportar …** como PDF | clicáveis (também sem o Ghostscript) | como acima |
| **SVG** e **HTML** | `<a>` sobre o objeto; no HTML, os links de página saltam para a seção da página | `<title>` e `aria-label` com a função "imagem" |
| **PDF/X** e **PDF para a gráfica** | omitidos (o padrão proíbe áreas clicáveis no formato final) | – |

> **Limite:** O TANGENTA ainda não gera um PDF acessível totalmente marcado (PDF/UA), com ordem de leitura e texto alternativo em cada imagem; o Qt e o Ghostscript não gravam estrutura para o conteúdo da página. Por isso, no PDF o texto alternativo só aparece em objetos com link. Para páginas web e SVG, ele é completo.

A comprovação da caixa de diálogo [PDF](12-dateien.md#dlg-pdf) informa, se você quiser, as imagens sem texto alternativo: aba **Documento**, **Avisar sobre imagens sem texto alternativo**.

## Modelagem: soldar, aparar, interseção

Com os comandos de modelagem, você combina vários objetos em novos contornos. Eles estão disponíveis em **Organizar > Modelagem**, como botões na barra de propriedades (assim que pelo menos dois objetos estiverem selecionados) e na janela de encaixe **Modelagem**.

<!-- Image: result of Weld, Trim, and Intersect on two circles -->

| Comando | Resultado |
|---|---|
| Soldar | todos os objetos são unidos em um único contorno |
| Aparar | o destino perde o que os outros objetos cobrem; os outros permanecem |
| Interseção | novo objeto a partir da área comum; os originais permanecem |
| Simplificar | cada objeto perde o que é coberto pelos objetos acima dele |
| Frente menos verso | o objeto mais à frente menos todos os outros; os outros desaparecem |
| Verso menos frente | o objeto mais atrás menos todos os outros; os outros desaparecem |
| Limite | novo contorno em volta de tudo, sem furos e sem preenchimento, acima dos objetos; os originais permanecem |

Pelo menu e pela barra de propriedades, o **destino** de Soldar, Aparar e Interseção é o objeto selecionado por último. O resultado adota o estilo do destino. As linhas abertas são mantidas como segmentos de linha na medida em que ficam dentro da área do outro objeto.

**Com imagens:** quando uma imagem está envolvida, o resultado não é uma curva, mas um SuperClip com uma máscara; a imagem e a
forma são mantidas. Uma imagem recortada corta com o seu motivo, não com o retângulo da imagem: Aparar recorta o motivo do
destino, Interseção mantém apenas a parte do destino dentro do motivo. Soldar e Simplificar não funcionam com imagens. Veja
[Imagens como máscaras](07-effekte.md).

**Com margem:** à direita dos botões Aparar e Interseção na barra de propriedades, a caixa de seleção **Espaçamento** ativa
uma margem; o controle deslizante (até 20 mm) e o campo (até 1000 mm) a definem. Ao **aparar**, o objeto que corta age como
se fosse maior pela margem: fica um espaço em toda a volta da ferramenta, e a própria ferramenta não é alterada (por exemplo, texto sobre uma
área com 2 mm de espaço em volta das letras). A **interseção** é reduzida pela margem e assim mantém distância
dos dois originais. Os cantos da margem são arredondados como na ferramenta Contorno. A margem também vale pelo
menu; com imagens, o quadro do SuperClip fica maior ou menor de acordo (se a própria ferramenta for uma imagem, ela corta
sem margem).

[Vídeo: Criar um cardápio completo – padrões, soldar, fotos e tipografia](https://www.youtube.com/watch?v=DI_K6VM9rEI)

### Janela de encaixe Modelagem {#docker-shaping}

**Organizar > Modelagem > Modelagem …** abre a janela de encaixe **Modelagem**. Ela mostra uma visualização da operação escolhida e permite decidir o que resta dos originais.

1. Selecione os objetos de origem.
2. Escolha a operação na janela de encaixe.
3. Marque ou desmarque **Manter o objeto de origem original** e **Manter o objeto de destino original**. Padrão: Aparar mantém a origem, Interseção mantém os dois.
4. Clique em **Soldar a**, **Aparar** ou **Interseção com** e depois clique no objeto de destino. Nas outras operações, clique em **Aplicar**; elas valem para a seleção.

**Linhas abertas grossas como áreas (a partir de 0,5 mm de contorno)** (ativada): linhas abertas com contorno grosso são soldadas, aparadas e intersectadas com a sua largura visível. Assim você pode, por exemplo, cortar um letreiro em faixas com traços grossos. Linhas mais finas, ou com a opção desativada: apenas a própria linha, como antes.

## Converter em curvas

- **Organizar > Converter em curvas** (`Ctrl+Q`) transforma um retângulo, uma elipse, um polígono, um texto e outras formas básicas em uma curva cujos nós você pode editar livremente. Os traços de mídia artística são divididos nesse processo. As propriedades da forma básica (por exemplo, o raio dos cantos) não podem mais ser alteradas depois.
- **Organizar > Converter contorno em objeto** (`Ctrl+Shift+Q`) transforma o contorno em uma área preenchida, por exemplo para plotters de recorte.
- **Organizar > Unir curvas** une as extremidades próximas entre si das curvas abertas selecionadas. Se a extremidade encontra o seu próprio início, a curva é fechada.

## Editar nós com Forma

Edite curvas com a ferramenta [Forma](03-werkzeuge.md#tool-shape) (`F10`). Selecione a curva e mude para Forma, ou clique na curva com Forma.

<!-- Image: curve with selected nodes, control points, and node menu -->

### Selecionar e mover nós

- Um clique em um nó o seleciona, `Shift`+clique adiciona à seleção, uma moldura em uma área vazia seleciona vários. **Editar > Selecionar tudo > Nós** (`Ctrl+Shift+Alt+A`) seleciona todos.
- Arrastar move os nós selecionados; `Ctrl` restringe à horizontal ou à vertical.
- Um clique em um segmento seleciona o nó final dele. Arrastar um segmento de curva o curva.
- Os nós selecionados mostram os pontos de controle dos segmentos de curva vizinhos; arraste-os para alterar a curvatura.

### Adicionar e excluir nós

- Clicar duas vezes na linha adiciona um nó ali.
- Clicar duas vezes em um nó o exclui, `Del` exclui todos os nós selecionados.
- **Adicionar nó** na barra de propriedades adiciona um novo nó no meio do segmento antes de cada nó selecionado.

### Comandos de nó

Os comandos estão na barra de propriedades e no menu de nós (clique com o botão direito em um nó):

| Comando | Efeito |
|---|---|
| Adicionar nó / Excluir nó | veja acima |
| Converter em linha | o segmento fica reto |
| Converter em curva | o segmento recebe pontos de controle e pode ser curvado |
| Nó cúspide | os pontos de controle são independentes: surge um canto |
| Nó suave | os pontos de controle ficam em uma linha, mas podem ter comprimentos diferentes |
| Nó simétrico | os pontos de controle ficam em uma linha e têm o mesmo comprimento |
| Fechar/abrir curva | liga o início e o fim, ou abre a curva |
| Inverter direção | inverte a direção do caminho (importante, por exemplo, para pontas de seta) |

Os tipos de nó só existem para nós com segmentos dos dois lados. Para unir curvas separadas, use **Organizar > Unir curvas**; para separar subcaminhos, use **Separar** (`Ctrl+K`).

### Transformar vários nós

Quando vários nós estão selecionados, **Esticar e dimensionar nós** ou **Girar ou inclinar nós** coloca uma moldura em volta deles, e você os transforma como objetos (`Shift`: a partir do centro, `Ctrl`: passos de 15° ao girar). **Espelhar nós horizontalmente** e **Espelhar nós verticalmente** espelham os nós selecionados.

[Vídeo: Borda ornamental a partir de um quadrado – girar nós com a ferramenta Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Formas básicas sem conversão

- **Retângulo:** arrastar um nó de canto arredonda os cantos, mesmo em retângulos girados ou inclinados. Se **Cantos iguais** estiver desativado, apenas esse canto.
- **Elipse:** arrastar o nó para dentro cria um setor, arrastá-lo para fora cria um arco (`Ctrl`: passos de 15°).
- **Polígono e estrela:** um nó puxa todos os nós correspondentes junto. Arrastar os cantos cria uma estrela; arrastar os pontos médios dos lados cria um polígono de lados curvos. `Ctrl` restringe à direção radial.

## Janela de encaixe Cantos {#docker-corners}

A janela de encaixe **Cantos** (**Janela > Janelas de encaixe > Cantos**) edita os cantos agudos de curvas e formas básicas.

1. Selecione os objetos. Se apenas determinados cantos devem mudar, selecione esses nós com Forma.
2. Escolha **Arredondar**, **Recortar** ou **Chanfrar**.
3. Digite o **Raio** (no chanfro, a **Distância**) em mm.
4. Clique em **Aplicar**.

A observação na janela de encaixe mostra sobre o que ela age: todos os cantos agudos da seleção ou apenas os nós selecionados. As formas básicas são convertidas em curvas nesse processo; a posição, o estilo e os efeitos permanecem. O raio é em mm, mesmo em objetos dimensionados.

[Vídeo: Padrão de cubos a partir de hexágonos – arredondar cantos e Preenchimento inteligente](https://www.youtube.com/watch?v=-cqhIu04bSM)

## Ajuste {#snapping}

Quando você desenha, move e dimensiona, os pontos se ajustam a outros objetos, às linhas-guia, à grade e à página. Uma indicação ao lado do ponto de ajuste mostra a que ele se ajustou.

- **Dimensionar proporcionalmente** (arrastando um canto): o canto arrastado se ajusta e a proporção é mantida. Se ele se ajustar a uma linha-guia vertical ou horizontal, essa linha determina o novo tamanho.
- **Ferramenta Forma:** os nós e os pontos de controle também se ajustam enquanto você os arrasta, inclusive quando você altera a forma de uma imagem.
- O alcance do ajuste é dado em pixels da tela (**Raio de ajuste**, veja abaixo). Com o zoom reduzido, ele cobre, portanto, mais milímetros na página; com o zoom aumentado, menos.

Ative e desative o ajuste em **Exibir > Ajustar a**:

| Item | Tecla |
|---|---|
| Linhas-guia | – |
| Objetos | `Alt+Z` |
| Página | – |
| Grade | `Ctrl+Y` |
| Guias dinâmicas | `Alt+Shift+D` |
| Guias de alinhamento | `Alt+Shift+A` |
| Grade de linha de base | – |

**Exibir > Ajustar a > Configurações …** abre a página **Ajustar aos objetos** nas opções. Lá você define:

- **Raio de ajuste** em pixels: quão perto o mouse precisa chegar.
- **Mostrar marcas de posição de ajuste** e **Dica na tela**.
- Os tipos de ajuste: **Nó**, **Interseção**, **Ponto médio**, **Quadrante**, **Tangente**, **Perpendicular**, **Borda**, **Centro**, **Linha de base do texto**.

As **Guias dinâmicas** mostram linhas temporárias pelos pontos de ajuste enquanto você desenha (com uma dica na tela de ângulo e distância). As **Guias de alinhamento** mostram quando as bordas ou os centros do objeto arrastado se alinham com outros objetos. As configurações delas estão nas páginas de opções de mesmo nome. O capítulo [Páginas e camadas](11-seiten-ebenen.md#guides) descreve as linhas-guia, a grade e a grade de linha de base.

### Espaçamentos iguais e centro da página {#equal-spacing}

Ao mover um objeto ao lado de outros, ele se ajusta assim que a distância até o vizinho fica igual à distância do outro lado ou à distância entre os vizinhos seguintes. Trechos violeta com a medida em mm mostram os espaçamentos iguais: na horizontal, em uma linha; na vertical, em uma coluna. Ao mover, o objeto também se ajusta ao centro horizontal e ao centro vertical da página; uma linha tracejada indica esse centro. Ao redimensionar, o TANGENTA também mostra os espaçamentos iguais e se ajusta a eles.

Assim você distribui três ou mais objetos de forma uniforme, sem medir. Isso vale nas duas perspectivas. Para desativar, use **Ferramentas > Opções > Área de trabalho > Guias de alinhamento**, opção **Mostrar espaçamentos iguais** (veja [Guias de alinhamento](20-optionen.md#opt-ws-alignment-guides)).

## Gráficos {#charts}

Um gráfico mostra números como colunas, barras, linha, área, pizza, rosca ou indicador de progresso. Ele é um objeto próprio: os números ficam salvos no documento, e o gráfico se redesenha a cada alteração. Ele é um gráfico vetorial e fica nítido em qualquer tamanho; o texto usa a fonte padrão do documento.

> **Procedimento:** Passo a passo em [Gráfico a partir de uma tabela do Excel ou do Calc](18-ablaeufe.md#workflow-chart).

| Tipo | Para que serve | Particularidades |
|---|---|---|
| **Gráfico de colunas** | comparar valores, por exemplo o faturamento por trimestre | também empilhado |
| **Gráfico de barras** | como colunas, mas na horizontal; bom para nomes longos | também empilhado |
| **Gráfico de linhas** | evolução ao longo do tempo | suavizado, com pontos |
| **Gráfico de área** | evolução com área preenchida | também empilhado, suavizado |
| **Gráfico de pizza** | partes de um todo | somente a primeira série |
| **Gráfico de rosca** | como a pizza, com um furo no centro | somente a primeira série |
| **Indicador de progresso** | um valor em relação a um máximo, como anel ou barra, com um número grande | somente o primeiro valor |

Todos os tipos, exceto o indicador de progresso, existem também **em 3D**: colunas e barras ficam como paralelepípedos, cilindros, cones ou pirâmides diante de um piso e de uma parede de fundo com as linhas de grade, pizza e rosca são inclinadas e têm uma parede lateral, linhas e áreas ficam como fitas uma atrás da outra. Os sólidos são sombreados em tons graduados da cor da série (luz de cima, à esquerda); eixos, valores e legenda permanecem planos. Também em 3D tudo continua sendo gráfico vetorial.

### Inserir

- **Inserir > Gráfico > Gráfico …** abre a caixa de diálogo [Dados do gráfico](#dlg-chart): escolha o tipo, digite ou cole os números, **Inserir**.
- **Inserir > Gráfico > Gráfico de colunas** (e os demais tipos) insere o gráfico diretamente, com dados de exemplo, no centro da página visível.
- Na perspectiva "Simples": aba **Elementos**, seção **Gráficos**, com modelos como "Colunas 100%", "Meia rosca" e "Medidor" (veja [Gráficos na perspectiva "Simples"](21-einfach.md#simple-elemente-charts)).

Um novo gráfico usa as cores do documento: as cores da marca, se houver um pacote de CI vinculado; caso contrário, as cores próprias da paleta do documento; caso contrário, as cores padrão. Inserir é uma etapa de desfazer.

### Alterar

- Um **clique duplo** no gráfico ou **Editar dados do gráfico …** no menu de contexto (clique com o botão direito) abre a caixa de diálogo [Dados do gráfico](#dlg-chart) com todas as configurações.
- Para um gráfico selecionado, a **barra de propriedades** mostra a posição e o tamanho, o **Tipo de gráfico**, conforme o tipo **Empilhado** (e então também **100% (participações)**), **Suavizado**, **Mostrar pontos** e **Semicírculo** (pizza, rosca; no progresso, **Semicírculo (medidor)**), a **Legenda** (nenhuma, em cima, à direita, embaixo), **Mostrar valores**, **3D** (ativado, com mais **Forma do corpo**, **Profundidade em porcentagem** e **Inclinação**), em pizza e rosca **Destacar fatias em porcentagem**, **Editar dados do gráfico …** e as cores (um clique no campo de cor mostra a cor de cada série para alterá-la).
- Na perspectiva "Simples", a barra contextual mostra **Tipo**, **Editar dados …**, **Cores**, **Legenda**, Mostrar valores e Empilhado e **3D** (um menu: **Representação 3D** ativada e desativada, forma do sólido, inclinação **Plana de frente**, **Levemente de cima** ou **Bem de cima**, em pizza e rosca **Destacar fatias**; veja [A barra contextual](21-einfach.md#simple-context)).
- Mova, dimensione e gire o gráfico como qualquer outro objeto. O tamanho da fonte dos rótulos é definido na caixa de diálogo.

Cada alteração dos dados ou das configurações é uma etapa de desfazer.

### Converter em formas e textos

**Organizar > Converter em curvas** (`Ctrl+Q`) transforma o gráfico em um grupo comum de formas e textos; na perspectiva "Simples", use **Mais … > Converter em formas e textos**. Depois disso, você pode formatar cada coluna e cada rótulo individualmente, mas não pode mais alterar os números. Isso é uma etapa de desfazer.

### Saída e limites

- Na tela, na impressão, no PDF, em imagens e também em SVG e EPS, o gráfico aparece como gráfico vetorial; no PDF, os rótulos continuam sendo texto real e pesquisável.
- Formatos sem um tipo de gráfico próprio (por exemplo CDR, AI e DXF) recebem o gráfico como um grupo de curvas e textos.
- Um gráfico tem no máximo 100 categorias e 12 séries.
- Versões mais antigas do TANGENTA (até a 0.95) não conhecem gráficos e não conseguem abrir documentos com gráficos. Se alguém precisar abrir o documento com uma versão mais antiga, converta antes os gráficos em formas e textos.

## Dados do gráfico {#dlg-chart}

Ao inserir, a caixa de diálogo se chama **Inserir gráfico**; ao alterar, **Editar dados do gráfico**. Em cima você escolhe o tipo; à esquerda ficam os dados, à direita a visualização e, abaixo dela, as guias **Aparência** e **Cores e fonte**. A visualização mostra cada alteração imediatamente. **Inserir** ou **OK** aplica tudo em uma única etapa de desfazer; **Cancelar** descarta as alterações.

### Tipo

Os botões em cima mostram os sete tipos com uma pequena imagem nas cores escolhidas: **Gráfico de colunas**, **Gráfico de barras**, **Gráfico de linhas**, **Gráfico de área**, **Gráfico de pizza**, **Gráfico de rosca** e **Indicador de progresso**. Um clique muda o tipo; os dados permanecem.

### Dados

A tabela é organizada como em uma planilha:

- A **primeira linha** contém os nomes das séries, por exemplo "2025" e "2026".
- A **primeira coluna** contém as categorias, por exemplo "T1" a "T4" ou os meses.
- As demais células contêm os números. Digite-os como de costume; em português, com vírgula decimal (`12,5`).

Abaixo da tabela aparece quantas categorias e séries existem. Células sem número válido ficam em vermelho e permanecem vazias no gráfico.

| Botão | Efeito |
|---|---|
| **Adicionar categoria (linha)** | nova linha no final |
| **Remover as linhas selecionadas** | exclui as categorias selecionadas |
| **Adicionar série (coluna)** | nova coluna no final |
| **Remover as séries selecionadas** | exclui as séries selecionadas |
| **Usar a tabela da área de transferência (Excel, LibreOffice Calc)** | substitui os dados pela tabela copiada |
| **Importar tabela (CSV, Excel, Calc) …** | lê um arquivo: `.csv`, `.tsv`, `.txt`, `.xlsx` ou `.ods` |

**Colar do Excel ou do Calc:** selecione na planilha as células junto com os cabeçalhos, copie-as (`Ctrl+C`), clique na tabela da caixa de diálogo e pressione `Ctrl+V`. O TANGENTA reconhece sozinho se a primeira linha contém nomes e a primeira coluna, categorias. Se o arquivo importado não contiver nenhuma tabela ou nenhum número, a caixa de diálogo informa isso.

Se a primeira coluna contiver apenas anos como "2020" a "2026", sob um cabeçalho como "Ano" ou um canto vazio, eles também contam como categorias. `Ctrl+V` cola a partir da célula escolhida, como numa planilha; já **Usar a tabela da área de transferência** substitui todos os dados.

### Aparência

| Campo | Efeito | Vale para |
|---|---|---|
| **Título:** | título acima do gráfico; vazio = sem título | todos |
| **Legenda:** | **Nenhuma**, **Em cima**, **À direita** ou **Embaixo** | todos, exceto progresso |
| **Mostrar valores** | escreve o número em cada coluna, cada ponto ou cada fatia | todos, exceto progresso |
| **Linhas de grade** | linhas auxiliares nos valores do eixo, atrás das colunas e das linhas | colunas, barras, linha, área |
| **Empilhado** | séries umas sobre as outras em vez de lado a lado | colunas, barras, área |
| **Suavizado** | curvas arredondadas em vez de cantos | linha, área |
| **Mostrar pontos** | pontos nos valores | linha |
| **Unidade:** | símbolo após os números, por exemplo %, CHF, € ou kg; vazio = nenhum | todos |
| **Casas decimais:** | **Automático** ou de 0 a 4 | todos |
| **Ângulo inicial:** | onde começa a primeira fatia (de 0 a 359 graus) | pizza, rosca |
| **Tamanho do furo:** | tamanho do furo em porcentagem | rosca, progresso como anel |
| **Máximo:** | o valor que corresponde ao anel ou à barra completos (100 = porcentagem) | progresso |
| **Estilo:** | **Anel** ou **Barra** | progresso |
| **3D:** | ativar ou desativar a **Representação 3D**; **Profundidade** em porcentagem (50% = colunas tão profundas quanto largas, pizza e rosca com um quarto do raio de espessura) e **Inclinação** em graus (de 10 a 80: quanto se olha de cima) | todos, exceto progresso |
| **Forma do corpo:** | **Paralelepípedo**, **Cilindro**, **Cone** ou **Pirâmide**; empilhados, cones e pirâmides formam um único sólido por categoria com a ponta na soma | colunas, barras em 3D |
| **Destacar:** | desloca as fatias para fora nessa porcentagem do raio, **Todas as fatias** ou só uma (também em 2D) | pizza, rosca |

### Cores e fonte

| Campo | Efeito |
|---|---|
| **Paleta:** | **Cores da marca (CI “…”)**, se houver um pacote de CI vinculado, **Cores do documento**, **Padrão**, **Tons de azul**, **Tons quentes**, **Tons de verde**, **Tons de cinza** ou **Cores personalizadas**. A paleta "Padrão" foi escolhida de forma que cores vizinhas continuem distinguíveis mesmo para quem tem deficiência na visão de cores. |
| **Por série:** ou **Por categoria:** | um botão de cor por série; em pizza e rosca, por categoria. Uma cor própria muda a paleta para **Cores personalizadas** |
| **Texto:** | cor dos rótulos |
| **Fundo:** | ativar ou desativar **Área atrás do gráfico** e escolher a sua cor |
| **Tamanho da fonte:** | tamanho dos rótulos em pontos |
| **Cantos das colunas:** | cantos arredondados em mm (colunas, barras) |
| **Espessura da linha:** | espessura da linha em mm (linha, área) |

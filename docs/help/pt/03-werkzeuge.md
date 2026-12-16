# Ferramentas

Este capítulo descreve todas as ferramentas da **Caixa de ferramentas** na borda esquerda da janela: o que elas fazem, como você as opera com o mouse e as teclas modificadoras e quais configurações a barra de propriedades oferece para elas.

[Vídeo: Noções básicas do TANGENTA para iniciantes – todas as ferramentas importantes em um curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## A caixa de ferramentas

<!-- Image: toolbox with an open flyout -->

- Um botão com um pequeno triângulo é um **submenu desdobrável**: clique no triângulo ou mantenha o botão do mouse pressionado para ver as outras ferramentas do grupo. Em seguida, o botão mostra a ferramenta escolhida por último.
- A maioria das ferramentas tem um atalho (veja a tabela). Você pode atribuir mais atalhos em **Ferramentas > Opções …**, nos comandos do grupo "Caixa de ferramentas".
- Na área de desenho, `Space` alterna entre **Seleção** e a ferramenta de desenho usada por último (Retângulo, Elipse, Polígono, Estrela, Estrela complexa, Espiral, Papel milimetrado, Mão livre, Linha de 2 pontos, Bézier, Mídia artística).
- A **barra de propriedades** no topo se adapta à ferramenta ativa e à seleção. A maioria das configurações vale para novos objetos e, se algo estiver selecionado, também para a seleção.
- Bem embaixo na caixa de ferramentas, o botão **Pesquisa de imagens** abre a pesquisa de fotos e ícones gratuitos (veja [Pesquisa de imagens](10-bildersuche.md)). Ele não é uma ferramenta.

| Ferramenta | Tecla |
|---|---|
| Seleção | `Space` (alternar) |
| Forma | `F10` |
| Borracha | `X` |
| Zoom / Panorâmica | `Z` / `H` |
| Mão livre | `F5` |
| Mídia artística | `I` |
| Desenho inteligente | `Shift+S` |
| Retângulo / Elipse | `F6` / `F7` |
| Polígono / Papel milimetrado / Espiral | `Y` / `D` / `A` |
| Texto | `F8` |
| Preenchimento interativo / Preenchimento de malha | `G` / `M` |

## Seleção {#tool-pick}

Use a ferramenta **Seleção** para selecionar, mover, dimensionar, girar e inclinar objetos.

- **Clique** em um objeto para selecioná-lo; `Shift`+clique o adiciona à seleção ou o remove dela.
- `Ctrl`+clique seleciona um único objeto dentro de um grupo sem desagrupá-lo (não com a atribuição de teclas "Padrão do Windows", em que `Ctrl` duplica ao arrastar).
- **Arrastar em uma área vazia** desenha uma moldura de seleção. São selecionados apenas os objetos que ficam completamente dentro da moldura. Com `Shift`, eles são adicionados à seleção existente.
- **Arrastar um objeto** move a seleção. Enquanto você arrasta, o original fica no lugar e a nova posição aparece como um contorno azul.
- As **alças de canto** dimensionam proporcionalmente, as **alças laterais** em uma só direção.
- Um **segundo clique** na seleção muda para o modo de girar e inclinar: as alças de canto giram em torno do centro de rotação ⊙ (móvel), as alças laterais inclinam.
- `Esc` limpa a seleção. Clicar duas vezes em um texto o abre com a ferramenta Texto.

| Tecla modificadora | Efeito |
|---|---|
| `Ctrl` ao mover | somente na horizontal ou na vertical |
| `Shift` ao dimensionar | a partir do centro |
| `Ctrl` ao dimensionar | em passos de 100 % (arrastado além do lado oposto: espelhar) |
| `Ctrl` ao girar | em passos de 15° |
| clique direito ao arrastar | o original fica, uma cópia é criada ao soltar |
| `Space` ao arrastar | carimba uma cópia imediatamente e continua arrastando |

Clique em um objeto com o **botão direito do mouse** para abrir o menu de contexto. Se, em vez disso, você arrastar com o botão direito pressionado, um menu aparece ao soltar: **Mover para cá**, **Copiar para cá**, **Copiar preenchimento para cá**, **Copiar contorno para cá**, **Copiar todas as propriedades para cá**, **SuperClip dentro** ou **Cancelar**.

Sem nada selecionado, a barra de propriedades mostra a página (tamanho do papel, orientação, unidades, distância de deslocamento e de duplicação); com uma seleção, ela mostra posição, tamanho, escala, ângulo de rotação, espelhar e os campos do tipo de objeto. Todo o resto sobre selecionar e transformar está no capítulo [Objetos](04-objekte.md).

> **Dica:** Em **Ferramentas > Opções …**, página **Área de trabalho > Caixa de ferramentas > Ferramenta Seleção**, você pode alterar o comportamento de `Ctrl` e `Shift`: "Clássico" (`Ctrl` = restringir, `Shift` = a partir do centro) ou "Padrão do Windows" (`Ctrl` = duplicar o original, `Shift` = restringir, `Alt` = a partir do centro). Lá você também encontra o cursor em cruz e "Tratar todos os objetos como preenchidos".

[Vídeo: A ferramenta Seleção – dimensionar, espelhar, girar, inclinar, duplicar](https://www.youtube.com/watch?v=NiArYGaMrtI)

## Forma e ferramentas de modelagem {#tool-shape}

### Forma

A ferramenta **Forma** (`F10`) edita os nós de uma curva. Selecione uma curva e mude para Forma, ou clique em um objeto diretamente com Forma.

<!-- Image: Shape tool with nodes and control points -->

- Clique em um nó e arraste-o para movê-lo; `Shift` adiciona à seleção, uma moldura em uma área vazia seleciona vários nós. `Ctrl` restringe à horizontal/vertical.
- Os nós selecionados mostram seus pontos de controle; arraste-os para modelar a curva.
- Arrastar um segmento o curva; um segmento reto vira uma curva. Isso também funciona no contorno de uma imagem: clique duas vezes na borda para adicionar um nó, arraste a borda para cortar a imagem ao longo de uma onda ou de um arco.
- Clicar duas vezes na linha adiciona um nó, clicar duas vezes em um nó o exclui. `Del` exclui os nós selecionados.
- Clicar com o botão direito em um nó abre o menu de nós.
- **Editar > Selecionar tudo > Nós** (`Ctrl+Shift+Alt+A`) seleciona todos os nós da curva.

A barra de propriedades mostra os comandos de nó: **Adicionar nó**, **Excluir nó**, **Converter em linha**, **Converter em curva**, **Nó cúspide**, **Nó suave**, **Nó simétrico**, **Fechar/abrir curva**, **Inverter direção**, além de **Esticar e dimensionar nós**, **Girar ou inclinar nós**, **Espelhar nós horizontalmente** e **Espelhar nós verticalmente**, bem como a indicação "… de … nós selecionados".

Forma edita formas básicas diretamente, sem convertê-las em curvas:

- **Retângulo:** arrastar um nó de canto arredonda os cantos (todos, ou apenas um, se "Cantos iguais" estiver desativado).
- **Elipse:** arrastar o nó para dentro cria um setor, arrastá-lo para fora cria um arco (`Ctrl`: passos de 15°).
- **Polígono e estrela:** arrastar um nó move todos os nós correspondentes junto.

Em uma imagem, Forma edita a moldura da imagem; isso corta a imagem. Os detalhes estão no capítulo [Objetos](04-objekte.md), seção "Editar nós com Forma".

[Vídeo: Borda ornamental a partir de um quadrado – girar nós com a ferramenta Forma](https://www.youtube.com/watch?v=pE20JQipODE)

### Borrar, Redemoinho, Atrair, Repelir, Esfumar, Tornar áspero

Essas ferramentas do submenu Forma deformam os objetos selecionados com uma ponta redonda enquanto você arrasta ou mantém o botão do mouse pressionado. Sem seleção, elas agem sobre o objeto sob o mouse. Formas básicas e texto viram curvas nesse processo.

| Ferramenta | Efeito |
|---|---|
| Borrar | o contorno segue o movimento do mouse, afinando suavemente |
| Esfumar | como Borrar, mas com ponta dura: puxa saliências |
| Redemoinho | torce o contorno sob a ponta enquanto você mantém o botão pressionado |
| Atrair | puxa o contorno em direção ao centro da ponta |
| Repelir | empurra o contorno para longe do centro da ponta |
| Tornar áspero | deixa a borda sob a ponta irregular |

Na barra de propriedades, defina **Tamanho da ponta (raio)** em mm e **Intensidade** em %. Cada traço é um passo de desfazer.

## Transformação livre {#tool-transform}

**Transformação livre** também está no submenu Forma. Selecione os objetos primeiro. Um clique define o centro de rotação, arrastar transforma a seleção em torno desse ponto. Escolha o modo na barra de propriedades:

- **Girar livremente**
- **Espelhar livremente** – em relação à linha que passa pelo centro de rotação na direção do arrasto
- **Dimensionar livremente**
- **Inclinar livremente**

## Cortar, Faca, Borracha {#tool-crop}

### Cortar

1. Selecione os objetos que deseja cortar (sem seleção, vale para tudo na página).
2. Arraste um retângulo com **Cortar**. Mova-o ou altere-o com as alças; a área de fora fica escurecida.
3. Clique duas vezes dentro do retângulo ou pressione `Enter`. Tudo o que estiver completamente fora desaparece.

`Esc` remove o retângulo. A barra de propriedades mostra a posição e o tamanho da moldura de corte e o botão **Limpar seleção de corte**.

### Faca

**Faca** divide objetos ao longo de uma linha: clique, clique corta em linha reta, arrastar corta livremente. Todo objeto que a linha atravessa (com uma seleção, apenas os selecionados) se divide em duas partes. Em **Ferramentas > Opções …**, página **Faca**, você define se as partes ficam juntas com **Deixar como um objeto** e se a ferramenta deve **Fechar o objeto automaticamente**.

### Borracha

**Borracha** (`X`) remove, ao longo do caminho do mouse, tudo o que está sob a ponta dos objetos selecionados (sem seleção, de todos os objetos tocados). As áreas continuam sendo um único objeto. Na barra de propriedades: **Espessura da borracha**, **Ponta redonda**, **Ponta quadrada**. As opções (página **Ferramenta Borracha**) também oferecem **Reduzir automaticamente os nós dos objetos resultantes**.

### Excluir segmento virtual

Clicar em um segmento de linha o exclui até as interseções mais próximas com outros objetos ou consigo mesmo. Uma moldura arrastada exclui todos os segmentos que ficam completamente dentro dela. A ferramenta funciona em linhas e áreas compostas de nós, não em grupos, imagens ou texto.

[Vídeo: Logotipo de cata-vento a partir de um círculo e cápsulas – Excluir segmento virtual e Preenchimento inteligente](https://www.youtube.com/watch?v=EVehL4Kwtvc)

## Zoom e Panorâmica {#tool-zoom}

- **Zoom** (`Z`): um clique aumenta o zoom, `Shift`+clique ou clique direito diminui o zoom, um retângulo arrastado aplica zoom nessa área.
- **Panorâmica** (`H`): arrastar desloca a exibição.

Independentemente da ferramenta, a roda do mouse aplica zoom e o botão do meio do mouse desloca a exibição. Em **Ferramentas > Opções …**, página **Zoom/Panorâmica**, você define se o botão direito do mouse diminui o zoom ou mostra um menu de contexto (**Ampliar**, **Reduzir**, **Ajustar à página**, **Zoom 100 %**). Para mais informações sobre a exibição, veja o capítulo [Interface](02-oberflaeche.md).

## Desenhar curvas {#tool-curve}

O submenu com **Mão livre** contém todas as ferramentas para linhas e curvas. Você edita as curvas prontas com [Forma](#tool-shape).

### Mão livre

**Mão livre** (`F5`):

- Clique, clique desenha uma linha reta do primeiro ao segundo ponto.
- Arrastar desenha uma linha livre que segue o mouse.
- Um clique duplo no fim de uma linha inicia imediatamente o próximo segmento.
- Um clique em uma extremidade da curva selecionada a continua; se a continuação terminar na outra extremidade, a curva se fecha.
- `Ctrl` ajusta a direção em passos de 15°, `Esc` cancela.

Defina a suavização e os limites em **Ferramentas > Opções …**, página **Mão livre/Bézier**: **Suavização à mão livre**, **Limite de canto**, **Limite de linha reta**, **Junção automática**.

[Vídeo: Linhas à mão livre suaves com uma configuração – Suavização à mão livre](https://www.youtube.com/watch?v=Qrj84PMCOR0)

### Linha de 2 pontos

Arrastar desenha um segmento de linha reta. `Ctrl` ajusta em passos de 15°. Como em Mão livre, um clique em uma extremidade da curva selecionada a continua.

### LiveSketch {#tool-livesketch}

Desenhe como com um lápis, em vários traços. Um traço desenhado em cerca de quatro segundos perto da última linha a aprimora: desenhar por cima calcula a média da linha entre o traço antigo e o novo, e continuar desenhando a partir de uma extremidade a prolonga. Depois de uma pausa, ou longe da última linha, começa uma nova curva. Cada aprimoramento é um passo de desfazer próprio.

### Bézier

**Bézier** coloca os nós um a um:

- Um clique coloca um nó cúspide; o segmento até ele é reto.
- Clicar e arrastar coloca um nó simétrico; o segmento vira uma curva.
- Um clique no primeiro nó fecha a curva.
- Clique duplo, `Enter` ou trocar de ferramenta conclui a curva, `Esc` a descarta. `Space` conclui a curva e muda para Seleção.
- Se o primeiro clique começar em uma extremidade da curva selecionada, a curva é continuada.

[Vídeo: Design de logotipo: gota de lótus com a ferramenta Bézier e preenchimentos gradientes](https://www.youtube.com/watch?v=WoF8l2iVe-w)

### Caneta

**Caneta** funciona como Bézier, mas mostra a linha sendo criada enquanto você desenha, na cor e na largura do contorno padrão.

### Desenho inteligente

**Desenho inteligente** (`Shift+S`) reconhece formas: desenhe livremente. Após um breve intervalo, o traço vira uma forma básica reconhecida (linha, retângulo, elipse, triângulo, quadrilátero) ou uma curva suavizada. Enquanto o intervalo estiver correndo, você pode continuar desenhando. Defina o intervalo em **Ferramentas > Opções …**, página **Reconhecimento de formas**.

### B-spline

Os cliques colocam pontos de controle; a curva passa suavemente por eles. Clique duplo ou `Enter` conclui, um clique no primeiro ponto fecha, `Esc` descarta.

[Vídeo: Criar um folheto de viagem – faixa com B-splines, Preenchimento inteligente, foto no SuperClip](https://www.youtube.com/watch?v=76vrZ5WbWgU)

### Polilinha

Os cliques colocam segmentos retos, arrastar desenha livremente entre eles. Clique duplo ou `Enter` conclui, um clique no início fecha, `Esc` descarta.

### Curva de 3 pontos

1. Arraste uma linha do início ao fim da curva (`Ctrl`: passos de 15°).
2. Mova o mouse para definir a curvatura e clique.

## Mídia artística {#tool-artistic}

**Mídia artística** (`I`, no submenu Mão livre) desenha um traço suavizado com largura variável. A curva continua editável com Forma, e o traço a acompanha. As configurações valem para novos traços e para os traços de mídia selecionados.

<!-- Image: Artistic Media property bar with brush selection -->

Escolha o tipo na barra de propriedades:

| Tipo | Efeito |
|---|---|
| Predefinição | traço com perfil de largura; forma em **Forma do traço** |
| Pincel | um motivo é esticado ao longo do caminho (**Pincelada**, **Repetir o motivo em vez de esticá-lo**) |
| Pulverizador | objetos são pulverizados ao longo do caminho (**Lista de pulverização**, **Variação de tamanho**, **Espaçamento dos toques**, **Objetos por toque**, **Girar aleatoriamente (caso contrário, ao longo do caminho)**, **Deslocamento transversal ao caminho**, **Ordem dos objetos**) |
| Caligráfico | ponta fixa com **Ângulo da pena** |
| Pressão | largura de acordo com a pressão da caneta digitalizadora; com o mouse, você altera a largura durante o desenho com as teclas de seta para cima/para baixo |

Todos os tipos têm **Suavização à mão livre** e **Largura do traço** (no pulverizador, **Tamanho dos objetos**).

`Ctrl+K` (**Separar**) divide um traço de pincel ou de pulverizador nas partes coloridas e no caminho.

### Janela de encaixe Mídia artística {#docker-artistic}

**Janela > Janelas de encaixe > Mídia artística** mostra a biblioteca de traços com miniaturas.

| Parte | Efeito |
|---|---|
| Seleção na parte superior | **Usados recentemente**, **Predefinições**, **Pincéis**, **Listas de pulverização** ou **Traços personalizados** |
| Lista | um clique aplica o traço aos objetos selecionados; a barra de status indica o nome dele |
| **Aplicar** | o mesmo que um clique no traço marcado |
| **Excluir** | exclui um traço personalizado da biblioteca |
| **Salvar os objetos selecionados como:** | **Pincelada** (os objetos são esticados ao longo do caminho) ou **Lista de pulverização** (os objetos são pulverizados ao longo do caminho), com **Nome** e **Salvar**; para isso, os objetos precisam ter preenchimento ou contorno |

Os traços personalizados aparecem depois em **Traços personalizados** e na barra de propriedades da ferramenta.

## Retângulo {#tool-rectangle}

- **Retângulo** (`F6`): arraste o retângulo. `Ctrl` cria um quadrado, `Shift` desenha a partir do centro. Os pontos inicial e final se ajustam. Em seguida, a ferramenta Seleção volta a ficar ativa e o novo retângulo fica selecionado.
- **Retângulo de 3 pontos**: primeiro arraste um lado de base (`Ctrl`: passos de 15°), depois defina a altura com o mouse e clique. Assim você também pode criar retângulos girados.

Em um retângulo selecionado, a barra de propriedades mostra **Tipo de canto** (Canto arredondado, Canto recortado ou Canto chanfrado), os quatro raios dos cantos e **Cantos iguais**. Defina os padrões para novos retângulos em **Ferramentas > Opções …**, página **Ferramenta Retângulo** (tipo de canto, cantos do retângulo, dimensionar cantos).

## Elipse {#tool-ellipse}

- **Elipse** (`F7`): arraste como no retângulo; `Ctrl` cria um círculo, `Shift` desenha a partir do centro.
- **Elipse de 3 pontos**: primeiro arraste um eixo pelo centro, depois defina a metade do outro eixo e clique.

Sem nada selecionado, defina o tipo das novas elipses na barra de propriedades: **Elipse**, **Setor** ou **Arco**, além de **Ângulo inicial**, **Ângulo final** e **Mudar direção (sentido horário)**. Os mesmos campos aparecem em uma elipse selecionada.

## Polígono, Estrela, Espiral, Papel milimetrado {#tool-polygon}

Todas as ferramentas deste submenu são arrastadas como um retângulo (`Ctrl` = largura e altura iguais, `Shift` = a partir do centro). Como em Retângulo e Elipse, a ferramenta Seleção volta a ficar ativa depois; `Space` leva você de volta à ferramenta de desenho. Sem seleção, as configurações da barra de propriedades valem para novos objetos.

| Ferramenta | O que é criado | Barra de propriedades |
|---|---|---|
| Polígono (`Y`) | polígono regular | Pontos ou lados do polígono |
| Estrela | pontas e reentrâncias alternadas | Pontas da estrela, Nitidez das pontas |
| Estrela complexa | polígono estrelado: cada canto é ligado a um canto mais distante | Pontas da estrela, Nitidez das pontas |
| Papel milimetrado (`D`) | grupo de células (retângulos) | Colunas, Linhas |
| Espiral (`A`) | espiral que preenche o retângulo arrastado | Voltas da espiral, Espiral simétrica, Espiral logarítmica, Expansão da espiral (logarítmica) |

Polígonos e estrelas continuam sendo polígonos mesmo depois de dimensionados. Com [Forma](#tool-shape), você pode transformar um polígono em uma estrela ou em um polígono de lados curvos.

## Formas perfeitas {#tool-shapes}

Cinco ferramentas criam formas prontas que você pode ajustar depois:

| Ferramenta | Formas |
|---|---|
| Formas básicas | Paralelogramo, Trapézio, Triângulo, Triângulo retângulo, Losango, Hexágono, Octógono, Cruz, Anel, Cilindro, Cubo, Coração, Raio, Moldura |
| Formas de seta | setas para a direita, esquerda, cima, baixo, setas duplas, seta quádrupla |
| Formas de fluxograma | Processo, Processo alternativo, Decisão, Dados, Processo predefinido, Documento, Terminação, Preparação, Entrada manual, Conector, Banco de dados, Conector fora da página |
| Formas de faixa e estrela | Faixa, Faixa ondulada, estrelas de 5 e 8 pontas, Explosão, Selo |
| Formas de balão | Balão retangular, Balão arredondado e Balão oval, Balão de pensamento |

1. Escolha a ferramenta e a forma na barra de propriedades.
2. Arraste a forma.
3. Arraste a alça vermelha para alterá-la (recuo, espessura, ponta do balão etc.).

Se você escolher outra forma na lista enquanto uma forma estiver selecionada, a forma é substituída.

## Texto {#tool-text}

A ferramenta **Texto** (`F8`):

- **Clicar** coloca texto artístico; a linha de base da primeira linha fica no ponto do clique.
- **Arrastar** desenha um quadro para texto de parágrafo.
- **Clicar em um texto existente** o edita nessa posição.

`Esc`, um clique fora ou trocar de ferramenta encerra a edição; só então é criado um passo de desfazer. A barra de propriedades mostra fonte, tamanho da fonte, negrito, itálico, sublinhado e alinhamento. Todo o resto, inclusive vincular quadros, está no capítulo [Texto](06-text.md).

## Tabela {#tool-table}

- Arraste uma tabela com **Tabela**. As linhas e colunas vêm de **Ferramentas > Opções …**, página **Ferramenta Tabela**.
- Um clique em uma célula inicia a edição; digite o texto. Com a ferramenta Seleção, basta um clique duplo na célula. O cursor fica no fim do conteúdo, e o que você digitar é acrescentado.
- `Ctrl+A` seleciona todo o conteúdo da célula; a próxima digitação o substitui, `Backspace` ou `Del` esvazia a célula, uma tecla de seta desfaz a seleção.
- Dependendo da opção, `Tab` salta para a próxima célula ou insere um caractere de tabulação; `Shift+Tab` volta. As teclas de seta trocam de célula se a célula estiver vazia.
- `Shift`+clique ou arrastar sobre as células seleciona um intervalo.
- Uma cor da paleta (clique esquerdo) colore o fundo da célula atual.
- `Esc` ou um clique fora encerra a edição.
- **Estilo de tabela** na barra de propriedades configura a tabela inteira a partir de uma cor de destaque: estilo (Linhas, Faixas, Arredondado, Moldura, Grade, Só linha do cabeçalho, Simples), linha de título, de cabeçalho e de total, primeira coluna e **Cor de destaque …**. As novas linhas adotam o estilo; as cores próprias das células têm prioridade (veja [Tabelas na perspectiva "Simples"](21-einfach.md#simple-elemente-tables)).

### Colar do Excel ou do Calc {#table-paste}

Copie células no Excel ou no LibreOffice Calc e cole-as no TANGENTA com `Ctrl+V`:

- **Nada selecionado:** o TANGENTA reconhece as células como tabela (não como imagem) e abre **Importar tabela**; lá você escolhe a área visível.
- **Uma tabela selecionada:** apenas os valores são substituídos, a partir da primeira célula. Fonte, cores, bordas e larguras das colunas permanecem; as linhas ou colunas que faltarem são adicionadas no formato da última. Assim você atualiza uma tabela bem formatada com números novos.
- **Tabela em edição:** os valores começam na célula atual; depois, o intervalo colado fica selecionado.
- Uma única célula sem tabela selecionada vira texto. **Editar > Colar especial …** também oferece **Tabela (Excel, Calc)** ou **Imagem** para escolher.

### Criar nova tabela {#dlg-new-table}

**Tabela > Criar nova tabela …** cria uma tabela no centro da página atual, sem que você precise arrastá-la.

| Campo | Efeito | Padrão |
|---|---|---|
| **Linhas:** | número de linhas (1 a 200) | como em **Ferramentas > Opções … > Área de trabalho > Caixa de ferramentas > Ferramenta Tabela** |
| **Colunas:** | número de colunas (1 a 200) | idem |
| **Altura:** | altura da tabela inteira em mm; as linhas a dividem igualmente | 60 mm |
| **Largura:** | largura da tabela inteira em mm; as colunas a dividem igualmente | 120 mm |

Os campos aceitam cálculos (`297/2`). **OK** cria a tabela em um único passo de desfazer.

### Importar tabela {#dlg-table-import}

A caixa de diálogo **Importar tabela** aparece quando você cola células do Excel ou do Calc (`Ctrl+V`, nada selecionado), escolhe um arquivo de planilha com **Tabela > Importar tabela (CSV, Excel, Calc) …** ou o abre com **Arquivo > Importar …**. Na parte superior, ela indica o que será inserido ("Inserir … como tabela.").

| Campo | Efeito |
|---|---|
| **Planilha:** | só em arquivos com várias planilhas: qual planilha |
| **Importar: uma cópia dos dados, independente do arquivo** | (padrão) os valores entram uma única vez no documento |
| **Vincular: se o arquivo mudar, o TANGENTA aplica as alterações automaticamente** | a tabela permanece ligada ao arquivo. Esta opção só existe ao importar um arquivo, não a partir da área de transferência |
| **Área visível** | qual parte da tabela fica visível na página, veja [Definir a seção visível](#dlg-table-window) |

**Inserir** cria a tabela.

### Definir a seção visível {#dlg-table-window}

Uma tabela grande não precisa caber inteira na página: a seção visível determina quais linhas e colunas aparecem. Você a define na importação (área **Área visível**) ou depois, para uma tabela selecionada, com **Tabela > Seção > Definir a seção visível …** (também no menu de contexto da tabela). Os dois mostram o mesmo:

- **Visualização** como em uma planilha, com letras de coluna e números de linha. Marque com o mouse a área que deve ficar visível. A área é um quadro com alças: arrastar os cantos e as bordas a altera, arrastar por dentro a move, arrastar por fora marca uma nova área. Um clique nas letras de coluna ou nos números de linha seleciona colunas ou linhas inteiras.
- **Visível de** … **até** …: a mesma área como endereços de célula, por exemplo `A1` até `P34`.
- **Mostrar tudo**: a tabela inteira.
- **Linhas de cabeçalho fixas:** e **Colunas fixas à esquerda:** permanecem no lugar ao rolar (na visualização, com fundo azul), por exemplo a linha de títulos.
- Abaixo, um resumo, como "Visível: Linhas 1–20 de 300, mais a linha de cabeçalho 1; todas as 6 colunas." Se nem tudo estiver visível, role na página com a roda do mouse, `Shift`+roda do mouse ou as barras de rolagem da tabela.

**Aplicar** (ou **Inserir** na importação) define a seção visível.

No menu **Tabela**, você encontra **Criar nova tabela …**, **Converter texto em tabela …**, inserir, selecionar e excluir linhas e colunas, **Distribuir linhas uniformemente**, **Distribuir colunas uniformemente** e **Mesclar células** (`Ctrl+M`).

## Cota {#tool-dimension}

Três ferramentas no submenu: **Cota paralela**, **Cota horizontal ou vertical** e **Cota angular**.

1. Clique no primeiro e no segundo ponto (na cota angular, no vértice e nos dois lados). Os pontos se ajustam.
2. Defina a posição da linha de cota com o mouse e clique. Na cota horizontal ou vertical, a direção em que você arrasta decide entre horizontal e vertical.

`Esc` cancela. Defina o estilo, a precisão, as unidades, o prefixo e o sufixo do texto da cota em **Ferramentas > Opções …**, páginas **Cota** e **Cota angular**. A fonte corresponde ao padrão do texto artístico.

## Conector {#tool-connector}

**Conector de linha reta**, **Conector em ângulo reto** e **Conector em ângulo reto arredondado** ligam dois objetos, por exemplo em fluxogramas.

- Arraste do primeiro ao segundo objeto. As extremidades se ajustam aos cantos, aos pontos médios dos lados e ao centro. Fora dos objetos, uma extremidade fica livre.
- Se você mover os objetos depois, o conector os acompanha.
- **Organizar > Separar conector** (também no menu de contexto) desprende o conector dos objetos.

Em **Ferramentas > Opções …**, página **Ferramenta Conector**, ative **Usar pontos de ancoragem geométricos como pontos de ajuste** (então as extremidades também se ajustam aos nós) e defina a **Distância das linhas aos objetos**.

## Conta-gotas {#tool-eyedropper}

### Conta-gotas de cor

1. Clique em um ponto do desenho. A cor é capturada como aparece desenhada (incluindo o fundo e a transparência).
2. Depois, clique dentro de um objeto para definir o preenchimento, ou na borda dele (ou com `Shift`) para definir a cor do contorno.
3. `Ctrl`+clique ou `Esc` captura uma nova cor.

Na barra de propriedades: **Selecionar da área de trabalho** (capturar uma cor em qualquer ponto da tela) e **Adicionar à paleta**.

### Conta-gotas de atributos

Um clique em um objeto captura os atributos dele; depois disso, cada clique os aplica ao objeto clicado (`Ctrl` = capturar novamente, `Esc`). Na barra de propriedades, escolha o que é aplicado: **Propriedades (preenchimento, contorno, texto)**, **Transformações (tamanho, rotação)**, **Efeitos (transparência, desfoque)**.

## Contorno e Preenchimento {#tool-outline}

Os dois botões **Contorno** e **Preenchimento** não são ferramentas, mas submenus com comandos para a seleção. Os mesmos comandos estão em **Organizar > Contorno** e **Organizar > Preenchimento**.

| Contorno | Preenchimento |
|---|---|
| Caneta de contorno … (`F12`) | Preenchimento uniforme … (`Shift+F11`) |
| Cor do contorno … (`Shift+F12`) | Preenchimento gradiente … (`F11`) |
| Sem contorno | Preenchimento de padrão … |
| Linha fina, 0,25 mm, 0,5 mm, 1 mm, 2 mm | Preenchimento de textura … |
| | Sem preenchimento |

Muitas vezes é mais fácil com a paleta de cores: o clique esquerdo define o preenchimento, o clique direito o contorno. Mais no capítulo [Preenchimento e contorno](05-fuellung-kontur.md).

## Preenchimento interativo {#tool-fill}

**Preenchimento interativo** (`G`) fica no último submenu da caixa de ferramentas e cria preenchimentos gradientes diretamente no objeto.

<!-- Image: Interactive Fill with gradient line and node window -->

- Arraste sobre um objeto: é criado um preenchimento gradiente do ponto inicial ao ponto final. Você pode mover os pontos das extremidades depois. `Ctrl` ajusta o ângulo em passos de 15°.
- Clique em um nó: uma pequena janela com cor, conta-gotas, transparência e posição aparece ao lado do nó. Um clique em uma cor da paleta colore o nó selecionado.
- Clicar duas vezes na linha do gradiente adiciona um nó, clicar com o botão direito em um nó intermediário o remove.
- Arraste uma cor da paleta para um nó ou para a linha para colori-lo ou para adicionar um nó.

Na barra de propriedades: **Tipo de preenchimento** (Sem preenchimento, Uniforme, Linear, Radial, Cônico), **Cor inicial**, **Cor final**, **Ângulo do gradiente**, **Preenchimento da borda** e **Editar preenchimento gradiente … (F11)**.

## Preenchimento de malha {#tool-mesh}

**Preenchimento de malha** (`M`) colore um objeto por meio de uma grade de nós.

1. Selecione um objeto e clique dentro dele com a ferramenta. É criada uma malha com as colunas e linhas definidas nas opções (página **Preenchimento de malha**).
2. Clique nos nós (`Shift` adiciona, uma moldura seleciona vários) e arraste-os.
3. Clique em uma cor da paleta: ela colore os nós selecionados (sem seleção, todos).

`Ctrl+A` seleciona todos os nós, `Del` exclui a malha, `Esc` limpa a seleção de nós. Na barra de propriedades: **Número de colunas da malha**, **Número de linhas da malha** (as cores são mantidas) e **Limpar preenchimento de malha**.

## Preenchimento inteligente {#tool-smartfill}

**Preenchimento inteligente** transforma uma área fechada em um objeto separado. Clique dentro de uma área delimitada por quaisquer linhas: formas fechadas, linhas e curvas abertas, inclusive em grupos. O TANGENTA cria um novo objeto de curva fechada exatamente com essa forma, por cima. Os originais permanecem.

Na barra de propriedades:

- **Preenchimento:** Padrão, Especificar (com cor de preenchimento) ou Nenhum.
- **Contorno:** Padrão, Especificar (com largura e cor do contorno) ou Nenhum.
- **Lacuna:** lacunas até essa largura contam como fechadas.
- **Dentro dos contornos** (botão): a nova área termina na borda interior visível das linhas grossas em vez de na linha central delas – útil para logotipos feitos de traços fortes.

[Vídeo: Letra T como uma fita dobrada – Preenchimento inteligente e preenchimento gradiente](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vídeo: Monograma em anel de quatro cores: Preenchimento inteligente com linhas-guia abertas](https://www.youtube.com/watch?v=jchlvRJj8hI)

## Ferramentas de efeitos interativos {#tool-effects}

As ferramentas de efeitos ficam no mesmo submenu do Preenchimento interativo. Elas agem sobre o objeto em que você começa a arrastar. O capítulo [Efeitos](07-effekte.md) descreve os próprios efeitos.

### Mistura

Arraste de um objeto até outro. Entre eles são criados passos intermediários que fazem a transição uniforme de forma, preenchimento e contorno. Se você alterar o início ou o fim, os passos acompanham. Na barra de propriedades: **Etapas da mistura**, **Direção da mistura (rotação)**, **Novo caminho: anexar a mistura a um caminho**, **Inverter a ordem (fim por baixo)**; em uma mistura em um caminho, também **Separar do caminho**, **Mistura ao longo de todo o caminho** e **Girar todos os objetos (conforme o caminho)**.

[Vídeo: Mola espiral a partir de dois círculos: mistura ao longo de um caminho](https://www.youtube.com/watch?v=AO6bjf3GnCc)

### Contorno

Arraste da borda do objeto para fora ou para dentro. Na barra de propriedades: **Para o centro**, **Contorno interno**, **Contorno externo**, **Etapas do contorno**, **Deslocamento do contorno**, **Cor de preenchimento do contorno**, **Cor da linha do contorno** e **Limpar contorno**.

### Distorcer

Arraste para longe do objeto; o comprimento do arrasto determina a intensidade. Escolha o tipo na barra de propriedades:

- **Empurrar e puxar** – arrastado para fora, o contorno se abaúla para fora; arrastado para dentro, ele se abaúla para dentro.
- **Zíper** – com **Frequência do zíper** e as opções **Aleatório**, **Suave** (ondas em vez de zigue-zagues) e **Local** (a amplitude diminui do centro para fora).
- **Torção**

[Vídeo: Letreiro 3D com ranhuras a partir de linhas – Perspectiva, Distorcer, Mistura](https://www.youtube.com/watch?v=pBJzuD48PWU)

### Sombreamento

Arraste para longe do objeto: é criada uma sombra plana com esse deslocamento. Se você começar na borda inferior ou superior, é criada uma sombra em perspectiva. As sombras existentes mostram uma alça inicial e uma alça final; você pode mover a alça final. Na barra de propriedades: **Predefinições** (por exemplo Plano inferior direito, Brilho (centro), Perspectiva superior, Borda interna, Brilho interno), **Tipo de sombra** (Sombreamento ou Sombra interna), ângulo, estiramento, esmaecimento, deslocamento, **Opacidade da sombra**, **Difusão da sombra**, **Cor da sombra**, **Modo de mesclagem da sombra** e **Limpar sombra**.

### Sombra em bloco

Arraste a partir do objeto em uma direção: é criada uma sombra sólida e plana. Você pode mover a alça final para alterar a direção e a profundidade. Na barra de propriedades: **Profundidade da sombra em bloco**, **Direção da sombra em bloco**, **Cor da sombra em bloco**, **Expandir sombra em bloco**, **Simplificar: omitir a parte sob o objeto**, **Remover furos**, **Incluir o contorno do objeto**, **Separar sombra em bloco (Ctrl+K)** e **Limpar sombra em bloco**.

### Envelope

Oito alças (cantos e pontos médios dos lados) deformam o envelope do objeto. O próprio objeto é preservado; o texto continua sendo texto. Na barra de propriedades: **Predefinições** (Arco para cima, Abaulamento, Bandeira, Perspectiva, Círculo, Coração, Onda …), os modos **Modo linha reta**, **Modo arco simples**, **Modo arco duplo**, **Modo sem restrições**, o **Modo de mapeamento** (Livre, Horizontal, Original, Massa, Vertical), além de **Adicionar novo envelope**, **Criar envelope a partir do objeto** e **Limpar envelope**.

[Vídeo: Curvar texto em uma forma: envelope a partir de objeto, gradiente dourado e contorno duplo](https://www.youtube.com/watch?v=mULVFW4GiXg)

### Extrusão

Arraste a partir do objeto em direção ao ponto de fuga. Em uma extrusão existente, mova o ponto de fuga (cruz). Na barra de propriedades: **Tipo de extrusão** (Pequeno atrás (ponto de fuga) ou Paralelo atrás), **Profundidade da extrusão**, **Cor da extrusão**, **Iluminação (sombreado das laterais)**, **Girar extrusão** (arraste a esfera, com `Shift` em torno do eixo de visão, ou digite os ângulos X, Y, Z), **Redefinir rotação** e **Limpar extrusão**.

### Transparência e Desfoque

**Transparência** e **Desfoque** funcionam da mesma forma: arraste sobre um objeto para criar um gradiente linear (de opaco a transparente ou de nítido a desfocado). Você pode mover os pontos das extremidades depois; `Ctrl` ajusta o ângulo em passos de 15°. Um clique em um ponto de extremidade da transparência mostra uma janela com o valor dele.

Na barra de propriedades, escolha o tipo (Nenhum, Uniforme, Linear, Radial, Cônico e, na transparência, também Padrão), os valores **Início** e **Fim** e, na transparência, o **Modo de mesclagem**.

> **Dica:** **Efeitos > Adicionar perspectiva** inicia outra ferramenta interativa: quatro alças de canto distorcem o objeto em perspectiva. Para isso, o objeto é convertido em curvas; `Esc` conclui.

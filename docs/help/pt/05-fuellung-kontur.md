# Preenchimento e contorno

Todo objeto tem um preenchimento (a área) e um contorno (a linha da borda). Este capítulo mostra como escolher cores, criar preenchimentos gradientes, padrões e preenchimentos de malha e definir contornos com largura, estilo de linha, cantos e pontas de seta.

## Visão geral

Você chega ao preenchimento e ao contorno de várias formas:

- **Paleta de cores** na borda direita da janela: o clique esquerdo preenche, o clique direito colore o contorno.
- **Organizar > Preenchimento** e **Organizar > Contorno**, com todos os tipos de preenchimento e comandos de contorno. Os mesmos comandos estão nos submenus **Preenchimento** e **Contorno** da caixa de ferramentas.
- **Barra de propriedades**: largura do contorno, estilo de linha e pontas de seta do objeto selecionado.
- **Janela de encaixe Propriedades do objeto** (`Alt+Enter`): preenchimento, contorno, transparência e modo de mesclagem em um só lugar.

| Comando | Atalho |
|---|---|
| Preenchimento uniforme … | `Shift+F11` |
| Preenchimento gradiente … | `F11` |
| Caneta de contorno … | `F12` |
| Cor do contorno … | `Shift+F12` |
| Preenchimento interativo (ferramenta) | `G` |
| Preenchimento de malha (ferramenta) | `M` |
| Propriedades do objeto | `Alt+Enter` |

> **Dica:** Se nada estiver selecionado quando você escolher uma cor, ela se torna o padrão para os objetos que você desenhar depois.

## Paleta de cores

A paleta de cores mostra as cores padrão como amostras de cor. A amostra **Nenhuma** (riscada) remove o preenchimento ou o contorno.

- **Clique esquerdo** em uma amostra de cor: preenchimento dos objetos selecionados.
- **Clique direito** em uma amostra de cor: cor do contorno dos objetos selecionados.
- **Arrastar uma cor**: se você arrastar uma amostra de cor com o botão esquerdo do mouse até um objeto, esse objeto recebe a cor como preenchimento – mesmo que não esteja selecionado. Com a ferramenta **Preenchimento interativo**, uma cor arrastada colore um nó do preenchimento gradiente ou adiciona um novo nó na linha do gradiente.
- O botão no topo da paleta (**Expandir paleta de cores**) mostra todas as cores em colunas lado a lado.
- Se nem todas as cores couberem na barra, role com as setas ou com a roda do mouse.
- Quando você passa o mouse sobre uma amostra de cor, a dica de ferramenta mostra o nome, os valores RGB e o valor hexadecimal da cor.

Você adiciona cores próprias com o **Conta-gotas de cor** (veja "Capturar cores com o conta-gotas" abaixo).

<!-- Image: color palette, expanded on the right, with a tooltip over a color swatch -->

## Paleta do documento

A **paleta do documento** é a barra de cores embaixo, acima da barra de status (**Janela > Paleta do documento**). Ela pertence ao documento e é salva com ele.

- Na frente ficam **+** (nova cor) e o campo **nenhuma**, seguidos das suas **cores próprias**. Depois de uma linha fina, aparecem automaticamente todas as outras cores usadas no documento (preenchimentos, cores de gradientes, contornos, cores de texto).
- O **clique esquerdo** colore o preenchimento da seleção, o **clique direito** o contorno. Uma amostra pode ser arrastada para a área de desenho exatamente como na paleta de cores.
- **Nova cor**: clique em **+** para abrir a caixa de diálogo de cores.
- **Trazer cores da paleta de cores**: arraste uma amostra da paleta de cores à direita (ou da caixa de diálogo de cores) para a paleta do documento.
- **Menu**: clique com o botão direito em um ponto vazio ou mantenha o botão direito pressionado sobre uma amostra. Ele oferece **Nova cor …**, **Adicionar cores da seleção**, para as cores próprias **Editar cor …** e **Remover da paleta** e, para as cores usadas, **Manter a cor na paleta**.

As alterações na paleta do documento podem ser desfeitas.

## Escolher uma cor {#dlg-color}

A caixa de diálogo de cores aparece sempre que você define uma única cor: com **Organizar > Preenchimento > Preenchimento uniforme …** (`Shift+F11`), **Organizar > Contorno > Cor do contorno …** (`Shift+F12`) e em todos os campos de cor de outras caixas de diálogo.

A caixa de diálogo tem duas abas:

- **Modelos**: em **Modelo:**, escolha entre RGB e HSB. No campo grande, você define a saturação e o brilho; na faixa vertical ao lado, o matiz.
- **Paletas**: a **Paleta RGB padrão** em forma de grade. Com o controle deslizante **Tonalidade:**, você clareia a cor escolhida (100 = cor plena).

No lado direito da caixa de diálogo:

- **Conta-gotas** (ícone no canto superior esquerdo): clique nele e depois em qualquer lugar da tela para capturar uma cor – mesmo fora do TANGENTA.
- **Visualização**: a cor anterior em cima, a nova cor embaixo.
- **Hex**: o valor da cor como número hexadecimal, por exemplo `1F5FAE`. Você pode digitá-lo diretamente.
- Três campos numéricos com os valores do modelo escolhido (R, G, B ou H, S, B).
- **Nome:** escolha uma cor com nome da paleta padrão.

Confirme com **OK**.

## Preenchimento uniforme

Um preenchimento uniforme é uma única cor.

1. Selecione o objeto.
2. Clique em uma cor da paleta – ou escolha **Organizar > Preenchimento > Preenchimento uniforme …** (`Shift+F11`) e defina a cor na [caixa de diálogo de cores](#dlg-color).

**Organizar > Preenchimento > Sem preenchimento** torna o interior do objeto transparente; só o contorno continua visível.

## Preenchimento gradiente {#dlg-gradient}

Um preenchimento gradiente passa de uma cor para outra, por quantas cores intermediárias você quiser. Abra a caixa de diálogo com **Organizar > Preenchimento > Preenchimento gradiente …** (`F11`). Se o objeto ainda não tiver um preenchimento gradiente, a caixa de diálogo começa com um preenchimento linear da cor de preenchimento anterior até o branco.

Configurações da caixa de diálogo **Preenchimento gradiente**:

| Campo | Efeito |
|---|---|
| **Tipo:** | **Linear** (reto), **Radial** (circular a partir do centro) ou **Cônico** (em volta do ponto central) |
| **Deslocamento do centro** – **Horizontal:** / **Vertical:** | move o centro dos preenchimentos radiais e cônicos, em porcentagem do tamanho do objeto |
| **Ângulo:** | direção do preenchimento em graus |
| **Preenchimento da borda:** | parte no início e no fim que mostra a cor final sem alteração (0 a 49 %) |

Em **Mistura de cores**, escolha:

- **Duas cores**: **De:** e **Até:** definem a cor inicial e a final; o controle deslizante **Ponto médio:** move o ponto em que as duas cores se misturam meio a meio.
- **Personalizado**: na barra de cores, você adiciona quantas paradas de cor quiser. Um clique seleciona uma parada de cor, arrastar a move, um clique duplo adiciona uma nova, `Del` exclui a selecionada. Para a parada selecionada, defina **Posição:** (em %) e **Cor:**.

A visualização mostra o preenchimento nas proporções do objeto.

![Caixa de diálogo Preenchimento gradiente com um preenchimento personalizado de três paradas de cor](img/dlg-gradient.png)

### Editar o preenchimento diretamente no objeto

Com a ferramenta **Preenchimento interativo** (`G`), você cria preenchimentos gradientes diretamente na área de desenho; veja também [Ferramentas](03-werkzeuge.md#tool-fill).

1. Selecione o objeto e pressione `G`.
2. Arraste sobre o objeto: é criado um preenchimento linear da cor de preenchimento anterior até o branco ao longo da linha arrastada.
3. Arraste os pontos das extremidades para alterar a direção e o comprimento.

Outras ações:

- **Clicar em um nó**: aparece ao lado do nó uma pequena janela com a cor, o conta-gotas, a transparência do nó e – nos nós intermediários – a posição dele.
- **Clicar duas vezes na linha do gradiente**: adiciona ali um nó com a cor desse ponto.
- **Clicar com o botão direito em um nó intermediário** ou pressionar `Del`: remove-o.
- **Clicar em uma cor da paleta** enquanto um nó está selecionado: colore o nó.
- **Arrastar uma cor da paleta até um nó ou até a linha**: colore o nó ou adiciona um novo nó nessa cor.
- Com duas cores, mova o ponto médio com o controle deslizante no meio da linha.

Na barra de propriedades, você define **Tipo de preenchimento** (Sem preenchimento, Uniforme, Linear, Radial, Cônico), **Cor inicial**, **Cor final**, **Ângulo do gradiente** e **Preenchimento da borda**. **Preenchimento gradiente …** abre a caixa de diálogo.

[Vídeo: Letra T como uma fita dobrada – Preenchimento inteligente e preenchimento gradiente](https://www.youtube.com/watch?v=kMmbYMK-XjA)
[Vídeo: Infográfico com fitas de papel dobradas – preenchimentos gradientes, realce e matiz](https://www.youtube.com/watch?v=WIikt-8EeLI)
[Vídeo: Design de logotipo: gota de lótus com a ferramenta Bézier e preenchimentos gradientes](https://www.youtube.com/watch?v=WoF8l2iVe-w)

## Preenchimento de padrão e de textura {#dlg-pattern}

**Organizar > Preenchimento > Preenchimento de padrão …** e **Organizar > Preenchimento > Preenchimento de textura …** abrem a caixa de diálogo **Preenchimento de padrão e de textura**. No topo, escolha o tipo:

- **Duas cores**: um padrão da lista em duas cores. **Primeiro plano:** e **Fundo:** definem as cores.
- **Bitmap**: uma imagem é repetida lado a lado. Com **Carregar imagem …**, escolha um arquivo de imagem próprio (PNG, JPEG, BMP, GIF, TIFF).
- **Textura**: uma estrutura gerada da lista em duas cores (**Cor 1:**, **Cor 2:**). **Aleatorizar** cria uma nova variante da mesma textura.

**Bloco:** define o tamanho de um bloco do padrão em milímetros. A visualização à direita mostra o resultado.

<!-- Image: Pattern and Texture Fill dialog with a texture selected -->

## Preenchimento de malha

Um preenchimento de malha coloca uma grade de nós sobre o objeto; cada nó tem a sua própria cor, e as cores se misturam suavemente entre eles. Isso cria transições de cor em várias direções, por exemplo para realces ou tecidos.

1. Escolha a ferramenta **Preenchimento de malha** (`M`); veja também [Ferramentas](03-werkzeuge.md#tool-mesh).
2. Clique dentro do objeto. A malha é criada com a cor de preenchimento anterior.
3. Clique em um nó e depois em uma cor da paleta.

Outras ações:

- **Arrastar nós**: move os nós selecionados.
- `Shift`+clique: adiciona nós à seleção ou os remove dela.
- Arrastar dentro do objeto ao lado dos nós: moldura de seleção sobre vários nós.
- Na barra de propriedades, defina o **Número de colunas da malha** e o **Número de linhas da malha**. **Limpar malha** volta a ser um preenchimento uniforme.

O padrão para novas malhas está em **Ferramentas > Opções … > Área de trabalho > Caixa de ferramentas > Preenchimento de malha**.

<!-- Image: ellipse with mesh fill, mesh with selected nodes -->

## Contorno

O contorno é a linha que delimita um objeto ou que forma uma linha aberta.

O caminho rápido:

- **Clique direito** em uma cor da paleta: cor do contorno.
- **Organizar > Contorno**: **Linha fina**, **0,25 mm**, **0,5 mm**, **1 mm**, **2 mm** definem a largura diretamente; **Sem contorno** o remove.
- **Barra de propriedades**: o campo **Largura do contorno** e a lista **Estilo de linha**. Em linhas com extremidades abertas, são adicionados **Ponta de seta no início** e **Ponta de seta no fim**.

Se quiser continuar editando o contorno como um objeto separado e preenchível, escolha **Organizar > Converter contorno em objeto** (`Ctrl+Shift+Q`).

### Caneta de contorno {#dlg-outline-pen}

Você encontra todas as configurações de contorno na caixa de diálogo **Caneta de contorno**: **Organizar > Contorno > Caneta de contorno …** (`F12`).

| Configuração | Efeito |
|---|---|
| **Cor:** | cor do contorno; **Sem contorno** remove o contorno |
| **Largura:** | largura da linha em mm |
| **Estilo:** | sólida ou tracejada/pontilhada |
| **Cantos** | **Pontiagudo**, **Arredondado** ou **Chanfrado** |
| **Pontas da linha** | **Plana**, **Arredondado** ou **Quadrada** |
| **Posição do contorno** | **Centralizado** no caminho, totalmente **Interno** ou totalmente **Externo** |
| **Pontas de seta** – **Início:** / **Fim:** | ponta de seta nas extremidades da linha, por exemplo Seta aberta, Triângulo, Farpa, Círculo, Quadrado, Losango, Barra, Seta dupla, Ponto |
| **Atrás do preenchimento** | o contorno fica atrás do preenchimento; de contornos largos, só a metade externa continua visível |
| **Dimensionar com o objeto** | a largura do contorno aumenta e diminui quando você dimensiona o objeto |
| **Caligrafia** – **Esticar:** / **Ângulo:** | dá à ponta a forma de uma elipse: abaixo de 100 %, a ponta fica mais achatada, e o ângulo a gira. Assim a linha fica mais grossa ou mais fina conforme a direção. **Padrão** volta a 100 % e 0° |
| **Largura variável** | a largura muda ao longo da linha: predefinições como **Afilado nas duas pontas**, **Afilado no fim**, **Bojudo**, **Estrangulado** ou **Pincelada**. No perfil abaixo, arraste os pontos (largura como múltiplo da largura do contorno); um clique duplo adiciona um ponto, um clique direito o remove |

A **Visualização:** à direita mostra uma área e uma linha aberta com as configurações atuais.

![Caixa de diálogo Caneta de contorno com pontas de seta e ponta caligráfica](img/dlg-outline-pen.png)

[Vídeo: Curvar texto em uma forma: envelope a partir de objeto, gradiente dourado e contorno duplo](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Propriedades do objeto {#docker-properties}

A janela de encaixe **Propriedades do objeto** mostra as propriedades mais importantes da seleção e permite alterá-las diretamente. Abra-a com **Editar > Propriedades do objeto** (`Alt+Enter`) ou **Janela > Janelas de encaixe > Propriedades do objeto**.

No topo aparece o que está selecionado (um objeto com o seu tipo, ou o número de objetos). Abaixo disso:

| Campo | Efeito |
|---|---|
| **Nome:** | nome próprio do objeto; ele aparece no Gerenciador de objetos e na barra de status (somente para um único objeto) |
| **Preenchimento:** | mostra o tipo ou a cor do preenchimento; um clique abre a caixa de diálogo de cores para um preenchimento uniforme |
| **Contorno:** | mostra a cor do contorno; um clique abre a caixa de diálogo de cores |
| **Largura do contorno:** | largura em mm |
| **Estilo de linha:** | **Sólida** ou um dos estilos tracejados |
| **Transparência:** | transparência uniforme em porcentagem |
| **Modo de mesclagem:** | como o objeto é combinado com o que está abaixo dele; veja [Efeitos](07-effekte.md) |
| **Desfoque:** | desfoque gaussiano em mm |
| **Bloqueado** | bloqueia o objeto contra seleção e alterações |
| **Link:** | endereço web, endereço de e-mail, número de telefone ou `#seite-N`; endereços inválidos ficam com contorno vermelho e não alteram nada. **…** abre a caixa de diálogo [Link](04-objekte.md#dlg-link) |
| **Texto alternativo:** | breve descrição para leitores de tela; **…** abre a caixa de diálogo [Texto alternativo](04-objekte.md#dlg-alt-text) |

## Capturar cores com o conta-gotas

Os conta-gotas compartilham um submenu na caixa de ferramentas; veja também [Ferramentas](03-werkzeuge.md#tool-eyedropper).

### Conta-gotas de cor

1. Escolha o **Conta-gotas de cor**.
2. Clique em um ponto do desenho. A cor é capturada e aparece como uma amostra de cor ao lado do ponteiro do mouse; o ponteiro vira um balde de tinta.
3. Clique dentro de um objeto para preenchê-lo com a cor. Um clique na borda do objeto (ou com a tecla `Shift` pressionada) define, em vez disso, a cor do contorno.

- `Ctrl`+clique captura uma nova cor, `Esc` descarta a cor capturada.
- **Selecionar da área de trabalho** na barra de propriedades: captura uma cor em qualquer ponto da tela, mesmo em outro programa.
- **Adicionar à paleta**: a cor capturada aparece como cor própria na paleta de cores.

### Conta-gotas de atributos

O **Conta-gotas de atributos** transfere propriedades inteiras de um objeto para outros.

1. Na barra de propriedades, escolha o que é transferido: **Propriedades (preenchimento, contorno, texto)**, **Transformações (tamanho, rotação)** e/ou **Efeitos (transparência, desfoque)**.
2. Clique no objeto de origem.
3. Clique, um após o outro, nos objetos que devem receber as propriedades.

`Ctrl`+clique captura um novo objeto de origem, `Esc` conclui.

### Copiar propriedades {#dlg-copy-properties}

**Editar > Copiar propriedades de …** transfere propriedades de forma específica para os objetos selecionados: marque **Caneta de contorno (largura, estilo de linha, setas)**, **Cor do contorno**, **Preenchimento** e/ou **Propriedades do texto** e depois clique no objeto do qual vêm as propriedades.

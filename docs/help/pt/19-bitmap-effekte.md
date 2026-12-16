# Efeitos de bitmap em detalhe

Este capítulo descreve cada diálogo de efeito dos menus **Bitmaps** e **Efeitos** com todos os campos, seus intervalos, valores padrão e efeitos. Uma visão geral dos grupos está em [Efeitos de bitmap](08-bitmaps.md#dlg-bitmap-effects).

## Como os diálogos funcionam

Todos os diálogos de efeito têm a mesma estrutura (veja também [Diálogos com visualização](08-bitmaps.md)):

- À esquerda fica a visualização; à direita ficam os campos e, abaixo deles, um histograma do resultado. Abaixo da visualização, você alterna entre **Somente resultado** e **Antes/depois**. Em Antes/depois, o lado esquerdo mostra o original; a linha divisória pode ser arrastada ou reposicionada com um clique na imagem. **−**, **+** e **Imagem inteira** aplicam zoom, assim como a roda do mouse; com a imagem ampliada, você desloca o recorte arrastando, e um clique duplo volta a mostrar a imagem inteira.
- Controle deslizante e campo numérico andam juntos: arraste o controle ou digite o valor. Campos com "(1/0)" no nome são interruptores: 1 = ligado, 0 = desligado. Diálogos com muitos controles deslizantes os mostram em uma área com rolagem.
- Um clique em uma amostra de cor abre o [diálogo de cores](05-fuellung-kontur.md#dlg-color).
- **Redefinir** restaura os valores padrão das tabelas abaixo. Somente os diálogos **Cilindro** e **Curvatura de página** não têm esse botão.
- **OK** aplica o efeito, **Cancelar** o descarta.
- **Em uma imagem**, o efeito altera os pixels em resolução total. Isso é uma única etapa de desfazer (`Ctrl+Z`). Efeitos complexos são calculados em segundo plano; se demorar mais, aparece uma janela de progresso com **Cancelar**.
- **Em um objeto vetorial, um texto ou um grupo**, o efeito é anexado como efeito ao vivo; o objeto continua editável. Na janela de encaixe **Efeitos**, você o reabre com um clique duplo, o desativa, altera a ordem ou o exclui (veja [Efeitos](07-effekte.md#docker-effects)).
- **Valores em pixels** (indicados nas tabelas com "pixels" no intervalo): em uma imagem, eles se referem aos pixels dessa imagem. Em efeitos ao vivo, eles se referem a 300 dpi, ou seja, cerca de 12 pixels por milímetro. Se o TANGENTA rasterizar de forma mais fina ou mais grossa conforme o zoom ou a saída, ele converte esses valores, para que o efeito mantenha o mesmo tamanho.
- Efeitos com elemento aleatório (por exemplo Adicionar ruído, Difundir, Vento, Ladrilhos, Cristalizar) geram sempre o mesmo padrão com os mesmos valores.
- Em **Ferramentas > Opções > Global > Efeitos de bitmap**, você define com qual visualização os diálogos são abertos (**Modo de visualização ao abrir**) e se eles mostram os valores usados por último.

## Modo {#fx-group-mode}

Em **Bitmaps > Modo**, você converte as cores de uma imagem. **Tons de cinza (8 bits)** e **Tons de cinza (16 bits)** atuam sem diálogo: cada pixel fica cinza de acordo com seu brilho; com 8 bits, arredondado para 256 níveis.

### Preto e branco {#fx-mode-bw}

**Bitmaps > Modo > Preto e branco (1 bit) …**

Transforma a imagem em preto e branco puros. As áreas transparentes continuam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Limiar:** | 0 a 255 (128) | Pixels cujo brilho atinge esse valor ficam brancos; todos os outros, pretos. Mais alto = mais preto. |

Se linhas escuras finas se perderem, aumente o limiar; se a imagem ficar escura demais, diminua-o.

### Duotônico {#fx-mode-duotone}

**Bitmaps > Modo > Duotônico (8 bits) …** e **Bitmaps > Modo > Duotônico (16 bits) …**

Converte a imagem, de acordo com seu brilho, em duas cores de impressão sobre papel branco; as cores se sobrepõem como na impressão. A cor 1 cobre as sombras, a cor 2 os meios-tons. As duas entradas de menu abrem o mesmo diálogo: com 8 bits, o resultado é arredondado para 256 níveis por canal; com 16 bits, ele mantém a profundidade total.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Cor 1 (sombras):** | amostra de cor (#000000, preto) | cor dos tons escuros |
| **Cor 2:** | amostra de cor (#965f28, um marrom) | cor dos meios-tons |
| **Peso da cor 2:** | 0 a 100 (50) | Mais alto = a cor 2 fica mais forte e avança mais nos tons claros, a cor 1 recua para os tons mais profundos. Mais baixo = mais cor 1. |

## Ajustar e Correção {#fx-group-adjust}

**Efeitos > Ajustar** e **Efeitos > Correção** contêm correções de cor e de tons. Uma visão geral breve está em [Mais correções de cor](08-bitmaps.md#dlg-color-corrections). Atuam sem diálogo:

- **Realce de contraste**: estica os brilhos de todos os canais em conjunto para a faixa completa; as cores permanecem.
- **Dessaturar**: converte a imagem em tons de cinza.
- **Inverter** (em **Efeitos > Correção**): cria um negativo.

**Curva de tons …** é descrita na seção [Curva de tons](08-bitmaps.md#dlg-tone-curve).

### Equalização local {#fx-adjust-localequalize}

**Efeitos > Ajustar > Equalização local …**

Equaliza o brilho por áreas: o TANGENTA divide a imagem em janelas do tamanho definido, redistribui os brilhos em cada janela e faz uma transição suave entre as janelas. Assim, partes apagadas da imagem ganham contraste. O reforço é limitado, para que o ruído não se destaque. As cores apenas ficam mais claras ou mais escuras; pixels transparentes não são afetados.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Largura (pixels):** | 4 a 2000 pixels (100) | largura de uma janela |
| **Altura (pixels):** | 4 a 2000 pixels (100) | altura de uma janela |

Janelas pequenas atuam de forma muito local; uma janela do tamanho da imagem equaliza a imagem inteira em conjunto.

### Equilíbrio amostra/destino {#fx-adjust-sampletarget}

**Efeitos > Ajustar > Equilíbrio amostra/destino …**

Corrige dominantes de cor e tons por meio de três pares de cores: para sombras, meios-tons e realces, você coleta uma **Amostra** da imagem e define qual cor ela deve ter no resultado (**Destino**). O TANGENTA traça, para cada canal de cor, uma curva pelos três pares. Em cada canal vale: o que for mais escuro que a amostra das sombras recebe o valor do destino das sombras; o que for mais claro que a amostra dos realces, o valor do destino dos realces.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Sombras:** Amostra, Destino | amostras de cor (#000000 e #000000) | Amostra: cor de um ponto escuro da imagem; Destino: a cor que ele deve receber |
| **Meios-tons:** Amostra, Destino | amostras de cor (#808080 e #808080) | o mesmo para um tom médio |
| **Realces:** Amostra, Destino | amostras de cor (#ffffff e #ffffff) | o mesmo para um ponto claro |
| **Conta-gotas** (por linha) | botão | Ative o conta-gotas e clique na visualização: a cor ali se torna a amostra. Nos meios-tons, o conta-gotas define ao mesmo tempo o destino como o cinza neutro de mesmo brilho. |

> **Dica:** Com o conta-gotas dos meios-tons, clique em um ponto que deveria ser cinza, como um muro ou uma rua. Assim, você remove uma dominante de cor em uma única etapa.

### Brilho/contraste/intensidade {#fx-adjust-bci}

**Efeitos > Ajustar > Brilho/contraste/intensidade …** (`Ctrl+B`)

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Brilho:** | −100 a 100 (0) | desloca todos os tons de maneira uniforme para mais claro (+) ou mais escuro (−) |
| **Contraste:** | −100 a 100 (0) | + afasta os tons do cinza médio (escuro mais escuro, claro mais claro), − deixa a imagem mais apagada |
| **Intensidade:** | −100 a 100 (0) | clareia (+) ou escurece (−) os meios-tons; as extremidades da escala tonal permanecem |

Ao editar texto, `Ctrl+B` aplica negrito em vez disso.

### Equilíbrio de cores {#fx-adjust-colorbalance}

**Efeitos > Ajustar > Equilíbrio de cores …** (`Ctrl+Shift+B`)

Desloca as cores entre cores opostas, sobretudo nos meios-tons; sombras e realces mudam menos. Com isso, você compensa dominantes de cor.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Ciano – Vermelho:** | −100 a 100 (0) | + mais vermelho, − mais ciano |
| **Magenta – Verde:** | −100 a 100 (0) | + mais verde, − mais magenta |
| **Amarelo – Azul:** | −100 a 100 (0) | + mais azul, − mais amarelo |

Se uma foto tiver uma dominante amarela, puxe **Amarelo – Azul** um pouco para o positivo.

### Gama {#fx-adjust-gamma}

**Efeitos > Ajustar > Gama …**

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Valor de gama (×100):** | 10 a 500 (100) | o valor de gama vezes 100. 100 (= 1,0) deixa a imagem inalterada; valores mais altos clareiam os meios-tons, mais baixos os escurecem. Preto e branco permanecem. |

### Matiz/saturação/brilho {#fx-adjust-hsl}

**Efeitos > Ajustar > Matiz/saturação/brilho …** (`Ctrl+Shift+U`)

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Matiz:** | −180 a 180 (0) | gira todas as cores no círculo cromático por esse número de graus; o cinza continua cinza. ±180 resulta nas cores opostas. |
| **Saturação:** | −100 a 100 (0) | − mais pálido, em −100 totalmente cinza; + mais intenso |
| **Brilho:** | −100 a 100 (0) | + em direção ao branco, − em direção ao preto; ±100 resulta em totalmente branco ou totalmente preto |

### Cor seletiva {#fx-adjust-selectivecolor}

**Efeitos > Ajustar > Cor seletiva …**

Altera apenas uma faixa de cores, por exemplo os vermelhos, por meio das proporções das cores de impressão ciano, magenta, amarelo e preto. Os controles deslizantes valem por faixa de cores: escolha a faixa no alto, ajuste os controles e passe depois para a próxima. Todas as faixas atuam em conjunto. Um pixel pertence tanto mais a uma faixa de cores quanto mais nitidamente mostra esse matiz; os brancos são os pixels claros, os pretos os escuros e os neutros os médios, pouco coloridos.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Cores:** | Vermelhos, Amarelos, Verdes, Cianos, Azuis, Magentas, Brancos, Neutros, Pretos (Vermelhos) | qual faixa é editada; os controles deslizantes mostram seus valores |
| **Ciano (%):** | −100 a 100 (0) | + mais ciano (menos vermelho), − menos ciano |
| **Magenta (%):** | −100 a 100 (0) | + mais magenta (menos verde), − menos magenta |
| **Amarelo (%):** | −100 a 100 (0) | + mais amarelo (menos azul), − menos amarelo |
| **Preto (%):** | −100 a 100 (0) | + mais escuro, − mais claro; atua nos três canais de cor |
| **Método:** | Relativo, Absoluto (Relativo) | Relativo: a alteração se baseia na quantidade de cor existente. Absoluto: a alteração é uma quantidade fixa. |

### Substituir cores {#fx-adjust-replacecolors}

**Efeitos > Ajustar > Substituir cores …**

Substitui uma cor, junto com as cores semelhantes, por outra. As nuances são preservadas: o TANGENTA desloca o matiz, a saturação e o brilho dos pixels atingidos pela diferença entre a cor antiga e a nova. Se a cor antiga for um cinza, os pixels recebem o matiz da cor nova.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Cor antiga:** | amostra de cor (#ff0000, vermelho) com o botão **Conta-gotas** | a cor que é substituída; com o conta-gotas, você clica nela na visualização |
| **Cor nova:** | amostra de cor (#0000ff, azul) | a cor que toma o seu lugar |
| **Intervalo:** | 0 a 100 (30) | quão semelhante uma cor precisa ser da antiga para ser substituída também. Na metade interna do intervalo, a substituição é total; para fora, ela diminui suavemente; 0 = somente essa cor exata. |
| **Matiz:** | −180 a 180 (0) | gira adicionalmente o matiz dos pixels substituídos (graus) |
| **Saturação:** | −100 a 100 (0) | deixa os pixels substituídos adicionalmente mais pálidos (−) ou mais intensos (+) |
| **Brilho:** | −100 a 100 (0) | deixa os pixels substituídos adicionalmente mais escuros (−) ou mais claros (+) |

### Mixer de canais {#fx-adjust-channelmixer}

**Efeitos > Ajustar > Mixer de canais …**

Recompõe cada canal de cor do resultado a partir de proporções dos três canais de entrada. Escolha no alto o **Canal de saída** e ajuste sua mistura; cada canal de saída mantém seus próprios valores. O canal de saída resulta de vermelho × proporção de vermelho + verde × proporção de verde + azul × proporção de azul + constante, dividido por 100.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Canal de saída:** | Vermelho, Verde, Azul (Vermelho) | qual canal do resultado é ajustado |
| **Vermelho (%):** | −200 a 200 (100 no canal de saída Vermelho, senão 0) | proporção do canal de entrada vermelho |
| **Verde (%):** | −200 a 200 (100 no canal de saída Verde, senão 0) | proporção do canal de entrada verde |
| **Azul (%):** | −200 a 200 (100 no canal de saída Azul, senão 0) | proporção do canal de entrada azul |
| **Constante (%):** | −100 a 100 (0) | eleva (+) ou reduz (−) o canal de saída em uma parcela fixa do valor total |

> **Dica:** Para uma imagem em tons de cinza, defina a mesma mistura nos três canais de saída, por exemplo Vermelho 30, Verde 59, Azul 11. É essa também a ponderação de **Dessaturar**.

### Posterizar {#fx-correction-posterize}

**Efeitos > Correção > Posterizar …**

Reduz o número de níveis tonais; gradientes viram degraus.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Níveis:** | 2 a 32 (4) | número de níveis tonais por canal de cor; menos níveis = áreas mais grosseiras |

Um efeito semelhante tem **Bitmaps > Traços artísticos > Posterizar …** (padrão de 6 níveis).

## Efeitos 3D {#fx-group-3d}

**Bitmaps > Efeitos 3D** deforma a imagem como se ela estivesse no espaço ou sobre uma superfície curva. O resultado mantém o tamanho da imagem.

### Rotação 3D {#fx-3d-rotate}

**Bitmaps > Efeitos 3D > Rotação 3D …**

Gira a imagem como um cartão no espaço, com encurtamento em perspectiva. A imagem girada é encaixada no formato anterior; os demais pontos ficam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Vertical (graus):** | −75 a 75 (20) | inclina a imagem em torno do eixo horizontal |
| **Horizontal (graus):** | −75 a 75 (20) | gira a imagem em torno do eixo vertical |

### Perspectiva {#fx-3d-perspective}

**Bitmaps > Efeitos 3D > Perspectiva …**

Encurta uma borda da imagem, de modo que ela pareça se afastar obliquamente em profundidade. A imagem distorcida é encaixada no formato anterior; os demais pontos ficam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Horizontal (%):** | −100 a 100 (40) | + encurta a borda direita, − a esquerda |
| **Vertical (%):** | −100 a 100 (0) | + encurta a borda superior, − a inferior |

Em 100, a borda encurtada tem apenas um décimo do comprimento da borda oposta.

### Esfera {#fx-3d-sphere}

**Bitmaps > Efeitos 3D > Esfera …**

Abaula o centro da imagem para a frente como uma esfera: em um círculo em torno do centro da imagem, cujo diâmetro corresponde ao lado menor da imagem, o centro é ampliado e a borda é comprimida. Fora do círculo, a imagem permanece inalterada.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 0 a 100 (60) | 0 = sem abaulamento, 100 = esfera completa |

### Cilindro {#fx-3d-cylinder}

**Bitmaps > Efeitos 3D > Cilindro …**

Curva a imagem em uma direção, como se ela estivesse colocada em volta de um cilindro.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Modo:** | Horizontal, Vertical (Horizontal) | Horizontal: a imagem se curva ao longo da largura (eixo vertical). Vertical: ela se curva ao longo da altura (eixo horizontal). |
| **Porcentagem:** | −100 a 100 (40) | + para fora: centro ampliado, bordas comprimidas; − para dentro: centro comprimido; 0 = inalterado |

### Curvatura de página {#fx-3d-pagecurl}

**Bitmaps > Efeitos 3D > Curvatura de página …**

Enrola um canto da imagem como uma folha de papel. O rolo é sombreado e projeta uma sombra sobre a imagem; sob o canto enrolado aparece o fundo.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Canto:** | quatro botões: superior esquerdo, superior direito, inferior direito, inferior esquerdo (inferior direito) | qual canto se enrola |
| **Direção:** | Vertical, Horizontal (Vertical) | Vertical: o canto se enrola para cima ou para baixo. Horizontal: ele se enrola para o lado. |
| **Papel:** | Opaco, Transparente (Opaco) | Opaco: o verso mostra a cor da curvatura. Transparente: a imagem transparece espelhada, clareada com a cor da curvatura. |
| **Cor da curvatura:** | amostra de cor (#ffffff, branco) | cor do verso do papel |
| **Cor de fundo:** | amostra de cor (#ffffff, branco) e interruptor **Transparente** (desligado) | o que fica visível sob o canto enrolado; com **Transparente**, o ponto continua transparente |
| **Largura (%):** | 1 a 100 (50) | até onde a área enrolada avança na largura da imagem |
| **Altura (%):** | 1 a 100 (50) | até onde a área enrolada avança na altura da imagem |

### Relevo {#fx-3d-emboss}

**Bitmaps > Efeitos 3D > Relevo …**

Faz a imagem parecer gravada em relevo: diferenças de brilho se tornam bordas com um lado claro e um lado escuro. Os contornos de áreas opacas também recebem uma borda; as áreas transparentes continuam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Outra cor:** | amostra de cor (#c8a03c, um tom dourado) | cor base do relevo quando **Cor** está em 3 |
| **Profundidade:** | 1 a 100 (20) | quanto as bordas se destacam |
| **Direção (graus):** | 0 a 359 (135) | direção do relevo: define qual lado de uma borda fica claro e qual fica escuro |
| **Cor (0 original, 1 cinza, 2 preto, 3 outra):** | 0 a 3 (0) | cor base: 0 = cores da imagem, 1 = cinza médio, 2 = preto, 3 = **Outra cor** |

### Comprimir/Inflar {#fx-3d-pinch}

**Bitmaps > Efeitos 3D > Comprimir/Inflar …**

Abaula o centro da imagem para fora ou o puxa para dentro. O efeito atua em um círculo em torno do centro da imagem, cujo diâmetro corresponde ao lado menor da imagem; fora dele, a imagem permanece inalterada.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade (− comprimir, + inflar):** | −100 a 100 (50) | + abaula o centro para fora (amplia), − o puxa para dentro (reduz) |

## Traços artísticos {#fx-group-art}

**Bitmaps > Traços artísticos** transforma a imagem em um desenho ou uma pintura. Como **Bloco de esboços**, **Carvão**, **Aquarela** e **Impressionismo** procedem é descrito no capítulo [Bitmaps](08-bitmaps.md#dlg-bitmap-effects), na seção "Desenhar e pintar como se fosse à mão". Esses efeitos levam mais tempo para calcular; enquanto isso, uma barra de progresso corre abaixo da visualização. No fim do menu está **Desenhar com IA …**, veja [Desenhar com IA](08-bitmaps.md#dlg-ai-art).

**Modelos de desenho:** Em **Bloco de esboços**, **Carvão** e **Aquarela**, o diálogo mostra no alto uma observação com o botão **Baixar modelos de desenho** quando faltam os modelos "Informative Drawings" (linhas como se fossem feitas à mão) ou o modelo de profundidade "Depth Anything V2" (o que está à frente e o que está ao longe). A observação informa o tamanho, a origem e o local de armazenamento. Os modelos são baixados e verificados uma única vez; depois disso, a observação desaparece e a visualização mostra as linhas dos modelos. Sem os modelos, o TANGENTA calcula as linhas por conta própria. A observação só aparece se o ONNX Runtime estiver presente.

### Posterizar {#fx-art-posterize}

**Bitmaps > Traços artísticos > Posterizar …**

Reduz o número de níveis de cor e torna a imagem gráfica e chapada, como um cartaz. As áreas transparentes continuam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Níveis:** | 2 a 32 (6) | número de níveis por canal de cor; menos níveis = áreas de cor maiores e uniformes |

### Carvão {#fx-art-charcoal}

**Bitmaps > Traços artísticos > Carvão …**

Desenha a imagem como desenho a carvão sobre papel claro: poucos níveis tonais em traços largos, contornos fortes, grão do papel. As áreas transparentes continuam transparentes. Sobre os modelos de desenho, veja acima.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho:** | 1 a 20 pixels (3) | largura do carvão: contornos, traços largos e grão ficam mais grosseiros |
| **Borda:** | 0 a 100 (50) | força dos contornos |
| **Detalhes (poucos – muitos):** | 0 a 100 (40) | à esquerda apenas as formas grandes, à direita cada detalhe |
| **Soltura (limpo – gestual):** | 0 a 100 (65) | à esquerda contornos limpos, à direita traços soltos e gestuais |
| **Carvão nas superfícies:** | 0 a 100 (60) | quanto carvão as superfícies recebem (traços com a lateral do carvão) |
| **Esfumar:** | 0 a 100 (50) | esfregado com o dedo na direção do traço; 0 = sem esfumar |
| **Apagar as luzes:** | 0 a 100 (50) | traços claros, levantados com a borracha nas luzes; 0 = nenhum |
| **Textura do papel:** | 0 a 100 (50) | intensidade do grão do papel; o carvão adere apenas às elevações |
| **Ângulo da mão (graus):** | −90 a 90 (−55) | direção básica dos traços, como a mão os conduz; em formas nítidas, eles seguem em parte a forma |
| **Margem aberta:** | 0 a 100 (0) | o desenho se dissolve de forma irregular no papel em direção à borda da imagem; 0 = desenhado até a borda |

### Impressionismo {#fx-art-impressionism}

**Bitmaps > Traços artísticos > Impressionismo …**

Repinta a imagem com pinceladas na maneira de um pintor. A lista **Estilo** fica no alto do diálogo. Com **Monet**, o TANGENTA pinta a imagem preparada também por transferência de estilo, com a pincelada de "Impression, soleil levant", de Monet; para isso, são necessários os modelos de transferência de estilo incluídos e o ONNX Runtime; caso contrário, **Pincelada do modelo** fica sem efeito. Em uma foto, o efeito pode levar algum tempo para calcular.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Estilo:** | Sem modelo; Monet – impressão, luz e névoa; Renoir – suave e quente; Pissarro – pinceladas densas e cruzadas; Sisley – luminoso e frio; Van Gogh – pinceladas ondulantes; Seurat – pontos de cor pura; Cézanne – planos de cor e contornos (Monet) | maneira de pintar: comprimento e direção dos traços, harmonia de cores, sombras, contornos e tela conforme o modelo |
| **Tamanho do traço (pixels):** | 3 a 100 pixels (16) | tamanho das pinceladas |
| **Coloração:** | 0 a 100 (30) | quão coloridos e quebrados os traços ficam |
| **Brilho:** | −100 a 100 (0) | mais claro ou mais escuro |
| **Resolução (detalhado – solto):** | 0 a 100 (40) | à esquerda as formas continuam legíveis, com traços finos; à direita os detalhes se dissolvem em traços maiores e névoa |
| **Comprimento do traço (curto – longo):** | 0 a 100 (50) | 50 = como o estilo escolhido, à esquerda mais curto, à direita mais longo; sem efeito em Seurat (pontos) |
| **Sombras coloridas:** | 0 a 100 (50) | sombras em direção ao azul-violeta; 50 = como o estilo. Sem efeito em "Sem modelo" e Monet. |
| **Tela visível:** | 0 a 100 (0) | a tela clara transparece entre os traços (além do estilo) |
| **Contornos:** | 0 a 100 (0) | contornos escuros além do estilo; sem efeito em Monet |
| **Pincelada do modelo:** | 0 a 100 (80) | somente em Monet: com que intensidade a transferência de estilo atua; 0 = desligada |
| **Cores (foto – modelo):** | 0 a 100 (0) | somente em Monet: à esquerda permanecem as cores da foto, à direita a imagem assume a harmonia de cores de Monet |

### Aquarela {#fx-art-watercolor}

**Bitmaps > Traços artísticos > Aquarela …**

Pinta a imagem como aquarela: aguadas do claro para o escuro, bordas escorridas, granulação no papel e, se desejado, desenho prévio a lápis. O papel branco transparece. Sobre os modelos de desenho, veja acima.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho do pincel:** | 1 a 50 pixels (5) | tamanho das aguadas |
| **Granulação:** | 0 a 100 (50) | a tinta se acumula nos poros do papel |
| **Quantidade de água:** | 0 a 100 (50) | até onde a tinta escorre e com que força as bordas das aguadas se destacam |
| **Brilho:** | −100 a 100 (0) | mais claro ou mais escuro |
| **Resolução (detalhado – solto):** | 0 a 100 (40) | à esquerda mais aguadas e mais finas, à direita áreas maiores e soltas |
| **Detalhes (poucos – muitos):** | 0 a 100 (50) | à esquerda áreas de cor calmas em vez de miudezas, à direita cada detalhe |
| **Desenho prévio a lápis:** | 0 a 100 (30) | linhas leves de lápis que transparecem através das aguadas; 0 = nenhum |
| **Reservar as luzes:** | 0 a 100 (30) | pontos muito claros continuam sendo papel branco |
| **Intensidade da cor:** | 0 a 100 (50) | 50 = cores como na imagem, à esquerda mais pálidas, à direita mais intensas |
| **Margem aberta:** | 0 a 100 (0) | a aquarela se dissolve no papel em direção à borda da imagem; 0 = pintada até a borda |

### Raspagem {#fx-art-scraperboard}

**Bitmaps > Traços artísticos > Raspagem …**

Compõe a imagem a partir de linhas claras e oblíquas sobre preto, como em um cartão de raspagem: quanto mais claro um ponto, mais largas as linhas. As áreas transparentes continuam transparentes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Densidade:** | 1 a 100 (50) | espaçamento das linhas; mais alto = linhas mais próximas |
| **Largura do traço:** | 1 a 100 (50) | quão largas as linhas ficam nas áreas claras |
| **Colorido (1/0):** | 0 a 1 (0) | 0 = linhas brancas, 1 = linhas nas cores da imagem |

### Papel ondulado {#fx-art-wavypaper}

**Bitmaps > Traços artísticos > Papel ondulado …**

Coloca a imagem sobre papel ondulado com estrutura de fibras: ondas irregulares deslocam e sombreiam levemente a imagem, e fibras claras e escuras absorvem a cor de forma diferente. O comprimento de onda depende do tamanho da imagem.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Pressão do pincel:** | 0 a 100 (50) | intensidade das ondas e da estrutura do papel |
| **Colorido (1/0):** | 0 a 1 (1) | 1 = cores da imagem, 0 = tons de cinza |

### Bloco de esboços {#fx-art-sketch}

**Bitmaps > Traços artísticos > Bloco de esboços …**

Desenha a imagem como esboço a lápis sobre papel: contornos com pressão variável, tracejado em grupos de traços, grafite levemente esfumado, muito papel branco nas luzes. As áreas transparentes continuam transparentes. Sobre os modelos de desenho, veja acima.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Largura do traço (pixels):** | 1 a 20 pixels (3) | largura do lápis; define também a largura e o espaçamento dos traços do tracejado |
| **Detalhes (poucos – muitos):** | 0 a 100 (50) | à esquerda um esboço rápido das formas grandes, à direita cada detalhe |
| **Linhas:** | 0 a 100 (70) | intensidade dos contornos; 0 = sem contornos |
| **Soltura (limpo – esboçado):** | 0 a 100 (40) | à esquerda linhas limpas e contínuas, à direita traços de esboço soltos com pequenas falhas |
| **Tracejado:** | 0 a 100 (60) | tom por meio de tracejado; 0 = somente linhas |
| **Espaçamento do tracejado (apertado – largo):** | 0 a 100 (50) | espaçamento dos traços do tracejado |
| **Direção (forma – mão):** | 0 a 100 (25) | à esquerda o tracejado segue mais a forma, à direita ele corre sempre no ângulo da mão |
| **Ângulo da mão (graus):** | −90 a 90 (−50) | direção do tracejado feito pela mão |
| **Tracejado cruzado:** | 0 a 100 (50) | tracejado adicional, transversal, nas sombras; 0 = nenhum |
| **Deixar as luzes:** | 0 a 100 (50) | quanto das áreas claras permanece papel branco |
| **Lápis (H – 6B):** | 0 a 100 (50) | dureza do lápis: à esquerda H (claro e fino), à direita 6B (macio e escuro) |
| **Textura do papel:** | 0 a 100 (50) | intensidade da textura do papel; nos vales do papel, o branco permanece |
| **Margem aberta:** | 0 a 100 (0) | o desenho se dissolve de forma irregular no papel em direção à borda da imagem; 0 = desenhado até a borda |

### Tinta a óleo {#fx-art-oilpaint}

**Bitmaps > Traços artísticos > Tinta a óleo …**

Junta pixels vizinhos em manchas de cor, como pinceladas a óleo: cada pixel recebe a cor média do nível de brilho mais frequente em sua vizinhança.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho do pincel:** | 1 a 8 (3) | raio da vizinhança em pixels da imagem rasterizada (não é convertido em efeitos ao vivo); maior = manchas mais grosseiras |
| **Níveis de cor:** | 2 a 64 (20) | em quantos níveis de brilho a vizinhança é dividida; menos = áreas maiores e mais calmas |

## Desfoque {#fx-group-blur}

### Alisar {#fx-blur-smooth}

**Bitmaps > Desfoque > Alisar …**

Alisa a imagem com um pequeno filtro de média (3 × 3 pixels), várias vezes seguidas, conforme a intensidade.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (40) | número de passagens: abaixo de 40 uma, a partir de 40 duas, a partir de 60 três, a partir de 80 quatro, em 100 cinco. Valores dentro de um mesmo nível têm o mesmo efeito. |

### Suavizar {#fx-blur-soften}

**Bitmaps > Desfoque > Suavizar …**

Mistura à imagem uma versão levemente desfocada. A opacidade continua a do original; apenas as cores ficam mais suaves.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Porcentagem:** | 1 a 100 (50) | com que intensidade a versão suave é misturada |

Mesmo em 100, o efeito continua suave. Para um desfoque acentuado, use o **Desfoque gaussiano**.

### Desfoque gaussiano {#fx-blur-gaussian}

**Bitmaps > Desfoque > Desfoque gaussiano …**

Desfoca a imagem de maneira uniforme. Em efeitos ao vivo, a área rasterizada cresce junto, para que a borda suave não seja cortada.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Raio (pixels):** | 1 a 200 pixels (10) | intensidade do desfoque; ele se estende por cerca de 1,5 vez o raio |

Para um desfoque leve, 2 a 5 pixels bastam; valores grandes borram muito o motivo.

### Desfoque de movimento {#fx-blur-motion}

**Bitmaps > Desfoque > Desfoque de movimento …**

Borra a imagem em uma direção, como se o motivo ou a câmera tivessem se movido.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Distância (pixels):** | 1 a 200 pixels (20) | comprimento do borrão |
| **Direção (graus):** | 0 a 359 (0) | 0 = horizontal, 90 = vertical. O borrão se estende igualmente para os dois lados; por isso, 0 e 180 têm o mesmo efeito. |

### Desfoque radial {#fx-blur-radial}

**Bitmaps > Desfoque > Desfoque radial …**

Borra a imagem em uma rotação em torno do centro da imagem; quanto mais para fora, mais forte.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (20) | ângulo de rotação do borrão; 100 corresponde a 30 graus |

### Desfoque de zoom {#fx-blur-zoom}

**Bitmaps > Desfoque > Desfoque de zoom …**

Borra a imagem em raios em direção ao centro da imagem; o centro permanece nítido, e o desfoque aumenta para fora.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (30) | comprimento do borrão; em 100, ele alcança um quarto do caminho até o centro da imagem |

## Transformação de cor {#fx-group-color}

### Solarizar {#fx-color-solarize}

**Bitmaps > Transformação de cor > Solarizar …**

Inverte, em cada canal de cor, os valores acima do nível (como um negativo); os valores abaixo dele permanecem.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Nível:** | 0 a 255 (128) | a partir de qual valor ocorre a inversão; 255 = sem alteração, 0 = negativo quase completo |

### Psicodélico {#fx-color-psychedelic}

**Bitmaps > Transformação de cor > Psicodélico …**

Triplica os valores de cor e os deixa transbordar: gradientes viram faixas de cor berrantes, repetidas várias vezes.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Nível:** | 0 a 255 (60) | desloca as faixas de cor; outros valores resultam em outras cores |

### Meio-tom {#fx-color-halftone}

**Bitmaps > Transformação de cor > Meio-tom …**

Converte a imagem em uma retícula de pontos pretos sobre branco: quanto mais escuro um ponto da imagem, maior o ponto da retícula. As cores se perdem. As áreas transparentes continuam transparentes e as semitransparentes mantêm sua opacidade.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho da célula (pixels):** | 2 a 100 pixels (8) | espaçamento dos pontos da retícula; maior = retícula mais grossa |

## Contorno {#fx-group-contour}

Os efeitos em **Bitmaps > Contorno** produzem uma imagem opaca em tons de cinza; as cores e a transparência do original se perdem.

### Localizar bordas {#fx-contour-findedges}

**Bitmaps > Contorno > Localizar bordas …**

Desenha as bordas da imagem em escuro sobre branco.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (50) | mais alto = bordas mais escuras; bordas fracas também ficam visíveis |

### Detectar bordas {#fx-contour-detectedges}

**Bitmaps > Contorno > Detectar bordas …**

Desenha as bordas da imagem em claro sobre preto.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (50) | mais alto = bordas mais claras; bordas fracas também ficam visíveis |

### Traçar contorno {#fx-contour-trace}

**Bitmaps > Contorno > Traçar contorno …**

Traça linhas pretas finas sobre branco em todos os pontos onde o brilho passa acima ou abaixo do limiar.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Limiar:** | 0 a 255 (128) | brilho em cujo limite as linhas surgem |

## Criativo {#fx-group-creative}

### Tecido {#fx-creative-fabric}

**Bitmaps > Criativo > Tecido …**

Tece a imagem em armação tafetá: os fios passam alternadamente por cima e por baixo dos fios transversais e assumem as cores da imagem.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho (pixels):** | 3 a 200 pixels (16) | largura de um fio |
| **Complexidade:** | 0 a 100 (50) | mais filamentos por fio (até quatro), mais torcidos e mais irregulares |
| **Brilho:** | −100 a 100 (0) | mais claro ou mais escuro |
| **Rotação (graus):** | −90 a 90 (0) | gira a direção dos fios |

### Bloco de vidro {#fx-creative-glassblock}

**Bitmaps > Criativo > Bloco de vidro …**

Mostra a imagem através de blocos de vidro: cada bloco amplia levemente o seu recorte e o distorce com ondas finas; juntas escuras e chanfros com um lado claro e um lado escuro separam os blocos.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Largura do bloco (pixels):** | 4 a 2000 pixels (60) | largura de um bloco |
| **Altura do bloco (pixels):** | 4 a 2000 pixels (60) | altura de um bloco |

### Moldura {#fx-creative-frame}

**Bitmaps > Criativo > Moldura …**

Coloca uma borda decorativa em volta da imagem. Os modelos são calculados e acompanham a escala da imagem; o resultado não depende da resolução.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Modelo de moldura:** | Papel rasgado, Pincelada, Borda suave, Selo postal, Respingos, Onda, Oval, Tesoura de picotar (Papel rasgado) | forma da borda; a lista mostra uma miniatura de cada modelo |
| **Modo:** | Máscara (borda transparente), Borda colorida (Máscara) | Máscara: a borda fica transparente. Borda colorida: a borda é pintada sobre a imagem na cor da moldura; a opacidade da imagem permanece. |
| **Cor da moldura:** | amostra de cor (#ffffff, branco) | cor da borda, somente no modo **Borda colorida** |
| **Largura da borda (%):** | 1 a 50 (12) | largura da borda em porcentagem do lado menor da imagem |
| **Opacidade (%):** | 0 a 100 (100) | com que intensidade a borda atua; abaixo de 100, a imagem continua parcialmente visível na borda |
| **Suavidade (%):** | 0 a 100 (10) | suavidade da transição entre a imagem e a borda |
| **Escala (%):** | 10 a 300 (100) | tamanho da moldura em relação à imagem; o que fica fora de uma moldura reduzida pertence à borda |
| **Rotação (graus):** | −180 a 180 (0) | gira a moldura em torno do centro da imagem |
| **Variação:** | 1 a 100 (1) | outra forma aleatória em **Papel rasgado**, **Pincelada** e **Respingos** |

[Vídeo: Foto com moldura desfiada e tom vermelho – efeito de moldura e multiplicação](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Vidro fumê {#fx-creative-smokedglass}

**Bitmaps > Criativo > Vidro fumê …**

Mostra a imagem como se estivesse atrás de um vidro colorido e fosco: a cor do vidro filtra e vela, o fosco dispersa e borra; somam-se a isso uma granulação fina e um leve brilho de luz no canto superior esquerdo.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Cor:** | amostra de cor (#202020, cinza escuro) | cor do vidro |
| **Tonalidade (%):** | 0 a 100 (50) | com que intensidade o vidro tinge; 0 = sem tingimento |
| **Desfoque (%):** | 0 a 100 (20) | intensidade do fosco; ela depende do tamanho da imagem (em 100, cerca de 2 % do lado maior). 0 = vidro límpido |

### Cristalizar {#fx-creative-crystallize}

**Bitmaps > Criativo > Cristalizar …**

Decompõe a imagem em células poligonais irregulares; cada célula recebe a cor do seu núcleo.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho da célula (pixels):** | 2 a 200 pixels (16) | tamanho aproximado de uma célula |

### Mosaico {#fx-creative-mosaic}

**Bitmaps > Criativo > Mosaico …**

Compõe a imagem a partir de tesselas quadradas na sua cor média, separadas por juntas claras.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho da tessela (pixels):** | 2 a 200 pixels (12) | comprimento do lado de uma tessela |

### Vinheta {#fx-creative-vignette}

**Bitmaps > Criativo > Vinheta …**

Faz a borda da imagem passar gradualmente para a cor escolhida; o centro não é afetado. A forma segue a proporção da imagem.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Cor:** | amostra de cor (#000000, preto) | cor para a qual a borda passa |
| **Intensidade (%):** | 0 a 100 (60) | cobertura da cor nos cantos; 100 = cantos totalmente na cor |
| **Área interna (%):** | 5 a 100 (50) | tamanho do centro não afetado; maior = a vinheta começa mais para fora |

## Distorcer {#fx-group-distort}

### Pixelizar {#fx-distort-pixelate}

**Bitmaps > Distorcer > Pixelizar …**

Compõe a imagem a partir de blocos quadrados grosseiros; cada bloco recebe a cor média dos seus pixels.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Tamanho do pixel:** | 1 a 200 pixels (10) | comprimento do lado de um bloco |

### Ondulação {#fx-distort-ripple}

**Bitmaps > Distorcer > Ondulação …**

Desloca a imagem em ondas, na horizontal e na vertical ao mesmo tempo.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Amplitude (pixels):** | 0 a 200 pixels (8) | até onde os pixels se deslocam |
| **Período (pixels):** | 2 a 1000 pixels (60) | comprimento de onda |

### Redemoinho {#fx-distort-swirl}

**Bitmaps > Distorcer > Redemoinho …**

Gira a imagem com mais força no centro; em direção aos cantos, a rotação diminui até zero.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Rotações completas:** | −10 a 10 (0) | voltas completas de 360 graus cada |
| **Graus adicionais:** | −359 a 359 (120) | ângulo que é somado |

O ângulo de rotação no centro é rotações × 360 + graus; valores negativos giram no sentido contrário.

### Vento {#fx-distort-wind}

**Bitmaps > Distorcer > Vento …**

Puxa rastros dos pixels para a direita, como se soprados pelo vento; pixels claros puxam rastros mais longos que os escuros.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 200 pixels (30) | comprimento máximo dos rastros |

### Ladrilhos {#fx-distort-tiles}

**Bitmaps > Distorcer > Ladrilhos …**

Corta a imagem em ladrilhos de mesmo tamanho e os desloca aleatoriamente uns em relação aos outros; o que fica livre é branco.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Ladrilhos por linha:** | 1 a 100 (8) | número de ladrilhos lado a lado; na vertical, há o mesmo número |
| **Deslocamento (%):** | 0 a 100 (20) | até onde os ladrilhos são deslocados aleatoriamente; 0 = sem deslocamento |

### Difundir {#fx-distort-diffuse}

**Bitmaps > Distorcer > Difundir …**

Substitui cada pixel por um pixel aleatório da sua vizinhança; as áreas ficam granuladas e as bordas, desfiadas.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Distância (pixels):** | 1 a 50 pixels (4) | distância máxima em que fica o pixel substituto |

## Ruído {#fx-group-noise}

### Adicionar ruído {#fx-noise-add}

**Bitmaps > Ruído > Adicionar ruído …**

Coloca um grão aleatório sobre a imagem. As áreas transparentes permanecem livres.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade (%):** | 0 a 100 (25) | quanto os valores de cor variam aleatoriamente; 0 = sem ruído |
| **Monocromático (1/0):** | 0 a 1 (0) | 1 = mesma variação em todos os canais (grão cinza), 0 = cada canal separadamente (ruído colorido) |

### Remover ruído {#fx-noise-median}

**Bitmaps > Ruído > Remover ruído …**

Substitui cada valor de cor pelo valor do meio (mediana) da sua vizinhança. Valores isolados fora do comum, como poeira ou pixels espúrios, desaparecem.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Raio (pixels):** | 1 a 10 (2) | tamanho da vizinhança: 1 = 3 × 3 pixels, 2 = 5 × 5 pixels etc. O valor vale em pixels da imagem rasterizada e não é convertido em efeitos ao vivo. |

Para pixels espúrios isolados, 1 ou 2 bastam; valores maiores também eliminam detalhes finos.

## Nitidez {#fx-group-sharpen}

### Nitidez {#fx-sharpen-sharpen}

**Bitmaps > Nitidez > Nitidez …**

Reforça as bordas da imagem. O efeito corresponde à **Máscara de nitidez** com o dobro da intensidade como valor percentual, raio de 1,5 pixel e limiar 0.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Intensidade:** | 1 a 100 (40) | com que intensidade as bordas são reforçadas; 40 corresponde a 80 % na Máscara de nitidez |

### Máscara de nitidez {#fx-sharpen-unsharp}

**Bitmaps > Nitidez > Máscara de nitidez …**

Aumenta a nitidez reforçando a diferença entre a imagem e uma versão desfocada dela. Com os três controles deslizantes, você controla o aumento de nitidez com mais precisão do que com **Nitidez**.

| Campo | Intervalo (padrão) | Efeito |
|---|---|---|
| **Porcentagem:** | 1 a 500 (100) | intensidade; em 100, a diferença é somada uma vez |
| **Raio (pixels):** | 1 a 50 pixels (2) | raio do desfoque para a comparação; pequeno = bordas finas, grande = halos de contraste mais largos |
| **Limiar:** | 0 a 255 (0) | diferenças abaixo desse valor não são afetadas; 0 = tudo recebe mais nitidez |

Se, ao aumentar a nitidez, surgir ruído em áreas lisas, aumente o **Limiar**.

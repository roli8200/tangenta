# Efeitos

Os efeitos alteram a aparência dos objetos sem destruir os próprios objetos: misturas, linhas de contorno, sombras, extrusões, envelopes, transparência, lentes e muito mais. A maioria dos efeitos continua ajustável até você separá-los ou convertê-los. Este capítulo descreve todos os efeitos, o SuperClip, símbolos e clones, e códigos QR.

## Visão geral

Você acessa os efeitos pelo menu **Efeitos** e pelo submenu suspenso das ferramentas interativas na caixa de ferramentas (veja [Ferramentas](03-werkzeuge.md#tool-effects)). A barra de propriedades mostra as configurações de cada efeito.

| Efeito | Menu / ferramenta | Atalho |
|---|---|---|
| Mistura | **Efeitos > Mistura** | |
| Mistura ao longo de um caminho | **Efeitos > Mistura ao longo do caminho …** | |
| Contorno | **Efeitos > Contorno** | `Ctrl+F9` |
| Envelope | **Efeitos > Envelope** | `Ctrl+F7` |
| Extrusão | **Efeitos > Extrusão** | |
| Distorção | **Efeitos > Distorção** | |
| Chanfro | **Efeitos > Chanfro …** | |
| Lente | **Efeitos > Lente …** | `Alt+F3` |
| Perspectiva | **Efeitos > Adicionar perspectiva** | |
| Transparência | **Efeitos > Transparência …** | |
| Desfoque | **Efeitos > Desfoque …** | |
| Sombreamento, sombra interna | Ferramenta **Sombreamento** | |
| Sombra em bloco | Ferramenta **Sombra em bloco** | |

Para todos os efeitos:

- **Efeitos > Limpar efeito** remove os efeitos dos objetos selecionados.
- **Efeitos > Copiar efeito > Efeitos de …** e **Efeitos > Clonar efeito > Efeitos de …**: selecione os objetos de destino, escolha o comando e clique no objeto cujos efeitos você quer aplicar.
- **Efeitos > Clonar efeito > Ligado a …** aplica os efeitos da mesma forma, mas os mantém ligados: quando você altera depois os efeitos da origem, os efeitos dos destinos também mudam. **Desligar** encerra essa ligação; os efeitos permanecem como estão.
- **Organizar > Separar** (`Ctrl+K`) separa misturas, contornos, extrusões e sombras em bloco em objetos comuns individuais.

## Mistura

Uma mistura cria uma série de etapas intermediárias entre dois objetos, que transformam gradualmente a forma e a cor de um no outro.

1. Desenhe dois objetos, p. ex. duas estrelas de cores diferentes.
2. Escolha **Efeitos > Mistura** (ou a ferramenta **Mistura**).
3. Arraste do primeiro objeto até o segundo.

Quando a mistura está selecionada, a barra de propriedades mostra:

| Campo | Efeito |
|---|---|
| **Etapas da mistura** | número de etapas intermediárias (1 a 999, padrão 20) |
| **Direção da mistura (rotação)** | gira adicionalmente as etapas intermediárias, em graus |
| **Novo caminho: anexar a mistura a um caminho** | veja abaixo |
| **Inverter a ordem (fim por baixo)** | move o objeto final para trás |

Se depois você alterar um dos dois objetos das extremidades (forma, cor, posição), a mistura acompanha.

<!-- Image: blend between two stars -->

### Mistura ao longo de um caminho

1. Selecione a mistura e um caminho (p. ex. uma curva ou um círculo) e escolha **Efeitos > Mistura ao longo do caminho …**.
2. Se apenas a mistura estiver selecionada, clique no caminho depois de escolher o comando.

Quando a mistura está anexada a um caminho, a barra de propriedades acrescenta:

- **Separar do caminho**
- **Mistura ao longo de todo o caminho**: distribui as etapas por todo o comprimento do caminho.
- **Girar todos os objetos (conforme o caminho)**: alinha cada etapa com a direção do caminho.

[Vídeo: Mola helicoidal a partir de dois círculos: mistura ao longo de um caminho](https://www.youtube.com/watch?v=AO6bjf3GnCc)

## Contorno

O efeito Contorno cria cópias do contorno deslocadas uniformemente para dentro ou para fora – como as curvas de nível em um mapa.

1. Escolha **Efeitos > Contorno** (`Ctrl+F9`).
2. Arraste sobre o objeto: afastando-se do centro para fora, em direção ao centro para dentro. O comprimento do arrasto determina o deslocamento.

Configurações na barra de propriedades:

| Campo | Efeito |
|---|---|
| **Para o centro**, **Contorno interno**, **Contorno externo** | direção; **Para o centro** preenche o objeto até o centro |
| **Etapas do contorno** | número de linhas |
| **Deslocamento do contorno** | distância entre as linhas |
| **Cor de preenchimento**, **Cor do contorno** | cor da última etapa; as etapas intermediárias passam da cor do objeto para ela |
| **Limpar contorno** | remove o efeito |

[Vídeo: Criando um folheto escolar – gradiente radial, mistura, soldar, SuperClip, contorno](https://www.youtube.com/watch?v=iQoI5JG7NBE)

## Distorção

A ferramenta **Distorção** (**Efeitos > Distorção**) deforma o contorno de um objeto. Arraste para longe do objeto; o comprimento do arrasto determina a intensidade. Nesse processo, o objeto se torna uma curva.

Escolha o tipo na barra de propriedades:

- **Empurrar e puxar**: puxa as bordas para fora ou para dentro (formas de flor ou de estrela).
- **Zíper**: acrescenta zigue-zagues ao contorno. **Frequência do zíper** define a quantidade. Além disso: **Aleatório** (a amplitude varia), **Suave** (ondas em vez de zigue-zagues) e **Local** (a amplitude diminui do centro para fora).
- **Redemoinho**: torce o contorno em espiral em torno do centro.

## Sombreamento e sombra interna

A ferramenta **Sombreamento** (no submenu suspenso das ferramentas interativas) coloca uma sombra suave sob o objeto ou dentro dele.

1. Escolha a ferramenta e arraste sobre o objeto.
   - Arrastar a partir do centro: uma sombra plana, deslocada na direção do arrasto.
   - Arrastar a partir da borda inferior ou superior: uma sombra em perspectiva, que parece projetada no chão.
2. Arraste a alça final para alterar a sombra. O pequeno controle deslizante na linha define a opacidade.

Configurações na barra de propriedades:

| Campo | Efeito |
|---|---|
| **Predefinições** | sombras prontas, p. ex. **Plano inferior direito**, **Brilho (centro)**, **Perspectiva superior**; para sombras internas **Borda interna**, **Brilho interno**, **Interno superior esquerdo** etc. |
| **Tipo de sombra** | **Sombreamento** (sob o objeto) ou **Sombra interna** (dentro do objeto, ao longo das bordas internas) |
| **Ângulo da sombra**, **Alongamento da sombra** | inclinação e comprimento de uma sombra em perspectiva |
| **Deslocamento horizontal da sombra** / **vertical** | deslocamento de uma sombra plana |
| **Opacidade da sombra** | o quanto a sombra é opaca |
| **Difusão da sombra** | o quanto a borda se esvai suavemente |
| **Esmaecimento da sombra** | uma sombra em perspectiva fica mais clara em direção ao seu fim |
| **Cor da sombra** | cor da sombra |
| **Modo de mesclagem da sombra** | novas sombras se multiplicam com o fundo |
| **Limpar sombra** | remove a sombra |

<!-- Image: lettering with a perspective shadow and a circle with an inner shadow -->

[Vídeo: Letreiro com padrão floral e sombra interna – SuperClip em texto](https://www.youtube.com/watch?v=WC3aLc3fIvE)

## Sombra em bloco

A ferramenta **Sombra em bloco** cria uma sombra vetorial sólida, sem borda suave, como um bloco empurrado para a profundidade.

1. Escolha a ferramenta e arraste a partir do objeto na direção desejada. Com `Ctrl`, a direção se ajusta em passos de 15°.
2. Arraste a alça final para alterar a direção e a profundidade.

Na barra de propriedades: **Profundidade da sombra em bloco**, **Direção da sombra em bloco**, **Cor da sombra em bloco**, **Expandir sombra em bloco**, **Simplificar: omitir a parte sob o objeto**, **Remover furos**, **Incluir o contorno do objeto**, **Separar sombra em bloco (Ctrl+K)** e **Limpar sombra em bloco**.

## Envelope

Um envelope coloca uma moldura deformável em torno do objeto; o objeto se adapta à forma da moldura. O texto continua editável como texto.

1. Selecione o objeto e escolha **Efeitos > Envelope** (`Ctrl+F7`). A janela de encaixe **Envelope** se abre.
2. Clique em **Novo envelope**: um envelope retangular aparece em torno do objeto.
3. Arraste as alças do envelope para deformá-lo.

Na janela de encaixe e na barra de propriedades:

- **Escolha uma predefinição:** formas prontas como **Arco para cima**, **Arco para baixo**, **Abaulamento**, **Cintura**, **Bandeira**, **Perspectiva**, **Círculo**, **Losango**, **Almofada**, **Barril**, **Brasão**, **Coração** ou **Onda**.
- **Envelope a partir de objeto …**: usa a forma de outro objeto como envelope; depois clique nesse objeto.
- Modos para arrastar as alças: **Modo linha reta**, **Modo arco simples**, **Modo arco duplo**, **Modo sem restrições**.
- **Mapeamento:** como o objeto é mapeado no envelope: **Livre**, **Horizontal**, **Original**, **Massa** ou **Vertical**.
- **Adicionar sobre o envelope existente**: um novo envelope atua em adição ao existente.
- **Limpar envelope**, **Aplicar**.

As mesmas configurações estão disponíveis com a ferramenta **Envelope** no submenu suspenso das ferramentas interativas.

<!-- Image: lettering in the "Arc Up" envelope with handles -->

[Vídeo: Dobrando texto em forma: envelope a partir de objeto, gradiente dourado e contorno duplo](https://www.youtube.com/watch?v=mULVFW4GiXg)

## Extrusão

Uma extrusão estende o objeto em profundidade, de modo que ele pareça tridimensional.

1. Escolha **Efeitos > Extrusão** (ou a ferramenta **Extrusão**).
2. Arraste para longe do objeto. As faces laterais se estendem até o ponteiro do mouse.
3. Em seguida, arraste a alça do ponto de fuga para alterar a direção e a profundidade.

Configurações na barra de propriedades:

| Campo | Efeito |
|---|---|
| **Tipo de extrusão** | **Pequeno atrás (ponto de fuga)**: a parte de trás fica menor; **Paralelo atrás**: a parte de trás mantém o mesmo tamanho |
| **Profundidade da extrusão** | profundidade das faces laterais |
| **Cor da extrusão** | cor das faces laterais |
| **Iluminação (sombreado das laterais)** | sombreia as faces laterais mais claras ou mais escuras conforme a direção delas |
| **Limpar extrusão** | remove o efeito |

### Girando a extrusão no espaço

Em **Girar extrusão**, você encontra uma esfera: arraste-a para girar a extrusão livremente no espaço; com `Shift`, ela gira em torno do eixo de visão. Digite valores exatos nos campos:

- **X:** rotação em torno do eixo horizontal (inclinação)
- **Y:** rotação em torno do eixo vertical (panorâmica)
- **Z:** rotação no plano

**Redefinir rotação** define todos os ângulos como 0.

<!-- Image: extruded letter rotated in space, with the rotation sphere in the property bar -->

## Perspectiva

**Efeitos > Adicionar perspectiva** coloca um quadrilátero com quatro alças de canto sobre o objeto selecionado. Arraste os cantos para distorcer o objeto em perspectiva, p. ex. para que pareça estar sobre uma superfície inclinada. Nesse processo, o objeto é convertido em curvas. `Esc` encerra a ferramenta.

[Vídeo: Letreiro 3D com ranhuras feito de linhas – perspectiva, distorção, mistura](https://www.youtube.com/watch?v=pBJzuD48PWU)

## Transparência

**Efeitos > Transparência …** seleciona a ferramenta **Transparência**. Arraste sobre o objeto para criar um gradiente de transparência. Escolha o tipo na barra de propriedades:

- **Nenhuma**, **Uniforme**, **Linear**, **Radial**, **Cônico** ou **Padrão**
- **Início:** e **Fim:** transparência no início e no fim do gradiente (para **Uniforme**, apenas **Início:**)
- **Modo de mesclagem**: veja abaixo
- para **Padrão**: **Escolher padrão de transparência …**

Quando você clica em um nó do gradiente, uma pequena janela ao lado dele mostra a transparência desse nó.

Você também pode definir uma transparência simples e uniforme na janela de encaixe [Propriedades do objeto](05-fuellung-kontur.md#docker-properties).

## Desfoque

**Efeitos > Desfoque …** seleciona a ferramenta **Desfoque**. Ela funciona como a ferramenta Transparência: de forma uniforme ou como um gradiente arrastado sobre o objeto. O desfoque funciona em qualquer objeto, inclusive grupos, texto e imagens; os caminhos permanecem nítidos e editáveis.

## Modos de mesclagem

O modo de mesclagem determina como um objeto é combinado com tudo o que está abaixo dele. Você o define na barra de propriedades da ferramenta Transparência ou na janela de encaixe **Propriedades do objeto**, em **Modo de mesclagem:**.

As opções incluem **Normal**, **Multiplicação**, **Tela**, **Sobreposição**, **Luz suave**, **Luz direta**, **Subexposição de cores**, **Superexposição de cores**, **Adicionar**, **Subtrair**, **Diferença**, **Exclusão**, **Se mais claro**, **Se mais escuro**, **Matiz**, **Saturação**, **Cor**, **Luminosidade** e **Inverter**.

> **Dica:** **Multiplicação** tinge uma foto sem clarear as áreas escuras – por exemplo, com um retângulo vermelho sobre uma imagem em preto e branco.

[Vídeo: Foto com moldura desfiada e tom vermelho – efeito de moldura e multiplicação](https://www.youtube.com/watch?v=ErBpKuSLqDo)

## Lente {#docker-lens}

Uma lente altera a aparência de tudo o que está abaixo dela – o objeto lente atua como um filtro ou uma lupa.

1. Desenhe uma forma sobre os objetos, p. ex. um círculo, e selecione-a.
2. Escolha **Efeitos > Lente …** (`Alt+F3`). A janela de encaixe **Lente** se abre.
3. Em **Tipo:**, escolha a lente, defina os valores e clique em **Aplicar**.

| Tipo | Efeito |
|---|---|
| **Clarear** | clareia (ou escurece) |
| **Adicionar cor** | adiciona uma cor |
| **Limite de cor** | deixa passar apenas uma cor |
| **Mapa de cores personalizado** | mapeia o brilho para uma faixa entre duas cores (**De:** / **Para:**) |
| **Olho de peixe** | abaula a imagem sob a lente (**Taxa:**) |
| **Mapa de calor** | cores falsas como em uma câmera térmica (**Rotação da paleta:**) |
| **Inverter** | inverte as cores |
| **Ampliar** | lupa (**Quantidade:**) |
| **Tons de cinza com matiz** | tons de cinza em uma única cor |
| **Transparência** | torna a lente translúcida |
| **Aramado** | mostra os objetos subjacentes apenas como contornos, na própria cor de contorno e de preenchimento |
| **Efeito de bitmap** | aplica um efeito de bitmap (**Efeito:**) à área sob a lente |

Mais configurações:

- **Congelada**: o que a lente mostra no momento se torna objetos separados que você pode mover.
- **Ponto de vista**: a lente mostra o que está em torno deste ponto (**X:**, **Y:**) em vez do que está diretamente abaixo dela.

<!-- Image: circle as a magnifying glass over a map, Lens docker -->

## Chanfro

**Efeitos > Chanfro …** dá à área selecionada uma borda iluminada tridimensionalmente.

| Campo | Efeito |
|---|---|
| **Estilo:** | **Nenhum**, **Borda suave** ou **Relevo** |
| **Deslocamento:** | **Até o centro** ou uma **Distância:** fixa em mm a partir da borda |
| **Intensidade:** | intensidade da luz e da sombra |
| **Direção da luz:** | a direção de onde vem a luz (0 a 360°) |
| **Elevação da luz:** | a altura da luz (1 a 89°) |

## SuperClip

Com o SuperClip, você coloca fotos, padrões ou gráficos dentro de um quadro: em uma forma, em um círculo ou até em um texto. Só fica visível o que está dentro do quadro; o conteúdo continua podendo ser movido e substituído.

**Colocar conteúdo dentro de um quadro:**

1. Selecione o conteúdo, p. ex. uma foto.
2. Escolha **Efeitos > SuperClip > Colocar dentro do quadro …**.
3. Clique no quadro.

Mais rápido arrastando: arraste o conteúdo sobre o quadro com a ferramenta Seleção e pressione `W` antes de soltar – o conteúdo entra no quadro (somado ao conteúdo existente). Com `R` em vez de `W`, ele substitui o conteúdo existente.

**Mais comandos no menu Efeitos > SuperClip:**

| Comando | Efeito |
|---|---|
| **Extrair conteúdo** | retira o conteúdo do quadro |
| **Editar SuperClip** | seleciona o conteúdo para que você possa movê-lo, dimensioná-lo ou alterá-lo |
| **Concluir edição** | volta ao quadro |
| **Criar quadro SuperClip vazio** | transforma o objeto selecionado em um quadro vazio para conteúdo que você adiciona depois |
| **Bloquear conteúdo no SuperClip** | o conteúdo se move junto com o quadro |
| **Mostrar o exterior (recortar a forma)** | mostra o conteúdo apenas fora do quadro: a forma do quadro se torna um furo |
| **Ocultar moldura (só máscara)** | o próprio quadro não é exibido e atua apenas como máscara |
| **Centralizar conteúdo**, **Ajustar conteúdo proporcionalmente**, **Preencher quadro proporcionalmente**, **Esticar conteúdo até o quadro** | ajusta o conteúdo ao quadro |

Quando um SuperClip está selecionado, aparece uma pequena barra acima do desenho com **Editar SuperClip**, **Selecionar o conteúdo do SuperClip**, **Extrair conteúdo**, **Bloquear conteúdo (move-se com o quadro)** e **Ajustar conteúdo**. Ao editar, conclua com **Concluído** ou `Esc`.

### Imagens como máscaras

Uma imagem também pode ser o quadro. Se ela estiver recortada (veja [Assistente de recorte](08-bitmaps.md)), não é o retângulo
da imagem que recorta, mas o motivo: onde a imagem é opaca o conteúdo aparece, onde é transparente ele não
aparece. Assim você pode, por exemplo, preencher a silhueta de uma pessoa com um padrão ou com uma segunda foto.

**Mostrar o exterior (recortar a forma)** inverte isso: o conteúdo recebe um furo com a forma do motivo, como um letreiro
do qual a silhueta foi recortada. **Ocultar moldura** deixa de mostrar a própria imagem; ela então atua apenas como máscara. Você
também pode alternar as duas opções na barra do SuperClip. Tudo continua não destrutivo: **Extrair conteúdo** traz os
originais de volta.

O caminho mais rápido são os comandos de modelagem (capítulo [Objetos](04-objekte.md)): **Aparar** com uma imagem recortada como ferramenta
recorta o motivo dela do destino, **Interseção** mantém apenas a parte do destino que fica dentro do motivo. Também
funciona ao contrário: uma foto pode ser aparada com uma forma vetorial sem ser transformada em curva.

<!-- Image: photo inside lettering as a SuperClip, with the SuperClip bar -->

[Vídeo: Criando um folheto imobiliário completo – molduras de foto, SuperClip e tipografia](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Ajustes {#docker-adjustments}

A janela de encaixe **Ajustes** (**Janela > Janelas de encaixe > Ajustes**) corrige imagens diretamente com controles deslizantes, sem diálogo. Ela atua sobre o objeto selecionado – tanto imagens quanto objetos vetoriais, texto e grupos. Os ajustes são adicionados à pilha de efeitos como efeitos ao vivo: o próprio objeto permanece inalterado e os valores podem ser alterados a qualquer momento.

| Seção | Controles deslizantes |
|---|---|
| **Equilíbrio de brancos** | Temperatura (mais frio–mais quente), Tonalidade (verde–magenta) |
| **Luz** | Brilho, Contraste, Realces, Sombras, Meios-tons |
| **Cor** | Matiz, Saturação, Luminosidade |
| **Equilíbrio de cores** | Ciano–Vermelho, Magenta–Verde, Amarelo–Azul |

- Clique em um título para expandir ou recolher uma seção.
- A **caixa de seleção** à direita desativa uma seção e a ativa novamente – prático para comparar com o original.
- A seta **Redefinir** volta uma seção a zero; **Redefinir tudo**, embaixo, redefine tudo.
- **Predefinições**, no alto, define vários controles deslizantes de uma vez (por exemplo *Mais quente*, *Clarear sombras*, *Cores vivas*, *Preto e branco*). Com **+** você salva as configurações atuais como predefinição própria.
- **Aplicar** converte o objeto com todos os seus efeitos em uma imagem; depois disso, os ajustes não podem mais ser alterados.

Soltar um controle deslizante cria uma etapa de desfazer. As seções também aparecem na janela de encaixe **Efeitos**, onde podem ser reordenadas.

## Efeitos de bitmap em objetos vetoriais {#docker-effects}

Os filtros do menu **Bitmaps** (desfoque, efeitos artísticos, molduras etc.) também funcionam em objetos vetoriais e em texto. Neles, os filtros não alteram os objetos, mas são anexados como **efeito ao vivo**: o objeto continua editável e o efeito é recalculado a cada alteração. Em uma imagem, por outro lado, os filtros alteram os pixels. O capítulo [Bitmaps](08-bitmaps.md#dlg-bitmap-effects) descreve cada filtro.

A janela de encaixe **Efeitos** (**Janela > Janelas de encaixe > Efeitos**) lista os efeitos ao vivo do objeto selecionado, de cima para baixo, na ordem em que são aplicados.

| Controle | Efeito |
|---|---|
| Marca de seleção (olho) | ativar ou desativar o efeito |
| Clique duplo em um efeito, **Editar …** | abrir as configurações do efeito |
| **Mover para cima (aplicar antes)** / **Mover para baixo (aplicar depois)** | alterar a ordem |
| **Excluir efeito** | remover o efeito |
| **Aplicar efeitos** | converte o objeto junto com seus efeitos em um bitmap |

<!-- Image: Effects docker with two live effects on a text -->

[Vídeo: Efeitos de bitmap em resumo: 8 efeitos em uma foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

## Efeitos de traçado {#docker-path-effects}

Os efeitos de traçado alteram a forma de um objeto sem destruí-lo: você continua editando a forma original (por exemplo, com a ferramenta Forma), enquanto o resultado é desenhado e exportado. A janela de encaixe **Efeitos de traçado** (**Janela > Janelas de encaixe > Efeitos de traçado**) lista os efeitos do objeto selecionado; eles são aplicados em ordem.

| Efeito | Efeito sobre a forma |
|---|---|
| **Tornar áspero** | desloca a linha aleatoriamente no sentido transversal: **Espaçamento:** entre os pontos, **Intensidade:** do deslocamento, **Semente:** para um padrão diferente, **Suave** para transições arredondadas em vez de serrilhadas |
| **Arredondar cantos** | arredonda todos os cantos agudos com o **Raio:** |
| **Curvar** | curva a forma ao longo de um arco; **Curvatura:** em % de um semicírculo, valores negativos curvam para baixo |
| **Padrão ao longo do traçado** | repete uma forma ao longo da linha (**Repetir**) ou a estica uma vez por todo o comprimento; **Espaçamento:** entre as repetições, **Largura:** transversal à linha |
| **Simetria espelhada** | acrescenta a imagem espelhada em relação a um eixo que passa por **Centro X:** / **Centro Y:** com o ângulo **Eixo:** |
| **Simetria rotacional** | acrescenta **Quantidade:** cópias giradas em torno do centro |

Escolha o efeito na lista no alto e clique em **Adicionar**. Para **Padrão ao longo do traçado**, selecione a linha e a forma do padrão juntas; o objeto selecionado mais acima se torna o padrão. A caixa de seleção na frente de um efeito o desativa e ativa, **Subir** / **Descer** alteram a ordem e **Remover** o exclui. **Organizar > Converter em curvas** transforma o resultado em uma curva fixa.

### Desenho simétrico

Com **Desenhar novas formas simetricamente**, todas as curvas, retângulos, elipses e polígonos desenhados a partir daí recebem automaticamente um efeito de simetria: **Espelhar** em relação a um eixo (ângulo **Eixo:**) ou **Rodar** com **Quantidade:** cópias. Defina o centro com **Centro da página**, **Centro da seleção** ou como números. Enquanto o modo estiver ativo, a área de desenho mostra o eixo ou os raios como uma linha tracejada laranja.

### Desenho em perspectiva

Na área **Desenho em perspectiva**, ative **Desenhar novas formas no plano** e escolha o **Plano:** **Chão**, **Parede esquerda**, **Parede direita** ou **Da seleção**. Para a última opção, selecione primeiro um quadrilátero, por exemplo uma curva com quatro nós, e clique em **Usar o quadrilátero selecionado**. O plano aparece como uma grade azul.

Tudo o que você desenhar agora com as ferramentas Retângulo, Elipse, Polígono ou de curva fica sobre o plano: um retângulo se torna um trapézio na grade, um círculo uma elipse em perspectiva. Os cantos que você arrasta ficam onde você os arrastou. As formas mantêm o efeito de traçado **Perspectiva** e continuam editáveis no plano; junto com o desenho simétrico, as cópias são criadas sobre o plano.

## Símbolos e clones {#docker-symbols}

Símbolos e clones são referências a um original: quando você altera o original, todas as referências mudam junto. Isso economiza trabalho com logotipos, ícones ou elementos decorativos que aparecem várias vezes.

### Clones

1. Selecione um objeto.
2. Escolha **Editar > Clonar**.

Você pode mover, dimensionar e girar o clone. Ele assume a forma, a cor e os efeitos do original.

### Clones em mosaico {#dlg-tiled-clones}

**Editar > Clones em mosaico …** cria um padrão de linhas e colunas a partir de um objeto selecionado. A visualização mostra o resultado imediatamente.

| Configuração | Efeito |
|---|---|
| **Linhas:** / **Colunas:** | tamanho da grade; o original forma o ladrilho superior esquerdo |
| **Simetria:** | **Deslocar**, **Espelhar colunas**, **Espelhar colunas e linhas**, **Rodar 180° alternadamente** ou **Rodar 90° (roseta de 4)** |
| **Espaço horizontal:** / **Espaço vertical:** | espaço entre os ladrilhos em % do tamanho do objeto (negativo: sobrepostos) |
| **Deslocamento por linha:** | desloca cada linha em % da largura, por exemplo 50 % para um padrão de tijolos |
| **Rodar:** / **Escalar:** | rotação em graus e alteração de tamanho em % que aumenta de coluna para coluna (campo esquerdo) ou de linha para linha (campo direito) |
| **Clones ligados (seguem o original)** | os ladrilhos são clones: altere o original, e todo o padrão muda. Sem esta opção, são criadas cópias independentes |
| **Matiz (só cópias):** | nas cópias, gira o matiz do preenchimento e do contorno por coluna ou linha pelo ângulo indicado |

Os ladrilhos são colocados em um grupo "Clones em mosaico" ao lado do original.

### Símbolos

1. Selecione um ou mais objetos.
2. Escolha **Editar > Símbolo > Novo símbolo …** e digite um nome.

Os objetos se tornam a definição do símbolo; uma instância do símbolo ocupa o lugar deles.

A janela de encaixe **Gerenciador de símbolos** (**Editar > Símbolo > Gerenciador de símbolos**, `Ctrl+F3`) lista todos os símbolos do documento com o número de suas instâncias:

- **Inserir** (ou clique duplo): coloca uma instância no centro da página atual.
- **Renomear …**: dá um novo nome ao símbolo.
- **Excluir**: remove o símbolo. Isso só é possível quando nenhuma instância está em uso.

### De volta a objetos comuns

**Editar > Símbolo > Converter de volta em objetos** transforma clones ou instâncias de símbolo selecionados em objetos independentes, que não seguem mais o original.

## Código QR {#dlg-qrcode}

**Editar > Inserir código QR …** cria um código QR como objeto vetorial. Ele continua editável: quando um código QR está selecionado, **Editar código QR …** na barra de propriedades abre o mesmo diálogo.

1. Em **Conteúdo:**, escolha o tipo: **Texto**, **Site**, **E-mail**, **Telefone**, **SMS**, **Wi-Fi** ou **Cartão de visita**.
2. Preencha os campos, p. ex. o endereço web ou, para Wi-Fi, **Nome da rede:**, **Senha:** e **Criptografia:**.
3. Defina a aparência em **Aparência** e clique em **OK**.

| Configuração | Efeito |
|---|---|
| **Correção de erros:** | **L – 7 %**, **M – 15 %**, **Q – 25 %** ou **H – 30 %**. Uma correção de erros mais alta permite a leitura mesmo com sujeira ou com um logotipo no centro, mas precisa de mais módulos |
| **Módulos:** | **Quadrados** ou **Pontos** |
| **Zona de silêncio:** | margem em branco em torno do código, em módulos; a norma exige 4 |
| **Cor:** | cor dos módulos |
| **Fundo:** | caixa de seleção e cor para um fundo |
| **Tamanho:** | comprimento da borda em mm (somente ao inserir) |

Abaixo da visualização, o diálogo mostra a versão, o número de módulos e a quantidade de dados. Se os módulos ficarem pequenos demais para impressão, ele avisa você.

> **Dica:** Sempre teste um código QR com um celular antes de imprimir.

[Vídeo: Folheto de empresa com mosaico de fotos e código QR – retângulos girados, SuperClip, modo de mesclagem](https://www.youtube.com/watch?v=VYYiiuXrGNw)

## Código de barras {#barcode}

**Editar > Inserir código de barras** coloca um código de barras no centro da página. Ele continua sendo um objeto editável: na barra de propriedades, escolha o tipo (**EAN-13**, **EAN-8**, **UPC-A**, **Code 128** ou **ITF (2 de 5 intercalado)**), digite o conteúdo e ative ou desative o texto legível abaixo das barras.

- Para EAN e UPC, basta o número sem o dígito verificador; o TANGENTA o acrescenta. Um dígito verificador errado é informado, e o código é então mostrado como uma moldura vazia.
- O Code 128 aceita letras, dígitos e sinais de pontuação (sem tremas); conteúdo só de dígitos com comprimento par é codificado de forma especialmente compacta.
- As barras usam a cor de preenchimento do objeto. Dimensionar altera a largura e a altura dos módulos; para impressão, a largura do módulo EAN não deve ficar abaixo de 0,26 mm (tamanho padrão 0,33 mm).

## Fotomosaico e pontilhismo

**Efeitos > Fotomosaico …** reconstrói uma imagem selecionada a partir das imagens de uma pasta, e **Efeitos > Pontilhismo …** a reconstrói como uma grade vetorial de círculos, quadrados ou de uma segunda forma selecionada. Os efeitos em **Efeitos > Ajustar** e **Efeitos > Correção** atuam sobre imagens. O capítulo [Bitmaps](08-bitmaps.md) descreve ambos.

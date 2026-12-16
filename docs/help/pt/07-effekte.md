# Efeitos

Os efeitos alteram a aparência dos objetos sem destruir os próprios objetos: misturas, linhas de contorno, sombras, extrusões, envelopes, transparência, lentes e muito mais. A maioria dos efeitos continua ajustável até você separá-los ou convertê-los. Este capítulo descreve todos os efeitos, o SuperClip, símbolos e clones, códigos QR, códigos de barras e a fatura QR suíça.

## Visão geral

Você acessa os efeitos pelo menu **Efeitos** e pelo submenu suspenso das ferramentas interativas na caixa de ferramentas (veja [Ferramentas](03-werkzeuge.md#tool-effects)). A barra de propriedades mostra as configurações de cada efeito.

| Efeito | Menu / ferramenta | Atalho |
|---|---|---|
| Mistura | **Efeitos > Mistura** | |
| Mistura ao longo de um caminho | **Efeitos > Mistura ao longo do caminho …** | |
| Contorno | **Efeitos > Contorno** | `Ctrl+F9` |
| Envelope | **Efeitos > Envelope** | `Ctrl+F7` |
| Extrusão | **Efeitos > Extrusão** | |
| 3D real | **Efeitos > 3D > Converter em 3D** | `Ctrl+Alt+3` |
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

## Envelope {#docker-envelope}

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

## 3D real {#docker-3d}

O 3D real transforma objetos vetoriais em corpos no espaço, que um raytracer calcula com luz, material, sombras e reflexos (na placa de vídeo; se não houver, na CPU).

- **Efeitos > 3D > Converter em 3D** (`Ctrl+Alt+3`) transforma a seleção em um objeto 3D; cada objeto (um grupo como um todo) vira um corpo da mesma cena. **Converter em 3D individualmente** cria um objeto 3D próprio para cada objeto, e **Desfazer 3D** restaura os objetos originais.
- **Inserir sólido básico** (esfera, cubo, cilindro, cone, toro, cápsula), **Importar modelo 3D (OBJ, STL)**, **Inserir chama** e **Chamas a partir do corpo** ficam no mesmo menu.
- Com a ferramenta **Girar em 3D**, você gira a cena e os corpos com o mouse e arrasta as luzes como sóis sobre o círculo.

Na janela de encaixe **3D**, você ajusta tudo: **Forma** (profundidade, inflar, sólido de revolução, chanfro, fatias, posição), **Material** (biblioteca, superfície, padrão), **Luz** e **Cena** (câmera, ambiente, sombra na página, qualidade, impressão e exportação). Cada alteração é um passo de desfazer. Todos os campos estão descritos na seção [Janela de encaixe 3D](#docker-3d-settings).

### Janela de encaixe 3D {#docker-3d-settings}

Você abre a janela de encaixe por **Efeitos > 3D > Painel 3D** ou **Janela > Janelas de encaixe > 3D**; depois de **Efeitos > 3D > Converter em 3D** (`Ctrl+Alt+3`), **Inserir sólido básico**, **Inserir chama** e **Importar modelo 3D (OBJ, STL) …**, ela aparece automaticamente. Ela mostra as configurações do objeto 3D selecionado. Cada alteração tem efeito imediato e é um passo de desfazer próprio. Nos campos numéricos, você também pode fazer cálculos, por exemplo `120/4`.

**Na parte superior da janela de encaixe**

- Título: o nome do objeto 3D (caso contrário, "Objeto 3D"). Se nenhum objeto 3D estiver selecionado, aparece aqui "Nenhum objeto 3D selecionado" com uma dica, e as abas ficam ocultas.
- **Converter em 3D**: a seleção se torna um objeto 3D; cada objeto (um grupo como um todo) se torna um corpo da mesma cena. O botão só aparece quando a seleção contém objetos que ainda não são 3D.
- **Individual**: cada objeto selecionado se torna um objeto 3D próprio. Só aparece quando vários objetos estão selecionados.
- **Desfazer 3D**: volta aos objetos a partir dos quais o objeto 3D foi criado. Se ele tiver sido movido, girado ou dimensionado desde então, isso também vale para os objetos de origem. Só aparece em objetos 3D convertidos; sólidos básicos, chamas e modelos não têm objetos de origem.
- **Corpo:** escolhe a quais corpos se aplicam os campos que se referem a um corpo (aba **Forma** sem o grupo **Cena inteira**, aba **Material**):
    - **Todos os corpos** (com um só corpo, o item se chama **Objeto inteiro**)
    - um corpo individual, por exemplo **Corpo 2** ou **Corpo 2: Chama**; corpos combinados levam o complemento "(soldado)", "(recorta)" ou "(interseção)"

    Os campos mostram os valores do corpo selecionado ou do primeiro corpo; uma alteração vale para todos os corpos selecionados. Campos que não combinam com o tipo do corpo ficam ocultos, assim como grupos sem nenhum campo adequado.
- Linha de status bem embaixo: "Calculando …", depois "Calculando: … de … amostras", no fim "Calculado com …: … amostras, … s" com o método de cálculo (por exemplo CPU ou Vulkan) e uma eventual mensagem de erro.

> **Dica:** Uma chama sobre um objeto 3D (**Inserir chama** com um objeto 3D selecionado, **Chamas a partir do corpo**) é um corpo próprio da cena. Selecione-a em **Corpo:** para que o grupo **Fogo** apareça.

**Aba Forma**

| Campo | Efeito | Intervalo (padrão) |
|---|---|---|
| **Grupo "Forma"** | Aparência do corpo | |
| **Tipo:** | Como o contorno se torna um corpo: **Extrudar** o estende em linha reta em profundidade, **Inflar** abaúla a superfície para a frente, **Sólido de revolução** gira o contorno em torno de um eixo vertical. Só em corpos feitos de objetos vetoriais. | Extrudar, Inflar, Sólido de revolução (Extrudar) |
| **Sólido básico:** | Forma do sólido básico. Só em sólidos básicos. | Esfera, Cubo, Cilindro, Cone, Toro, Cápsula (como inserido) |
| **Profundidade:** | Extrudar: profundidade do corpo. Inflar: altura do abaulamento. Chamas a partir de um corpo: profundidade da superfície de onde as chamas sobem. | 0,1 a 2000 mm (ao converter, 20 % do lado menor da seleção, 1 a 40 mm) |
| **Abaulamento para dentro:** | Só em Inflar: até onde o abaulamento chega da borda para dentro, em % da forma. | 1 a 100 % (100 %) |
| **Abaulado na frente e atrás** | Só em Inflar: o lado de trás também se abaúla. | ativado/desativado (desativado) |
| **Eixo de rotação:** | Só em Sólido de revolução: posição do eixo ao longo da largura do contorno, 0 % = borda esquerda, 100 % = borda direita. | 0 a 100 % (0 %) |
| **Largura:** | Só em sólidos básicos: largura; na esfera, no cilindro, no cone e na cápsula, o diâmetro; no toro, o diâmetro externo. | 0,1 a 5000 mm (40 mm) |
| **Altura:** | Sólidos básicos, exceto esfera e toro: altura. | 0,1 a 5000 mm (40 mm) |
| **Profundidade:** | Só no cubo e no toro: no cubo, a profundidade; no toro, a espessura do tubo. | 0,1 a 5000 mm (cubo 40 mm, toro 12 mm) |
| **Arredondar bordas:** | Só no cubo e no cilindro: raio das bordas arredondadas; atua no máximo até a metade da menor dimensão. | 0 a 1000 mm (0 mm) |
| **Raio superior:** | Só no cone: raio superior em % do raio da base; 0 % = pontiagudo, 100 % = tão largo quanto embaixo. | 0 a 100 % (0 %) |
| **Escala:** | Só em modelos 3D (OBJ, STL): tamanho do modelo. | 1 a 10000 % (100 %) |
| **Grupo "Fogo"** | Só em chamas. As partículas sobem da fonte, giram, esfriam e viram fumaça. | |
| **Altura das chamas:** | Até onde as chamas sobem. | 0,5 a 5000 mm (quatro vezes a largura da fonte; inserida sozinha, 24 mm; chamas a partir do corpo: 70 % da altura do contorno) |
| **Largura da fonte:** | Diâmetro do disco horizontal de onde as chamas sobem (como um pavio). Só em chamas inseridas, não em chamas a partir de um corpo. | 0,1 a 5000 mm (inserida sozinha, 6 mm; sobre um objeto 3D, 30 % da menor dimensão (largura ou profundidade) do corpo mais alto, 1 a 60 mm) |
| **Turbulência:** | Quanto as chamas giram. | 0 a 100 % (30 %; chamas a partir do corpo 45 %) |
| **Temperatura:** | Temperatura na parte mais quente; dela vem a cor. Mais quente = mais claro e mais branco. Valores de referência: brasas 1000 K, fogueira 1400 K, vela 1900 K, chama de gás 2200 K. | 800 a 12000 K (1900 K; chamas a partir do corpo 1500 K) |
| **Brilho:** | Luminosidade das chamas. | 0 a 1000 % (100 %) |
| **Fumo:** | Fumaça acima das chamas. | 0 a 100 % (0 %) |
| **Valor aleatório:** | Outro valor dá outra chama. | 1 a 99999 (1) |
| **Grupo "Combinação"** | Só quando, em **Corpo:**, está selecionado um corpo individual a partir do segundo; não em modelos e chamas. **Organizar > Modelagem** (Soldar, Aparar, Interseção) cria essas combinações quando aplicado a objetos 3D. | |
| **Com os corpos à frente:** | Como o corpo atua sobre o que os corpos anteriores produzem desde o último corpo independente: **Independente** (fica por si só), **Soldado** (funde-se com eles), **Recorta** (recorta a sua forma deles), **Interseção** (só a parte em comum permanece). Ao recortar e na interseção, o corpo é a ferramenta e fica ele mesmo invisível. | Independente, Soldado, Recorta, Interseção (Independente) |
| **Transição suave:** | Transição suave entre os corpos combinados nessa largura; 0 = aresta viva. Não em **Independente**. | 0 a 1000 mm (0 mm) |
| **Grupo "Fatiar"** | Não em modelos e chamas. | |
| **Fatias:** | Corta o corpo nesse número de fatias horizontais. | 1 a 64 (1 = **nenhuma**) |
| **Junta:** | Distância entre as fatias. A partir de 2 fatias. | 0 a 1000 mm (2 mm) |
| **Rotação por fatia:** | Cada fatia é girada esse valor a mais em torno da vertical. A partir de 2 fatias. | −180 a 180° (0°) |
| **Cores:** | **Todas iguais**, **Arco-íris** (a partir da cor básica) ou **Mais escuro para baixo**. A partir de 2 fatias. | Todas iguais, Arco-íris, Mais escuro para baixo (Todas iguais) |
| **Grupo "Chanfro"** | Só no tipo **Extrudar**. | |
| **Chanfro:** | Forma da aresta frontal. | Nenhum, Plano, Arredondado, Côncavo (Nenhum) |
| **Largura:** | Até onde o chanfro avança na superfície. Não em **Nenhum**. | 0 a 500 mm (1 mm) |
| **Profundidade:** | Até onde o chanfro avança em profundidade. Não em **Nenhum**. | 0 a 500 mm (1 mm) |
| **Chanfrar a parte de trás igual** | A aresta de trás também recebe o mesmo chanfro. Não em **Nenhum**. | ativado/desativado (desativado) |
| **Grupo "Posição do corpo"** | Vale para os corpos selecionados em **Corpo:**. | |
| **Rotação x:** | Gira o corpo em torno do próprio centro; valores positivos inclinam a borda superior para trás. | −360 a 360° (0°) |
| **Rotação y:** | Valores positivos giram o lado direito para trás. | −360 a 360° (0°) |
| **Rotação z:** | Gira no plano; valores positivos no sentido horário. | −360 a 360° (0°) |
| **Deslocamento x:** | Desloca o corpo; positivo = para a direita. | −10000 a 10000 mm (0 mm) |
| **Deslocamento y:** | Positivo = para baixo, como na página. | −10000 a 10000 mm (0 mm) |
| **Deslocamento z:** | Positivo = em direção à câmera. | −10000 a 10000 mm (0 mm) |
| **Projeta sombra** | O corpo projeta sombra. | ativado/desativado (ativado) |
| **Recebe sombra** | Aparecem sombras sobre o corpo. | ativado/desativado (ativado) |
| **Grupo "Cena inteira"** | Vale sempre para o objeto 3D inteiro. | |
| **Rotação x:** | Gira a cena inteira em torno do seu centro, direções como acima. | −360 a 360° (0°; sólidos básicos, exceto a esfera, −20°) |
| **Rotação y:** | como acima | −360 a 360° (0°; sólidos básicos, exceto a esfera, 30°) |
| **Rotação z:** | como acima | −360 a 360° (0°) |
| **Os corpos projetam sombra uns sobre os outros** | Os corpos fazem sombra uns nos outros. Só com vários corpos. | ativado/desativado (ativado) |

Abaixo da aba há a dica: com a ferramenta **Girar em 3D** (**Efeitos > 3D > Girar em 3D**), você gira a cena e os corpos diretamente com o mouse.

**Aba Material**

Os campos valem para as partes dos corpos selecionados em **Corpo:** e **Parte:**. Uma parte tem forma e material próprios: em um grupo, cada objeto vira uma parte; em texto, cada cor; em modelos 3D, cada grupo de material.

| Campo | Efeito | Intervalo (padrão) |
|---|---|---|
| **Parte:** | **Todas as partes** ou uma parte individual (**Parte 1**, **Parte 2** … ou o nome dela). Só pode ser escolhida quando, em **Corpo:**, está selecionado um corpo individual com várias partes. | (Todas as partes) |
| **Grupo "Biblioteca"** | Materiais prontos: calculados (nítidos em qualquer tamanho, visualização como esfera calculada) e materiais fotográficos. | |
| Categoria (lista de seleção) | Mostra só uma categoria, por exemplo Madeira, Pedra, Parede, Chão, Metal, Tecido e couro, Plástico e pintura, Natureza, Outros. | **Todos** e as categorias existentes (Todos) |
| Campo de pesquisa **Pesquisar** | Filtra por nome, identificador e origem; se houver várias palavras, todas precisam aparecer. | (vazio) |
| Lista | Um clique aplica o material às partes selecionadas e substitui todo o material delas. O tamanho do padrão se orienta pelo corpo: nos materiais fotográficos, 60 % da sua maior dimensão (5 a 2000 mm); nos padrões calculados, na mesma proporção. Menu de contexto: **Aplicar**, **Remover da biblioteca** (só os baixados), origem. A dica de ferramenta indica a origem e a licença. | |
| **Mais materiais …** | Abre a caixa de diálogo **Baixar materiais** (ambientCG, Poly Haven). | |
| Nota sobre a origem | Materiais fotográficos e HDRIs da ambientCG e do Poly Haven, de uso livre (CC0); os links abrem os sites. | |
| **Grupo "Superfície"** | | |
| **Cor:** | Cor básica; um clique abre a seleção de cor. Se você der ao objeto 3D uma nova cor de preenchimento, todas as partes recebem essa cor. | campo de cor (ao converter, a cor de preenchimento; sem preenchimento, a cor do contorno; imagens branco; sólidos básicos #c83c28, um vermelho) |
| **Cor própria para as laterais e o chanfro** | As laterais e o chanfro recebem uma cor própria; ao ativar, uma versão um pouco mais escura da cor. | ativado/desativado (desativado; imagens convertidas ativado) |
| **Cor das laterais:** | Cor das laterais e do chanfro. Só quando o campo acima está ativado. | campo de cor (imagens convertidas #ebebeb, cinza-claro) |
| **Realces:** | Intensidade dos pontos de brilho. | 0 a 100 % (60 % ao converter e em sólidos básicos; imagens 30 %) |
| **Rugosidade:** | 0 % = liso, mais alto = mais fosco. Na biblioteca, por exemplo, Cromo 2 %, Mármore branco 6 %, Concreto 85 %. | 0 a 100 % (20 %) |
| **Metal:** | 100 % = metal; a cor passa a ser a cor do reflexo (cromo, ouro, cobre). | 0 a 100 % (0 %) |
| **Reflexão:** | Reflexo nítido na superfície; na biblioteca, por exemplo, Jade 5 %, Mármore branco 8 %. | 0 a 100 % (0 %) |
| **Transparência (vidro):** | Torna a parte transparente como vidro; Vidro transparente 95 %, Diamante 100 %. | 0 a 100 % (0 %) |
| **Índice de refração:** | Quanto o material transparente refrata a luz: água 1,33, vidro 1,5, cristal 1,6, diamante 2,42. Só com **Transparência** acima de 0. | 1,00 a 3,00 (1,50) |
| **Translucidez:** | A luz penetra e se espalha no interior, como em mármore, cera, jade ou pele; Cera de vela 85 %, Jade 80 %. | 0 a 100 % (0 %) |
| **Penetração da luz:** | Até onde a luz chega, em média, no interior. Só com **Translucidez** acima de 0. | 0,05 a 500 mm (3 mm) |
| **Brilho próprio:** | A parte emite luz própria. | 0 a 100 % (0 %) |
| **Escovado (brilho direcional):** | Brilho em ranhuras, como em metal escovado; as ranhuras seguem a direção x do corpo. | 0 a 100 % (0 %) |
| **Dispersão de cor (fogo):** | Decompõe a luz no material transparente em cores, o "fogo" de um diamante; 100 % corresponde a uma diferença de 0,1 no índice de refração entre azul e vermelho. Diamante 44 %, Cristal 15 %. Só com **Transparência** acima de 0. | 0 a 100 % (0 %) |
| **Grupo "Padrão"** | | |
| **Padrão:** | Imagem ou padrão calculado na superfície: Nenhum, Imagem, Xadrez, Listras, Madeira, Mármore, Ruído, Escovado, Granito, Concreto, Tijolos, Azulejos, Hexágonos, Terrazzo, Cortiça, Couro, Tecido, Carbono, Martelado, Ferrugem, Glitter metálico, Tábuas, Chapa xadrez, Reboco, Camuflagem, Pontos, Ondas, Nuvens, Lava, Escamas, Espinha de peixe, Vime trançado, Chapa perfurada, Malaquita. | 34 itens (Nenhum; imagens convertidas: Imagem) |
| **Projeção:** | Como o padrão chega ao corpo: **Plana** (no plano da página; uma imagem convertida fica como antes), **Cubo**, **Cilindro**, **Esfera**, **UV (modelo)** (coordenadas de imagem de um modelo 3D). Se você escolher um padrão calculado, **UV (modelo)** muda para **Cubo**. Não em **Nenhum**. | Plana, Cubo, Cilindro, Esfera, UV (modelo) (Plana; da biblioteca, Cubo) |
| **Tamanho:** | Tamanho de uma repetição do padrão. Não em **Nenhum**. | 0,1 a 10000 mm (10 mm; da biblioteca, conforme o tamanho do corpo) |
| **Cor 2:** | Segunda cor do padrão calculado. Só em padrões calculados (não em **Nenhum** e **Imagem**). | campo de cor (#3c3c3c) |
| **Cor 3:** | Terceira cor do padrão calculado; nem todo padrão a usa. Só em padrões calculados. | campo de cor (#141414) |
| **Relevo:** | O padrão parece tridimensional. Só em padrões calculados. | 0 a 100 % (0 %; Carvalho da biblioteca 15 %) |
| **Profundidade da textura:** | Intensidade da textura da superfície. Só em materiais fotográficos com mapa de normais. | 0 a 400 % (100 %) |

**Aba Luz**

Bem em cima fica a lista das luzes, cada linha com um campo de cor e, por exemplo, "Luz 1: Sol, 135°, altura 50°, 90 %" (tipo, direção, altura, intensidade). O tipo é **Sol**, **Luz pontual**, **Holofote**, **Tubo** ou **Área**. Um clique seleciona a luz para os campos abaixo. Uma cena nova tem duas luzes: uma luz principal (sol, direção 135°, altura 50°, intensidade 90 %, projeta sombra) e uma luz de preenchimento (direção −40°, altura 25°, intensidade 35 %, sem sombra).

| Campo | Efeito | Intervalo (padrão) |
|---|---|---|
| **Adicionar luz** | Acrescenta uma luz e a seleciona: sol, direção 45°, altura 35°, intensidade 50 %. | |
| **Remover** | Remove a luz selecionada. | |
| **Grupo "Luz selecionada"** | Só quando uma luz está selecionada. | |
| **Tipo de luz:** | Predefinição para a luz selecionada (veja abaixo); define tipo, tamanho, distância, temperatura de cor e intensidade; as predefinições de sol também definem o céu. Depois disso, a seleção volta para **Escolher predefinição …**. | Escolher predefinição …, Refletor de estúdio, Softbox, Tubo de neon, Luz de LED indireta, Lâmpada incandescente, Luz solar direta, Luz solar nublada, Sol atrás da neblina, Luz da manhã, Luz do entardecer |
| **Direção:** | De onde vem a luz: 0° = da direita, seguindo no sentido anti-horário. | −360 a 360° (135°) |
| **Altura:** | 0° = rasante, 90° = de frente. | 0 a 90° (50°) |
| **Tipo:** | **Sol ou luz pontual**, **Tubo** (tubo de neon) ou **Área** (softbox, luz de LED indireta). O tubo e a área ficam à distância indicada do centro da cena e voltados para ele. Ao mudar para tubo ou área, a distância 0 passa a ser 500 mm; um tubo cujo diâmetro seria maior que metade do comprimento recebe 600 × 26 mm. | Sol ou luz pontual, Tubo, Área (Sol ou luz pontual) |
| **Distância:** | Distância do centro da cena. 0 = **infinito (sol)**. Uma luz pontual com distância é uma esfera luminosa (lâmpada incandescente). A intensidade vale no centro da cena: mais longe = igualmente claro ali, mas com luz mais paralela e sombras mais duras. Tubo e área no mínimo 10 mm. | 0 a 1000000 mm (0 = infinito) |
| **Diâmetro:** | Luz pontual com distância: diâmetro da esfera luminosa. | 1 a 100000 mm (60 mm) |
| **Comprimento:** | Só no tubo: comprimento. | 1 a 100000 mm (veja **Tipo:**, normalmente 600 mm) |
| **Diâmetro:** | Só no tubo: diâmetro. | 1 a 10000 mm (veja **Tipo:**, normalmente 26 mm) |
| **Largura:** | Só na área: largura. | 1 a 100000 mm (60 mm) |
| **Altura da área:** | Só na área: altura. | 1 a 100000 mm (60 mm) |
| **Cone de luz:** | Luz pontual com distância: ângulo de abertura; acima de 0, ela vira um holofote. | 0 a 179° (0 = **em todas as direções**) |
| **Borda suave do cone:** | Em quantos % do cone a luz se esvai. Só com **Cone de luz** acima de 0. | 1 a 100 % (30 %) |
| **Cor:** | Cor da luz. | campo de cor (#ffffff, branco) |
| **Temperatura de cor:** | Cor da luz em kelvin, além da cor; 0 = **desligada (só cor)**, valores abaixo de 1000 K viram 1000 K. Valores de referência: luz de vela 1900 K, lâmpada incandescente 2700 K, halógena 3200 K, neon 4000 K, sol do meio-dia 5500 K, céu encoberto 6500 K. | 0 a 20000 K, passo 100 K (desligada) |
| **Intensidade:** | Luminosidade da luz no centro da cena. | 0 a 400 % (90 %) |
| **Projeta sombra** | A luz projeta sombra. | ativado/desativado (ativado) |
| **Tamanho do sol:** | Só no sol (luz pontual sem distância): tamanho do disco solar; maior = sombras mais suaves. | 0 a 100 % (25 %) |
| **Grupo "Luz ambiente"** | | |
| **Preenchimento:** | Quanto a luz do ambiente (estúdio fotográfico ou céu) clareia a cena. | 0 a 100 % (18 %) |

As predefinições em **Tipo de luz:** definem a cor como branco e ativam **Projeta sombra**, além de:

- Lâmpadas:
    - **Refletor de estúdio**: luz pontual, distância 700 mm, diâmetro 80 mm, cone de luz 35°, borda 35 %, 5600 K, intensidade 110 %
    - **Softbox**: área de 500 × 500 mm, distância 600 mm, 5600 K, intensidade 95 %
    - **Tubo de neon**: tubo de 600 mm de comprimento e 26 mm de diâmetro, distância 350 mm, 4300 K, intensidade 80 %
    - **Luz de LED indireta**: área de 1000 × 160 mm, distância 450 mm, 3200 K, intensidade 70 %
    - **Lâmpada incandescente**: luz pontual, distância 400 mm, diâmetro 60 mm, 2700 K, intensidade 85 %
- Sóis (também definem o ambiente como **Céu (posição do sol)** e removem um HDRI):
    - **Luz solar direta**: tamanho do sol 2 %, 5500 K, intensidade 120 %; névoa 2,5, nebulosidade 0 %
    - **Luz solar nublada**: tamanho 100 %, 6500 K, intensidade 35 %; névoa 6, nebulosidade 85 %
    - **Sol atrás da neblina**: tamanho 40 %, 5000 K, intensidade 60 %; névoa 9, nebulosidade 45 %
    - **Luz da manhã**: baixa, da esquerda (direção 165°, altura 30°), tamanho 4 %, 3600 K, intensidade 100 %; névoa 3, nebulosidade 0 %
    - **Luz do entardecer**: baixa, da direita (direção 15°, altura 25°), tamanho 5 %, 2600 K, intensidade 90 %; névoa 4,5, nebulosidade 5 %

Abaixo da aba há a dica: com a ferramenta **Girar em 3D**, você arrasta as luzes como sóis sobre o círculo; com a tecla `Shift` pressionada, altera a distância delas (totalmente para fora = infinitamente longe, como o sol).

**Aba Cena**

| Campo | Efeito | Intervalo (padrão) |
|---|---|---|
| **Grupo "Câmera"** | | |
| **Distância:** | Distância da câmera até o alvo; mais perto = perspectiva mais acentuada. Não na projeção paralela. | 10 a 100000 mm (800 mm) |
| **Panorâmica:** | Câmera para o lado em torno do alvo; positivo = câmera para a direita. | −180 a 180° (0°) |
| **Inclinação:** | Câmera para cima e para baixo; positivo = câmera para cima. | −89 a 89° (0°) |
| **Projeção paralela (sem ponto de fuga)** | Imagem sem ponto de fuga: arestas paralelas continuam paralelas. | ativado/desativado (desativado) |
| **Abertura (profundidade de campo):** | Diâmetro da abertura; acima de 0, só o plano de foco fica nítido, e antes e depois dele a imagem fica desfocada. Não na projeção paralela. | 0 a 200 mm (0 = sem profundidade de campo) |
| **Plano de foco:** | Posição do plano nítido antes (−) ou depois (+) do alvo. Só com **Abertura** acima de 0. | −5000 a 5000 mm (0 mm) |
| **Brilho difuso:** | Pontos claros irradiam sobre o seu entorno. | 0 a 200 % (20 %) |
| **Filtro estrela:** | Raios em forma de estrela sobre os pontos de brilho. | 0 a 200 % (0 %) |
| **Grupo "Ambiente"** | O que se reflete na cena e a ilumina de todos os lados. | |
| **Sem HDRI (estúdio fotográfico ou céu)** | Botão: remove o HDRI; em vez de uma foto do ambiente, um estúdio fotográfico calculado com softboxes ou um céu conforme a posição do sol. | |
| Categoria, campo de pesquisa **Pesquisar**, lista | Ambientes HDRI (fotos panorâmicas de 360°); seleção e pesquisa como na aba **Material**, categorias por exemplo Estúdio, Ao ar livre, Interior. Um clique define o HDRI; ele se reflete e ilumina a cena. | (sem HDRI) |
| **Mais HDRIs …** | Abre a caixa de diálogo **Baixar ambientes HDRI** (Poly Haven). | |
| **Rotação:** | Gira o HDRI em torno da vertical da página. Só com HDRI. | −360 a 360° (0°) |
| **Intensidade:** | Luminosidade do HDRI. Só com HDRI. | 0 a 1000 % (100 %) |
| **Sem HDRI:** | **Estúdio fotográfico** ou **Céu (posição do sol)**; a posição do sol é dada pelo primeiro sol entre as luzes. Só sem HDRI. | Estúdio fotográfico, Céu (posição do sol) (Estúdio fotográfico) |
| **Névoa:** | Só no céu: 2 = limpo, 10 = enevoado. | 2,0 a 10,0 (3,0) |
| **Nebulosidade:** | Só no céu. | 0 a 100 % (0 %) |
| **Paredes:** | Só no estúdio fotográfico: cor das paredes. | campo de cor (#70747e, cinza) |
| **Chão:** | Só no estúdio fotográfico: cor do chão. | campo de cor (#e2e5ec, cinza-claro) |
| **Grupo "Página"** | A página fica como um chão sob o ponto mais baixo dos corpos. | |
| **Projetar sombra na página** | Os corpos projetam uma sombra na página. | ativado/desativado (ativado) |
| **Opacidade:** | Opacidade dessa sombra. Só quando o campo acima está ativado. | 0 a 100 % (55 %) |
| **Distância da página:** | A página fica essa quantidade de mm abaixo do ponto mais baixo. Só quando **Projetar sombra na página** está ativado. | 0 a 1000 mm (0 mm) |
| **Grupo "Cálculo"** | | |
| **Qualidade:** | **Rascunho**: 1 amostra por pixel, 3 reflexões de luz, sem oclusão de ambiente. **Normal**: 16 amostras, 6 reflexões de luz. **Alta**: 64 amostras, 10 reflexões de luz. Na exibição, o TANGENTA calcula quatro vezes mais amostras e refina a imagem gradualmente. | Rascunho, Normal, Alta (Normal) |
| **Grupo "Impressão e exportação"** | Veja também [3D na impressão e na exportação](#print-3d). | |
| **Saída:** | **Raster de alta resolução**: a imagem calculada na resolução de saída. **Vetorial simplificado**: superfícies planas sombreadas conforme a luz em vez de uma imagem, a sombra em degraus; só para cenas opacas, sem reflexos, sem vidro, fogo nem profundidade de campo; caso contrário, é gerada a imagem. | Raster de alta resolução, Vetorial simplificado (Raster de alta resolução) |
| **Resolução máxima:** | PDF, SVG e EPS calculam a imagem 3D nesta resolução; impressoras e imagens com menos dpi, na sua própria. Com 600 dpi não se veem mais pixels na impressão. Só em **Raster de alta resolução**. | 72 a 2400 dpi, passo 100 (600 dpi) |
| **Amostras:** | Amostras por pixel para impressão e exportação; mais = sombras suaves e vidro mais uniformes, porém mais lento. 0 = **conforme a qualidade**. Só em **Raster de alta resolução**. | 0 a 4096, passo 16 (conforme a qualidade) |
| **Bordas como caminho vetorial (nítidas em qualquer ampliação)** | Em PDF, SVG e na impressão, os corpos são recortados com seu contorno como caminho vetorial; a sombra na página e o brilho continuam suaves. Só em **Raster de alta resolução**. | ativado/desativado (ativado) |

Abaixo da aba há a dica: o método de cálculo (placa de vídeo ou CPU) é escolhido em **Ferramentas > Opções > Global > 3D**.

Saiba mais: [3D na impressão e na exportação](#print-3d), [Baixar materiais e ambientes](#dlg-material-download), [3D real](#docker-3d).

### Baixar materiais e ambientes {#dlg-material-download}

Na biblioteca de materiais da janela de encaixe **3D**, **Mais materiais …** e **Mais HDRIs …** (nos ambientes) buscam superfícies adicionais na internet. A caixa de diálogo se chama **Baixar materiais** ou **Baixar ambientes HDRI**.

| Campo | Efeito |
|---|---|
| **Origem:** | **ambientCG** (só materiais) ou **Poly Haven**; todo o conteúdo é de uso livre (CC0) |
| Campo de pesquisa e **Pesquisar** | termo de pesquisa em inglês, por exemplo wood, marble, metal ou studio, sunset, forest |
| Lista | os resultados com miniatura; marque um ou vários |
| **Carregar mais** | busca mais resultados |
| **Resolução:** | **1K**, **2K** ou **4K**: 1K basta para a maioria dos objetos na página; 4K, para grandes superfícies na impressão |
| **Baixar** | baixa os itens marcados e os guarda na biblioteca |

Uma barra mostra o progresso; abaixo dela aparece o resultado. No menu de contexto da biblioteca, **Remover da biblioteca** remove um item baixado; a origem aparece na dica de ferramenta.

### 3D na impressão e na exportação {#print-3d}

Na tela, você vê o objeto 3D na resolução da tela. Ao imprimir e ao exportar como PDF, SVG, EPS ou imagem, o TANGENTA o calcula de novo, tão fino quanto a saída exige – na impressão não se veem pixels:

- **PDF, SVG e EPS** recebem a imagem na **Resolução máxima** da cena (padrão 600 dpi). **Impressoras** e **imagens** (PNG, JPEG, TIFF …) recebem a sua própria resolução, no máximo a da cena.
- **Bordas como caminho vetorial**: em PDF, SVG, EPS e na impressão, os corpos são recortados com o seu contorno como caminho vetorial. Por isso, a borda contra a página continua nítida em qualquer ampliação. A sombra na página, o brilho e as chamas não fazem parte do contorno: continuam suaves e não são cortados. Com profundidade de campo (abertura), as bordas ficam desfocadas de propósito; nesse caso não há recorte.
- Imagens grandes são calculadas em blocos e gravadas no PDF como várias imagens; assim a memória de trabalho continua pequena, mesmo com 1200 dpi ou mais. Objetos muito grandes são limitados a no máximo 400 megapixels.
- Durante o cálculo, uma janela mostra o progresso; **Cancelar** encerra a impressão ou a exportação sem gravar um arquivo pela metade.
- O resultado fica guardado: uma segunda exportação da mesma cena na mesma resolução não calcula de novo.

As configurações ficam na janela de encaixe **3D**, aba **Cena**, grupo **Impressão e exportação**:

| Campo | Efeito |
|---|---|
| **Saída** | **Raster de alta resolução**: a imagem calculada, como acima. **Vetorial simplificado**: só superfícies vetoriais, veja abaixo |
| **Resolução máxima** | resolução da imagem 3D em PDF, SVG e EPS, limite superior para impressoras e imagens (72 a 2400 dpi) |
| **Amostras** | amostras por pixel para impressão e exportação; **conforme a qualidade** usa o nível de qualidade da cena. Mais amostras deixam as sombras suaves e o vidro mais uniformes, mas demoram mais. |
| **Bordas como caminho vetorial** | recorta os corpos com o seu contorno (desativado: a imagem 3D é gerada sem alteração) |

Dica: para cartazes e impressões grandes, 600 dpi geralmente bastam; a borda nítida vem do caminho vetorial, não da resolução.

**Vetorial simplificado** gera o objeto 3D totalmente sem imagem: os corpos se dividem em superfícies de mesma orientação, cada superfície é sombreada em uma cor conforme as luzes da cena, e superfícies vizinhas da mesma cor são unidas. Assim, cada lado reto vira uma superfície, e as partes arredondadas viram faixas. A sombra na página vira três degraus semitransparentes. Isso serve para plotters de recorte, serigrafia, logotipos e arquivos que devem continuar pequenos. Faltam reflexos, realces especulares, detalhes de padrões e as sombras que os corpos projetam uns sobre os outros. Cenas com vidro, reflexo, fogo ou profundidade de campo não podem ser geradas como vetor; elas continuam sendo geradas como imagem. Na tela, a vista calculada permanece.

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

## Chanfro {#dlg-bevel}

**Efeitos > Chanfro …** dá à área selecionada uma borda iluminada tridimensionalmente.

| Campo | Efeito |
|---|---|
| **Estilo:** | **Nenhum**, **Borda suave** ou **Relevo** |
| **Deslocamento:** | **Até o centro** ou uma **Distância:** fixa em mm a partir da borda |
| **Intensidade:** | intensidade da luz e da sombra |
| **Direção da luz:** | a direção de onde vem a luz (0 a 360°) |
| **Elevação da luz:** | a altura da luz (1 a 89°) |

## SuperClip {#superclip}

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

## Fatura QR suíça {#dlg-qrbill}

**Editar > Fatura QR suíça …** coloca a parte de pagamento com o recibo na borda inferior da página: 210 × 105 mm, recibo 62 mm, parte de pagamento 148 mm, Swiss QR Code de 46 × 46 mm com a cruz suíça, tamanhos de fonte e títulos exatamente conforme as especificações da SIX (Implementation Guidelines 2.4, Style Guide 1.1). Tudo é vetorial: o código QR continua nítido na impressão, e os textos no PDF são texto real e pesquisável. Um clique duplo na fatura QR ou **Editar fatura QR …** na barra de propriedades abre o diálogo de novo.

| Aba | Conteúdo |
|---|---|
| **Beneficiário** | caixa de seleção **Beneficiário das opções** com os botões **Preencher nas opções …**, **Copiar das opções** e **Salvar nas opções** (veja abaixo); grupo **Conta e endereço**: **IBAN:** (IBAN ou QR-IBAN da Suíça ou do Liechtenstein), nome, rua e número, código postal e localidade, país – exatamente como constam na conta do banco |
| **Pagador** | grupo **Pagável por**: endereço do pagador; deixar vazio gera um campo para preencher à mão |
| **Valor e referência** | grupo **Valor e moeda**: **Moeda:** CHF ou EUR, **Valor:** (deixe vazio se o pagador for preenchê-lo); grupo **Referência**: **Tipo de referência:** e **Referência:** |
| **Mensagem** | **Mensagem:** (p. ex. o número da fatura), **Info. fatura:** (informações de faturamento para a contabilidade, começam com `//`); grupo **Procedimentos alternativos**: até dois (p. ex. eBill) |
| **Aparência** | **Idioma:**, **Fonte:** (Arial, Helvetica, Frutiger ou Liberation Sans), **Linhas de separação:**, fundo branco |

À direita, o diálogo mostra a visualização da parte de pagamento e, abaixo dela, o que ainda falta ou não está correto. Cada campo já é verificado durante a digitação: um campo errado ou vazio recebe uma moldura vermelha e, no final, um sinal vermelho cuja dica de ferramenta indica o motivo; um IBAN válido recebe uma marca de seleção verde. Quando a fatura QR é válida, o diálogo indica a versão e o tamanho do código QR.

### Beneficiário das opções

O melhor é preencher uma única vez a conta e o endereço da sua empresa em **Ferramentas > Opções > Global > Fatura QR** (veja [Opções](13-anpassen.md#dlg-options-qrbill)). Uma fatura QR com **Beneficiário das opções** mostra e imprime então esses dados; no diálogo, os campos ficam azuis e bloqueados. Se depois você alterar as opções (novo endereço, outra conta), todas essas faturas QR acompanham imediatamente.

- As faturas QR recém-inseridas vêm com a opção ativada assim que houver conta ou endereço nas opções. O modelo de fatura incluído também usa os dados das opções.
- Se as opções estiverem vazias, a fatura QR mostra, em vez do código QR, "Falta o beneficiário – Ferramentas › Opções › Global › Fatura QR". A barra de status informa o mesmo depois que o documento é aberto e enquanto a fatura QR estiver selecionada. No diálogo, **Preencher nas opções …** abre diretamente a página certa; em seguida, o diálogo mostra os novos dados.
- As imagens de visualização dos modelos incluídos são geradas sem os seus dados: nelas aparece, no lugar do código QR, uma **Amostra** cinza.
- **Copiar das opções** insere os dados das opções como dados fixos desta fatura QR. A opção continua desativada, e alterações posteriores nas opções não valem para ela.
- **Salvar nas opções** guarda a conta e o endereço desta fatura QR nas opções e ativa a opção. O botão fica cinza enquanto a opção estiver ativada, enquanto os dados estiverem incompletos ou inválidos ("Preencha primeiro dados válidos") e quando exatamente esses dados já estiverem nas opções ("As opções já contêm estes dados"); a dica de ferramenta do botão indica o motivo em cada caso. Da mesma forma, **Copiar das opções** fica cinza enquanto não houver nada nas opções.
- Desativar a opção: a fatura QR volta a usar os seus próprios dados; se não tinha nenhum, os das opções ficam como dados próprios. A opção também existe na barra de propriedades.

**Enviar documentos a outras pessoas:** ao salvar, o TANGENTA grava no arquivo uma cópia dos dados usados; o PDF e a impressão os contêm de qualquer forma, tanto na parte de pagamento quanto no código QR. Quando alguém abre o arquivo `.vek` em outro computador, vale o seguinte:

| No outro computador | A fatura QR mostra |
|---|---|
| Opção ativada, há dados nas opções desse computador | os dados das opções **desse** computador – eles têm prioridade |
| Opção ativada, as opções desse computador estão vazias | a cópia salva junto, ou seja, a mesma fatura que o remetente vê |
| Opção desativada | sempre os dados próprios da fatura QR; as opções não contam |

Se uma fatura tiver de permanecer exatamente igual no destinatário (por exemplo, para uma contabilidade que também emite faturas QR), desative **Beneficiário das opções** antes de enviá-la.

### Valor a partir de uma tabela {#dlg-qrbill-cell}

Ao lado de cada campo há um símbolo de tabela (**Da tabela …**). Ele abre uma visão geral das tabelas do documento; clique na célula cujo valor deve entrar na fatura QR. Para o valor, o último número da coluna da direita já vem selecionado – geralmente o total. O campo mostra então em azul de qual tabela e célula vem o valor.

A caixa de diálogo **Valor da tabela** mostra na parte superior, em **Tabela:**, as tabelas do documento e, abaixo, as células da tabela escolhida. Clique na célula; abaixo da tabela aparecem o endereço e o valor dela, por exemplo "Célula D7: …". **OK** ou um clique duplo a adota. Se o documento não contiver nenhuma tabela, a caixa de diálogo informa isso e **OK** fica cinza.

Se depois você alterar uma quantidade ou um preço na tabela, a tabela recalcula o total, e o valor e o código QR acompanham imediatamente. O símbolo ao lado de um campo vinculado desfaz o vínculo. Se a tabela for excluída, a fatura QR mostra um aviso em vez do código QR.

### Impressão em série e campos de data

Todos os campos podem conter marcadores de impressão em série como `{Nome}` ou `{Valor}`. **Arquivo > Impressão em série …** insere os valores de cada registro – assim cada fatura recebe o seu próprio código QR com o valor e o pagador corretos. Sem registro, a fatura QR mostra quais campos ainda não têm valor. Campos de data como `[YY][MM][DD]` são preenchidos pelo TANGENTA ao abrir um modelo, também na fatura QR.

### Regras que o TANGENTA verifica

- O IBAN deve começar com CH ou LI, ter 21 caracteres e o dígito verificador correto.
- Um **QR-IBAN** (instituição 30000–31999) só funciona com a **referência QR** (QRR, 27 dígitos com dígito verificador) e só em CHF. Um IBAN comum funciona com a **Creditor Reference** (SCOR, começa com RF) ou **sem referência** (NON). **Adicionar dígito verificador** completa um número de fatura até formar uma referência válida.
- Os endereços são estruturados: nome, código postal, localidade e país são obrigatórios (nome com no máximo 70 caracteres, localidade com no máximo 35).
- Mensagem e informações de faturamento juntas têm no máximo 140 caracteres; são permitidas letras latinas com acentos, dígitos e os sinais de pontuação habituais, mas não aspas tipográficas nem travessões.
- O valor fica entre 0.01 e 999 999 999.99; 0.00 só junto com a mensagem "DO NOT USE FOR PAYMENT" (não usar para pagamento; vale também o mesmo texto em alemão, francês, italiano ou romanche, p. ex. "NICHT ZUR ZAHLUNG VERWENDEN").

Uma fatura QR inválida mostra, em vez do código QR, uma moldura vermelha com os motivos, tanto na tela quanto na impressão. **Compartilhar como PDF** a informa como problema na comprovação, assim como uma fatura QR dimensionada: ela precisa ser impressa no tamanho original.

### Aparência

| Configuração | Efeito |
|---|---|
| **Idioma:** | **Idioma da página** usa o idioma do documento ou da versão de idioma da página (senão, o da interface); ou fixo: alemão, francês, italiano, inglês, romanche |
| **Linhas de separação:** | **Sem linhas de separação** para papel pré-perfurado; **com tesoura** ou **com a indicação "Destacar antes de pagar"** quando a fatura é enviada como PDF |
| **Fundo branco** | cobre cores e imagens sob a parte de pagamento |

Idioma, moeda, linhas de separação, fonte e fundo também podem ser alterados diretamente na barra de propriedades, assim como um valor fixo.

> **Dica:** O modelo incluído **Invoice and quotation (Swiss QR bill)** (Arquivo > Novo a partir de modelo …, categoria Office) contém uma fatura QR cujo valor está vinculado ao total da tabela de itens. A conta e o endereço vêm das opções; o pagador é um exemplo.

### Passo a passo: fatura com parte de pagamento QR {#qrbill-steps}

1. **Preencher as opções:** **Ferramentas > Opções …**, página **Global > Fatura QR**. Informe a conta (IBAN ou QR-IBAN), o nome, a rua, o número, o código postal, a localidade e o país – exatamente como constam na conta do banco. O TANGENTA verifica cada campo imediatamente; "✔ Completo e válido" significa que está tudo certo. Salve com **OK**. Isso só é necessário uma vez.
2. **Escolher o modelo:** **Arquivo > Novo a partir de modelo …**, categoria **Office**, modelo **Invoice and quotation (Swiss QR bill)**. A parte de pagamento no pé da fatura já mostra a sua conta e o seu endereço. O cabeçalho, a linha do remetente e o rodapé são texto comum: substitua ali o exemplo pelos seus dados.
3. **Pagador e valor:** um clique duplo na parte de pagamento abre o diálogo. Na aba **Pagador**, preencha o endereço do cliente e, em **Mensagem**, o número da fatura. O valor está vinculado ao total da tabela de itens: se você alterar quantidades ou preços na tabela, o valor e o código QR acompanham. Com um QR-IBAN, escolha em **Valor e referência** o tipo de referência **Referência QR** e transforme o número da fatura em uma referência válida com **Adicionar dígito verificador**.
4. **Verificar:** abaixo da visualização deve aparecer "A fatura QR é válida". Os campos vermelhos e o sinal vermelho no fim do campo indicam o que ainda falta ou não está correto.
5. **PDF ou impressão:** **Arquivo > Compartilhar como PDF …** para enviar por e-mail, **Arquivo > Imprimir …** para papel. A comprovação informa uma fatura QR inválida ou dimensionada.

> **Atenção:**
>
> - **Perfuração:** para papel pré-perfurado, escolha "Sem linhas de separação" em **Aparência**. Para PDF e impressões em papel comum, as linhas de separação fazem parte ("com tesoura" ou "com indicação"), para que o pagador possa destacar a parte de pagamento corretamente.
> - **Papel e impressora:** imprima sempre no tamanho original (100 %, não "Ajustar à página"), em papel A4 branco; a parte de pagamento fica na borda inferior da página e não pode ser deslocada nem dimensionada.
> - **QR-IBAN só com referência QR:** um QR-IBAN (instituição 30000–31999) só funciona com a referência QR e só em CHF; um IBAN comum, com a Creditor Reference ou sem referência.

## Fotomosaico e pontilhismo {#dlg-mosaic}

**Efeitos > Fotomosaico …** reconstrói uma imagem selecionada a partir das imagens de uma pasta, e **Efeitos > Pontilhismo …** a reconstrói como uma grade vetorial de círculos, quadrados ou de uma segunda forma selecionada. Os efeitos em **Efeitos > Ajustar** e **Efeitos > Correção** atuam sobre imagens; eles são descritos no capítulo [Bitmaps](08-bitmaps.md#dlg-color-corrections).

### Fotomosaico {#dlg-photo-mosaic}

**Efeitos > Fotomosaico …** (com uma imagem selecionada):

| Campo | Efeito |
|---|---|
| **Biblioteca de imagens:** | pasta com as imagens para os blocos (**Procurar …**); abaixo aparece quantas imagens foram encontradas |
| **Colunas:**, **Linhas:** | número de blocos; **Automático** nas linhas gera células quadradas a partir da proporção |
| **Ajuste de cor:** | aproxima os blocos da cor do original |
| **Repetições:** | quantas vezes, no máximo, a mesma imagem aparece (**Ilimitadas** = sem limite) |
| **Sem imagens iguais lado a lado** | evita que blocos iguais fiquem vizinhos |
| **Saída:** | **Grupo de imagens** (cada bloco é uma imagem própria) ou **Imagem única** |
| **Resolução dos blocos:** | largura de um bloco em pixels |
| **Substituir original** | a imagem de origem é substituída pelo mosaico |

A visualização mostra o mosaico; ela cresce com a janela. Quanto mais imagens, e de cores mais variadas, a pasta contiver, mais fielmente o mosaico reproduz o original.

### Pontilhismo {#dlg-pointillize}

**Efeitos > Pontilhismo …** (com uma imagem selecionada; para **Forma personalizada**, também um segundo objeto):

| Campo | Efeito |
|---|---|
| **Forma:** | **Círculo**, **Quadrado** ou **Forma personalizada** (selecione um segundo objeto junto com a imagem; a forma dele é usada) |
| **Método:** | **Cor**, **Tamanho pelo brilho** ou **Cor e tamanho** |
| **Espaçamento da grade:** | distância entre os pontos da grade (densidade) |
| **Escala:**, **Tamanho mínimo:** | tamanho das formas em % do espaçamento da grade ou menor forma na modulação de tamanho |
| **Ângulo da grade:**, **Rotação das formas:** | ângulo da grade e de cada forma |
| **Deslocamento aleatório:** | deslocamento aleatório dos pontos em % do espaçamento da grade |
| **Limitar cores:** | número de cores (**Todas** = sem limite) |
| **Cor:** | cor das formas no método **Tamanho pelo brilho** |
| **Formas grandes em áreas claras** | inverte a modulação de tamanho (não no método **Cor**) |
| **Resultado:** | **Objetos individuais**, **Um grupo por cor** ou **Um objeto por cor** |
| **Manter original** | a imagem permanece sob a grade |

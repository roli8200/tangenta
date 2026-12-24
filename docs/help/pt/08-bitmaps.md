# Bitmaps

Este capítulo descreve como trazer fotos e outras imagens de pixels para o TANGENTA, ajustá-las, aplicar efeitos, convertê-las em vetores, melhorá-las com IA e recortá-las. A maioria dos comandos está no menu **Bitmaps**; algumas correções de cor estão em **Efeitos > Ajustar**.

## Importando imagens

- **Arquivo > Importar …** (`Ctrl+I`) coloca uma ou mais imagens no documento atual.
- **Arquivo > Abrir …** (`Ctrl+O`) abre uma imagem como novo documento (tamanho de página A4).
- **Inserir > Imagem da pesquisa …** ou **Bitmaps > Pesquisa de imagens …** procura fotos e ícones gratuitos na internet, veja [Pesquisa de imagens](10-bildersuche.md#dlg-image-search).
- **Bitmaps > Gerar imagem com IA …** deixa uma IA criar uma imagem a partir da sua descrição, veja [Gerar imagem com IA](#dlg-ai-generate).

O TANGENTA lê todos os formatos de imagem suportados pelo Qt (PNG, JPEG, TIFF inclusive 16 bits, WebP, GIF, BMP …), além de PSD e PCX.

### Arquivos raw de câmera

Você abre e importa arquivos raw de câmeras digitais como qualquer outra imagem, por exemplo NEF, NRW, CR2, CR3, CRW, ARW, SRF, SR2, DNG, RAF, ORF, RW2, PEF, SRW, RWL, 3FR, IIQ, X3F, ERF, KDC, MRW e RAW. O TANGENTA os revela na importação com 16 bits por canal, o equilíbrio de brancos da câmera e o espaço de cores sRGB. Depois disso, você edita a imagem como qualquer outra, por exemplo com o [Editor de ajuste de imagem](#dlg-image-adjust).

> **Dica:** Em **Ferramentas > Opções > Global > Filtros > Associar**, você pode definir que arquivos NEF sejam abertos no TANGENTA com um clique duplo (no Windows).

## Convertendo em bitmap {#dlg-convert-bitmap}

**Bitmaps > Converter em bitmap …** converte os objetos vetoriais selecionados em uma imagem de pixels.

| Campo | Efeito | Padrão |
|---|---|---|
| **Resolução:** | 36 a 2400 dpi; mais dpi resulta em uma imagem mais nítida, porém maior | a resolução de renderização em **Ferramentas > Opções … > Documento > Tamanho da página** |
| **Fundo transparente** | em volta dos objetos, a imagem continua transparente; sem a marca, ela é preenchida de branco | ativado |

## Cortar bitmap, máscara de cor, modo {#bitmap-commands}

| Comando | Efeito |
|---|---|
| **Bitmaps > Cortar bitmap** | Em uma imagem cortada (moldura menor que a imagem), os pixels fora da moldura são removidos permanentemente. O arquivo fica menor. |
| **Bitmaps > Máscara de cor do bitmap …** | Oculta uma cor: escolha a cor em **Ocultar cor** e, em **Tolerância** (0–100 %), defina até que ponto cores semelhantes são incluídas. |
| **Bitmaps > Modo** | Converte a imagem para **Preto e branco (1 bit) …** (com **Limiar**), **Tons de cinza (8 bits)**, **Tons de cinza (16 bits)**, **Duotônico (8 bits) …** ou **Duotônico (16 bits) …** (duas cores, ponderação da segunda cor). |
| **Bitmaps > Reamostrar …** | Recalcula a imagem para uma nova resolução, veja abaixo. |
| **Bitmaps > Endireitar imagem …** | Endireita uma imagem torta, veja abaixo. |

As caixas de diálogo de **Preto e branco (1 bit) …** e **Duotônico …** estão descritas em [Efeitos de bitmap em detalhe](19-bitmap-effekte.md#fx-mode-bw).

### Máscara de cor do bitmap {#dlg-color-mask}

**Bitmaps > Máscara de cor do bitmap …** torna transparente uma cor da imagem, por exemplo um fundo branco. A visualização mostra o resultado sobre um tabuleiro de xadrez.

| Campo | Efeito | Padrão |
|---|---|---|
| **Ocultar cor:** | a cor que deve desaparecer (campo de cor) | branco |
| **Tolerância (%):** | 0 a 100: o quanto uma cor pode diferir e ainda assim ser ocultada; valores mais altos levam junto tons semelhantes (sombras, suavização de bordas) | 10 |

### Reamostrar {#dlg-resample}

**Bitmaps > Reamostrar …** recalcula a imagem para um novo número de pixels. O tamanho na página permanece o mesmo.

| Campo | Efeito |
|---|---|
| **Resolução:** | 10 a 4800 dpi, em relação ao tamanho na página; a resolução atual vem sugerida. Um valor menor deixa o arquivo menor (por exemplo, 150 dpi para a tela, 300 dpi para impressão); um valor maior não deixa a imagem mais nítida |
| **Novo tamanho:** | mostra o número de pixels resultante |

### Endireitar imagem {#dlg-straighten}

**Bitmaps > Endireitar imagem …** endireita uma imagem fotografada ou digitalizada torta, com visualização.

| Campo | Efeito | Padrão |
|---|---|---|
| **Ângulo de rotação (0,1°):** | −450 a 450 em décimos de grau, ou seja, −45° a +45°; 15 significa 1,5° | 0 |
| **Cortar (1/0):** | 1: a imagem é ampliada até não restarem bordas inclinadas (as bordas são descartadas); 0: a imagem é apenas girada, e surgem cunhas transparentes nos cantos | 1 |

## Diálogos com visualização

Quase todos os comandos de imagem abrem um diálogo com visualização:

- Abaixo da visualização, você alterna entre **Somente resultado** e **Antes/depois**. Em Antes/depois, a metade esquerda mostra o original e a metade direita o resultado.
- À direita dos controles deslizantes há um histograma do resultado.
- Áreas transparentes aparecem sobre um tabuleiro de xadrez.
- **OK** aplica o resultado à imagem inteira em resolução total. Cada aplicação é uma etapa de desfazer (`Ctrl+Z`).

Em **Ferramentas > Opções > Global > Efeitos de bitmap**, você define com qual método de visualização os diálogos são abertos e se eles mostram os valores usados por último.

## Editor de ajuste de imagem {#dlg-image-adjust}

**Bitmaps > Editor de ajuste de imagem …** reúne as correções de foto mais importantes em um único diálogo.

![Editor de ajuste de imagem com visualização antes/depois e controles deslizantes](img/dlg-image-adjust.jpg)

| Configuração | Efeito |
|---|---|
| **Ajuste automático** | Interruptor: estica a faixa tonal automaticamente antes que os controles deslizantes atuem. |
| **Temperatura** | mais quente (mais amarelo) ou mais frio (mais azul) |
| **Tonalidade** | desloca entre verde e magenta, contra dominantes de cor |
| **Saturação** | cores mais fortes ou mais pálidas |
| **Brilho** | imagem inteira mais clara ou mais escura |
| **Contraste** | diferença entre claro e escuro |
| **Realces** | apenas as áreas claras |
| **Sombras** | apenas as áreas escuras |
| **Meios-tons** | os níveis médios de brilho |

**Redefinir para o original** coloca todos os controles deslizantes em zero e desativa o ajuste automático.

**Bitmaps > Ajuste automático** aplica apenas a correção tonal automática, sem diálogo.

### Mais correções de cor {#dlg-color-corrections}

Em **Efeitos > Ajustar** e **Efeitos > Correção**, há mais correções com visualização. Cada diálogo com todos os campos está descrito no capítulo [Efeitos de bitmap em detalhe](19-bitmap-effekte.md#fx-adjust-bci):

| Comando | Descrição breve |
|---|---|
| **Realce de contraste**, **Equalização local …** | melhoram o contraste de forma global ou por área |
| **Equilíbrio amostra/destino …** | para sombras, meios-tons e realces, colete uma **Amostra** com o conta-gotas na visualização e atribua a cada uma uma **Cor de destino** |
| **Curva de tons …** | veja [Curva de tons](#dlg-tone-curve) |
| **Brilho/contraste/intensidade …** (`Ctrl+B`), **Equilíbrio de cores …** (`Ctrl+Shift+B`), **Gama …** | controles deslizantes clássicos |
| **Matiz/saturação/brilho …** (`Ctrl+Shift+U`) | desloca cores, saturação e brilho |
| **Cor seletiva …** | altera uma faixa de **Cores** (vermelhos, amarelos … pretos) em ciano, magenta, amarelo e preto, **Relativo** ou **Absoluto** |
| **Substituir cores …** | substitui uma **Cor antiga** (também com o conta-gotas) por uma **Cor nova**; **Intervalo**, matiz, saturação, brilho |
| **Dessaturar** | converte em tons de cinza |
| **Mixer de canais …** | para cada **Canal de saída**, mistura as proporções de vermelho, verde, azul e uma constante |
| **Inverter**, **Posterizar …** | negativo; reduz o número de níveis tonais |

## Curva de tons {#dlg-tone-curve}

**Efeitos > Ajustar > Curva de tons …** altera a distribuição do brilho com uma curva. O valor de entrada corre na horizontal, o valor de saída na vertical; a diagonal significa "sem alteração".

1. Em **Canal ativo**, escolha RGB (todos os canais) ou um único canal (**Vermelho**, **Verde**, **Azul**).
2. Clique na curva para definir um ponto e arraste-o. Para cima fica mais claro, para baixo mais escuro. Uma leve forma de S aumenta o contraste.
3. Para remover um ponto, arraste-o para bem longe do campo. Sempre restam dois pontos.
4. **Redefinir canal ativo** redefine apenas a curva do canal selecionado.

![curva de tons com uma curva em S no canal RGB](img/dlg-tone-curve.jpg)

## Efeitos de bitmap {#dlg-bitmap-effects}

No menu **Bitmaps**, os efeitos estão organizados em grupos:

| Grupo | Efeitos |
|---|---|
| **Efeitos 3D** | Rotação 3D, Perspectiva, Esfera, Cilindro, Curvatura de página, Relevo, Comprimir/Inflar |
| **Traços artísticos** | Posterizar, Carvão, Impressionismo, Aquarela, Raspagem, Papel ondulado, Bloco de esboços, Tinta a óleo |
| **Desfoque** | Alisar, Suavizar, Desfoque gaussiano, Desfoque de movimento, Desfoque radial, Desfoque de zoom |
| **Transformação de cor** | Solarizar, Psicodélico, Meio-tom |
| **Contorno** | Localizar bordas, Detectar bordas, Traçar contorno |
| **Criativo** | Tecido, Bloco de vidro, Moldura, Vidro fumê, Cristalizar, Mosaico, Vinheta |
| **Distorcer** | Pixelizar, Ondulação, Redemoinho, Vento, Ladrilhos, Difundir |
| **Ruído** | Adicionar ruído, Remover ruído |
| **Nitidez** | Nitidez, Máscara de nitidez |

Todo efeito com configurações abre um diálogo de visualização com controles deslizantes. **Redefinir** restaura os valores padrão. Cada um desses diálogos, com todos os campos, intervalos e valores padrão, está descrito no capítulo [Efeitos de bitmap em detalhe](19-bitmap-effekte.md); `F1` ou **?** no diálogo levam diretamente à seção correspondente.

**Aplicado a uma imagem**, o efeito altera os pixels diretamente.

**Aplicado a um objeto vetorial, a um texto ou a um grupo**, o efeito é anexado como efeito ao vivo: o objeto continua editável. A janela de encaixe **Efeitos** lista os efeitos do objeto; ali você pode mostrá-los e ocultá-los, editá-los, reordená-los ou excluí-los, ou convertê-los permanentemente em um bitmap com **Aplicar efeitos** (veja [Efeitos](07-effekte.md#docker-effects)).

### Diálogos especiais

**Cilindro**, **Curvatura de página** e **Moldura** (Criativo) têm diálogos próprios: veja [Cilindro](19-bitmap-effekte.md#fx-3d-cylinder), [Curvatura de página](19-bitmap-effekte.md#fx-3d-pagecurl) e [Moldura](19-bitmap-effekte.md#fx-creative-frame). Em um quadro SuperClip, o efeito **Moldura** recorta o conteúdo na borda calculada.

### Desenhar e pintar como se fosse à mão

**Bloco de esboços**, **Carvão**, **Aquarela** e **Impressionismo** trabalham como um artista: primeiro simplificam a imagem (folhagens, redes e pequenos elementos dispersos se tornam áreas calmas), depois desenham os contornos e, por fim, acrescentam tom, tracejado ou cor. Um controle com o mesmo nome funciona da mesma forma em todos eles:

- **Detalhes (poucos – muitos)**: à esquerda, um esboço rápido das formas grandes; à direita, cada detalhe.
- **Soltura**: à esquerda, linhas limpas e contínuas; à direita, traços de esboço soltos com linhas de busca.
- **Deixar as luzes / Apagar as luzes / Reservar as luzes**: quanto das áreas claras permanece como papel branco.
- **Margem aberta**: o desenho se dissolve de forma irregular no papel em direção à borda da imagem.

No **Bloco de esboços**, você também controla o tracejado, o espaçamento do tracejado, a direção (seguindo a forma ou sempre no **Ângulo da mão**), o tracejado cruzado nas sombras, a **dureza do lápis** de H (claro e fino) a 6B (macio e escuro) e a textura do papel. **Carvão** acrescenta **Carvão nas superfícies** e **Esfumar**; **Aquarela** acrescenta um **Desenho prévio a lápis** que transparece através das aguadas, e **Intensidade da cor**.

**Impressionismo** tem a lista **Estilo** no alto: Monet (segundo "Impressão, nascer do sol": o TANGENTA primeiro observa a imagem – o que está perto e é essencial é elaborado, a distância é apenas sugerida na névoa –, aplica uma base fina com algumas marcas deliberadas e depois pinta tudo por transferência de estilo com a pincelada do quadro de Monet; **Pincelada do modelo** define com que intensidade, **Cores (foto – modelo)** se as cores da foto permanecem ou se é usada a harmonia de cores de Monet), Renoir (suave e quente), Pissarro (traços densos e cruzados), Sisley (claro e frio), Van Gogh (pinceladas longas e amplas com contornos), Seurat (pontos de cor pura) e Cézanne (planos de cor inclinados com contornos azuis). **Comprimento do traço** e **Sombras coloridas** partem do estilo escolhido (meio = como o pintor); **Tela visível** e **Contornos** acrescentam a ele.

**Modelos de desenho:** Bloco de esboços, Carvão e o desenho prévio da Aquarela desenham os contornos como se fosse à mão com os modelos “Informative Drawings” (licença MIT); com o modelo de profundidade “Depth Anything V2” (Apache-2.0), o TANGENTA percebe o que está na frente e o que, ao longe, é apenas sugerido. Se eles estiverem faltando, o diálogo mostra **Baixar modelos de desenho** no alto: dois modelos de desenho de cerca de 17 MB cada e o modelo de profundidade com cerca de 27 MB, ao todo cerca de 61 MB, baixados uma única vez e conferidos com soma de verificação. Sem os modelos, o TANGENTA calcula as linhas por conta própria; todos os controles continuam funcionando. Os efeitos são calculados em segundo plano: o ponteiro do mouse mostra a ampulheta, e uma barra de progresso corre abaixo da visualização.

[Vídeo: Efeitos de bitmap em resumo: 8 efeitos em uma foto](https://www.youtube.com/watch?v=zhL5F3JGeNI)

[Vídeo: Foto com moldura desfiada e tom vermelho – efeito de moldura e multiplicação](https://www.youtube.com/watch?v=ErBpKuSLqDo)

### Desenhar com IA {#dlg-ai-art}

**Bitmaps > Traços artísticos > Desenhar com IA …** é a segunda opinião sobre os traços calculados: um modelo de imagem (OpenAI ou Google Gemini, acesso como em [Otimizar imagem com IA](#dlg-ai-image)) redesenha a imagem.

- **Estilo**: **Esboço a lápis**, **Desenho a carvão**, **Desenho a nanquim**, **Aquarela** ou **Impressionismo** com **No estilo de** Monet, Renoir, Pissarro, Sisley, van Gogh, Seurat ou Cézanne.
- **Configurações**: controles deslizantes como nos traços calculados, dependendo do estilo, p. ex. **Detalhes**, **Contornos**/**Borda**, **Soltura**, **Tracejado**, **Dureza**, **Esfumar**, **Água**, **Intensidade da cor**, **Tamanho do traço**, **Comprimento do traço** e **Luzes**. Os modelos de imagem não têm controles de estilo próprios; o TANGENTA escreve a configuração como instrução na solicitação. No meio (padrão) nada é acrescentado; em direção às extremidades, de forma cada vez mais clara. Por isso o efeito é menos exato do que nos efeitos calculados. **Proximidade à foto** vale para todos os estilos: baixa = interpretação livre do motivo, alta = formas e detalhes como na foto (com gpt-image-1 também a configuração "input_fidelity"). Os controles deslizantes são memorizados por estilo.
- **Pedido**: adicional, p. ex. "fundo apenas sugerido".
- **Desenhar** envia a imagem para a IA; cada nova solicitação gera uma nova **variante**, com o original à esquerda para comparação.
- **Aplicar** substitui os pixels da imagem (pode ser desfeito). Imagens recortadas continuam recortadas.

A IA mantém a composição e as proporções, mas inventa os detalhes de novo. Os efeitos calculados, por outro lado, funcionam sem internet, exatamente sobre o original e como efeitos ao vivo.

## SuperTrace e Traçado rápido {#dlg-trace}

> **Procedimento:** Passo a passo em [Vetorizar um logotipo ou esboço](18-ablaeufe.md#workflow-trace).

O SuperTrace converte uma imagem de pixels em curvas vetoriais, por exemplo um logotipo digitalizado.

- **Bitmaps > Traçado rápido** vetoriza sem diálogo. Você escolhe qual predefinição ele usa em **Ferramentas > Opções > Área de trabalho > SuperTrace** (**Traçado rápido:** "Último usado" ou um tipo de imagem fixo). Ali, **Desempenho** também controla quanto a imagem é reduzida antes (mais rápido ou mais preciso).
- **Bitmaps > Traçado de contorno** abre o diálogo **SuperTrace** com uma predefinição: **Arte de linha**, **Logotipo**, **Logotipo detalhado**, **Clipart**, **Imagem de baixa qualidade** ou **Imagem de alta qualidade**.

![Diálogo SuperTrace com visualização antes e depois](img/dlg-trace.jpg)

### Visualização

No alto, você escolhe a **Visualização**: **Antes e depois**, **Visualização grande** ou **Sobreposição de aramado** (com **Transparência** ajustável). A roda do mouse aplica zoom, e você desloca a visualização com o mouse; há também botões para Aumentar zoom, Diminuir zoom e Ajustar imagem inteira.

### Guia Configurações

| Configuração | Efeito |
|---|---|
| **Tipo de imagem** | predefinição como acima; ajusta todos os controles deslizantes de acordo |
| **Detalhe** | Pouco detalhe junta pequenas manchas com o seu entorno. |
| **Suavização** | Suaviza os contornos e economiza nós. |
| **Suavidade dos cantos** | Valores mais altos arredondam os cantos. |
| **Excluir imagem original** | A imagem é removida após o traçado. |
| **Remover fundo** | Omite a cor de fundo: **Escolher a cor automaticamente** (a cor de borda mais frequente) ou **Especificar cor:** (amostra de cor ou conta-gotas, depois clique na visualização) |
| **Remover a cor da imagem inteira** | Sem a marca de seleção, desaparecem apenas as áreas dessa cor que tocam a borda da imagem. |
| **Unir objetos adjacentes da mesma cor** | menos curvas, maiores |
| **Remover sobreposição de objetos** | Cada área de cor fica apenas em sua própria região, em vez de empilhadas umas sobre as outras. |
| **Agrupar objetos por cor** | Curvas da mesma cor vão para um grupo. |
| **Detectar gradientes** | Gradientes de cor se tornam preenchimentos de gradiente reais em vez de muitas etapas de cor. Para logotipos com fundo, ative antes **Remover fundo**. Com **Linhas de contorno**, isso evita linhas nas etapas de cor de um gradiente. |

No canto superior direito, você escolhe o **Tipo de traçado**:

- **Contorno (áreas)**: áreas coloridas, como descrito acima.
- **Linha central (traços)**: linhas escuras se tornam traços ao longo do seu meio, com largura de contorno ajustável. Adequado para desenhos de linha, plantas e escrita à mão.
- **Linhas de contorno (só contornos)**: apenas os contornos das áreas como linhas, por exemplo para plotters de recorte ou lasers.

Enquanto o TANGENTA recalcula após uma alteração, a visualização mostra **Recalculando …**; depois, mostra o estado atual.

### Guia Cores

Em **Número de cores**, você define quantas cores são usadas no traçado; **Classificar por** ordena a lista por **Frequência** ou **Semelhança**. Selecione várias cores e clique em **Mesclar** para combiná-las em uma só cor; **Editar …** altera a cor selecionada.

### Resultado

**Detalhes do resultado do traçado** mostra o número de curvas, nós e cores. Com os botões **Desfazer** e **Refazer**, você volta e avança dentro do diálogo, **Redefinir** restaura a predefinição, **Opções …** abre as opções do SuperTrace e **Ajuda** mostra instruções breves. **OK** cria as curvas como um grupo.

[Vídeo: Contorno de imagem para cortadoras a laser e de vinil: linha de corte em torno de uma figura](https://www.youtube.com/watch?v=NNYndGIMJc4)

## Vetorização por linha central {#trace-centerline}

**Bitmaps > Vetorização por linha central …** transforma desenhos de linha, plantas, escrita à mão ou assinaturas em linhas abertas ao longo do meio dos traços – ao contrário do SuperTrace, que vetoriza contornos como áreas. As linhas recebem a largura de traço medida como contorno e extremidades arredondadas.

| Configuração | Efeito |
|---|---|
| **Limiar (0 = automático):** | a partir de qual brilho um pixel conta como traço; 0 determina o limiar automaticamente |
| **Linha mais curta (pixels):** | trechos mais curtos são descartados (pontinhos, fiapos) |
| **Suavização:** | mais alto = menos nós, linhas mais calmas |
| **Mesma largura (1/0):** | 1: uma largura de contorno comum em uma curva; 0: cada linha com sua própria largura como curva própria |

A visualização mostra a imagem esmaecida com as linhas encontradas em vermelho. O resultado é colocado acima da imagem; os cruzamentos dividem as linhas em subcaminhos separados.

## Gerar imagem com IA {#dlg-ai-generate}

**Bitmaps > Gerar imagem com IA …** deixa um modelo de imagem criar uma imagem a partir da sua descrição: uma foto, uma ilustração, uma aquarela. Isso ajuda quando a [Pesquisa de imagens](10-bildersuche.md#dlg-image-search) não encontra nenhuma foto gratuita adequada. Na perspectiva "Simples", a mesma caixa de diálogo é aberta pela aba **Elementos**, pela aba **IA** e por **Imagem IA …** na barra contextual de uma moldura de foto vazia, veja [Gerar imagem com IA na perspectiva "Simples"](21-einfach.md#simple-elemente-ai).

1. Em **O que a imagem deve mostrar?**, descreva o motivo com suas próprias palavras, por exemplo "campo de girassóis ao entardecer, com montanhas ao fundo". Pode escrever em português. `Enter` gera as imagens, `Shift+Enter` inicia uma nova linha.
2. Escolha o **Estilo**: **Foto**, **Ilustração**, **Aquarela**, **Plano** (formas simples em cores nítidas, sem gradientes), **3D**, **Desenho**, **Pintura a óleo** ou **Quadrinhos**.
3. Verifique a **Proporção:** (veja abaixo) e escolha em **Variantes:** quantas imagens a IA cria: 1, 2, 3 ou 4.
4. Clique em **Gerar imagens**. O [indicador de progresso](09-ki.md#ai-progress) mostra o que está acontecendo; nele é possível cancelar a solicitação. A IA costuma levar de meio minuto a dois minutos.
5. Em **Variantes**, clique na melhor imagem. **Gerar mais variantes** pede novas imagens à IA; as variantes anteriores continuam lá.
6. Insira a variante com um dos botões embaixo. Um clique duplo em uma variante equivale ao botão em negrito.

| Proporção | Pré-selecionada quando … |
|---|---|
| **Como a moldura** | uma moldura de foto está selecionada |
| **Como a imagem** | uma imagem está selecionada |
| **Como a página**, por exemplo "(A4 Retrato)" | nada disso está selecionado |
| **Quadrado (1:1)**, **Paisagem (3:2)**, **Retrato (2:3)**, **Widescreen (16:9)** | livre escolha |

A OpenAI cria imagens com 1024 × 1024, 1536 × 1024 ou 1024 × 1536 pixels; o TANGENTA pede o formato mais próximo e o corta no centro na proporção escolhida. O Google Gemini recebe a proporção junto com a solicitação.

| Botão | Efeito |
|---|---|
| **Inserir** ou **Inserir como nova imagem** | A variante entra como nova imagem no centro da página: na proporção da página, do tamanho da página; caso contrário, com no máximo 60 % da página. |
| **Colocar na moldura** (uma moldura de foto está selecionada) | A variante preenche a moldura. Um clique duplo na moldura seleciona a imagem dentro dela, para movê-la. |
| **Substituir imagem** (uma imagem está selecionada) | A variante substitui os pixels da imagem. Posição, tamanho, moldura e efeitos permanecem; se a proporção for outra, o TANGENTA corta a imagem no centro. |

A inserção é uma etapa de desfazer. O nome da imagem (aba **Camadas** ou Gerenciador de objetos) indica a origem, por exemplo "Imagem IA (OpenAI, gpt-image-2): Campo de girassóis ao entardecer". A sua descrição vira o [texto alternativo](04-objekte.md#dlg-alt-text) da imagem.

### Para impressão: aumentar a resolução

Uma imagem da IA tem no máximo cerca de 1500 pixels. Em uma folha A4, isso dá cerca de 125 dpi; para impressão são necessários cerca de 300 dpi. Por isso, em formatos de papel, a caixa de diálogo mostra abaixo do botão quantos dpi a imagem tem no tamanho escolhido e oferece **Depois, aumentar a resolução para impressão** (ativado; o TANGENTA memoriza a escolha). Se a opção estiver marcada e a imagem tiver menos de 300 dpi, depois da inserção abre-se [Aumentar resolução com IA](#dlg-ai-upscale) com a nova imagem. O aumento de resolução é feito no seu computador e não custa nada. Em formatos de tela em pixels (Instagram, apresentação), essa opção não aparece; neles, a imagem da IA basta.

### Acesso à IA, dados e custos

- A caixa de diálogo precisa de um [acesso à IA](09-ki.md#dlg-ai-accounts) ao **OpenAI** ou ao **Google Gemini** com chave de API, como em [Otimizar imagem com IA](#dlg-ai-image). Em **Acesso à IA:**, escolha o acesso, o modelo de imagem e, na OpenAI, a qualidade (**Alta**, **Média** como padrão, **Baixa**). Sem um acesso adequado, a caixa de diálogo mostra uma observação com **Configurar IA …**.
- Acima do botão **Gerar imagens** aparece para onde vai a descrição: a sua descrição (com o estilo, complementada em inglês) é enviada ao provedor escolhido e processada lá. Nenhuma imagem do seu documento é enviada pelo TANGENTA nesse processo.
- A cobrança é feita pelo provedor, conforme o uso, e não pelo TANGENTA. Cada variante é uma imagem própria: 4 variantes custam cerca do dobro de 2. A OpenAI cria todas as variantes em uma única solicitação; o Gemini, uma após a outra.
- A IA não coloca texto na imagem, a menos que a descrição peça. Títulos e textos ficam melhores como texto do TANGENTA por cima da imagem: eles continuam nítidos e editáveis.

> **Atenção:** Verifique bem as imagens da IA antes de imprimir, principalmente mãos, rostos e textos. Para as imagens da IA valem os termos de uso do provedor.

## Otimizar imagem com IA {#dlg-ai-image}

**Bitmaps > Otimizar imagem com IA …** melhora uma foto selecionada com um serviço de IA. Em **Método**, você escolhe entre duas abordagens:

- **A IA edita a imagem**: um modelo de imagem (OpenAI ou Google Gemini) edita uma cópia da imagem. O TANGENTA transfere o resultado para o original.
- **A IA sugere valores para os controles**: a IA vê uma cópia reduzida e apenas sugere valores para os controles deslizantes; o cálculo é feito no TANGENTA sobre o original. Rápido e barato, mas limitado a esses controles.

Os dois métodos exigem um [acesso à IA](09-ki.md#dlg-ai-accounts) com sua própria chave de API. **Configurar …** ao lado do campo **Acesso à IA** abre diretamente **Ferramentas > Opções > Global > IA**.

![Diálogo Otimizar imagem com IA, método "A IA edita a imagem"](img/dlg-ai-image.jpg)

### Por que o campo Acesso à IA está acinzentado

O campo fica bloqueado se nenhum acesso adequado estiver configurado. O diálogo então mostra uma observação.

- O acesso **Claude (assinatura via Claude Code)** não pode transmitir imagens e nunca aparece aqui.
- Para **A IA edita a imagem**, aparecem apenas acessos **OpenAI** e **Google Gemini**, porque somente eles oferecem um modelo de imagem.
- Para **A IA sugere valores para os controles**, também são adequados Claude com chave de API, DeepSeek, Ollama e LiteLLM, desde que o modelo selecionado consiga ver imagens.

### A IA edita a imagem

1. Escolha o **Acesso à IA** e, em **Modelo de imagem**, o modelo do provedor (para OpenAI, por exemplo, gpt-image-2, gpt-image-1.5, gpt-image-1-mini; para Gemini, gemini-2.5-flash-image ou gemini-3-pro-image-preview). Você pode digitar nomes de modelo próprios. Para OpenAI, você também escolhe a qualidade **Alta**, **Média** ou **Baixa**: mais alta é mais precisa, demora mais e custa mais.
2. Em **Objetivo**, escolha a aparência desejada: **Natural e equilibrado**, **Vivo, cores intensas**, **Quente**, **Frio**, **Claro e agradável**, **Atmosférico, mais escuro** ou **Para impressão**.
3. Em **Melhorar**, marque as tarefas:
    - **Remover dominante de cor, balanço de branco**
    - **Exposição e contraste**
    - **Cores naturais e intensas**
    - **Realçar o céu**
    - **Aumentar a nitidez, realçar detalhes**
    - **Remover ruído**
    - **Suavizar a pele (retrato)**
    - **Restaurar foto antiga**
    - **Colorir foto em preto e branco**
4. Em **Pedido**, você também pode descrever com suas próprias palavras o que deve mudar, por exemplo "céu um pouco mais azul, rostos mais claros".
5. Em **Aplicar**, escolha como o resultado entra na imagem (veja abaixo).
6. Clique em **Deixar a IA editar** (Enter no campo **Pedido** faz o mesmo). A resposta costuma levar de meio minuto a dois minutos.

#### Aplicar: cor e luz ou imagem da IA

- **Transferir cor e luz para o original**: o original mantém sua resolução total, profundidade de cor e nitidez. As cores, o equilíbrio de brancos, a exposição e as correções de grandes áreas da IA são transferidos. Este é o padrão.
- **Aplicar imagem da IA**: a imagem da IA substitui o original. Ela tem no máximo 1536 pixels e é ampliada para o tamanho original; os detalhes podem mudar.

As tarefas de aumentar a nitidez, remover ruído, suavizar a pele, restaurar e colorir alteram o conteúdo da imagem. Elas não podem ser transferidas como cor e luz: se você marcar uma delas, o TANGENTA define **Aplicar** automaticamente como **Aplicar imagem da IA**.

> **Dica:** Se a IA deslocou ou redesenhou a imagem, o diálogo informa isso. Com "cor e luz", são transferidos então principalmente a cor e o brilho gerais.

#### Variantes, intensidade e ajuste fino

Cada novo clique em **Outra variante** envia uma nova solicitação e cria mais uma variante. Em **Variante**, você compara todos os resultados.

| Controle deslizante | Efeito |
|---|---|
| **Intensidade (%)** | 0 % = original, 100 % = o resultado da IA, até 150 % amplificado |
| **Local (%)** | somente com "cor e luz": com que finura as correções de grandes áreas da IA (céu, áreas clareadas) são transferidas; 0 = um único mapeamento de cores para a imagem inteira |
| Temperatura, Tonalidade, Saturação, Brilho, Contraste, Realces, Sombras, Meios-tons | ajuste fino como no [Editor de ajuste de imagem](#dlg-image-adjust) |
| **Esticar os tons antes (como Ajuste automático)** | correção tonal automática antes dos controles deslizantes |

**OK** aplica à imagem a variante selecionada com todos os controles deslizantes.

### A IA sugere valores para os controles

1. Escolha o **Acesso à IA**, o **Objetivo** e, em **A IA pode alterar**, as áreas permitidas: **Dominante de cor (temperatura, tonalidade)**, **Exposição e contraste**, **Saturação**.
2. Digite um **Pedido**, se necessário.
3. Clique em **Perguntar à IA**. A IA ajusta os controles deslizantes; um comentário da IA aparece abaixo do botão.
4. Ajuste os controles deslizantes, se necessário, ou clique em **Perguntar à IA novamente**. **OK** aplica os valores.

### Custos

A cobrança é feita pelo uso junto ao provedor, não pelo TANGENTA. Para a edição de imagens, o TANGENTA envia a imagem com no máximo 1536 pixels; para as sugestões de controles, uma cópia reduzida.

## Aumentar resolução com IA {#dlg-ai-upscale}

> **Procedimento:** Passo a passo em [Aumentar a resolução de imagens para impressão](18-ablaeufe.md#workflow-upscale).

Uma foto que aparece grande na impressão precisa de muitos pixels: cerca de 300 dpi no tamanho impresso. Se tiver poucos, ela parece borrada ou pixelada. **Bitmaps > Aumentar resolução com IA …** recalcula a imagem com mais pixels. Nesse processo, uma IA acrescenta detalhes finos que faltam no original; o resultado parece mais nítido do que uma ampliação comum.

- O tamanho na página continua exatamente o mesmo. Apenas os pixels são substituídos; moldura, recorte, rotação e efeitos ficam como estão.
- Tudo é calculado no seu computador. Nenhuma imagem sai do computador e não há custos.
- Um JPEG continua sendo JPEG (alta qualidade), uma imagem com transparência é salva como PNG. Assim, os arquivos mantêm um tamanho razoável.

Selecione uma imagem e abra a caixa de diálogo. Na perspectiva "Simples", também é possível usar **Aumentar resolução** na barra contextual ou na aba **IA**.

| Campo | Significado |
|---|---|
| **Imagem:** | pixels da imagem e o tamanho dela na página em mm |
| **Resolução:** | a resolução efetiva em dpi nesse tamanho |
| **Objetivo:** | **Para impressão: 300 dpi** (padrão), **Para impressões grandes: 400 dpi**, **Tamanho duplo (2 ×)** ou **Tamanho quádruplo (4 ×)**. Abaixo aparecem os novos pixels, o fator, a nova resolução e o tamanho aproximado do arquivo. Se a imagem já atingir o objetivo, a caixa de diálogo informa "não há nada a fazer". O TANGENTA não amplia mais de oito vezes. |
| **Qualidade:** | **Melhor qualidade (fotos)**: modelo Real-ESRGAN x4plus, para fotos. **Rápido**: modelo Real-ESRGAN General x4v3, cerca de dez vezes mais rápido, um pouco mais suave. Abaixo aparece quanto tempo deve levar, aproximadamente, e se o cálculo é feito pelo processador ou pela placa gráfica. |
| **Imagens:** | **Somente a imagem selecionada** ou **Todas as imagens abaixo de … dpi** no documento. O limite é 300 dpi; a caixa de diálogo informa quantas imagens estão abaixo dele. São contadas todas as páginas, a página mestre e todos os idiomas de um documento multilíngue, cada imagem com o seu tamanho na página. |

**Visualização:** à esquerda, a caixa de diálogo mostra o centro da imagem na resolução de destino, pixel a pixel: à esquerda sem IA (apenas ampliado), à direita com IA. Assim você vê, antes do cálculo, o que a IA traz.

**Aumentar resolução** inicia o processo. Uma janela de progresso mostra o andamento, com várias imagens, por exemplo, "Aumentando a resolução com IA: imagem 2 de 5 …". Depois de **Cancelar**, todas as imagens ficam como estavam. Todas as imagens processadas juntas formam uma única etapa de desfazer. Em seguida, a barra de status informa quantas imagens foram processadas.

**Qual qualidade?** Se uma placa gráfica dedicada fizer o cálculo (veja [Placa gráfica para os modelos de IA](09-ki.md#ai-gpu)), **Melhor qualidade (fotos)** vem pré-selecionada; caso contrário, **Rápido**. No processador, "Melhor qualidade" pode levar facilmente meia hora com uma foto grande; "Rápido" basta para a maioria dos impressos. A estimativa de tempo se baseia em medições feitas no seu computador e fica mais precisa a cada execução.

**Modelos:** a instalação típica traz os dois modelos Real-ESRGAN (licença BSD-3-Clause). Se eles estiverem faltando, a caixa de diálogo mostra **Baixar modelos**: o TANGENTA os baixa uma única vez da internet, verifica-os e os guarda na pasta de modelos. As suas imagens não são transmitidas nesse processo.

> **Dica:** Quais imagens são pequenas demais também é indicado pela comprovação de **Compartilhar como PDF** (com CMYK e PDF/X: bitmaps abaixo de 150 dpi) e pelo relatório de [Reunir para saída](12-dateien.md#collect-output) (imagens abaixo de 200 dpi). Ambos indicam **Bitmaps > Aumentar resolução com IA …** como solução.

> **Atenção:** A IA inventa detalhes. Com texto na imagem, rostos e padrões finos, ela pode errar. Verifique o resultado na visualização e com zoom de 100 %.

## Expandir a imagem com IA {#dlg-ai-expand}

**Bitmaps > Expandir a imagem com IA …** pinta em uma foto uma borda que falta, combinando com a imagem: mais céu, mais prado, a continuação de uma parede. Isso é frequentemente necessário no trabalho de diagramação: uma foto em formato retrato precisa preencher uma moldura em formato paisagem, ou faltam alguns milímetros de sangria na borda da página para a impressão.

O original é mantido pixel a pixel. Somente nas bordas expandidas ele se funde suavemente com a nova borda em uma faixa estreita. A imagem cresce com a nova borda e permanece no lugar.

| Configuração | Significado |
|---|---|
| **Expandir** | **Preencher a moldura**: até a moldura, se a imagem estiver em um quadro SuperClip ou se a moldura dela tiver sido ampliada com a ferramenta Forma. **Até a borda da página com sangria**: nos lados próximos à borda da página, além da borda. **Proporção**: de forma igual dos dois lados, p. ex. para 16:9 ou para o formato A. **Livre**: valores próprios por lado. |
| **Sangria** | até onde a imagem ultrapassa a borda da página (gráficas geralmente querem 2 ou 3 mm) |
| **Nova borda** | Esquerda, Superior, Direita, Inferior em mm, como aparecem no documento. Alterar um valor aqui muda para **Livre**. Abaixo, você vê o novo tamanho em mm e pixels e a parcela da nova borda na área. |
| **Na nova borda** | vazio = continuar a imagem de forma adequada; caso contrário, um pedido, p. ex. "mais céu com nuvens" |
| **Acesso à IA**, **Modelo de imagem** | acesso a OpenAI ou Google Gemini com chave de API, como em [Otimizar imagem com IA](#dlg-ai-image) |

**Expandir** envia a imagem para a IA; a janela de progresso mostra o que está acontecendo. Cada nova solicitação (**Outra variante**) gera uma nova variante; navegue com as setas. **Aplicar** insere a variante exibida; **Editar > Desfazer** restaura a imagem original.

É bom saber:

- A IA trabalha com no máximo cerca de 1500 pixels. Em fotos grandes, a nova borda fica, portanto, menos nítida que o original; para alguns milímetros de sangria, isso não é perceptível.
- Quanto maior a nova borda em relação à imagem, mais a IA precisa inventar. Se ela for maior que a própria imagem, o diálogo avisa você.
- Para sangria sem IA, a imposição oferece **Completar a sangria em falta (espelhar a borda da página)**, veja [Preparar para impressão](12-dateien.md#print-ready).

## Assistente de recorte {#dlg-cutout-assistant}

> **Procedimento:** Passo a passo em [Remover o fundo de uma imagem](18-ablaeufe.md#workflow-cutout).

**Bitmaps > Assistente de recorte …** remove o fundo de uma foto. Experimente primeiro a IA: **Recortar com IA** encontra o motivo e o marca. Se não ficar exatamente certo, retoque à mão ou marque tudo à mão: você pinta uma faixa sobre a borda, preenche o interior e o TANGENTA calcula a opacidade de cada pixel na faixa. Cabelos finos são preservados, e halos de cor do fundo antigo podem ser removidos.

![Assistente de recorte com uma faixa verde em torno de uma pessoa com cabelo](img/dlg-cutout-assistant.jpg)

### Recortar com IA {#dlg-cutout}

No alto do assistente, escolha o **Método** e clique em **Recortar com IA**:

- **Local, com precisão de pixel (offline)**: um modelo de recorte encontra o motivo no seu computador. Nenhuma imagem sai do computador.
- **OpenAI (contorno pela nuvem)**: envia a imagem para a OpenAI (gpt-image-1.5). Somente o contorno é usado; as cores continuam sendo as do original. Isso exige um acesso OpenAI com chave de API; a OpenAI cobra os custos.

A IA coloca a faixa verde sobre a borda e preenche o motivo; a visualização aparece imediatamente. Verifique as bordas contra fundos diferentes e com zoom. Onde faltar algo ou sobrar demais, retoque com as ferramentas abaixo (veja as etapas). `Ctrl+Z` remove novamente a marcação da IA.

Na primeira vez que você recorta localmente, o TANGENTA pergunta se deve baixar uma única vez o modelo **BiRefNet** (cerca de 224 MB, licença MIT). O arquivo é verificado e salvo na pasta de dados do programa, em `models`. Depois disso, o recorte funciona sem internet.

> **Observação:** O recorte local exige o ONNX Runtime. Ele está incluído nos pacotes para Windows, Linux e Macs com Apple silicon; em Macs com processador Intel, você mesmo o instala (veja [Perguntas frequentes](16-fragen.md)). O recorte à mão funciona sem ele.

### Procedimento à mão

1. **Desenhar borda**: arraste uma faixa sobre a borda do objeto, metade sobre o objeto e metade sobre o fundo. Para cabelos e pelos, pinte mais largo, de modo que todos os fios finos fiquem dentro da faixa verde. A borda da imagem fecha a faixa.
2. **Preenchimento**: clique dentro da borda (não sobre a faixa) para preencher o objeto. Se depois quase a imagem inteira ficar preenchida, a borda tem uma falha: desfaça o passo, feche a falha com **Desenhar borda** e preencha de novo.
3. Clique em **Visualização**. O TANGENTA calcula as bordas; uma barra de progresso mostra o andamento. Depois de calculada, a visualização é recalculada automaticamente após cada alteração.
4. Verifique o resultado sobre fundos diferentes. Se faltar algo ou sobrar fundo, corrija ali a borda com **Desenhar borda** e a **Borracha** e preencha de novo com **Preenchimento**.
5. Escolha o **Resultado** e clique em **OK**.

### Ferramentas

| Ferramenta | Efeito |
|---|---|
| **Desenhar borda** | pinta a faixa verde sobre a borda |
| **Borracha** | remove a borda desenhada e o preenchimento |
| **Preenchimento** | preenche o interior da borda |
| **Mão** | move a imagem; também mantendo a `barra de espaço` pressionada ou com o botão do meio do mouse |

Em **Opções da ferramenta**, você define o **Tamanho da ponta** em pixels; as teclas `[` e `]` o diminuem e aumentam. A roda do mouse aplica zoom; os botões acima da imagem aumentam o zoom, diminuem o zoom e mostram a imagem em **Tamanho original (1:1)** ou como **Imagem inteira**. A área **Dicas** explica a ferramenta selecionada no momento.

### Visualização

- **Mostrar marcação**, **Mostrar preenchimento**: mostram ou ocultam a faixa e o preenchimento.
- **Mostrar imagem original**: mostra a imagem inalterada.
- **Fundo**: **Tabuleiro de xadrez**, **Branco**, **Preto**, **Cinza** ou **Verde**. Verifique as bordas sobre fundos claros e escuros: isso revela halos e restos.

### Bordas

| Configuração | Efeito |
|---|---|
| **Remover halo de cor** | Bordas semitransparentes (cabelos) assumem a cor do objeto em vez da cor do fundo antigo. |
| **Deslocar borda** | desloca a borda para dentro (−) ou para fora (+), em pixels; contra halos claros ou escuros |
| **Borda suave** | torna a borda mais suave |
| **Dureza da borda** | torna mais duras as transições semitransparentes |

### Resultado

- **Recorte**: a imagem é substituída pelo motivo recortado.
- **Recorte e imagem original**: o motivo é colocado como cópia na mesma posição, acima do original inalterado.

### Desfazer

No assistente, `Ctrl+Z` desfaz a última etapa e `Ctrl+Y` a refaz (também pelos botões abaixo da imagem). **Redefinir** exclui todas as marcações. Depois de **OK**, todo o recorte é uma única etapa de desfazer no documento.

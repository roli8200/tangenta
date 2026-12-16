# Texto

O TANGENTA tem dois tipos de texto: texto artístico para títulos, letreiros e legendas curtas, e texto de parágrafo para textos mais longos em quadros. Este capítulo mostra como digitar texto, formatá-lo, ajustá-lo a um caminho, fazê-lo fluir por vários quadros, alinhá-lo à grade de linha de base e verificar a ortografia.

## Digitar texto

Escolha a ferramenta **Texto** (`F8`), veja também [Ferramentas](03-werkzeuge.md#tool-text).

- **Texto artístico**: clique na área de desenho e comece a digitar. A linha de base da primeira linha fica no ponto do clique. O texto artístico não tem quadro; cada nova linha começa com `Enter`.
- **Texto de parágrafo**: arraste um quadro e digite. O texto quebra automaticamente na borda do quadro.

Para editar um texto existente, clique nele com a ferramenta Texto. `Esc` encerra a edição. Um texto do qual você excluiu todos os caracteres desaparece quando você encerra a edição.

Enquanto você digita, valem estas teclas:

| Tecla | Efeito |
|---|---|
| `Enter` | novo parágrafo |
| `Tab` | inserir uma tabulação |
| `Ctrl+Left arrow` / `Ctrl+Right arrow` | uma palavra para trás / para a frente |
| `Home` / `End` | início da linha / fim da linha |
| `Ctrl+Home` / `Ctrl+End` | início do texto / fim do texto |
| `Ctrl+Backspace` / `Ctrl+Del` | excluir a palavra à esquerda / à direita |
| `Shift`+clique ou arrastar | selecionar texto |
| `Ctrl+B` / `Ctrl+I` / `Ctrl+U` | negrito / itálico / sublinhado |
| `Esc` | encerrar a edição |

> **Dica:** Enquanto você digita, todas as teclas pertencem ao texto. Atalhos de letra como `F` ou `T` não trocam de ferramenta nesse momento.

### Caixas de texto com altura automática {#text-autoheight}

Os textos que você insere na perspectiva "Simples" são **caixas de texto**: quadros de texto de parágrafo cuja altura acompanha o texto. O texto quebra na largura do quadro; se você escrever mais, o quadro fica mais alto; se excluir texto, ele fica mais baixo. Assim o texto nunca transborda, e não sobra espaço vazio abaixo dele.

- As alças à esquerda e à direita alteram a largura; o quadro mantém a altura automática.
- Se você arrastar, em "Avançado", a alça de cima ou de baixo, a caixa de texto vira um quadro de texto de parágrafo comum, com essa altura fixa.
- Se você vincular uma caixa de texto a outro quadro, valem as alturas fixas da cadeia.

Versões mais antigas do TANGENTA leem uma caixa de texto como quadro de texto de parágrafo com a altura que ela tinha ao ser salva. Mais sobre o trabalho com caixas de texto na perspectiva "Simples": [A caixa de texto](21-einfach.md#simple-textfeld).

<!-- Image: artistic text and paragraph text with a dashed frame side by side -->

## Formatar caracteres e parágrafos

Com a ferramenta Texto e com um texto selecionado, a barra de propriedades mostra:

| Campo | Efeito |
|---|---|
| **Fonte** | escolher ou pesquisar uma fonte (veja abaixo) |
| **Tamanho da fonte** | tamanho em pontos |
| **Negrito**, **Itálico**, **Sublinhado** | estilo dos caracteres selecionados |
| **Alinhar à esquerda**, **Centralizar**, **Alinhar à direita**, **Justificar** | alinhamento dos parágrafos |
| **Usar hifenização** | somente texto de parágrafo: hifeniza as palavras no fim da linha |
| **Ajustar à grade de linha de base** | somente texto de parágrafo, veja [Grade de linha de base](#baseline-grid) |

Enquanto você digita, fonte, tamanho e estilo valem para os caracteres selecionados ou para o que você digitar em seguida. Se o objeto de texto estiver apenas selecionado (não em edição), as configurações valem para o texto inteiro.

No **texto artístico**, o alinhamento também decide qual ponto fica fixo quando o texto fica mais longo ou mais curto: alinhado à esquerda, a borda esquerda; **centralizado, o meio**; **alinhado à direita, a borda direita**. Um texto artístico alinhado à direita cresce, portanto, para a esquerda enquanto você digita, e um centralizado para os dois lados. Isso também vale quando você altera a fonte ou o tamanho ou quando um campo de data de um modelo é preenchido. Alterar apenas o alinhamento não move o texto.

Você escolhe a **cor do texto** como em qualquer objeto: clique esquerdo em uma cor da paleta preenche as letras, clique direito lhes dá um contorno. Para mais informações, veja [Preenchimento e contorno](05-fuellung-kontur.md).

### Pesquisar uma fonte

No campo **Fonte**, digite parte do nome, por exemplo `pop`. A lista mostra todas as fontes que contêm esse texto em qualquer parte do nome; maiúsculas e minúsculas não importam. Se várias fontes corresponderem, a lista de resultados permanece aberta e você escolhe uma. Se você digitar um nome completo e pressionar `Enter`, essa fonte é selecionada. As fontes usadas recentemente aparecem no topo da lista.

Você define quais fontes a lista mostra em **Ferramentas > Opções … > Área de trabalho > Texto > Fontes**.

### Tabulações

Quando você edita um texto de parágrafo, a régua superior destaca o quadro.

- Clique na régua acima do quadro para definir uma tabulação.
- Arraste uma tabulação para o lado para movê-la.
- Arraste-a para baixo, para fora da régua, para removê-la.

`Tab` move o texto até a próxima parada de tabulação.

### Marcadores e capitulares

No menu **Texto**, você ativa e desativa dois formatos de parágrafo:

- **Texto > Marcadores**: coloca um marcador na frente do parágrafo.
- **Texto > Capitular**: amplia a primeira letra do parágrafo pela altura de três linhas.

Listas numeradas (1., 2., 3. …), tachado e maiúsculas e minúsculas são definidos na barra contextual da perspectiva "Simples", veja [Formatar texto](21-einfach.md#simple-context-text). Em "Avançado", eles são mantidos.

Enquanto você digita, os dois comandos valem para o parágrafo em que está o cursor ou para todos os parágrafos selecionados; se um objeto de texto estiver apenas selecionado, eles valem para o texto inteiro.

<!-- Image: paragraph with a drop cap across three lines and a bulleted list -->

### Separar texto artístico e convertê-lo em curvas

- **Organizar > Separar** (`Ctrl+K`) divide o texto artístico: texto de várias linhas em linhas, uma linha em palavras, uma palavra em caracteres individuais. As partes continuam sendo texto e permanecem no mesmo lugar.
- **Organizar > Converter em curvas** (`Ctrl+Q`) transforma o texto em curvas. Depois disso, você não pode mais editar o texto, mas pode remodelar cada letra com a ferramenta Forma.

### Pesquisar e substituir texto {#dlg-replace-text}

- **Editar > Selecionar tudo > Texto** seleciona todos os objetos de texto.
- **Editar > Pesquisar e substituir > Substituir texto …** substitui um texto no documento inteiro. Na caixa de diálogo, informe **Localizar:** e **Substituir por:**; **Diferenciar maiúsculas e minúsculas** e **Somente palavras inteiras** restringem a pesquisa. **Substituir tudo** substitui cada ocorrência, e a barra de status informa quantas foram. Um único `Ctrl+Z` desfaz tudo.

[Vídeo: Criar um folheto imobiliário completo – molduras de foto, SuperClip e tipografia](https://www.youtube.com/watch?v=2BEWZDCxU9A)

## Janela de encaixe Propriedades do texto: espaçamentos, recuos e colunas {#docker-text}

A janela de encaixe **Propriedades do texto** (**Janela > Janelas de encaixe > Propriedades do texto**) define o espaçamento de caracteres, o parágrafo, as colunas e o contorno de texto. Enquanto você edita com a ferramenta Texto, ela age sobre os caracteres selecionados ou sobre os parágrafos em que está o cursor; caso contrário, age sobre os textos selecionados inteiros.

| Configuração | Efeito |
|---|---|
| **Caractere** – **Espaçamento de caracteres:** | espaço entre as letras em milésimos do tamanho da fonte (‰ em); valores negativos aproximam as letras |
| **Parágrafo** – **Espaçamento entre linhas:** | distância entre as linhas em % da altura normal da linha |
| **Espaço antes:** / **Espaço depois:** | espaço antes ou depois do parágrafo em pontos (antes do primeiro parágrafo de um quadro não é adicionado espaço) |
| **Recuo esquerdo:** / **Recuo direito:** | distância do parágrafo até a borda do quadro em mm |
| **Primeira linha:** | recuo adicional da primeira linha; valores negativos produzem um recuo deslocado |
| **Grade de linha de base:** | como o parágrafo segue a [grade de linha de base](#baseline-grid) do documento: **Todas as linhas**, **Só a primeira linha** ou **Não alinhar** |
| **Evitar viúvas e órfãs** / **Pelo menos:** | quando um parágrafo passa para a próxima coluna ou para o próximo quadro vinculado, pelo menos esse número de linhas fica junto no início e no fim dele (2 a 5). Uma **órfã** (primeira linha sozinha embaixo) faz o parágrafo inteiro passar adiante; contra uma **viúva** (última linha sozinha em cima), mais linhas passam junto. Uma **palavra sozinha na última linha** de um parágrafo também é evitada: o TANGENTA leva a palavra anterior para a última linha. Os novos textos de parágrafo têm a configuração ativada com 2 linhas; ela também faz parte dos estilos de parágrafo. |
| **Última tabulação alinhada à direita na margem** / **Caractere de preenchimento:** | a última tabulação do parágrafo salta, alinhada à direita, para a borda do quadro; pontos, uma linha ou traços preenchem o espaço (sumário, lista de preços: "Café ....... 4.50") |
| **Moldura** – **Colunas:** / **Espaço entre colunas:** | divide um quadro de texto de parágrafo em colunas de mesma largura; o texto flui de coluna em coluna e depois para os quadros vinculados |

### Contorno de texto

O texto de parágrafo pode fluir em volta de outros objetos. Selecione o objeto (imagem, forma, curva) e defina a área **Contorno de texto** da janela de encaixe:

- **Contorno:** **Nenhum**, **Contorno** (o texto segue a forma do objeto) ou **Retângulo** (o texto evita o retângulo que envolve o objeto).
- **Distância:** espaço entre o objeto e o texto em mm.

O contorno de texto afeta todo o texto de parágrafo da mesma página; objetos na página mestre afetam todas as páginas. Quando você move o objeto, o texto se redistribui imediatamente. Uma linha ocupa o primeiro espaço livre ao lado do objeto que seja largo o suficiente.

## Estilos {#docker-styles}

Os estilos guardam formatações sob um nome. Quando você altera um estilo, todos os objetos que o usam também mudam. A janela de encaixe **Estilos** (**Janela > Janelas de encaixe > Estilos**) gerencia quatro tipos:

- **Estilos de parágrafo**: fonte, alinhamento, espaçamentos e recuos de um parágrafo.
- **Estilos de caractere**: fonte, tamanho, estilo, cor e espaçamento de caracteres individuais. Um estilo de caractere tem precedência sobre o estilo de parágrafo.
- **Estilos de objeto**: preenchimento e contorno de uma forma.
- **Estilos de cor**: uma cor com nome para preenchimento ou contorno.

Os **estilos de parágrafo e de caractere** são criados com **Novo …** e alterados com **Editar …** na [caixa de diálogo Estilo](#dlg-style).

Para estilos de objeto e de cor:

1. Formate um objeto ou um texto da forma como o estilo deve ficar e selecione-o.
2. Escolha o tipo no topo e clique em **Novo …**. Digite um nome. O estilo é criado e aplicado imediatamente ao objeto selecionado.
3. Aplique o estilo a outros objetos clicando duas vezes nele na lista ou com **Aplicar**. Na ferramenta Texto, isso afeta apenas os caracteres ou parágrafos selecionados.
4. Para alterar um estilo, formate novamente um objeto que o usa, selecione-o e clique em **Redefinir**. Todos os objetos com esse estilo acompanham.

Nos estilos de cor, **Novo …** define a cor na caixa de diálogo de cores; **Como preenchimento** e **Como contorno** a aplicam, e **Alterar cor …** a altera para todos os objetos. **Renomear …** e **Excluir** existem para todos os tipos; depois de excluir, os objetos mantêm a aparência, mas deixam de estar vinculados ao estilo. Os estilos são salvos no documento, e toda alteração pode ser desfeita.

### Caixa de diálogo Estilo {#dlg-style}

**Novo …** ou **Editar …** na janela de encaixe **Estilos** abre a caixa de diálogo **Novo estilo de parágrafo** / **Alterar estilo de parágrafo** ou **Novo estilo de caractere** / **Alterar estilo de caractere**. Se um texto estiver selecionado ou em edição quando você criar o estilo, a caixa de diálogo adota a formatação dele e atribui o novo estilo imediatamente. Quando você altera um estilo, todos os textos com esse estilo acompanham.

**Propriedades**

| Campo | Efeito |
|---|---|
| **Nome:** | nome do estilo, por exemplo "Título 1" ou "Ênfase" |
| **Baseado em:** | usa os valores de um estilo existente como ponto de partida; **(nenhum – valores abaixo)** |
| **Estilo do parágrafo seguinte:** | só estilos de parágrafo: depois de Enter no fim de um parágrafo com esse estilo, a digitação continua nesse estilo, por exemplo "Corpo do texto" depois de "Título 1"; **(mesmo estilo)** |

**Formatação**

| Campo | Efeito |
|---|---|
| Fonte e **Tamanho da fonte** | tipo de letra (lista com pesquisa) e tamanho em pontos |
| **Negrito**, **Itálico**, **Sublinhado** | estilo da fonte e sublinhado |
| **Cor do texto** | **Escolher cor …** ou **Cor do objeto**: sem cor própria, o texto usa o preenchimento do objeto de texto |
| Alinhamento | só estilos de parágrafo: **Esquerda**, **Centrado**, **Direita**, **Justificado** |
| Espaçamento entre linhas | só estilos de parágrafo: **Espaçamento simples**, **Espaçamento 1,5**, **Espaçamento duplo** |
| Espaçamentos e recuos | só estilos de parágrafo: botões **Aumentar espaço acima (+6 pt)** / **Reduzir espaço acima (−6 pt)** e **Aumentar recuo (+5 mm)** / **Diminuir recuo (−5 mm)** |

Abaixo ficam as abas (estilos de parágrafo: todas; estilos de caractere: só **Caracteres**):

| Aba | Campos |
|---|---|
| **Espaçamentos e recuos** | **Espaço acima:** e **Espaço abaixo:** (espaço em relação ao texto ou objeto anterior ou seguinte, em pontos), **Espaçamento entre linhas:** (em % da altura normal da linha), **Esquerda:**, **Direita:** e **Primeira linha:** (recuos em mm; um valor negativo na primeira linha produz um recuo deslocado), **Grade de linha de base:** (**Todas as linhas** para o corpo do texto, **Só a primeira linha** para títulos, **Não alinhar** para legendas, notas de rodapé e citações) e **Espaçamento = grade** (cada linha tem exatamente a altura de um passo da grade) |
| **Fluxo do texto** | **Evitar viúvas e órfãs** com **Pelo menos:** … linhas; **Última tabulação alinhada à direita na margem** com **Caractere de preenchimento:** **Nenhum**, **Pontos ……**, **Linha ____** ou **Traços – – –** |
| **Marcadores e capitular** | **Marcador**; **Capitular em:** … linhas (**nenhuma**) |
| **Caracteres** | **Espaçamento:** em milésimos do tamanho da fonte |

Uma visualização mostra o estilo entre um parágrafo anterior e um seguinte; uma linha abaixo dela descreve todos os valores por extenso. Se o estilo estiver bloqueado por um [CI](17-ci-projekte.md#ci-rules), a caixa de diálogo mostra um aviso na parte superior e só permite visualizar (**Fechar**).

## Vincular quadros de texto de parágrafo

Se um texto não couber no quadro, deixe-o fluir para outros quadros. Os quadros vinculados formam uma cadeia; o texto passa de um quadro para o próximo.

**Com a aba no quadro:**

1. Edite o texto de parágrafo com a ferramenta Texto.
2. Clique na aba na borda inferior do quadro.
3. Arraste um novo quadro – ou clique em um quadro de texto de parágrafo existente. Clicar em uma área vazia cria um novo quadro do tamanho do atual.

**Com o menu:**

1. Selecione os quadros na ordem desejada (primeiro o primeiro, os demais com `Shift`+clique).
2. Escolha **Texto > Quadros de texto de parágrafo > Vincular**.

**Texto > Quadros de texto de parágrafo > Desvincular** desfaz a cadeia; cada quadro mantém o texto que contém no momento.

Em **Ferramentas > Opções … > Área de trabalho > Texto > Quadros de texto de parágrafo**, você ativa ou desativa **Mostrar vinculação de quadros de texto** e **Mostrar quadros de texto**.

<!-- Image: two linked paragraph text frames with a connecting arrow -->

## Texto no caminho

O texto pode seguir uma linha ou o contorno de um objeto, como um círculo.

1. Selecione o texto e o caminho (`Shift`+clique) e escolha **Texto > Ajustar texto ao caminho**.
2. Como alternativa: selecione apenas o texto, escolha **Texto > Ajustar texto ao caminho** e depois clique no objeto cujo contorno o texto deve seguir.

Quando um texto no caminho está selecionado, a barra de propriedades mostra:

| Campo | Efeito |
|---|---|
| **Distância do caminho** | afasta o texto do caminho (em mm) |
| **Deslocamento ao longo do caminho** | move o início do texto ao longo do caminho |
| **Espelhar lado (texto do outro lado)** | coloca o texto do outro lado do caminho |
| **Endireitar texto** | desprende o texto do caminho novamente |
| **Converter em curvas (Ctrl+Q)** | transforma o texto em curvas |

**Texto > Endireitar texto** também desprende o texto do caminho.

<!-- Image: lettering running around the top of a circle -->

## Verificar a ortografia {#dlg-spell}

### Durante a digitação

Se a verificação automática estiver ativada, o TANGENTA sublinha em vermelho as palavras desconhecidas. A palavra imediatamente antes do cursor só é verificada quando você continua digitando.

Clique com o botão direito em uma palavra sublinhada em vermelho:

- Uma sugestão (em negrito) substitui a palavra.
- **Ignorar tudo** ignora a palavra no documento inteiro.
- **Adicionar ao dicionário** adiciona a palavra ao seu dicionário próprio.

### Verificar o documento inteiro

**Texto > Verificação ortográfica …** (`Ctrl+F12`) verifica todos os textos, um após o outro. Se um texto estiver selecionado, a verificação começa nele.

| Campo / botão | Efeito |
|---|---|
| **Não está no dicionário:** | a palavra encontrada, no seu contexto |
| **Substituir por:** | a substituição; clicar em uma sugestão da lista a coloca aqui, clicar duas vezes substitui imediatamente |
| **Substituir** | substitui a palavra e continua a pesquisa |
| **Ignorar** | ignora esta ocorrência |
| **Ignorar tudo** | ignora a palavra em todos os lugares |
| **Adicionar** | adiciona a palavra ao seu dicionário próprio |

Quando a verificação não encontra mais nada, ela informa "Verificação ortográfica concluída.".

### Configurações

Em **Ferramentas > Opções … > Área de trabalho > Texto > Verificação ortográfica**:

- **Executar verificação ortográfica automática**
- **Visibilidade dos erros:** em todos os quadros de texto ou apenas no selecionado
- **Mostrar (sugestões de ortografia):** número de sugestões no menu de contexto
- **Adicionar correções à Correção rápida**: quando você escolhe uma sugestão no menu de contexto, a correção é adicionada à Correção rápida como texto de substituição e, a partir daí, aplicada automaticamente durante a digitação.
- **Mostrar erros ignorados**

O dicionário segue o idioma que você define em **Correção rápida**.

## Correção rápida

A Correção rápida melhora o texto enquanto você digita. Você a configura em **Ferramentas > Opções … > Área de trabalho > Texto > Correção rápida**:

| Configuração | Efeito |
|---|---|
| **Colocar em maiúscula a primeira letra das frases** | coloca em maiúscula a primeira letra depois do fim de uma frase |
| **Corrigir duas maiúsculas iniciais consecutivas** | "TAngenta" vira "Tangenta" |
| **Iniciar nomes dos dias com maiúscula** | os dias da semana começam com letra maiúscula |
| **Idioma:** | Alemão (Suíça), Alemão (Alemanha), Inglês ou Francês; também determina o dicionário da verificação ortográfica |
| **Trocar aspas retas por aspas tipográficas** | substitui `"` e `'` durante a digitação pelos caracteres em **Simples: abertura** / **fechamento** e **Duplas: abertura** / **fechamento** |
| **Usar aspas retas depois de números** | mantém retos os sinais de polegada e de minuto depois de números |
| **Substituir texto ao digitar** | substitui abreviações pelo texto de substituição |
| **Texto de substituição:** | entradas no formato `old=new`, separadas por ponto e vírgula ou quebras de linha, por exemplo `eg=e.g.;br=Best regards` |

## Instalar as fontes incluídas {#dlg-fonts}

O TANGENTA traz 226 famílias de fontes gratuitas (licenças OFL, Apache e semelhantes). As fontes instaladas ficam disponíveis em todos os programas, por exemplo também no Word.

**Windows:** você escolhe as fontes já no setup, e o setup as instala diretamente no Windows: na instalação típica, todas; na personalizada, as escolhidas (aba **Fontes**, veja [Instalação](01-erste-schritte.md#setup-custom)). Para alterar a seleção depois, use **Configurações > Aplicativos > TANGENTA > Modificar**, aba **Fontes**. **Ferramentas > Instalar fontes …** explica esse caminho; se o setup tiver guardado uma cópia de si mesmo, **Abrir o instalador** o abre diretamente em **Alterar**.

A caixa de diálogo **Instalar fontes** só aparece se as fontes estiverem na pasta do programa, por exemplo em uma instalação criada por uma versão mais antiga do TANGENTA:

| Parte | Para que serve |
|---|---|
| Lista à esquerda | fontes por grupo (sem serifa, com serifa, para títulos, manuscritas, técnicas, decorativas, históricas); para cada família, o número de estilos, a licença e o status |
| **Pesquisar** | mostra apenas as famílias cujo nome, grupo ou licença contém o texto pesquisado |
| Visualização à direita | todos os estilos da família selecionada com um texto de exemplo próprio e em um tamanho à sua escolha; a visualização vem diretamente do arquivo da fonte, nada é instalado para isso |
| **Todas**, **Nenhuma**, **Recomendadas**, **Como instalado** | marca todas as caixas, desmarca todas, escolhe cerca de 30 famílias populares de todas as categorias ou restaura o estado atual |
| **Para todos os usuários deste computador** | instala em `C:\Windows\Fonts`; o Windows pede direitos de administrador |
| **Só para mim** | instala apenas para o usuário conectado, sem direitos de administrador |

Uma caixa marcada significa: instalar ou manter instalada. Se você desmarcar uma família instalada, **Aplicar** a remove novamente. A coluna **Status** mostra antes o que vai acontecer ("será instalada", "será removida"), e a linha de baixo mostra o total. As famílias que já estão no computador por outro meio aparecem na lista como "já está no sistema"; o TANGENTA não as altera.

Se as fontes estiverem na pasta do programa, os modelos e documentos com fontes incluídas aparecem corretamente no TANGENTA mesmo sem instalação: ao abrir, o TANGENTA carrega as fontes que faltam para uso próprio. Se uma fonte faltar por completo (no Windows: não escolhida no setup), o TANGENTA mostra uma semelhante. Você só precisa instalá-las se também precisar delas em outros programas ou se quiser vê-las sempre na lista de fontes.

No macOS, você escolhe as fontes no instalador (**Personalizar**); no Linux, com o pacote `tangenta-fonts`.

<!-- Imagem: caixa de diálogo Instalar fontes com visualização de Barlow -->

## Substituição de fontes ao abrir {#dlg-font-match}

Quando você abre ou importa um arquivo de outro programa (por exemplo CDR ou PDF) cujas fontes não estão instaladas no seu computador, aparece a caixa de diálogo **Substituição de fontes**. Para cada fonte que falta, ela lista:

| Coluna | Conteúdo |
|---|---|
| **Fonte no arquivo** | nome e estilo (negrito, itálico) e se os contornos estão incorporados no arquivo |
| **Como no arquivo** | amostra de texto como aparece no arquivo (se incorporada) |
| **Substituir por** | a fonte substituta |
| **Como importado** | amostra de texto com a fonte substituta selecionada |

Em **Substituir por**, você pode escolher:

- fontes instaladas semelhantes, com uma porcentagem que mostra o quanto correspondem. O texto continua editável.
- **Como curvas – exatamente como no arquivo**: somente com contornos incorporados. O texto fica exatamente igual ao original, mas não pode mais ser editado como texto.
- **Outra fonte …**: qualquer fonte instalada.

**Obter fonte** abre a fonte no Google Fonts (se estiver disponível lá), alternativas gratuitas ou uma pesquisa na web pelo nome. Se você instalou uma fonte nesse meio-tempo, clique em **Recarregar fontes**: o TANGENTA carrega as novas fontes e compara novamente.

Clique em **Importar** para abrir o arquivo com essas substituições, ou em **Cancelar**.

<!-- Image: Font Substitution dialog with two missing fonts -->

## Grade de linha de base {#baseline-grid}

A grade de linha de base é um conjunto de linhas horizontais igualmente espaçadas sobre a página. O texto de parágrafo pode colocar as suas linhas sobre ela, de modo que as linhas em colunas e quadros vizinhos fiquem exatamente na mesma altura.

### Mostrar e configurar

- **Exibir > Grade de linha de base** mostra e oculta a grade.
- **Exibir > Ajustar a > Grade de linha de base** faz os objetos se ajustarem às linhas quando você os move.
- Você define os valores em **Ferramentas > Opções … > Documento > Grade**, na seção **Grade de linha de base**:

| Configuração | Efeito |
|---|---|
| **Linha superior (a partir do topo):** | distância da primeira linha até a borda superior da página |
| **Espaçamento das linhas:** | distância de linha a linha (em mm) |
| **Linha inferior (a partir da base):** | distância mínima da última linha até a borda inferior da página |
| **Cor:** | cor das linhas |
| **Ajustar à grade** | ajuste às linhas (como no menu **Exibir > Ajustar a**) |
| **Mostrar grade** | grade visível (como com **Exibir > Grade de linha de base**) |
| **Ajustar texto de parágrafo à grade** | permite que o texto de parágrafo coloque as suas linhas sobre a grade |
| **Redefinir linhas movidas (n)** | devolve todas as linhas movidas individualmente aos seus lugares |

### Alinhar texto de parágrafo à grade

1. Em **Ferramentas > Opções … > Documento > Grade**, ative **Ajustar texto de parágrafo à grade**.
2. Selecione um quadro de texto de parágrafo ou edite-o com a ferramenta Texto.
3. Na barra de propriedades, clique em **Ajustar à grade de linha de base**.

As linhas do quadro agora ficam sobre as linhas da grade. Em quadros vinculados, a configuração vale para a cadeia inteira. O botão só fica ativo para texto de parágrafo e somente se o documento permitir o ajuste à grade.

A grade pertence ao **documento**: todos os quadros de todas as páginas se alinham às mesmas linhas, de modo que as linhas em colunas e quadros vizinhos ficam na mesma altura. O botão no quadro apenas exclui um quadro inteiro.

### Estilos de parágrafo e a grade de linha de base {#grid-per-paragraph}

O quanto um parágrafo segue a grade é definido no **estilo de parágrafo** (caixa de diálogo de estilos, aba **Espaçamentos e recuos**, ou janela de encaixe **Propriedades do texto**), campo **Grade de linha de base:**

| Configuração | típico para | Efeito |
|---|---|---|
| **Todas as linhas** | corpo do texto (padrão) | cada linha fica sobre uma linha da grade |
| **Só a primeira linha** | títulos | a primeira linha fica sobre a grade, as demais usam o seu próprio espaçamento entre linhas, mais apertado |
| **Não alinhar** | legendas, notas de rodapé, citações em letra pequena | espaçamento entre linhas próprio, independente da grade |

O próximo parágrafo com **Todas as linhas** sempre volta a se ajustar, de modo que o corpo do texto continua na grade depois de um título ou de uma legenda.

- **Espaço acima/abaixo** é arredondado para cima até linhas inteiras da grade. Abaixo, a caixa de diálogo de estilos mostra em quantas linhas da grade o espaçamento resulta.
- **Espaçamento = grade** escolhe o espaçamento entre linhas de modo que cada linha tenha exatamente um passo da grade de altura (dois ou mais passos para letras grandes). Recomendado para o corpo do texto: assim não surgem lacunas.


### Editar linhas com o mouse

Quando a grade é mostrada, aparecem alças nas linhas ao lado da página. Arraste-as com a ferramenta Seleção:

| Alça | Efeito |
|---|---|
| arrastar a primeira ou a última linha | estica ou comprime a grade; a outra linha da extremidade fica fixa |
| arrastar qualquer outra linha | move somente essa linha, por exemplo para títulos e subtítulos |
| `Ctrl`+arrastar | move somente a linha arrastada (inclusive a primeira ou a última) |
| `Shift`+arrastar | move a grade inteira |
| clicar duas vezes em uma alça | redefine uma linha movida |
| clicar com o botão direito em uma alça | menu com **Redefinir linha de base**, **Redefinir todas as linhas de base** e **Configurar grade de linha de base …** |

Uma linha movida mantém o seu deslocamento mesmo que você altere depois o espaçamento ou a linha superior da grade.

<!-- Image: page with baseline grid, handles at the page edge, two columns of paragraph text on the lines -->

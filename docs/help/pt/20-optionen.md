# Opções em detalhe

Este capítulo descreve cada página do diálogo Opções: todos os campos, o que eles fazem e quais valores vêm predefinidos. Uma visão geral breve do diálogo está em [O diálogo Opções](13-anpassen.md#dlg-options).

- Abra **Ferramentas > Opções …** (`Ctrl+J`). Alguns lugares abrem as opções diretamente na página correspondente, por exemplo **Exibir > Ajustar a > Configurações …**.
- Em "Simples", você abre as opções com a engrenagem no extremo direito da barra superior ou com **Janela > Opções …** (veja [A barra superior](21-einfach.md#simple-topbar)).
- No alto, à esquerda, fica o campo **Pesquisar opções** (`Ctrl+F` coloca o cursor nele). Digite uma ou mais palavras, por exemplo "grade" ou "redimensionar": a árvore mostra apenas as páginas em que todas as palavras ocorrem (em títulos, rótulos, listas de seleção e dicas). Maiúsculas e minúsculas não importam, tremas também não ("groesse", "grosse" e "Grösse" encontram o mesmo). Abaixo do campo aparece o número de páginas ou "Nenhum resultado". Os campos correspondentes na página ficam com fundo colorido. `Enter` salta para a próxima página encontrada, `Esc` primeiro esvazia o campo e só fecha a janela quando o campo está vazio.
- À esquerda fica a árvore com as áreas **Área de trabalho**, **Documento** e **Global**; à direita, a página selecionada. Um item sem página própria (por exemplo **Texto** ou **Caixa de ferramentas**) mostra a sua primeira subpágina.
- `F1`, o botão "?" no canto superior direito e **Ajuda** na parte inferior abrem a ajuda na seção da página que está sendo exibida.
- As alterações só valem com **OK**; **Cancelar** as descarta. As exceções são botões que executam algo por conta própria, como **Adicionar moldura de página** ou os botões das barras de ferramentas próprias.
- Campos acinzentados pertencem a funções que o TANGENTA ainda não tem; a dica de ferramenta deles diz "Disponível em uma versão futura do TANGENTA". Nas tabelas, eles aparecem com "(ainda sem função)", assim como os poucos campos utilizáveis que ainda não têm efeito.
- A coluna "Padrão" indica o valor após uma nova instalação ou em um novo documento.

## Área de trabalho

Estas configurações valem para o seu trabalho com o TANGENTA, independentemente do documento. Elas são armazenadas para o seu usuário.

### Geral {#opt-ws-general}

Aqui você define como o TANGENTA inicia, quantas etapas ele pode desfazer e qual é a aparência da interface.

| Campo | Efeito | Padrão |
|---|---|---|
| **Inicialização** (grupo) | | |
| **Ao iniciar o TANGENTA:** | **Tela de boas-vindas** e **Nada**: página inicial sem documento (Novo, Abrir, arquivos abertos recentemente); **Novo documento**: um documento vazio; **Novo documento a partir de modelo**: o diálogo de modelos; **Abrir documento**: o diálogo para abrir; **Abrir o último documento editado**: o último arquivo usado, se ele ainda existir | Novo documento |
| **Mostrar a caixa de diálogo 'Novo documento'** | **Arquivo > Novo** mostra o diálogo "Criar um novo documento" com formato e número de páginas, assim como ao iniciar com "Novo documento"; desativado, um documento A4 com uma página é criado imediatamente | desativado |
| **Procurar novas versões ao iniciar** | após iniciar, consulta o GitHub (`api.github.com`) sobre a versão mais recente e avisa quando há uma versão mais nova; só a versão do programa é enviada | a escolha feita no setup; sem ela, desativada até você responder à pergunta feita uma vez após a primeira inicialização |
| **Perspectiva** (grupo) | | |
| **Perspectiva ao iniciar:** | **Simples**, **Avançado** ou **Última usada**: em qual perspectiva o TANGENTA inicia. Se um usuário ainda nunca tiver usado nenhuma, com "Última usada" vale o padrão do computador; caso contrário, "Avançado". | Última usada |
| **Perguntar pela perspectiva ao criar e abrir** | ao criar um documento, ao abrir e com modelos, pergunta se você quer trabalhar em "Simples" ou em "Avançado"; reativa a pergunta depois que você escolheu "Não perguntar novamente" | ativado (a TI pode defini-lo para todos os usuários) |
| **Níveis de desfazer** (grupo) | | |
| **Normal:** | quantas etapas **Editar > Desfazer** pode voltar (1–99999) | 150 |
| **Efeitos de bitmap:** | (ainda sem função) | 2 |
| **Interface do usuário** (grupo) | | |
| **Idioma (Language):** | **Igual ao sistema**, Deutsch, English, Français, Italiano, Español, Português ou 简体中文; a mesma escolha que em **Exibir > Idioma**. O idioma passa a valer na próxima vez que o programa for iniciado. | Igual ao sistema |
| **Esquema de cores:** | **Igual ao sistema**, **Claro** ou **Escuro**; muda imediatamente com **OK**, sem reiniciar | Claro |
| **Centralizar as caixas de diálogo ao exibir** | ativado: as caixas de diálogo abrem centralizadas sobre a janela principal; desativado: cada caixa de diálogo abre onde você a deixou da última vez | ativado |
| **Mostrar títulos em janelas de encaixe flutuantes** | (ainda sem função) | ativado |
| **Executar automaticamente menus pop-up com um único item** | (ainda sem função) | desativado |
| **Ativar sons** | (ainda sem função) | ativado |

Saiba mais: [A primeira inicialização](01-erste-schritte.md#first-start), [Criar um novo documento](01-erste-schritte.md#dlg-new-document), [Duas formas de trabalhar: Simples e Avançado](21-einfach.md#simple-perspectives), [Esquema de cores: claro ou escuro](13-anpassen.md#color-scheme).

### Exibição {#opt-ws-display}

Configurações da exibição na tela e da roda do mouse.

| Campo | Efeito | Padrão |
|---|---|---|
| **Provar cores por padrão** | (ainda sem função) | desativado |
| **Outros controles** (grupo) | | |
| **Atualização interrompível** | (ainda sem função) | ativado |
| **Atualização manual** | (ainda sem função) | desativado |
| **Usar imagem fora da tela** | (ainda sem função) | ativado |
| **Panorâmica automática** | (ainda sem função) | ativado |
| **Mostrar dicas de ferramentas** | mostra as dicas de ferramenta (tooltips) quando o mouse está sobre um botão ou campo; desativado, nenhuma aparece | ativado |
| **Mostrar rastreamento de nós** | (ainda sem função) | desativado |
| **Mostrar preenchimentos PostScript na exibição avançada** | (ainda sem função) | ativado |
| **Bitmaps com suavização na exibição aprimorada** | (ainda sem função) | ativado |
| **Ocultar a caixa delimitadora nas ferramentas de curva** | (ainda sem função) | desativado |
| **Realçar o contorno dos objetos selecionados** | (ainda sem função) | desativado |
| **Visualização em tela cheia** (grupo) | | |
| **Exibição de rascunho** / **Exibição aprimorada** | (ainda sem função) | Exibição aprimorada |
| **Mostrar borda da página** | desenha na tela uma moldura em volta da página; a mesma configuração que em **Documento > Tamanho da página**, ela pertence ao documento | ativado |
| **Etapas do gradiente na visualização:** | (ainda sem função) | 256 |
| **Ação padrão da roda do mouse:** | **Zoom**: a roda do mouse amplia ou reduz em torno da posição do mouse; **Rolagem**: a roda do mouse rola a exibição na vertical. Com `Ctrl`, a roda sempre rola na horizontal; com `Shift`, na vertical. | Zoom |

Saiba mais: [A interface](02-oberflaeche.md) e [Zoom/Panorâmica](#opt-tool-zoom).

### Editar {#opt-ws-edit}

Configurações gerais para editar objetos.

| Campo | Efeito | Padrão |
|---|---|---|
| **Geral** (grupo) | | |
| **Restringir ângulo:** | passo em que o ângulo se encaixa quando você gira ou inclina com a ferramenta Seleção mantendo pressionada a tecla de restrição (no modo clássico, `Ctrl`; veja [Ferramenta Seleção](#opt-tool-pick)); o mesmo vale ao arrastar preenchimentos e efeitos interativos com `Ctrl` (1–90 graus) | 15,0 graus |
| **Precisão do desenho:** | (ainda sem função; a barra de status mostra coordenadas com 3 casas decimais) | 3 casas decimais |
| **Tamanho mín. da faceta de extrusão:** | (ainda sem função) | 1,00 mm |
| **Tamanho do nó:** | **Pequeno**, **Médio** ou **Grande** (ainda sem função) | Pequeno |
| **Salvar tamanho da faceta com o documento** | (ainda sem função) | desativado |
| **Clicar duas vezes para editar bitmaps** | ativado: um clique duplo em uma imagem abre o [Editor de ajuste de imagem](08-bitmaps.md#dlg-image-adjust); desativado: o clique duplo apenas seleciona | ativado |
| **Mostrar a direção da curva ao editar** | (ainda sem função) | ativado |
| **Quadro SuperClip** (grupo) | | |
| **Centralizar automaticamente o novo conteúdo do quadro SuperClip:** | o que acontece com objetos que você coloca em um quadro SuperClip: **Quando o conteúdo estiver totalmente fora do quadro** – só então ele é movido para o centro do quadro; **Sempre** – sempre para o centro; **Nunca** – o conteúdo mantém a sua posição | Quando o conteúdo estiver totalmente fora do quadro |

Saiba mais: SuperClip no capítulo [Efeitos](07-effekte.md).

### Ajustar aos objetos {#opt-ws-snap}

Como os pontos se ajustam a outros objetos e à página ao desenhar, mover e dimensionar. **Exibir > Ajustar a > Configurações …** abre esta página diretamente.

| Campo | Efeito | Padrão |
|---|---|---|
| **Ativar Ajustar aos objetos (Alt+Z)** | ajuste a objetos ativado ou desativado, como **Exibir > Ajustar a > Objetos** (`Alt+Z`) | ativado |
| **Raio de ajuste:** | alcance em pixels da tela (1–50): quão perto um ponto precisa chegar para se ajustar | 10 pixels |
| **Mostrar marcas de posição de ajuste** | mostra um pequeno quadrado no ponto de ajuste | ativado |
| **Dica na tela** | escreve ao lado do ponto de ajuste a que o ponto se ajusta | ativado |
| **Ajustar à página** | ajuste à página, como **Exibir > Ajustar a > Página** | desativado |
| Lista dos tipos de ajuste | as marcas de seleção determinam a que os pontos se ajustam. Podem ser ativados e desativados **Nó**, **Borda** e **Centro**. **Interseção**, **Ponto médio**, **Quadrante**, **Tangente** e **Perpendicular** estão acinzentados (ainda sem função). **Linha de base do texto** está acinzentado, mas funciona: quando você move um texto, o início e o fim das suas linhas de base se ajustam. | todos ativados |
| **Selecionar tudo** / **Desmarcar tudo** | marca ou desmarca todas as caixas da lista | |

Saiba mais: [Ajuste](04-objekte.md#snapping).

### Guias dinâmicas {#opt-ws-dynamic-guides}

As guias dinâmicas são linhas-guia temporárias que surgem em ângulos fixos a partir dos nós e dos centros de outros objetos enquanto você desenha e move.

| Campo | Efeito | Padrão |
|---|---|---|
| **Ativar Guias dinâmicas (Alt+Shift+D)** | ativadas ou desativadas, como **Exibir > Ajustar a > Guias dinâmicas** | desativado |
| **Ajustar às marcas de escala** | ao longo de uma guia dinâmica, o ponto se ajusta em passos de **Espaçamento das marcas de escala:** | ativado |
| **Dica na tela do ângulo** | a indicação no ponto de ajuste informa o ângulo da guia | ativado |
| **Espaçamento das marcas de escala:** | passo ao longo da guia (0,1–100 mm) | 2,5 mm |
| **Dica na tela da distância** | a indicação informa a distância até o ponto de partida em mm | ativado |
| Lista de ângulos | as marcas de seleção determinam em quais ângulos as guias surgem: 0°, 30°, 45°, 60°, 90°, 120°, 135°, 150° | 0°, 45°, 90°, 135° |
| **Estender ao longo do segmento** | (ainda sem função) | ativado |

Saiba mais: [Ajuste](04-objekte.md#snapping), [Linhas-guia](11-seiten-ebenen.md#guides).

### Guias de alinhamento {#opt-ws-alignment-guides}

As guias de alinhamento aparecem ao mover, assim que as bordas ou os centros do objeto arrastado se alinham com os de outros objetos.

| Campo | Efeito | Padrão |
|---|---|---|
| **Guias de alinhamento ativadas (Alt+Shift+A)** | ativadas ou desativadas, como **Exibir > Ajustar a > Guias de alinhamento** | desativado |
| **Cor:** | cor das linhas; um clique abre a seleção de cor | Magenta (#ff00ff) |
| **Mostrar guias de alinhamento para:** | **Caixa delimitadora de um grupo**: um grupo conta como um todo; **Objetos individuais de um grupo**: cada objeto de um grupo fornece as suas próprias linhas | Caixa delimitadora de um grupo |
| **Alinhamento borda a centro** | os centros dos objetos também fornecem linhas, não apenas as suas bordas | ativado |
| **Usar as margens como guias de alinhamento** | linhas adicionais à distância **Margem:** fora das bordas dos objetos | desativado |
| **Margem:** | distância dessas linhas de margem às bordas dos objetos (0–100 mm) | 5,0 mm |
| **Mostrar para:** | **Somente margens**: somente as linhas de margem; **Margens e objeto**: linhas de margem e bordas do objeto | Margens e objeto |
| **Mostrar espaçamentos iguais** | ao mover e ao redimensionar, mostra espaçamentos iguais em relação aos objetos vizinhos com a sua medida e encaixa neles; ao mover, também no centro da página. Vale independentemente da opção **Guias de alinhamento ativadas**, nas duas perspectivas. | ativado |

Saiba mais: [Ajuste](04-objekte.md#snapping).

### Avisos {#opt-ws-warnings}

Previsto para ativar e desativar mensagens de aviso individuais. A lista está acinzentada.

| Campo | Efeito | Padrão |
|---|---|---|
| **Mostrar avisos para:** (lista com caixas de seleção) | Itens: Aplicação de transparência a uma cor especial, Preenchimento de padrão fora do modo RGB, Bitmaps duotônicos, Aplicação de efeitos de lente, Distorção muito complexa, Máscara suave, Efeitos em texto com gráficos, Colar e importar texto, Importar páginas lado a lado, O formato do arquivo de destino suporta apenas páginas simples, Alterar linhas-guia existentes (ainda sem função) | todos ativados |

### Scripts {#opt-ws-scripts}

A página tem o título "Scripts (JavaScript)" e define onde ficam os seus scripts e por quanto tempo um script pode ser executado.

| Campo | Efeito | Padrão |
|---|---|---|
| **Pasta de scripts:** | pasta com os seus scripts. Vazio = pasta `Skripte` na pasta de dados do programa; o caminho exato aparece abaixo do campo. | vazio |
| **Interromper o script após:** | limite de tempo para uma execução de script (1–3600 segundos) | 30 segundos |

Os scripts são JavaScript (ECMAScript 7) e trabalham com o documento por meio do objeto `tg`. Cada execução é uma etapa de desfazer; em caso de erro, o documento permanece inalterado. Os scripts não têm acesso a arquivos nem à rede. Saiba mais: [Janela de encaixe Scripts](14-skripte.md#docker-script).

### Salvar {#opt-ws-save}

Backup automático e cópia de backup ao salvar.

| Campo | Efeito | Padrão |
|---|---|---|
| **Backup automático** (grupo) | | |
| **Fazer backup automaticamente** | salva regularmente os documentos alterados como `AutoBackup_of_<name>.vek` | ativado |
| **a cada (minutos):** | intervalo entre os backups: 1, 2, 5, 10, 15, 20, 30, 45 ou 60 minutos | 20 |
| **Pasta padrão:** | para onde vão os backups: **Pasta temporária do usuário** ou **Pasta específica** (a do campo **Pasta:**); se essa pasta não existir, o TANGENTA usa a pasta temporária | Pasta temporária do usuário |
| **Pasta:** | pasta para **Pasta específica** | vazio |
| **Procurar …** | escolhe a pasta e define **Pasta padrão:** como **Pasta específica** | |
| **Salvar texto em uma versão anterior** (grupo) | | |
| **Preservar a aparência do texto** / **Manter o texto editável** | (ainda sem função) | Preservar a aparência do texto |
| **Perguntar antes de salvar** | (ainda sem função) | ativado |
| **Criar cópia de backup ao salvar** | antes de sobrescrever, coloca a versão anterior como `Backup_of_<file name>` na mesma pasta | ativado |

Saiba mais: seção "Cópias de backup" no capítulo [Primeiros passos](01-erste-schritte.md).

### SuperTrace {#opt-ws-supertrace}

Configurações para a vetorização de imagens.

| Campo | Efeito | Padrão |
|---|---|---|
| **Traçado rápido:** | tipo de imagem para **Bitmaps > Traçado rápido** (sem diálogo): **Último usado** usa o tipo de imagem escolhido por último no diálogo SuperTrace (inicialmente Logotipo); podem ser escolhidos de forma fixa **Arte de linha**, **Logotipo**, **Logotipo detalhado**, **Clipart**, **Imagem de baixa qualidade** e **Imagem de alta qualidade** | Último usado |
| **Desempenho (melhor desempenho … maior qualidade):** | controle deslizante 0–100: o TANGENTA reduz a imagem antes de vetorizar, de modo que o seu lado maior meça no máximo de 400 (controle totalmente à esquerda) a 1600 pixels (totalmente à direita). À esquerda é mais rápido, à direita mais preciso. Vale para o Traçado rápido e para o diálogo SuperTrace. | 50 |
| **Mesclagem de cores:** | que cor **Mesclar** produz na guia **Cores** do diálogo SuperTrace: **Mesclagem pela média das cores** (média das cores, ponderada pelo número de pixels) ou **Mesclar com a primeira cor selecionada** | Mesclagem pela média das cores |

Saiba mais: [SuperTrace e Traçado rápido](08-bitmaps.md#dlg-trace), [Vetorizar um logotipo ou esboço](18-ablaeufe.md#workflow-trace).

### Plug-ins {#opt-ws-plugins}

Previsto para pastas com extensões. A página inteira está acinzentada.

| Campo | Efeito | Padrão |
|---|---|---|
| **Pasta de plug-ins:** (lista) | (ainda sem função) | vazio |
| **Adicionar …** / **Remover** | (ainda sem função) | |

### Texto > Quadros de texto de parágrafo {#opt-text-frames}

Como os quadros de texto de parágrafo aparecem na tela.

| Campo | Efeito | Padrão |
|---|---|---|
| **Mostrar vinculação de quadros de texto** | mostra, em quadros de texto de parágrafo vinculados, a ligação de quadro a quadro | ativado |
| **Mostrar quadros de texto** | mostra o quadro do texto de parágrafo tracejado, somente na tela; em vermelho quando o texto não cabe no (último) quadro | ativado |
| **Expandir e reduzir quadros de texto de parágrafo para ajustar o texto** | (ainda sem função) | desativado |
| **Ao editar, aplicar a formatação do quadro de texto a:** | **todos os quadros vinculados**, **somente quadros selecionados** ou **quadros selecionados e seguintes** (ainda sem função) | quadros selecionados e seguintes |
| **Tornar todos os novos quadros de texto de parágrafo compatíveis com a web** | (ainda sem função) | desativado |

Saiba mais: texto de parágrafo no capítulo [Texto](06-text.md).

### Texto > Fontes {#opt-text-fonts}

Quais fontes a lista de fontes mostra e como.

| Campo | Efeito | Padrão |
|---|---|---|
| **Conteúdo da lista de fontes** (grupo) | | |
| **Mostrar fontes TrueType** | a lista contém as fontes de contorno escaláveis (TrueType e OpenType) | ativado |
| **Mostrar símbolos TrueType** | a lista também contém fontes de símbolos | ativado |
| **Mostrar fontes Type 1** | (ainda sem função) | ativado |
| **Mostrar símbolos Type 1** | (ainda sem função) | ativado |
| **Mostrar somente as fontes do documento** | a lista mostra somente as fontes que já aparecem nos textos e nas tabelas do documento | desativado |
| **Submenu com amostra da fonte ao lado da lista de fontes** | (ainda sem função) | desativado |
| **Submenu com os estilos de fonte disponíveis** | (ainda sem função) | ativado |
| **Usar a própria fonte para exibir o nome da fonte** | a lista mostra cada nome de fonte na sua própria fonte | ativado |
| **Número de fontes usadas recentemente:** | esse número de fontes usadas por último aparece no topo da lista (0–20) | 5 |
| **Correspondência de fontes:** | **Não usar o catálogo de fontes** ou **Usar o catálogo de fontes ao abrir** (ainda sem função) | Usar o catálogo de fontes ao abrir |
| **Correspondência de fontes PANOSE …** | (ainda sem função) | |

> **Dica:** Se o documento estiver vinculado a um CI que não permite fontes fora do CI, a lista mostra somente as fontes do CI, independentemente destas configurações (veja [Bloqueios e regras](17-ci-projekte.md#ci-rules)).

### Texto > Verificação ortográfica {#opt-text-spelling}

Como o TANGENTA mostra e sugere erros de ortografia.

| Campo | Efeito | Padrão |
|---|---|---|
| **Executar verificação ortográfica automática** | sublinha em vermelho as palavras desconhecidas durante a edição | ativado |
| **Visibilidade dos erros:** | **Mostrar erros em todos os quadros de texto**: também nos demais textos; **Mostrar erros somente no quadro de texto selecionado**: somente no texto que você está editando | Mostrar erros somente no quadro de texto selecionado |
| **Mostrar (sugestões de ortografia):** | número máximo de sugestões no menu de contexto e no diálogo Verificação ortográfica (1–50) | 10 |
| **Adicionar correções à Correção rápida** | quando você escolhe uma sugestão no menu de contexto, a correção é adicionada como entrada `errado=certo` ao **Texto de substituição:** da Correção rápida | desativado |
| **Mostrar erros ignorados** | as palavras que você ignorou com **Ignorar tudo** continuam sublinhadas em cinza | ativado |

O dicionário segue o idioma definido em [Texto > Correção rápida](#opt-text-quickcorrect). Clicar com o botão direito em uma palavra sublinhada em vermelho mostra sugestões; **Texto > Verificação ortográfica …** (`Ctrl+F12`) verifica o documento inteiro. Saiba mais: [Verificar a ortografia](06-text.md#dlg-spell).

### Texto > Correção rápida {#opt-text-quickcorrect}

A Correção rápida melhora o texto enquanto você digita.

| Campo | Efeito | Padrão |
|---|---|---|
| **Colocar em maiúscula a primeira letra das frases** | coloca em maiúscula a primeira letra depois do fim de uma frase | desativado |
| **Corrigir duas maiúsculas iniciais consecutivas** | "TAngenta" vira "Tangenta" | ativado |
| **Iniciar nomes dos dias com maiúscula** | os dias da semana começam com letra maiúscula | ativado |
| **Criar hiperlinks automaticamente** | transforma endereços web (`www.…`, `https://…`) e endereços de e-mail em [links](04-objekte.md#links) durante a digitação, assim que vier um espaço ou o fim do parágrafo | ativado |
| **Idioma:** | **Alemão (Suíça)**, **Alemão (Alemanha)**, **Inglês** ou **Francês**; também determina o dicionário da verificação ortográfica | Alemão (Suíça) |
| **Trocar aspas retas por aspas tipográficas** | substitui as aspas retas, durante a digitação, pelos caracteres dos quatro campos abaixo | ativado |
| **Usar aspas retas depois de números** | mantém retas as aspas logo depois de algarismos (sinais de polegada e de minuto) | ativado |
| **Simples: abertura** | caractere para as aspas simples de abertura | ‹ |
| **Simples: fechamento** | caractere para as aspas simples de fechamento | › |
| **Duplas: abertura** | caractere para as aspas duplas de abertura | « |
| **Duplas: fechamento** | caractere para as aspas duplas de fechamento | » |
| **Substituir texto ao digitar** | substitui abreviações durante a digitação conforme a lista **Texto de substituição:** | ativado |
| **Texto de substituição:** | entradas no formato `antigo=novo`, separadas por ponto e vírgula ou nova linha, p. ex. `pex=p. ex.;att=Atenciosamente` | vazio |

Saiba mais: Correção rápida no capítulo [Texto](06-text.md).

### Caixa de ferramentas > Cota {#opt-tool-dimension}

Padrões para o valor numérico de novas cotas.

| Campo | Efeito | Padrão |
|---|---|---|
| **Estilo:** | **Decimal** ou **Fracionário** | Decimal |
| **Precisão:** | casas decimais do valor: `0`, `0.0`, `0.00` ou `0.000` | 0.00 |
| **Unidades:** | unidade do valor: mm, cm, m, in, pt, px, pc, km ou ft | mm |
| **Prefixo:** | texto antes do valor | vazio |
| **Sufixo:** | texto depois do valor | vazio |

A fonte e o contorno da cota vêm dos padrões para texto artístico e para contornos. A escala de desenho em **Documento > Réguas** também vale para o valor da cota. Saiba mais: [Cota](03-werkzeuge.md#tool-dimension), [Réguas](11-seiten-ebenen.md#rulers).

### Caixa de ferramentas > Reconhecimento de formas {#opt-tool-shape-recognition}

Configuração para o Desenho inteligente (`Shift+S`).

| Campo | Efeito | Padrão |
|---|---|---|
| **Atraso:** | controle deslizante 0,10–10,00 segundos: por quanto tempo, depois de soltar, você ainda pode continuar desenhando antes que a forma seja reconhecida | 1,00 segundo |

Saiba mais: Desenho inteligente em [Desenhar curvas](03-werkzeuge.md#tool-curve).

### Caixa de ferramentas > Mão livre/Bézier {#opt-tool-freehand}

Como um traço à mão livre se torna uma curva. Os valores em pixels são pixels da tela.

| Campo | Efeito | Padrão |
|---|---|---|
| **Suavização à mão livre:** | controle deslizante 0–100: quanto o traço é suavizado; mais suavização gera menos nós | 50 |
| **Limite de canto:** | a partir de que dobra um canto é mantido (1–10 pixels); valores menores geram mais cantos | 5 pixels |
| **Limite de linha reta:** | quanto a curva pode se desviar do traço desenhado (1–10 pixels) | 5 pixels |
| **Junção automática:** | se um traço terminar a essa distância (ou menos) do seu início ou, ao continuar uma curva, da outra extremidade dela, a curva é fechada (0–20 pixels) | 5 pixels |

Saiba mais: [Desenhar curvas](03-werkzeuge.md#tool-curve).

### Caixa de ferramentas > Ferramenta Seleção {#opt-tool-pick}

Comportamento da ferramenta Seleção.

| Campo | Efeito | Padrão |
|---|---|---|
| **Cursor em cruz** | mostra na posição do mouse um cursor em cruz pontilhado sobre toda a área de desenho | desativado |
| **Tratar todos os objetos como preenchidos** | um clique no interior seleciona também objetos sem preenchimento | ativado |
| **Mover e transformar** (grupo) | | |
| **Redesenhar objetos complexos** | ao arrastar, depois do **Atraso:** o próprio objeto aparece na nova posição; antes disso e sem esta opção, apenas um contorno azul | ativado |
| **Atraso:** | tempo de espera para isso (0–10 segundos) | 0,5 segundos |
| **Teclas Ctrl e Shift** (grupo) | | |
| **Clássico: Ctrl = restringir, Shift = alterar a partir do centro** | `Ctrl` restringe (mover somente na horizontal ou na vertical, ângulos em passos de [Restringir ângulo](#opt-ws-edit)), `Shift` altera a partir do centro; `Ctrl`+clique seleciona um objeto dentro de um grupo | selecionado |
| **Padrão do Windows: Ctrl = duplicar/manter o original, Shift = restringir** | `Ctrl` ao soltar deixa uma cópia e mantém o original no lugar, `Shift` restringe, `Alt` altera a partir do centro | |

Saiba mais: [Seleção](03-werkzeuge.md#tool-pick).

### Caixa de ferramentas > Ferramenta Elipse {#opt-tool-ellipse}

Padrões para novas elipses. A barra de propriedades define os mesmos valores com a ferramenta Elipse.

| Campo | Efeito | Padrão |
|---|---|---|
| **Elipse** / **Setor** / **Arco** | tipo da nova elipse: elipse fechada, setor ou arco aberto | Elipse |
| **Ângulo inicial:** | início do setor e do arco (−360 a 360 graus) | 0,0 graus |
| **Ângulo final:** | fim do setor e do arco (−360 a 360 graus) | 270,0 graus |
| **Anti-horário** / **Horário** | sentido do ângulo inicial ao ângulo final | Anti-horário |

Saiba mais: [Elipse](03-werkzeuge.md#tool-ellipse).

### Caixa de ferramentas > Ferramenta Borracha {#opt-tool-eraser}

Padrões para a ferramenta Borracha.

| Campo | Efeito | Padrão |
|---|---|---|
| **Espessura:** | largura da ponta da borracha (0,01–100 mm) | 1,00 mm |
| **Reduzir automaticamente os nós dos objetos resultantes** | as bordas dos objetos apagados recebem menos nós; desativado, elas seguem o rastro com mais precisão | ativado |

Saiba mais: [Cortar, Faca, Borracha](03-werkzeuge.md#tool-crop).

### Caixa de ferramentas > Ferramenta Retângulo {#opt-tool-rectangle}

Padrões para novos retângulos.

| Campo | Efeito | Padrão |
|---|---|---|
| **Tipo de canto:** | **Arredondado**, **Recortado** ou **Chanfrado** | Arredondado |
| **Cantos do retângulo:** | raio de canto para os quatro cantos (0–1000 mm) | 0,0 mm |
| **Dimensionar cantos** | quando você altera o tamanho de um retângulo, os cantos crescem ou encolhem junto; desativado, eles mantêm o seu raio. Vale para todos os retângulos. | ativado |

Saiba mais: [Retângulo](03-werkzeuge.md#tool-rectangle).

### Caixa de ferramentas > Ferramenta Tabela {#opt-tool-table}

Padrões para novas tabelas e para a tecla Tab em tabelas.

| Campo | Efeito | Padrão |
|---|---|---|
| **Linhas:** | linhas de uma nova tabela (1–99) | 3 |
| **Colunas:** | colunas de uma nova tabela (1–99) | 4 |
| **Ao editar uma tabela, a tecla Tab pode ser usada para:** | **Inserir um caractere de tabulação no texto** ou **Ir para a próxima célula** | Ir para a próxima célula |
| **Ordem de tabulação:** | **Da esquerda para a direita, de cima para baixo** ou **Da direita para a esquerda, de cima para baixo** | Da esquerda para a direita, de cima para baixo |

Saiba mais: [Tabela](03-werkzeuge.md#tool-table).

### Caixa de ferramentas > Ferramenta Conector {#opt-tool-connector}

Padrões para conectores.

| Campo | Efeito | Padrão |
|---|---|---|
| **Usar pontos de ancoragem geométricos como pontos de ajuste** | as extremidades de um conector se ajustam não apenas aos cantos, aos meios dos lados e ao centro de um objeto, mas também aos seus nós | ativado |
| **Distância das linhas aos objetos:** | distância da linha aos objetos conectados em novos conectores (0–100 mm); pode ser alterada individualmente na barra de propriedades | 8,0 mm |

Saiba mais: [Conector](03-werkzeuge.md#tool-connector).

### Caixa de ferramentas > Preenchimento de malha {#opt-tool-mesh}

Padrão para a malha que surge quando você clica em um objeto com a ferramenta Preenchimento de malha.

| Campo | Efeito | Padrão |
|---|---|---|
| **Número de colunas:** | colunas da malha (1–50) | 2 |
| **Número de linhas:** | linhas da malha (1–50) | 2 |

Saiba mais: [Preenchimento de malha](03-werkzeuge.md#tool-mesh).

### Caixa de ferramentas > Faca {#opt-tool-knife}

O que acontece com as partes que a faca corta.

| Campo | Efeito | Padrão |
|---|---|---|
| **Deixar como um objeto** | as duas partes continuam sendo um objeto (uma curva); desativado, surgem dois objetos | desativado |
| **Fechar o objeto automaticamente** | as partes se tornam áreas fechadas; desativado, permanecem curvas abertas sem aresta de corte | ativado |

Saiba mais: [Cortar, Faca, Borracha](03-werkzeuge.md#tool-crop).

### Caixa de ferramentas > Papel milimetrado {#opt-tool-graph-paper}

Padrão para a ferramenta Papel milimetrado; ela cria um grupo de retângulos do mesmo tamanho.

| Campo | Efeito | Padrão |
|---|---|---|
| **Número de células (largura):** | células lado a lado (1–99) | 4 |
| **Número de células (altura):** | células uma embaixo da outra (1–99) | 3 |

Saiba mais: [Polígono, Estrela, Espiral, Papel milimetrado](03-werkzeuge.md#tool-polygon).

### Caixa de ferramentas > Espiral {#opt-tool-spiral}

Padrões para novas espirais; a barra de propriedades define os mesmos valores.

| Campo | Efeito | Padrão |
|---|---|---|
| **Simétrica** / **Logarítmica** | **Simétrica**: voltas com espaçamento igual; **Logarítmica**: as voltas ficam mais largas para fora | Simétrica |
| **Número de voltas:** | voltas da espiral (1–100) | 4 |
| **Expansão:** | controle deslizante 1–100, somente para espirais logarítmicas: quanto maior, mais rápido as voltas se alargam | 100 |

Saiba mais: [Polígono, Estrela, Espiral, Papel milimetrado](03-werkzeuge.md#tool-polygon).

### Caixa de ferramentas > Cota angular {#opt-tool-angular-dimension}

Padrões para o valor numérico de novas cotas angulares.

| Campo | Efeito | Padrão |
|---|---|---|
| **Precisão:** | casas decimais: `0`, `0.0`, `0.00` ou `0.000` | 0.00 |
| **Unidades:** | **°** (graus), **Radianos** ou **Grados** | ° |
| **Prefixo:** | texto antes do valor | vazio |
| **Sufixo:** | texto depois do valor | vazio |

A fonte e o contorno vêm, como na [Cota](#opt-tool-dimension), dos padrões para texto artístico e para contornos. Saiba mais: [Cota](03-werkzeuge.md#tool-dimension).

### Caixa de ferramentas > Zoom/Panorâmica {#opt-tool-zoom}

Botão direito do mouse, nível de zoom 100 % e roda do mouse.

| Campo | Efeito | Padrão |
|---|---|---|
| **Botão direito do mouse na ferramenta Zoom:** | clique com o botão direito com a ferramenta Zoom: **Reduzir zoom** (metade da ampliação) ou **Menu de contexto** | Reduzir zoom |
| **Botão direito do mouse para a ferramenta 'Panorâmica':** | o mesmo para a ferramenta Panorâmica: **Reduzir zoom** ou **Menu de contexto** | Reduzir zoom |
| **Zoom relativo a 1:1** | 100 % mostra a página em tamanho real, calculado a partir da densidade de pixels da tela; desativado, 100 % corresponde a uma resolução de 96 dpi | ativado |
| **Centralizar o mouse ao aplicar zoom com a roda do mouse** | após cada passo de zoom com a roda do mouse, o ponto sob o mouse vai para o centro da janela | desativado |
| **Calibrar réguas …** | abre um diálogo com uma régua de 0 a 10 cm. Segure uma régua de verdade contra a tela e ajuste o tamanho (10–400 %) até que os centímetros coincidam. O valor vale para todos os documentos depois de **OK** nos dois diálogos. | 100 % |

Saiba mais: [Calibrar as réguas](11-seiten-ebenen.md#rulers), [Zoom e Panorâmica](03-werkzeuge.md#tool-zoom).

### Personalização > Paleta de cores {#opt-palette}

Previsto para a exibição da paleta de cores. A página inteira está acinzentada.

| Campo | Efeito | Padrão |
|---|---|---|
| **Atualizar automaticamente a paleta do documento** | (ainda sem função) | ativado |
| **Número máximo de linhas da paleta quando encaixada:** | (ainda sem função) | 1 |
| **Bordas largas** | (ainda sem função) | desativado |
| **Amostras grandes** | (ainda sem função) | desativado |
| **Mostrar amostra 'Sem cor'** | (ainda sem função) | ativado |
| **Botão direito do mouse:** | **Menu de contexto** ou **Definir cor do contorno** (ainda sem função) | Definir cor do contorno |

### Personalização > Aplicativo {#opt-application}

Previsto para uma interface transparente. A página inteira está acinzentada.

| Campo | Efeito | Padrão |
|---|---|---|
| **Tornar a interface do usuário transparente** | (ainda sem função) | desativado |
| **Barras de comandos** | (ainda sem função) | desativado |
| **Janelas de encaixe** | (ainda sem função) | desativado |
| **Interface do usuário com informações de cor** | (ainda sem função) | desativado |
| **Nível de transparência:** | (ainda sem função) | 0 % |

**Outras páginas da área de trabalho** estão descritas em detalhe em outros capítulos:

- **Personalização > Barras de comandos**: [Barras de ferramentas próprias](13-anpassen.md#dlg-customize-toolbars)
- **Personalização > Comandos**: [Alterando atalhos](13-anpassen.md#dlg-shortcuts)

## Documento

Estas configurações pertencem ao documento atual e são salvas com ele; outro documento tem os seus próprios valores.

### Geral {#opt-doc-general}

Configurações básicas, modo de exibição e distância de duplicação do documento.

| Campo | Efeito | Padrão |
|---|---|---|
| **Configurações básicas** (grupo) | | |
| **Preencher curvas abertas** | as curvas abertas também mostram o seu preenchimento; desativado, o TANGENTA preenche somente as partes fechadas de uma curva | desativado |
| **Converter automaticamente todos os bitmaps para efeitos de bitmap** | (ainda sem função) | ativado |
| **Modo de exibição:** | **Rascunho**, **Aprimorado**, **Aramado simples**, **Aramado**, **Normal** ou **Pixels**, como os modos de exibição no menu **Exibir**; a impressão e a exportação ocorrem sempre em qualidade total | Aprimorado |
| **Distância de duplicação** (grupo) | | |
| **Horizontal:** / **Vertical:** | deslocamento de duplicatas e clones em relação ao original (−1000 a 1000 mm); o mesmo valor que na barra de propriedades quando nada está selecionado | 5,00 mm / 5,00 mm |
| **Cores** (grupo) | | |
| **Modo de cor padrão:** | **RGB** ou **CMYK** (ainda sem função) | RGB |

O TANGENTA trabalha em RGB; as imagens coloridas são processadas internamente com 16 bits por canal. Mais sobre os modos de exibição no capítulo [A interface](02-oberflaeche.md).

### Tamanho da página {#opt-doc-page-size}

Tamanho, orientação, resolução e sangria das páginas.

| Campo | Efeito | Padrão |
|---|---|---|
| **Tamanho e orientação** (grupo) | | |
| **Tamanho:** | **Personalizado**, **A3**, **A4**, **A5**, **A6**, **Carta** ou **Ofício**; um formato define a largura e a altura e mantém a orientação retrato ou paisagem | formato da página atual |
| **Largura:** / **Altura:** | dimensões da página (1–10000 mm); se não corresponderem a nenhum formato, **Tamanho:** fica em **Personalizado** | dimensões da página atual |
| **Retrato** / **Paisagem** | troca a largura e a altura, se necessário | |
| **Aplicar o tamanho somente à página atual** | o novo tamanho vale somente para a página atual; sem a marca, para todas as páginas | desativado |
| **Mostrar borda da página** | desenha na tela uma moldura em volta da página | ativado |
| **Adicionar moldura de página** | cria imediatamente (e não só com **OK**) um retângulo exatamente do tamanho da página atual, posicionado sobre ela | |
| **Resolução** (grupo) | | |
| **Resolução de renderização:** | resolução para a exportação de bitmap e para imagens brutas sem resolução própria (72–2400 DPI); também é o padrão para **Converter em bitmap** | 300 DPI |
| **Sangria** (grupo) | | |
| **Sangria:** | largura da sangria em volta da página (0–100 mm); vale para a exibição abaixo e para a predefinição de linhas-guia **Área de sangria** | 0,0 mm |
| **Mostrar área de sangria** | mostra a sangria na tela como uma linha vermelha tracejada em volta da página | desativado |

Saiba mais: [Páginas](11-seiten-ebenen.md#pages), [PDF pronto para impressão na gráfica](18-ablaeufe.md#workflow-print-pdf).

### Layout {#opt-doc-layout}

Como as páginas são distribuídas nas folhas, como as páginas lado a lado aparecem e como a exibição de várias páginas organiza as páginas.

| Campo | Efeito | Padrão |
|---|---|---|
| **Layout:** | **Página inteira** (uma página por folha), **Livro** e **Livreto** (2 páginas lado a lado), **Cartão de mesa** (2 uma embaixo da outra), **Dobra lateral** e **Dobra superior** (4 cada), **Dobra paralela** (3 lado a lado). Abaixo aparecem a largura e a altura de uma página e quantas páginas cabem em uma folha; ao lado, uma visualização da folha. Com **OK**, cada página fica do tamanho de um campo da folha; ao imprimir, o TANGENTA distribui as páginas pelas folhas. | Página inteira |
| **Páginas lado a lado** | mostra ao lado da página atual a sua página parceira, somente na tela; um clique na segunda página a torna a página atual | desativado |
| **Livro: imprimir nas duas páginas os objetos que atravessam a lombada** | os objetos que ultrapassam a lombada aparecem também na página vizinha, no PDF e na impressão | desativado |
| **Começar em:** | divisão das páginas lado a lado: **Lado direito** – a página 1 fica sozinha à direita, depois seguem 2 e 3, 4 e 5 …; **Lado esquerdo** – 1 e 2, 3 e 4 … | Lado direito |
| **Exibição de várias páginas** (grupo) | | |
| **Mostrar todas as páginas ao mesmo tempo** | ativa a exibição de várias páginas, como **Exibir > Exibição de várias páginas** | desativado |
| **Disposição:** | **Grade**, **Horizontal** ou **Vertical** | Grade |
| **Colunas:** | páginas por linha na grade (1–50) | 4 |
| **Espaçamento entre páginas:** | espaço entre as páginas (0–1000 mm) | 40,0 mm |

Saiba mais: exibição de várias páginas no capítulo [Páginas, camadas e guias](11-seiten-ebenen.md), [Visualização de livro](11-seiten-ebenen.md#book-view), [Imprimindo](12-dateien.md#dlg-print), [Livreto com grampeamento a cavalo](18-ablaeufe.md#workflow-booklet).

### Fundo {#opt-doc-background}

Uma cor ou uma imagem como fundo de todas as páginas.

| Campo | Efeito | Padrão |
|---|---|---|
| **Sem fundo** / **Sólido** / **Bitmap** | tipo de fundo: nenhum (a página fica branca), uma cor ou uma imagem | Sem fundo |
| **Cor:** | cor para **Sólido**; um clique abre a seleção de cor | Branco (#ffffff) |
| **Bitmap:** | mostra o arquivo de imagem escolhido, ou "(incorporado)" quando a imagem está dentro do documento | vazio |
| **Procurar …** | escolhe uma imagem (PNG, JPEG, TIFF, BMP, WebP) e muda para **Bitmap** | |
| **Origem:** | **Vinculado**: o documento memoriza o caminho do arquivo de imagem; **Incorporado**: a imagem entra no documento com **OK** e é salva com ele | Incorporado |
| **Tamanho personalizado (caso contrário, tamanho padrão, lado a lado)** | a imagem é repetida lado a lado no tamanho **H:** × **V:**; sem a marca, no seu tamanho padrão (conforme a resolução do arquivo de imagem; sem essa informação, 96 dpi) | desativado |
| **H:** / **V:** | largura e altura de um ladrilho (0–10000 mm) | 0,0 mm |
| **Manter proporção** | com **Tamanho personalizado**: **V:** acompanha **H:** na proporção do arquivo de imagem (V passa a ser só indicação), a imagem não é distorcida | ativado |
| **Imprimir e exportar o fundo** | o fundo aparece também na impressão e na exportação; desativado, somente na tela | ativado |

### Linhas-guia {#opt-doc-guides}

A página **Linhas-guia** ativa e desativa as linhas-guia e define as suas cores. As subpáginas contêm as listas das linhas-guia individuais.

| Campo | Efeito | Padrão |
|---|---|---|
| **Mostrar linhas-guia** | como **Exibir > Linhas-guia** | ativado |
| **Ajustar às linhas-guia** | como **Exibir > Ajustar a > Linhas-guia** | desativado |
| **Cor padrão das linhas-guia:** | cor das linhas-guia | Azul (#0000ff) |
| **Cor padrão para linhas-guia predefinidas:** | cor das linhas-guia das [Predefinições](#opt-doc-guides-presets) | Verde (#008000) |

Saiba mais: [Linhas-guia](11-seiten-ebenen.md#guides).

### Linhas-guia > Horizontal {#opt-doc-guides-horizontal}

Criar, mover e excluir linhas-guia horizontais com números. As alterações na lista valem com **OK**.

| Campo | Efeito | Padrão |
|---|---|---|
| Campo de posição | posição da linha-guia em mm, medida a partir da borda superior da página | |
| **Somente nesta página** | a linha-guia vale somente na página atual, caso contrário em todas as páginas; na lista aparece então "(somente esta página)" | desativado |
| Lista | todas as linhas-guia horizontais; um clique em um item copia os seus valores para os campos | |
| **Adicionar** | cria uma linha-guia com os valores digitados | |
| **Mover** | dá à linha-guia selecionada os valores digitados | |
| **Excluir** | remove a linha-guia selecionada | |
| **Excluir tudo** | remove todas as linhas-guia horizontais | |
| **Mostrar linhas-guia** / **Ajustar às linhas-guia** | como na página [Linhas-guia](#opt-doc-guides) | ativado / desativado |

### Linhas-guia > Vertical {#opt-doc-guides-vertical}

Criar, mover e excluir linhas-guia verticais com números. As alterações na lista valem com **OK**.

| Campo | Efeito | Padrão |
|---|---|---|
| Campo de posição | posição da linha-guia em mm, medida a partir da borda esquerda da página | |
| **Somente nesta página** | a linha-guia vale somente na página atual, caso contrário em todas as páginas; na lista aparece então "(somente esta página)" | desativado |
| Lista | todas as linhas-guia verticais; um clique em um item copia os seus valores para os campos | |
| **Adicionar** | cria uma linha-guia com os valores digitados | |
| **Mover** | dá à linha-guia selecionada os valores digitados | |
| **Excluir** | remove a linha-guia selecionada | |
| **Excluir tudo** | remove todas as linhas-guia verticais | |
| **Mostrar linhas-guia** / **Ajustar às linhas-guia** | como na página [Linhas-guia](#opt-doc-guides) | ativado / desativado |

### Linhas-guia > Linhas-guia (inclinadas) {#opt-doc-guides-slanted}

A subpágina **Linhas-guia** contém as linhas-guia inclinadas. As alterações na lista valem com **OK**.

| Campo | Efeito | Padrão |
|---|---|---|
| **X:** / **Y:** | um ponto pelo qual a linha-guia passa, em mm a partir da borda esquerda ou superior da página | |
| **Ângulo:** | ângulo da linha-guia (−360 a 360 graus, no sentido anti-horário) | |
| **Somente nesta página** | a linha-guia vale somente na página atual, caso contrário em todas as páginas | desativado |
| Lista | todas as linhas-guia inclinadas como "(x, y) ângulo°"; um clique em um item copia os seus valores para os campos | |
| **Adicionar**, **Mover**, **Excluir**, **Excluir tudo** | como em [Horizontal](#opt-doc-guides-horizontal); **Excluir tudo** remove todas as linhas-guia inclinadas | |

Uma linha-guia que está na horizontal ou na vertical aparece na lista **Horizontal** ou **Vertical**, respectivamente.

### Linhas-guia > Predefinições {#opt-doc-guides-presets}

Conjuntos prontos de linhas-guia para margens, colunas e grades.

| Campo | Efeito | Padrão |
|---|---|---|
| **Predefinições padrão** / **Predefinições do usuário** | se valem os conjuntos da lista ou os valores do grupo **Personalizado** | Predefinições padrão |
| Lista com caixas de seleção | **Margens de um centímetro**: 10 mm para dentro das bordas da página; **Área de sangria**: à distância da sangria, fora da página (sem sangria, 3,175 mm); **Bordas da página**: sobre as bordas da página; **Área imprimível**: 4,233 mm para dentro das bordas da página; **Boletim de três colunas**: margem de 12,7 mm e três colunas com 6,35 mm de espaçamento; **Grade básica**: a cada 25,4 mm nas duas direções; **Origem da grade (canto superior esquerdo)**: uma linha-guia vertical e uma horizontal pelo canto superior esquerdo da página. Com **Predefinições do usuário**, só conta a marca **Grade básica**. | todos desativados |
| **Personalizado** (grupo) | vale com **Predefinições do usuário** | |
| **Margens:** | linhas-guia a essa distância para dentro das bordas da página (0 = nenhuma) | 12,70 mm |
| **Colunas:** | divide a área entre as margens nesse número de colunas (1–50) | 3 |
| **Largura da medianiz:** | espaço entre as colunas | 5,00 mm |
| **Grade horizontal (com 'Grade básica'):** | somente quando **Grade básica** está marcada: distância entre as linhas verticais da grade | 25,40 mm |
| **Grade vertical:** | também somente com **Grade básica**: distância entre as linhas horizontais da grade | 25,40 mm |
| **Aplicar predefinição** | insere nas listas as linhas-guia da predefinição escolhida com os valores desta página; elas são criadas com **OK**, **Cancelar** as descarta | |

### Salvar {#opt-doc-save}

Previsto para a otimização do arquivo salvo. Todos os campos estão acinzentados.

| Campo | Efeito | Padrão |
|---|---|---|
| **Salvar intercâmbio de apresentação (CMX)** | (ainda sem função) | desativado |
| **Otimização de arquivo:** | | |
| **Usar compactação de bitmap** | (ainda sem função) | ativado |
| **Usar compactação de objetos gráficos** | (ainda sem função) | ativado |
| **Padrões de preenchimento:** | **Salvar padrões de preenchimento com o arquivo** ou **Recriar padrões de preenchimento ao abrir o arquivo** (ainda sem função) | Salvar padrões de preenchimento com o arquivo |
| **Misturas e extrusões:** | **Salvar com o arquivo** ou **Recriar ao abrir o arquivo** (ainda sem função) | Recriar ao abrir o arquivo |

Os arquivos do TANGENTA (`.vek`) são arquivos ZIP; as imagens são armazenadas neles sem alteração.

### Exportação HTML {#opt-doc-html}

Previsto para **Arquivo > Publicar na web: HTML …**. Todos os campos estão acinzentados.

| Campo | Efeito | Padrão |
|---|---|---|
| **Tolerância de posição:** | (ainda sem função) | 0 |
| **Espaço em branco na imagem:** | (ainda sem função) | 100 |
| **Posicionar espaço em branco:** | (ainda sem função) | 4 |
| **Mapa de imagem: cliente** | (ainda sem função) | ativado |
| **Mapa de imagem: servidor** | (ainda sem função) | desativado |
| **NCSA** / **CERN** | (ainda sem função) | NCSA |

**Outras páginas da área Documento** estão descritas em detalhe em outros capítulos:

- **Etiqueta**: [Etiquetas](12-dateien.md#labels)
- **Grade**: [Grade](11-seiten-ebenen.md#grid)
- **Réguas**: [Réguas](11-seiten-ebenen.md#rulers)

## Global

Configurações para o programa inteiro. Elas são armazenadas para o seu usuário.

### Imprimir {#opt-print}

Padrões para **Arquivo > Imprimir …** e **Arquivo > Visualizar impressão …**.

| Campo | Efeito | Padrão |
|---|---|---|
| **Estilo de impressão padrão:** | no momento, apenas um item: **Padrão do TANGENTA** | Padrão do TANGENTA |
| **Imprimir somente a página atual por padrão** | o diálogo de impressão seleciona desde o início a página atual, e a visualização de impressão mostra somente a página atual | desativado |

Etiquetas (**Documento > Etiqueta**) e layouts como **Livro** são distribuídos pelas folhas na impressão. Saiba mais: [Imprimindo](12-dateien.md#dlg-print), [Imprimir na sua própria impressora](18-ablaeufe.md#workflow-print).

### Imprimir > Compatibilidade de driver {#opt-print-driver}

Como a folha vai para o papel da impressora.

| Campo | Efeito | Padrão |
|---|---|---|
| **Todo o texto como gráficos** | (ainda sem função) | desativado |
| **Usar recorte por software para preenchimentos** | (ainda sem função) | desativado |
| **Enviar bitmaps em blocos de 64 KB** | (ainda sem função) | desativado |
| **Enviar curvas de Bézier e segmentos de reta ao driver** | (ainda sem função) | desativado |
| **Enviar faixas ao driver** | (ainda sem função) | desativado |
| **A impressora pode ajustar os tamanhos de página do documento** | o TANGENTA ajusta o papel da impressora ao tamanho da folha; desativado, ele centraliza a folha no papel configurado e a reduz, se necessário | desativado |

O texto é sempre impresso como curvas; as demais opções se referem a drivers de impressora antigos do Windows e não têm efeito no TANGENTA.

### Efeitos de bitmap {#opt-bitmap-effects}

Padrões para os diálogos com visualização em **Efeitos > Ajustar** e **Efeitos > Correção**.

| Campo | Efeito | Padrão |
|---|---|---|
| **Modo de visualização ao abrir:** | com o que a visualização começa: **Tela cheia** e **Somente resultado** mostram o resultado, **Antes/depois** mostra à esquerda o original e à direita o resultado, **Último usado** mostra a exibição que você escolheu por último em um desses diálogos | Último usado |
| **Mostrar os últimos valores usados nos campos de entrada** | os controles de um diálogo começam com os valores que você aplicou por último ali com **OK** | desativado |

Em cada diálogo, a visualização pode ser alternada abaixo da imagem. Saiba mais: seção "Diálogos com visualização" no capítulo [Bitmaps](08-bitmaps.md).

### Filtros {#opt-filters}

Visão geral dos formatos que o TANGENTA pode importar.

| Campo | Efeito | Padrão |
|---|---|---|
| **Redefinir** | (ainda sem função) | |

O TANGENTA pode importar todos os formatos de imagem do Qt (PNG, JPEG, TIFF de 16 bits, WebP, GIF, BMP …) e dados brutos de câmera (NEF, CR2, CR3, ARW, DNG, RAF, ORF …). Saiba mais: [Formatos de arquivo](12-dateien.md#formats).

### Filtros > Associar {#opt-associate}

Quais tipos de arquivo estão associados ao TANGENTA no Windows.

| Campo | Efeito | Padrão |
|---|---|---|
| Lista com caixas de seleção: **VEK (TANGENTA)**, **SVG (Scalable Vector Graphics)**, **NEF (dados brutos Nikon)**, **PNG** | Se você alterar as marcas, o TANGENTA registra novamente os tipos de arquivo com **OK**. Depois disso, os arquivos VEK abrem no TANGENTA com um clique duplo; os demais tipos aparecem no Explorador de Arquivos em "Abrir com", sem substituir o programa padrão atual. | somente VEK |

No macOS e no Linux, a lista está acinzentada: lá, o pacote do aplicativo ou o arquivo desktop (`tangenta.desktop`) associa os tipos de arquivo; no macOS, o Finder escolhe outros programas em **Obter Informações > Abrir com**.

### Cor {#opt-color}

Previsto para cores especiais. Todos os campos estão acinzentados.

| Campo | Efeito | Padrão |
|---|---|---|
| **Paleta de cores especiais padrão:** | (ainda sem função) | Nenhuma (somente RGB) |
| **Cores PANTONE:** | (ainda sem função) | Nenhuma |
| **Mostrar a caixa de diálogo 'Selecionar paleta de cores'** | (ainda sem função) | ativado |

### Pesquisa de imagens {#opt-image-search}

Chaves de API para os acervos da pesquisa de imagens. Wikimedia Commons, Openverse e Icons8 (PNGs pequenos) funcionam sem chave. Um campo vazio significa que o acervo não é consultado. As chaves ficam armazenadas localmente nas configurações do seu usuário e ficam ocultas também durante a digitação; a dica de ferramenta de cada campo diz de onde vem a chave.

| Campo | Efeito | Padrão |
|---|---|---|
| **Icons8:** | chave de developers.icons8.com; com ela, os ícones vêm como SVG em vez de apenas PNGs pequenos | vazio |
| **Magnific / Flaticon:** | chave de magnific.com/developers/dashboard; o Flaticon usa a mesma chave. O Magnific cobra a interface separadamente da assinatura. | vazio |
| **Pixabay:** | chave da conta Pixabay, em "Documentation → API" | vazio |
| **Unsplash:** | "Access Key" de um aplicativo em unsplash.com/oauth/applications | vazio |
| **Pexels:** | chave de pexels.com/api | vazio |
| **Adobe Stock:** | chave do Adobe Developer Console; somente pré-visualizações com marca d'água | vazio |
| **Getty Images:** | chave de developers.gettyimages.com; somente pré-visualizações com marca d'água | vazio |
| **iStock:** | chave própria, interface igual à do Getty; somente pré-visualizações com marca d'água | vazio |
| **Testar** (ao lado de cada campo) | verifica a chave do campo, mesmo que ainda não esteja salva, com uma pequena pesquisa de teste, sem baixar nada; o resultado aparece abaixo com ✔ ou ✘ | |

Saiba mais: [Pesquisa de imagens](10-bildersuche.md#dlg-image-search).

### 3D {#opt-3d}

Com o que o traçador de raios calcula os objetos 3D.

| Campo | Efeito | Padrão |
|---|---|---|
| **Calcular com:** | **Automático** usa o método mais rápido disponível neste computador; podem ser escolhidos de forma fixa **CUDA** (NVIDIA), **Vulkan**, **Direct3D 11**, **OpenGL**, **Metal** e **CPU**. A CPU funciona sempre e calcula a mesma imagem, apenas mais devagar. | Automático |
| **Verificar placas gráficas** | mostra abaixo quais métodos de cálculo o TANGENTA encontra neste computador | |

Saiba mais: [3D real](07-effekte.md#docker-3d).

### Pesquisa na web {#opt-web-search}

Com o que o Assistente de IA pesquisa na web.

| Campo | Efeito | Padrão |
|---|---|---|
| **Serviço de pesquisa:** | **SearXNG (servidor próprio)**, um metabuscador livre em um servidor próprio, ou **Brave Search API**, um serviço com chave própria | SearXNG (servidor próprio) |
| **Endereço do SearXNG:** | endereço do seu servidor SearXNG; no `settings.yml` dele, a entrada `json` precisa constar em `search > formats` | `http://127.0.0.1:8888` |
| **Chave do SearXNG (se exigida):** | só é necessária se o seu servidor exigir uma; oculta | vazio |
| **Chave do Brave:** | chave de api-dashboard.search.brave.com (com cota gratuita); oculta | vazio |
| **Testar** | verifica o serviço de pesquisa escolhido com os valores do diálogo, mesmo que ainda não estejam salvos; o resultado aparece abaixo com ✔ ou ✘ | |

Saiba mais: [Assistente de IA](09-ki.md#docker-ai).

**Outras páginas da área Global** estão descritas em detalhe em outros capítulos:

- **Modelos**: [Pastas de modelos](12-dateien.md#template-folders)
- **Fatura QR**: [Fatura QR](13-anpassen.md#dlg-options-qrbill)
- **IA**: [Acessos de IA](09-ki.md#dlg-ai-accounts)
- **MCP**: [Interface MCP para programas externos](09-ki.md#dlg-mcp)

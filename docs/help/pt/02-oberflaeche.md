# A interface

Este capítulo mostra onde fica cada coisa na janela principal: menus, barras, caixa de ferramentas, paleta de cores, janelas de encaixe, barra de status e réguas. Ele também trata do zoom e dos modos de exibição, de várias janelas de documento e da troca de conteúdo pela área de transferência.

Aqui é descrita a perspectiva "Avançado", com todas as ferramentas. A perspectiva "Simples" mostra, em vez disso, uma barra lateral com modelos, elementos, texto e fotos, uma barra contextual enxuta e a faixa de páginas; ela tem um capítulo próprio: [Trabalhar na perspectiva Simples](21-einfach.md). Você alterna a qualquer momento com o botão no canto superior direito, ao lado dos menus, que mostra a perspectiva atual, ou em **Janela > Perspectiva**; o documento continua como está.

## A janela principal em resumo

![janela principal com as áreas identificadas (barra de menus, barra padrão, barra de propriedades, caixa de ferramentas, área de desenho com réguas, abas de página, janelas de encaixe, paleta de cores, barra de status)](img/main-window.png)

| Área | Localização | Finalidade |
|---|---|---|
| Barra de menus | em cima | todos os comandos, organizados por tema |
| Barra padrão | abaixo da barra de menus | Novo, Abrir, Salvar, área de transferência, Desfazer, Nível de zoom, Ajustar a, Assistente de IA |
| Barra de propriedades | logo abaixo | campos do objeto ou da ferramenta selecionada |
| Caixa de ferramentas | à esquerda | ferramentas de desenho e de edição |
| Área de desenho | no centro | a página com as réguas, as abas de página embaixo |
| Janelas de encaixe | à direita | Gerenciador de objetos, Propriedades do objeto e outras janelas como abas |
| Paleta de cores | totalmente à direita | cor de preenchimento e de contorno com um clique |
| Barra de status | embaixo | posição do mouse, informações sobre a seleção, o preenchimento e o contorno |

Para escolher quais barras ficam visíveis, use **Ferramentas > Opções > Área de trabalho > Personalização > Barras de comandos**: Barra de menus, Barra de status, Padrão, Barra de propriedades, Caixa de ferramentas e Réguas.

[Vídeo: Noções básicas do TANGENTA para iniciantes – todas as ferramentas importantes em um curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Barra de menus

| Menu | Conteúdo |
|---|---|
| Arquivo | Novo, Abrir, Fechar, Salvar, Importar, Exportar, Compartilhar como PDF, Imprimir, Visualizar impressão, Imposição, Sair |
| Editar | Desfazer, Repetir, área de transferência, Símbolo, Duplicar, Clonar, Etapa e repetição, Selecionar tudo, Pesquisar e substituir, Propriedades do objeto |
| Inserir | Imagem de arquivo, Imagem da pesquisa, Gerar imagem com IA, Layout, Colocar página, Criar nova tabela, Gráfico, Código QR, Código de barras, Fatura QR suíça, Etiquetas, Mockup |
| Exibir | modos de exibição, Exibição de várias páginas, Visualização em tela cheia, Zoom, Réguas, Linhas-guia, Grade, Ajustar a, Tamanho da interface, Idioma |
| Layout | inserir, duplicar, renomear, excluir, mover e percorrer páginas, alternar a orientação |
| Organizar | Transformações, Alinhar e distribuir, Ordem, Agrupar, Converter em curvas, Combinar, Modelagem, Bloquear, Espelhar, Preenchimento, Contorno |
| Efeitos | Desfoque, Transparência, Ajustar, Correção, Mistura, Contorno, Envelope, Extrudar, Lente, Perspectiva, SuperClip e outros |
| Bitmaps | Pesquisa de imagens, Otimizar imagem com IA, Aumentar resolução com IA, Expandir a imagem com IA, Assistente de recorte (também com IA), traçado, efeitos de bitmap |
| Texto | Ajustar texto ao caminho, Marcadores, Capitular, Quadros de texto de parágrafo, Verificação ortográfica |
| Tabela | inserir, selecionar, excluir e distribuir tabelas, mesclar células |
| Ferramentas | Opções, Assistente de IA, Scripts |
| Janela | organizar e alternar janelas de documento, Janelas de encaixe, Perspectiva |
| Ajuda | Conteúdo da ajuda, TANGENTA na Web, Procurar nova versão, Enviar feedback, Sobre o TANGENTA |

A maioria dos comandos de menu mostra um ícone e, se houver, o atalho. Quando você clica com o botão direito em objetos, o TANGENTA mostra um menu de contexto: Agrupar, Converter em curvas, Separar, Desfazer, Recortar, Copiar, Excluir, Bloquear objeto e Ordem.

## Barra padrão

Da esquerda para a direita, a barra padrão contém:

- **Novo**, **Abrir**, **Salvar**
- **Recortar**, **Copiar**, **Colar**
- **Desfazer** e **Refazer**
- o campo **Nível de zoom**: "Ajustar à página" ou um nível fixo de 10 % a 1600 %; você também pode digitar um número e confirmar com `Enter`
- o botão **Ajustar a** com os mesmos interruptores de **Exibir > Ajustar a** (Linhas-guia, Objetos, Página, Grade, Guias dinâmicas, Guias de alinhamento, Grade de linha de base)
- o botão **Assistente de IA** com os comandos de IA num só lugar: **Criar conteúdo com IA …** abre a janela encaixável IA; **Gerar imagem com IA …**, **Otimizar imagem com IA …**, **Expandir a imagem com IA …** e **Aumentar resolução com IA …** são os mesmos comandos do menu **Bitmaps**. O que não pode ser usado agora, por exemplo sem uma imagem selecionada, fica cinzento.

## Barra de propriedades

A barra de propriedades se adapta: ela sempre mostra os campos que pertencem à ferramenta ativa e à seleção.

- **Nada selecionado**: tamanho do papel, largura e altura da página, retrato ou paisagem, "Todas as páginas" ou "Página atual", unidades, distância de deslocamento das teclas de seta e distância de duplicação.
- **Objeto selecionado**: posição, tamanho, escala, ângulo de rotação, espelhar, largura do contorno, estilo de linha e pontas de seta, além de campos que dependem do tipo de objeto (por exemplo, raios dos cantos em um retângulo ou fonte em um texto).
- **Ferramenta ativa**: as configurações da ferramenta, como o número de pontas do polígono.

Os campos numéricos fazem cálculos: digite `297/2` ou `(210-20)*0.5`. Uma vírgula decimal também funciona. `Enter` ou sair do campo aplica o valor. Com uma unidade depois do número (`10 pt`, `2 in`, `3 cm`), o TANGENTA converte o valor.

<!-- Image: property bar with nothing selected and with a rectangle selected -->

## Caixa de ferramentas

A caixa de ferramentas na borda esquerda contém as ferramentas. Um clique seleciona uma ferramenta; muitas também têm um atalho, que aparece na dica de ferramenta.

- **Submenus desdobráveis**: botões com um pequeno triângulo agrupam ferramentas relacionadas. Clique no triângulo ou mantenha o botão do mouse pressionado para abrir o submenu. Em seguida, o botão mostra a ferramenta escolhida por último.
- **Contorno** e **Preenchimento**: esses dois botões abrem uma lista de comandos, por exemplo Caneta de contorno, Cor do contorno, Linha fina ou Preenchimento uniforme, Preenchimento gradiente, Preenchimento de padrão.
- **Pesquisa de imagens**: bem embaixo; abre a pesquisa de fotos e ícones gratuitos.
- `Space` na área de desenho alterna entre a ferramenta Seleção e a ferramenta usada por último.

Os grupos, de cima para baixo:

| Grupo | Ferramentas |
|---|---|
| Seleção | Seleção |
| Forma | Forma, Borrar, Redemoinho, Atrair, Repelir, Esfumar, Tornar áspero, Transformação livre |
| Cortar | Cortar, Faca, Borracha, Excluir segmento virtual |
| Zoom | Zoom, Panorâmica |
| Curvas | Mão livre, Linha de 2 pontos, Bézier, Mídia artística, Desenho inteligente, Caneta, B-spline, Polilinha, Curva de 3 pontos |
| Retângulo | Retângulo, Retângulo de 3 pontos |
| Elipse | Elipse, Elipse de 3 pontos |
| Polígono | Polígono, Estrela, Estrela complexa, Papel milimetrado, Espiral |
| Formas perfeitas | Formas básicas, Formas de seta, Formas de fluxograma, Formas de faixa e estrela, Formas de balão |
| Texto, Tabela | Texto, Tabela |
| Cota | Cota paralela, Cota horizontal ou vertical, Cota angular |
| Conector | Conector de linha reta, Conector em ângulo reto, Conector em ângulo reto arredondado |
| Conta-gotas | Conta-gotas de cor, Conta-gotas de atributos |
| Ferramentas interativas | Preenchimento interativo, Preenchimento de malha, Preenchimento inteligente, Mistura, Contorno, Distorcer, Sombreamento, Sombra em bloco, Envelope, Extrusão, Transparência, Desfoque |

Cada ferramenta é descrita no capítulo [Ferramentas](03-werkzeuge.md).

## Paleta de cores

A paleta de cores é uma barra estreita na borda direita da janela, à direita das janelas de encaixe.

- **Clique esquerdo** em uma amostra de cor: cor de preenchimento da seleção.
- **Clique direito** em uma amostra de cor: cor do contorno da seleção.
- **Arraste** uma amostra de cor até um objeto: preenche esse objeto, mesmo que ele não esteja selecionado.
- O botão no topo da paleta a expande, para que você veja mais cores de uma vez.
- Com o preenchimento interativo, um clique na paleta colore o nó selecionado do preenchimento gradiente.

Para mais informações sobre cores, veja o capítulo [Preenchimento e contorno](05-fuellung-kontur.md).

## Janelas de encaixe

As janelas de encaixe são janelas de trabalho que se encaixam à direita da área de desenho. Várias janelas de encaixe ficam empilhadas como abas; as abas correm na vertical ao longo da borda direita da área de encaixe. Um clique em uma aba traz essa janela para a frente.

Para mostrá-las ou ocultá-las: **Janela > Janelas de encaixe** e o item desejado. Uma marca de seleção indica quais janelas estão abertas.

| Janela de encaixe | Finalidade | Ajuda |
|---|---|---|
| Gerenciador de objetos | páginas, camadas e objetos em forma de árvore | [Gerenciador de objetos](11-seiten-ebenen.md#docker-objects) |
| Modelagem | soldar, aparar, interseção com visualização | [Janela de encaixe Modelagem](04-objekte.md#docker-shaping) |
| Propriedades do objeto | todas as propriedades da seleção (`Alt+Enter`) | [Propriedades do objeto](05-fuellung-kontur.md#docker-properties) |
| Gerenciador de símbolos | símbolos do documento (`Ctrl+F3`) | [Símbolos e clones](07-effekte.md#docker-symbols) |
| Transformações | Posição, Girar, Dimensionar e espelhar, Tamanho, Inclinação | [Janela de encaixe Transformações](04-objekte.md#docker-transform) |
| Scripts | editor de scripts para JavaScript | [Scripts](14-skripte.md#docker-script) |
| Lente | efeitos de lente (`Alt+F3`) | [Lente](07-effekte.md#docker-lens) |
| Envelope | envelopes com predefinições (`Ctrl+F7`) | [Envelope](07-effekte.md#docker-envelope) |
| Cantos | arredondar, recortar ou chanfrar cantos | [Janela de encaixe Cantos](04-objekte.md#docker-corners) |
| Propriedades do texto | espaçamentos, recuos, colunas e contorno de texto | [Janela de encaixe Propriedades do texto](06-text.md#docker-text) |
| Estilos | estilos de parágrafo, de caractere, de objeto e de cor | [Estilos](06-text.md#docker-styles) |
| Efeitos de traçado | efeitos de traçado, desenho simétrico e em perspectiva | [Efeitos de traçado](07-effekte.md#docker-path-effects) |
| 3D | forma, material, luz e cena de objetos 3D reais | [Janela de encaixe 3D](07-effekte.md#docker-3d-settings) |
| Efeitos | efeitos de bitmap de um objeto em forma de pilha | [Efeitos de bitmap em objetos vetoriais](07-effekte.md#docker-effects) |
| Ajustes | correções de imagem com controles deslizantes | [Ajustes](07-effekte.md#docker-adjustments) |
| Mídia artística | biblioteca de traços para pincel e spray | [Janela de encaixe Mídia artística](03-werkzeuge.md#docker-artistic) |
| Páginas | miniaturas de todas as páginas | [Janela de encaixe Páginas](11-seiten-ebenen.md#docker-pages) |
| IA | Assistente de IA (`Ctrl+Alt+K`) | [Assistente de IA](09-ki.md#docker-ai) |

Na barra de título de cada janela de encaixe há, à direita, três pequenos botões: **?** abre a ajuda para essa janela de encaixe (como `F1` quando você está trabalhando nela); ao lado ficam os botões para desencaixar e fechar.

Mover janelas de encaixe:

- Se você arrastar uma janela de encaixe pela barra de título para fora da área de encaixe, ela flutua livremente sobre a janela principal.
- Se você arrastá-la de volta para a borda direita ou esquerda da janela, ela se encaixa novamente. Se você soltá-la sobre outra janela de encaixe, ela vira mais uma aba ali.

O TANGENTA memoriza a posição e o tamanho das janelas de encaixe quando você sai.

![área de encaixe com abas verticais, Gerenciador de objetos na frente](img/docker-objects.png)

## Área de desenho, réguas e abas de página

A área de desenho mostra a página atual. As réguas ficam à esquerda e em cima, na unidade de medida que você definiu.

- **Arrastar uma linha-guia**: arraste a partir de uma régua para a área de desenho. Arrastá-la de volta para a régua ou pressionar `Del` remove a linha-guia (veja [Páginas e camadas](11-seiten-ebenen.md#guides)).
- **Mover a origem**: arraste a partir do canto entre as duas réguas para a área de desenho. A nova origem fica então nesse ponto.
- **Configurações das réguas**: clique duas vezes no canto entre as réguas. Isso abre **Ferramentas > Opções > Documento > Réguas**.
- **Mostrar ou ocultar as réguas**: **Exibir > Réguas**.

Abaixo da área de desenho fica a barra de páginas:

- os botões "Primeira página", "Página anterior", "Próxima página", "Última página", além de "Inserir página antes" e "Inserir página depois"
- a indicação do número da página, por exemplo "1 de 3"
- uma aba por página: um clique troca de página, arrastar reordena as páginas, um clique com o botão direito abre os comandos de página

`Page Up` e `Page Down` vão para a página anterior e para a próxima.

## Barra de status

A barra de status, embaixo, mostra:

- à esquerda, a posição do ponteiro do mouse na página
- no meio, informações sobre a seleção e mensagens curtas, como "Salvo: …" ou dicas da ferramenta ativa
- à direita, o preenchimento e o contorno da seleção
- durante trabalhos mais longos (abrir, salvar, importar, exportar, PDF, imprimir, impressão em série, traçado, efeitos), um círculo girando à direita, um texto com porcentagem e uma barra de progresso azul; o ponteiro do mouse vira uma ampulheta (uma seta com ampulheta quando o TANGENTA continua calculando em segundo plano – então você pode continuar trabalhando)

## Zoom e exibição

### Aplicar zoom e deslocar a exibição

| Ação | Efeito |
|---|---|
| roda do mouse | zoom |
| `Ctrl` + roda do mouse, `Shift` + roda do mouse | deslocar a exibição |
| arrastar com o botão do meio do mouse | deslocar a exibição |
| **Exibir > Ampliar** (`Ctrl++`) | aumentar o zoom |
| **Exibir > Reduzir** (`F3`) | diminuir o zoom |
| **Exibir > Ajustar à página** (`Shift+F4`) | mostrar a página inteira |
| **Exibir > Zoom na seleção** (`Shift+F2`) | a seleção preenche a janela |
| **Exibir > Zoom em todos os objetos** (`F4`) | mostrar todos os objetos |
| ferramenta Zoom (`Z`) | um clique aumenta o zoom, `Shift`+clique ou clique direito diminui o zoom, um retângulo arrastado preenche a janela |
| ferramenta Panorâmica (`H`) | deslocar a exibição com o mouse |

Para escolher se a roda do mouse aplica zoom ou rola a exibição, use o campo "Ação padrão da roda do mouse:" em **Ferramentas > Opções > Área de trabalho > Exibição**. Mais configurações de zoom e panorâmica estão em **Ferramentas > Opções > Área de trabalho > Caixa de ferramentas > Zoom/Panorâmica**.

### Modos de exibição

No menu **Exibir**, você escolhe com que precisão o TANGENTA desenha:

| Exibição | Representação |
|---|---|
| Aramado simples | somente os contornos; bitmaps aparecem como quadros |
| Aramado | somente os contornos; bitmaps aparecem em tons de cinza |
| Rascunho | preenchimentos e contornos sem suavização de bordas, sem desfoque, transparência e modos de mesclagem; efeitos de bitmap ocultos |
| Normal | como Rascunho, mas com efeitos de bitmap |
| Aprimorado | exibição completa com suavização de bordas (padrão) |
| Pixel | como a página ficaria como imagem de pixels a 96 dpi, ampliada sem suavização |

Você encontra a mesma configuração em **Ferramentas > Opções > Documento > Geral**, no campo "Modo de exibição:".

Outros comandos de exibição:

- **Exibir > Exibição de várias páginas** mostra todas as páginas lado a lado e editáveis; **Exibir > Ajustar a todas as páginas** encaixa todas elas na janela.
- **Exibir > Visualização em tela cheia** (`F9`) mostra a página sem janelas e barras. **Exibir > Visualizar objetos selecionados** mostra apenas a seleção.
- **Exibir > Réguas**, **Linhas-guia**, **Grade** e **Grade de linha de base** ativam e desativam esses auxílios.
- **Exibir > Ajustar a** define a que os objetos se ajustam ao desenhar e mover (veja [Editar objetos](04-objekte.md#snapping)).
- **Exibir > Profundidade de cor da tela …** mostra quantos bits por canal de cor as suas telas usam.

## Vários documentos {#windows}

O TANGENTA abre cada documento em sua própria janela de documento dentro da janela principal. No início, a janela de documento fica maximizada e ocupa toda a área de desenho; as novas janelas de documento adotam esse estado. Depois de **Janela > Cascata** ou **Janela > Lado a lado**, você vê vários documentos ao mesmo tempo.

O menu **Janela** contém:

| Comando | Efeito |
|---|---|
| Cascata | organiza as janelas de documento de forma escalonada |
| Lado a lado | divide o espaço entre todas as janelas de documento |
| Próxima janela (`Ctrl+F6`) | muda para o próximo documento |
| Janela anterior (`Ctrl+Shift+F6`) | muda para o documento anterior |
| Fechar (`Ctrl+F4`) | fecha o documento atual |
| Fechar tudo | fecha todos os documentos |
| Janelas de encaixe | mostra e oculta janelas de encaixe |
| lista numerada | todos os documentos abertos; o ativo tem uma marca de seleção, um clique traz um documento para a frente |

Dicas:

- Se o documento atual estiver vazio, sem título e sem alterações, um documento recém-aberto o substitui, em vez de abrir outra janela.
- Para copiar objetos de um documento para outro, use `Ctrl+C` e `Ctrl+V`.
- Ao sair, o TANGENTA traz cada documento modificado para a frente e pergunta se deve salvá-lo.

<!-- Image: two document windows side by side, Window menu open -->

## Área de transferência e outros programas {#clipboard}

O TANGENTA troca conteúdo com outros programas pela área de transferência, nos dois sentidos.

### Copiar do TANGENTA

**Editar > Copiar** (`Ctrl+C`) e **Editar > Recortar** (`Ctrl+X`) colocam a seleção na área de transferência em várias formas ao mesmo tempo:

- como objetos do TANGENTA, para colar no TANGENTA com todas as propriedades
- como gráfico vetorial SVG, por exemplo para o Inkscape ou programas de escritório que aceitam SVG
- como PNG com transparência e como bitmap, para edição de imagens, processamento de texto e e-mail (no máximo 300 dpi e 4000 pixels no lado maior)
- como texto, se a seleção contiver objetos de texto

Objetos bloqueados podem ser copiados, mas não recortados.

### Colar no TANGENTA

**Editar > Colar** (`Ctrl+V`) usa o melhor formato disponível, nesta ordem:

1. objetos do TANGENTA
2. arquivos (imagens, gráficos vetoriais), por exemplo copiados do gerenciador de arquivos
3. gráficos vetoriais SVG, colados como objetos editáveis
4. imagem (PNG, com transparência)
5. imagem (bitmap)
6. texto, colado como texto artístico no centro da página

O TANGENTA reduz imagens grandes, como capturas de tela, ao tamanho da página ao colar. Colar e dimensionar formam juntos um único passo de desfazer.

Se quiser um formato específico, escolha **Editar > Colar especial …** e o formato desejado no campo "Como:". Assim você pode, por exemplo, colar texto de uma página da web como texto em vez de como imagem.

> **Dica:** Você também pode arrastar imagens diretamente do gerenciador de arquivos ou do navegador para a área de desenho.

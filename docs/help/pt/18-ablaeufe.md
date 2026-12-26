# Passo a passo

Algumas tarefas exigem vários comandos na ordem certa: imprimir um livreto, criar um PDF para a gráfica, publicar um documento em vários idiomas. Este capítulo guia você por esses procedimentos do início ao fim. Cada procedimento indica o objetivo, os passos com os comandos de menu exatos e os erros típicos; as seções vinculadas explicam as configurações em detalhe.

## Visão geral {#workflows}

| Você quer … | Procedimento |
|---|---|
| imprimir um documento na sua impressora | [Imprimir na sua própria impressora](#workflow-print) |
| enviar um PDF a uma gráfica | [PDF pronto para impressão na gráfica](#workflow-print-pdf) |
| distribuir páginas em folhas maiores para impressão | [Imposição: qual disposição para quê](#workflow-imposition) |
| imprimir um livreto grampeado ou uma brochura | [Livreto com grampeamento a cavalo](#workflow-booklet) |
| colocar oito páginas em uma folha e dobrá-la | [Caderno de 8 páginas](#workflow-signature) |
| imprimir cartões de visita ou etiquetas | [Cartões de visita e etiquetas em uma folha](#workflow-step-repeat) |
| rotular pastas ou caixinhas, cada etiqueta diferente | [Rotular lombadas de pasta](#workflow-label-spines) |
| publicar um documento em vários idiomas | [Documentos multilíngues](#workflow-languages) |
| imprimir cartas, cartões ou placas com nomes variáveis | [Impressão em série](#workflow-print-merge) |
| criar um modelo para você ou para a empresa | [Criar e distribuir um modelo](#workflow-template) |
| criar um livro, um relatório ou uma revista | [Livros e documentos longos](#workflow-book) |
| remover o fundo de uma foto | [Remover o fundo de uma imagem](#workflow-cutout) |
| transformar um logotipo digitalizado em vetores | [Vetorizar um logotipo ou esboço](#workflow-trace) |
| reunir todos os arquivos para a gráfica ou para colegas | [Reunir arquivos para envio](#workflow-collect) |
| gerar imagens para um site ou para redes sociais | [Exportar para a web e para redes sociais](#workflow-web) |
| criar rapidamente um folheto, sem as muitas ferramentas | [Criar um folheto na perspectiva "Simples"](#workflow-flyer-simple) |
| deixar mais nítidas fotos pequenas demais para a impressão | [Aumentar a resolução de imagens para impressão](#workflow-upscale) |
| mostrar números do Excel ou do Calc como gráfico | [Gráfico a partir de uma tabela do Excel ou do Calc](#workflow-chart) |

## Imprimir na sua própria impressora {#workflow-print}

Você quer imprimir um documento na impressora do escritório ou de casa, inteiro ou só algumas páginas, em uma ou nas duas faces.

1. Escolha **Arquivo > Imprimir …** (`Ctrl+P`). Abre-se o diálogo de impressão; à direita, a visualização mostra a folha como ela sairá no papel.
2. Em **Geral**, escolha a **Impressora**. O **Papel** acompanha a página: com **Página: Ajustar orientação** (padrão), páginas em paisagem vão para papel em paisagem, mesmo que retrato e paisagem se alternem no mesmo trabalho.
3. Escolha o **Intervalo de impressão**: **Todas as páginas**, a **Página atual**, a **Seleção** ou **Páginas:** com entrada como `1-3, 5`. Com **Somente ímpares** e **Somente pares**, você imprime frente e verso manualmente.
4. Defina as **Cópias** e, se a impressora suportar, **Frente e verso:** na aba **Layout** (**Borda longa** para páginas em retrato, **Borda curta** para paisagem).
5. Na aba **Cor**, escolha **Cor**, **Tons de cinza** ou **Preto e branco**. A aba **Problemas** avisa quando, por exemplo, uma página é maior que o papel e seria cortada; um clique mostra o local no documento.
6. Clique em **Imprimir**. **Visualizar impressão** mostra antes a visualização grande, **Aplicar** lembra as configurações sem imprimir.

**Papel e tamanho da página:** por padrão, o TANGENTA imprime no tamanho real (100 %), centralizado no papel. Se a página for maior que o papel, escolha **Ajustar ao papel** (reduz) ou um papel maior em **Papel:** (aba **Layout**). Se você costuma imprimir só a página atual, marque **Imprimir somente a página atual por padrão** em **Ferramentas > Opções … > Global > Imprimir**. Configurações recorrentes, você salva embaixo como **Estilo de impressão**.

**Cores:** o TANGENTA passa as cores do documento (RGB) ao driver da impressora; ajustes de cor como modo econômico são configurados em **Configurações da impressora …**. Tons de cinza e preto e branco são convertidos pelo próprio TANGENTA. Cores vivas na tela costumam parecer mais foscas no papel.

**Etiquetas e cartões dobrados:** se uma folha de etiquetas estiver escolhida em **Ferramentas > Opções … > Documento > Etiqueta**, cada página vai para a próxima etiqueta. Um layout em **Documento > Layout** (**Livro**, **Livreto**, **Cartão de mesa**, **Dobra lateral**, **Dobra superior**, **Dobra paralela**) distribui várias páginas em uma folha. Veja [Etiquetas](12-dateien.md#labels).

Saiba mais: [Imprimindo](12-dateien.md#dlg-print).

## PDF pronto para impressão na gráfica {#workflow-print-pdf}

Você quer mandar imprimir profissionalmente um cartaz, um folheto ou um calendário. As gráficas geralmente pedem um PDF no **formato final mais sangria**: o que deve ir até a borda é impresso alguns milímetros maior em toda a volta e depois refilado. Assim não sobra nenhum filete branco na borda.

**Preparar no documento**

1. Crie o documento já no **formato final** (por exemplo, A4 ou 85 x 55 mm), com **Arquivo > Novo** ou na barra de propriedades, sem nenhum objeto selecionado.
2. Pergunte à gráfica qual é a **sangria** (muitas vezes 2 ou 3 mm). Informe-a em **Ferramentas > Opções … > Documento > Tamanho da página**, no campo **Sangria:**, e ative **Mostrar área de sangria**: uma linha vermelha tracejada mostra agora até onde imagens e áreas precisam ultrapassar a borda da página.
3. Estenda as imagens de fundo e as áreas de cor que devem ir até a borda **até a linha tracejada**. Textos e logotipos importantes, ao contrário, ficam a alguns milímetros da borda da página.
4. Verifique as imagens: na impressão, elas precisam de cerca de 300 dpi no tamanho impresso. Uma imagem muito ampliada fica desfocada. Para imagens pequenas demais, aumente a resolução com [Aumentar a resolução de imagens para impressão](#workflow-upscale).

**Gravar o PDF**

Há dois caminhos; pergunte à gráfica o que ela exige.

- **Formato final + sangria** (imposição; em CMYK ou como PDF/X se necessário):
    1. Abra **Arquivo > Imposição …** e, em **Disposição:**, escolha **Preparar para impressão (formato final + sangria)**.
    2. Defina **Sangria:** (sugestão: 2 mm) e deixe **Tamanho:** em **Tamanho original (100 %)** se o documento tiver sido criado no formato final.
    3. Deixe **Completar a sangria em falta (espelhar a borda da página)** ativado: onde uma imagem ou uma área termina exatamente na borda da página, o TANGENTA espelha a borda mais externa na sangria.
    4. **Salvar como PDF …**; o nome sugerido é "… – pronto-para-impressao.pdf". Cada página se torna uma folha PDF própria, com formato final (TrimBox) e sangria (BleedBox), sem marcas de corte. Se a gráfica exigir CMYK ou PDF/X, escolha na janela de salvar **Pré-impressão** ou **PDF/X-3** em **Predefinição de PDF:**; **Configurações …** abre as demais configurações de PDF.
- **CMYK ou PDF/X** (quando a gráfica exige isso expressamente):
    1. **Arquivo > Compartilhar como PDF …**, em **Predefinição de PDF:** escolha **Pré-impressão**, **PDF/X-1a** ou **PDF/X-3** e abra **Configurações …**.
    2. Guia **Pré-impressão**: ative **Limite de sangria:** e informe a sangria; **Marcas de corte** e as demais **Marcas de impressão** só se a gráfica as quiser.
    3. Guia **Cor**: **Exportar cores como:** **CMYK**.
    4. Guia **Objetos**: deixe **Incorporar fontes no documento** ativado (ou **Exportar todo o texto como curvas**, se a gráfica não quiser fontes).
    5. Última guia (**Nenhum problema** ou **Problemas**): a comprovação informa, por exemplo, imagens abaixo de 150 dpi, linhas finíssimas abaixo de 0,1 mm, a conversão de RGB em CMYK ou a falta do Ghostscript. Corrija o que puder e clique em **OK**.

> **Atenção:** CMYK, PDF/X, marcadores e senhas exigem o Ghostscript. Se ele estiver faltando, o TANGENTA grava o PDF mesmo assim, mas sem essas partes; a comprovação avisa antes.

**Verificar antes de enviar**

- Abra o PDF em um programa de PDF e verifique cada página: as imagens chegam até a sangria? Há algo importante perto demais da borda?
- O número e a ordem das páginas estão corretos? As gráficas querem páginas individuais, não um livreto já imposto, salvo acordo em contrário.
- Se você precisar do arquivo aberto mais tarde ou se outra pessoa for continuar o trabalho, reúna tudo em uma pasta com [Reunir arquivos para envio](#workflow-collect).

Saiba mais: [Preparar para impressão](12-dateien.md#print-ready), [PDF](12-dateien.md#dlg-pdf).

## Imposição: qual disposição para quê {#workflow-imposition}

Impor significa distribuir as páginas em folhas de impressão maiores de modo que, depois de imprimir, dobrar e refilar, surja o produto desejado. Tudo acontece em **Arquivo > Imposição …**; o próprio documento permanece inalterado.

| Disposição | Para quê | Procedimento |
|---|---|---|
| **Preparar para impressão (formato final + sangria)** | PDF para a gráfica, cada página separada | [PDF pronto para impressão](#workflow-print-pdf) |
| **Livreto – grampeamento a cavalo (2 páginas por lado da folha)** | livreto, brochura, programa: encaixar as folhas umas nas outras, dobrar ao meio e grampear | [Livreto](#workflow-booklet) |
| **Caderno de 8 páginas – dobra cruzada (4 páginas por lado da folha)** | formatos pequenos (A6 a partir de A4, A5 a partir de A3): uma folha é dobrada duas vezes | [Caderno](#workflow-signature) |
| **Várias por folha (páginas em sequência)** | várias páginas diferentes em uma folha, p. ex. quatro cartões A6 em A4 | escolher colunas e linhas, imprimir, cortar |
| **Repetir o layout (por ex., cartões de visita)** | a mesma página quantas vezes couber em uma folha | [Cartões de visita](#workflow-step-repeat) |
| **Páginas individuais (com sangria e marcas)** | cada página em uma folha maior com marcas de corte, para cortar você mesmo | escolher um papel maior que a página |

Para todas as disposições vale:

1. **Papel:** o formato da folha na impressora (por exemplo, **A4** ou **SRA3**). O TANGENTA escolhe sozinho entre retrato e paisagem.
2. **Páginas:** de … **até** … – quais páginas do documento.
3. **Tamanho:** **Tamanho original (100 %)**, **Ajustar ao papel**, um formato de destino como **Para A5 (148 x 210 mm)** ou **Personalizado**. Se as páginas não couberem, o TANGENTA oferece um botão para reduzi-las.
4. A visualização à direita mostra cada folha; **Voltar** e **Avançar** (ou `Page Up`/`Page Down`) folheiam, nas disposições frente e verso com frente e verso. Abaixo aparece quantas folhas resultam e como processá-las depois.
5. **Imprimir …** envia as folhas para a impressora; **Salvar como PDF …** as grava em um arquivo.

> **Dica:** Imprima uma folha de teste em papel comum, dobre-a e verifique a ordem e a posição antes de imprimir a tiragem inteira.

Saiba mais: [Imposição](12-dateien.md#dlg-imposition).

## Livreto com grampeamento a cavalo {#workflow-booklet}

Você quer imprimir um livreto grampeado, por exemplo um programa A5 em papel A4: quatro páginas por folha, as folhas encaixadas umas nas outras, dobradas ao meio e grampeadas.

1. **Número de páginas:** um livreto sempre tem um múltiplo de 4 páginas (4, 8, 12 …), porque cada folha leva quatro páginas. Se faltarem páginas, o TANGENTA acrescenta páginas em branco no final; é melhor planejar você mesmo onde ficam as páginas em branco (por exemplo, no verso da capa).
2. **Formato:** crie as páginas no formato final, aqui A5. Um documento A4 já pronto também pode ser reduzido (passo 5). Com a [visualização de livro](11-seiten-ebenen.md#book-view), você vê as páginas duplas como no livreto pronto.
3. Abra **Arquivo > Imposição …** e, em **Disposição:**, escolha **Livreto – grampeamento a cavalo (2 páginas por lado da folha)**.
4. **Papel:** **A4 (210 x 297 mm)**. O TANGENTA coloca as duas páginas A5 lado a lado em A4 paisagem.
5. **Tamanho:** **Tamanho original (100 %)** para páginas A5; para páginas A4, escolha **Para A5 (148 x 210 mm)**.
6. **Virar frente e verso:** **na borda curta** – é assim que uma impressora vira uma folha A4 paisagem na impressão frente e verso. Ao imprimir, o TANGENTA configura a impressora de acordo.
7. **Deslocamento (creep):** em livretos grossos (muitas folhas ou papel pesado), as folhas internas avançam para fora depois de dobradas. Um deslocamento de alguns décimos de milímetro aproxima da lombada as páginas das folhas internas. Em livretos finos, ele fica em 0.
8. Verifique na visualização a frente e o verso de cada folha. Abaixo da visualização aparece, por exemplo, "2 folhas, frente e verso" e as instruções para montar o livreto.
9. **Imprimir …** (frente e verso) ou **Salvar como PDF …**.
10. Depois da impressão, **encaixe as folhas umas nas outras na ordem em que foram impressas**, dobre-as ao meio e grampeie na dobra.

> **Atenção:** Se a sua impressora não imprimir frente e verso, salve as folhas como PDF. No PDF, cada frente é seguida do seu verso; imprima a partir de um programa de PDF primeiro as páginas ímpares, recoloque a pilha virada e imprima as pares. Teste a virada com uma folha.

> **Dica:** Para uma gráfica, não envie um livreto imposto, e sim um [PDF pronto para impressão](#workflow-print-pdf) com páginas individuais; a imposição fica por conta da gráfica.

## Caderno de 8 páginas {#workflow-signature}

Você quer imprimir páginas pequenas de forma econômica, por exemplo um livretinho A6 em A4 ou um livreto A5 em A3: uma folha leva quatro páginas em cada lado e é dobrada duas vezes (dobra cruzada).

1. Crie o documento no formato final; o número de páginas é um múltiplo de 8 (o TANGENTA completa as páginas que faltarem com páginas em branco).
2. **Arquivo > Imposição …**, **Disposição:** **Caderno de 8 páginas – dobra cruzada (4 páginas por lado da folha)**, **Papel:** por exemplo **A4 (210 x 297 mm)** para páginas A6.
3. **Cadernos:** **aninhadas (grampo a cavalo)**, se vários cadernos forem encaixados uns nos outros e grampeados, ou **empilhadas (lombada colada)**, se forem empilhados e encadernados.
4. **Espaçamento:** no caderno, é o refile da cabeça, que é cortado depois da dobra.
5. **Virar frente e verso:** conforme a sua impressora vira a folha; **Deslocamento (creep):** como no livreto.
6. **Imprimir …** ou **Salvar como PDF …**.
7. Dobre cada folha primeiro na transversal (cabeças uma sobre a outra), depois no sentido do comprimento. Conforme a escolha, encaixe vários cadernos uns nos outros e grampeie, ou empilhe-os em sequência e encaderne; depois refile na cabeça e na borda frontal.

> **Atenção:** Algumas páginas ficam de cabeça para baixo na folha; isso está certo. Não altere a rotação; verifique a ordem em uma folha de teste dobrada.

## Cartões de visita e etiquetas em uma folha {#workflow-step-repeat}

Você quer imprimir um cartão de visita, um crachá ou uma etiqueta várias vezes em uma folha.

**Em papel normal ou cartão, cortando depois**

1. Crie o documento no formato final, por exemplo 85 x 55 mm. Para o verso, crie uma segunda página.
2. **Arquivo > Imposição …**, **Disposição:** **Repetir o layout (por ex., cartões de visita)**.
3. **Papel:** por exemplo **A4 (210 x 297 mm)** ou **SRA3**. **Colunas / linhas:** em **auto**, o TANGENTA encaixa o máximo possível de cartões; caso contrário, informe você mesmo o número.
4. **Espaçamento:** entre os cartões; **Sangria:**, se o cartão tiver cor até a borda.
5. **Marcas:** **Marcas de corte** mostram onde cortar.
6. Cada página preenche uma folha própria: a folha 1 é a frente, a folha 2 o verso. Imprima o verso no verso da mesma folha e verifique antes a posição com uma impressão de teste contra a luz.
7. **Imprimir …** ou **Salvar como PDF …**; depois corte nas marcas de corte.

**Em uma folha de etiquetas**

1. Em **Ferramentas > Opções … > Documento > Etiqueta**, escolha **Etiquetas** e procure a sua folha na árvore **Tipos de etiqueta**, por exemplo com o número de artigo impresso na embalagem ("L7160") ou o tamanho ("70 x 37"). Se ela não estiver lá, informe as medidas com **Personalizar etiqueta …** e salve-as como etiqueta própria. Com **OK**, as páginas ficam do tamanho de uma etiqueta.
2. Crie uma página para cada etiqueta. Se todas as etiquetas forem iguais, em **Ao imprimir** ajuste **Cada página:** para **preenche a folha inteira**; caso contrário, cada página gera uma etiqueta.
3. Se a folha já tiver sido iniciada, informe em **Começar na etiqueta n.º:** a primeira etiqueta livre.
4. **Arquivo > Imprimir …**: cada página vai para a sua etiqueta. Como arquivo: **Arquivo > Exportar …** como PDF, **Folhas de etiquetas (para impressão)**.
Para endereços de uma tabela: [Impressão em série](12-dateien.md#dlg-print-merge); cada registro vai para a próxima etiqueta. O mais simples é por **Arquivo > Novas etiquetas …** (em "Simples" e em "Avançado"): escolha a finalidade **Endereços** e depois **Importar …** na aba ou janela de encaixe **Etiquetas**, ou em **Ferramentas > Etiquetas > Importar lista …**; no diálogo você verifica os cabeçalhos das colunas, as colunas ficam como marcadores na etiqueta, veja [Etiquetas](21-einfach.md#simple-labels).

> **Atenção:** Imprima primeiro em papel comum e coloque-o contra a luz sobre uma folha de etiquetas. Se a impressora imprimir deslocado, corrija **Margem esquerda** e **Margem superior** em **Personalizar etiqueta …**. Para a impressão de teste, ative **Imprimir também as bordas das etiquetas**.

Saiba mais: [Etiquetas](12-dateien.md#labels), [Imposição](12-dateien.md#dlg-imposition).

## Rotular lombadas de pasta {#workflow-label-spines}

Você quer rotular dez lombadas de pasta: cada uma tem um título diferente, uma tem outra cor, todas têm o mesmo ano. Em "Simples", isso é feito etiqueta por etiqueta na aba **Etiquetas**; nas outras perspectivas, vale o mesmo na janela de encaixe **Etiquetas**.

1. **Criar as etiquetas:** escolha **Arquivo > Novas etiquetas …**, a finalidade **Lombadas de pasta**, a folha (número da embalagem no campo de busca) e **Criar**. Em **3 Design**, **Vale para** já está em **Somente esta**.
2. **Escrever a etiqueta 1:** digite na etiqueta "Faturas" e "2027". A lista na aba **Etiquetas** se preenche sozinha.
3. **Alterar algo para todas:** para o ano, escolha em **Vale para** a opção **Todas**; então ele vale para todas as pastas. Depois volte para **Somente esta**.
4. **Mais etiquetas:** pressione `Ctrl+Enter` (ou o ícone **Nova etiqueta** acima da tabela) e digite "Comprovantes" sobre o texto marcado. Assim por diante até a etiqueta 10. Vários títulos de uma vez, você cola com `Ctrl+V` na lista.
5. **Deixar uma etiqueta diferente:** navegue com **‹ ›** acima da lista (ou com um clique na folha) até "Impostos", escolha vermelho e digite "2026". A etiqueta passa a ter um ponto na folha; **Como as outras** desfaz a cor própria; o ano digitado faz parte dos dados da lista e permanece ali (altere-o na lista, se necessário).
6. **Folha já iniciada:** em **4 Imprimir**, clique no lápis ao lado de **Posições usadas**. O botão permanece azul e pressionado, e aparece uma barra de informação azul: clique nas posições já coladas e termine com **Concluído**. Depois aparece ali quantas posições já estão usadas, por exemplo "Posições usadas: 2".
7. **Imprimir:** primeiro **Impressão de teste** em papel comum, depois **Imprimir …**. Com dez etiquetas e 7 por folha, resultam 2 folhas (7 e 3 etiquetas); o resto fica livre.

> **Dica:** Se outras etiquetas tiverem cor própria e você alterar a cor em **Todas**, elas mantêm a sua e o TANGENTA as cita sob a seção **3 Design**; a etiqueta a partir da qual você altera acompanha a nova cor. **Alterar também lá** aplica a nova cor também ali.

Saiba mais: [Etiquetas em "Simples"](21-einfach.md#simple-labels), [Seção 3 "Design"](21-einfach.md#simple-labels-strip), [Etiquetas](12-dateien.md#labels).

## Documentos multilíngues {#workflow-languages}

Você quer publicar um folheto, um cardápio ou um manual em vários idiomas, com layout compartilhado e um PDF por idioma.

1. **Concluir o original:** crie primeiro o documento completo no idioma original. Estilos de parágrafo e quadros de texto vinculados ajudam, porque textos traduzidos costumam ser mais longos.
2. **Adicionar um idioma:** **Layout > Idiomas > Novo idioma …**. Na primeira vez, escolha em **Idioma do documento:** o idioma do original e depois, em **Novo idioma:**, o idioma de destino.
3. **Mandar traduzir:** com **Traduzir agora todas as páginas com IA**, o TANGENTA traduz todas as páginas imediatamente; para isso, é preciso um acesso à IA em **Ferramentas > Opções … > Global > IA**. Sem essa opção, são criadas cópias do original, que você traduz por conta própria ou mais tarde com **Traduzir página** ou **Traduzir todas as páginas** (na barra de idiomas acima da régua ou em **Layout > Idiomas**).
4. **Verificar:** alterne entre os idiomas com as abas da barra de idiomas. Um ponto verde significa traduzida; cinza, ainda não traduzida; laranja, desatualizada. **Idiomas lado a lado** mostra o original e a tradução lado a lado. Fique atento a quadros de texto transbordando, à hifenização e às quebras de linha; corrija diretamente na página do respectivo idioma.
5. **Alterar depois:** se depois você alterar o original, a tradução é marcada como desatualizada, e os pontos alterados ficam emoldurados. **Traduzir alterações** aplica somente esses pontos; as suas correções na tradução são mantidas.
6. **Gerar a saída:** **Arquivo > Compartilhar como PDF …** pergunta, em documentos multilíngues: **Todos os idiomas (um PDF cada)** grava, por exemplo, `brochure-de-CH.pdf` e `brochure-en-US.pdf`; **Apenas …** grava somente o idioma exibido. A impressão e a exportação usam o idioma exibido.

> **Atenção:** Páginas novas, excluídas e movidas valem para todos os idiomas, assim como a página mestre e o tamanho da página. Por isso, conclua a estrutura de páginas antes de traduzir.

> **Dica:** Peça a alguém que conheça bem o idioma para revisar a tradução da IA, principalmente em textos publicitários e termos técnicos.

Saiba mais: [Documentos multilíngues](11-seiten-ebenen.md#languages).

## Impressão em série {#workflow-print-merge}

Você quer imprimir o mesmo documento várias vezes com dados variáveis, por exemplo convites com nomes, crachás ou vales numerados.

1. **Preparar os dados:** crie uma tabela em uma planilha: na primeira linha, os nomes dos campos (por exemplo, Nome, Sobrenome, Empresa) e, abaixo, um registro por linha. Salve-a como **arquivo CSV**.
2. **Inserir marcadores:** escreva nos textos do documento os nomes dos campos entre chaves, por exemplo "Prezado {Nome} {Sobrenome}". A grafia precisa corresponder exatamente à primeira linha da tabela.
3. Abra **Arquivo > Impressão em série …** e escolha **Abrir tabela de dados …**.
4. **Verificar:** o diálogo lista os marcadores do documento e informa aqueles para os quais não há coluna. Com **Pré-visualizar registro:** ou um clique na tabela, você vê um registro na área de desenho; fique atento a nomes longos que não cabem no quadro. **Mostrar marcadores** volta a mostrar os campos.
5. **Seleção:** em **Registros:**, limite a saída se necessário, por exemplo "1-3, 7"; vazio significa todos.
6. **Gerar a saída:** **Salvar como PDF …** grava todos os registros em um PDF (cada registro com todas as páginas); **Imprimir …** os envia para a impressora.

> **Atenção:** A impressão em série gera cada página em uma folha própria. Para vários crachás ou endereços em uma folha, escolha antes em **Documento > Etiqueta** a [folha de etiquetas](12-dateien.md#labels): então cada registro vai para a próxima etiqueta.

Saiba mais: [Impressão em série](12-dateien.md#dlg-print-merge).

## Criar e distribuir um modelo {#workflow-template}

Você quer usar repetidamente um papel timbrado, um folheto ou uma fatura, para você mesmo ou para todos na empresa.

1. **Criar:** monte o documento do jeito que todo documento novo deve começar: tamanho da página, página mestre (logotipo, rodapé), estilos, textos de exemplo.
2. **Campos de data:** onde deve aparecer a data atual, escreva campos entre colchetes, por exemplo "Londres, [D] de [MMM] de [YYYY]". O TANGENTA preenche a data de hoje ao abrir o modelo.
3. **Salvar:** **Arquivo > Salvar como modelo …** sugere a sua própria pasta de modelos. Se você colocar o modelo em uma subpasta, ele aparece no diálogo de modelos nessa categoria (por exemplo, "Cartas"). O TANGENTA salva junto uma imagem de visualização da primeira página; o documento aberto mantém o seu nome.
4. **Testar:** **Arquivo > Novo a partir de modelo …** abre o diálogo de modelos. Um clique duplo cria um documento novo, sem título; o modelo permanece inalterado.
5. **Para todos na empresa:** copie o arquivo `.vte` para a **pasta global de modelos** (a pasta em **Ferramentas > Opções … > Global > Modelos**; no Windows, por padrão, `C:\ProgramData\Tangenta\Vorlagen`; ali, somente administradores têm permissão de gravação). Se a sua conta puder gravar ali, o diálogo de salvamento de **Salvar como modelo …** mostra a pasta no título, e você salva diretamente nela. Em vez disso, a TI pode definir uma pasta de rede para todos os computadores; veja [Pastas de modelos](12-dateien.md#template-folders).
6. **Idiomas:** na pasta global, há pastas de idioma para os modelos incluídos (`de`, `en`, `fr`, `it`); uma subpasta dentro delas só aparece quando a interface está nesse idioma. Uma pasta de categoria diretamente na pasta de modelos aparece em todos os idiomas.
7. **Alterar:** crie um documento a partir do modelo, ajuste-o e salve-o com **Salvar como modelo …** com o mesmo nome.

> **Atenção:** Um documento criado a partir de um modelo é um documento novo. Por isso, **Arquivo > Salvar** pede um nome e grava um arquivo `.vek` comum; o próprio modelo só muda com **Salvar como modelo …**.

Saiba mais: [Modelos](12-dateien.md#templates).

## Livros e documentos longos {#workflow-book}

Você quer criar um relatório, uma revista ou um livro com muitas páginas, com números de página, cabeçalhos e índice.

1. **Criar:** **Arquivo > Novo** com o diálogo "Criar um novo documento" (se necessário, ative "Mostrar a caixa de diálogo 'Novo documento'" em **Ferramentas > Opções … > Área de trabalho > Geral**): formato da página, **Número de páginas:** e **Exibição de páginas:** **Visualização de livro (livro, livreto)**. Para um livreto grampeado, escolha um número de páginas divisível por 4.
2. **Estilos:** na janela de encaixe **Estilos** (**Janela > Janelas de encaixe > Estilos**), crie estilos de parágrafo, por exemplo "Título 1", "Título 2" e "Corpo do texto". Quem usa estilos altera depois todo o design em um só lugar.
3. **Página mestre:** o que deve aparecer em todas as páginas (cabeçalho, logotipo, moldura) você coloca na página e move para a página mestre com **Organizar > Mover para a página mestre**.
4. **Números de página:** **Layout > Inserir número de página > Em todas as páginas** insere um número de página contínuo. Um título corrente (o título do capítulo atual) você coloca na página mestre como variável, com **Texto > Inserir**.
5. **Texto corrido:** textos longos fluem de página em página por quadros de texto de parágrafo vinculados (veja [Vincular quadros de texto de parágrafo](06-text.md)); uma **grade de linha de base** mantém as linhas de colunas vizinhas na mesma altura.
6. **Índice:** na página desejada, **Layout > Índice …**, marque os estilos de parágrafo dos títulos e escolha os níveis. Os números de página se mantêm atualizados sozinhos; depois de alterar títulos, **Layout > Atualizar índices** busca os novos textos.
7. **Referências:** "veja a página 12" você insere com **Texto > Inserir > Referência cruzada …**; o número de página acompanha o destino.
8. **Revisar:** **Exibir > Visualização de livro** mostra as páginas duplas como no livro impresso, e a [verificação ortográfica](06-text.md#dlg-spell) verifica o documento inteiro.
9. **Gerar a saída:** como [PDF pronto para impressão](#workflow-print-pdf) para a gráfica ou, por conta própria, como [livreto](#workflow-booklet).

> **Dica:** Na visualização de livro, os objetos podem atravessar a lombada (o meio), por exemplo uma imagem sobre duas páginas. Em textos sobre a lombada, deixe um pequeno espaço no meio.

Saiba mais: [Visualização de livro](11-seiten-ebenen.md#book-view), [Variáveis de texto](11-seiten-ebenen.md#text-variables), [Índice](11-seiten-ebenen.md#toc), [Estilos](06-text.md#docker-styles).

## Remover o fundo de uma imagem {#workflow-cutout}

Você quer separar uma pessoa ou um objeto de uma foto para que o fundo desapareça, por exemplo para um folheto.

1. Selecione a imagem e abra **Bitmaps > Assistente de recorte …**.
2. **Com IA:** escolha no alto o **Método** (**Local, com precisão de pixel (offline)** no seu computador, ou pela OpenAI) e clique em **Recortar com IA**. Na primeira vez que você recorta localmente, o TANGENTA baixa o modelo uma única vez.
3. **Verificar:** em **Fundo**, alterne entre fundo claro e escuro e aplique zoom nas bordas. Em cabelos e bordas finas, os erros aparecem melhor sobre **Preto** e **Branco**.
4. **Retocar:** se faltar algo ou tiver sobrado fundo, pinte com **Desenhar borda** uma faixa sobre a borda, remova o excesso com a **Borracha** e preencha de novo com **Preenchimento**. Sem IA, o procedimento é o mesmo: faixa sobre toda a borda, preencher o interior, **Visualização**.
5. **Bordas:** **Remover halo de cor** contra restos do fundo antigo nos cabelos, **Deslocar borda** contra halos claros ou escuros.
6. **Resultado:** **Recorte** substitui a imagem pelo motivo; **Recorte e imagem original** coloca o motivo sobre a foto inalterada. **OK**.

> **Atenção:** Se a borda pintada tiver uma falha, o **Preenchimento** preenche quase a imagem inteira. Desfaça o passo (`Ctrl+Z`), feche a falha e preencha de novo.

Saiba mais: [Assistente de recorte](08-bitmaps.md#dlg-cutout-assistant).

## Vetorizar um logotipo ou esboço {#workflow-trace}

Você tem um logotipo só como imagem (digitalização, foto, arquivo PNG pequeno) ou um esboço à mão e quer transformá-lo em vetores que possam ser ampliados e editados à vontade.

1. **Importe a imagem** (**Arquivo > Importar …**) e selecione-a. Quanto maior e mais limpa a digitalização, melhor o resultado; endireite antes uma folha digitalizada torta com **Bitmaps > Endireitar imagem …**.
2. **Áreas (logotipo):** **Bitmaps > Traçado de contorno > Logotipo …** (para detalhes finos, **Logotipo detalhado …**). No diálogo **SuperTrace**:
    - Ative **Remover fundo**, para que o fundo branco não se torne uma área.
    - Com **Detalhe** e **Suavização**, equilibre precisão e contornos tranquilos; na guia **Cores**, ajuste o **Número de cores** às cores do logotipo e use **Mesclar** para juntar cores parecidas.
    - **Agrupar objetos por cor** facilita trocar as cores depois.
    - **OK** cria as curvas como grupo.
3. **Linhas (esboço, planta, assinatura):** **Bitmaps > Vetorização por linha central …** transforma traços em linhas abertas com a largura de traço medida; no diálogo **SuperTrace**, há para isso também o **Tipo de traçado** **Linha central (traços)**.
4. **Rápido, sem diálogo:** **Bitmaps > Traçado rápido** usa a predefinição de **Ferramentas > Opções … > Área de trabalho > SuperTrace**.
5. **Acabamento:** coloque o resultado ao lado do original e compare. Edite curvas individuais com a ferramenta [Forma](04-objekte.md); exclua a imagem quando não precisar mais dela (ou ative no diálogo **Excluir imagem original**).

> **Dica:** Para plotters de recorte e lasers, escolha como **Tipo de traçado** **Linhas de contorno (só contornos)**.

Saiba mais: [SuperTrace](08-bitmaps.md#dlg-trace), [Vetorização por linha central](08-bitmaps.md#trace-centerline).

## Reunir arquivos para envio {#workflow-collect}

Você quer entregar um documento a uma gráfica, a uma agência ou a outro computador, com tudo o que faz parte dele.

1. Salve o documento.
2. Escolha **Arquivo > Reunir para saída …** e uma pasta de destino. O TANGENTA cria nela a pasta "‹Nome› – Saída".
3. Nela ficam: uma cópia do documento (`.vek`), um PDF de todas as páginas, as pastas "Fontes" (todos os arquivos de fonte usados), "Imagens" (as imagens em sua forma original), no caso de páginas colocadas "Documentos vinculados", e o relatório "Info-saida.txt".
4. Leia a mensagem no final: ela indica fontes cujo arquivo não foi encontrado e imagens com baixa resolução (abaixo de 200 dpi). Substitua essas imagens, aumente a resolução delas com [Aumentar a resolução de imagens para impressão](#workflow-upscale) ou combine com o destinatário.
5. Compacte a pasta (por exemplo, como ZIP) e envie-a.

> **Atenção:** Verifique a licença das fontes antes de repassar arquivos de fonte. Muitas vezes basta um PDF sem os arquivos de fonte: no [PDF pronto para impressão](#workflow-print-pdf), as fontes estão incorporadas.

Saiba mais: [Reunir para saída](12-dateien.md#collect-output).

## Exportar para a web e para redes sociais {#workflow-web}

Você quer gerar um gráfico, uma publicação ou um banner como imagem para um site ou para redes sociais.

1. **Definir o formato:** crie a página na proporção que a plataforma exige, por exemplo quadrada para uma imagem de 1080 x 1080 pixels. Na barra de propriedades (sem nada selecionado), você também pode escolher **Pixels** em **Unidades:**.
2. **Criar o layout:** mantenha os textos importantes um pouco afastados da borda; algumas plataformas cortam as bordas ou colocam botões por cima.
3. **Exportar:** **Arquivo > Exportar …** (`Ctrl+E`), escolha o tipo de arquivo:
    - **PNG** para gráficos, logotipos e textos, também com **Fundo transparente**;
    - **JPEG** para fotos, **Qualidade:** em torno de 80–90 %;
    - **WebP** para sites (arquivos pequenos, também com transparência);
    - **SVG** para logotipos e ícones em sites que devem ser dimensionados com nitidez.
4. No diálogo **Exportar – …**, informe em **Largura** o número de pixels exigido; **Altura** e **Resolução** se ajustam, e a proporção é mantida. **Somente objetos selecionados** gera apenas a seleção, por exemplo um único logotipo.
5. **Modo de cor:** **Cor RGB (24 bits)** para telas.

> **Dica:** Várias páginas como um pequeno site são gravadas por **Arquivo > Publicar na web: HTML …**.

> **Dica:** Na perspectiva "Simples" é mais rápido: **Redimensionar …** transforma, por exemplo, um cartaz em um post do Instagram (1080 × 1350 px), e **Arquivo > Baixar … > Imagem PNG** grava cada página exatamente com esses pixels. Veja [Redimensionar](21-einfach.md#simple-resize) e [Baixar](21-einfach.md#simple-download).

Saiba mais: [Exportando](12-dateien.md#dlg-export).

## Criar um folheto na perspectiva "Simples" {#workflow-flyer-simple}

Você quer criar rapidamente um folheto, por exemplo para a festa de uma associação, e mandá-lo como PDF para a gráfica. Para isso, basta a perspectiva "Simples".

1. **Começar:** clique no botão com a perspectiva atual no canto superior direito, ao lado dos menus, e escolha **Simples**. Se nenhum documento estiver aberto, você vê a página inicial; caso contrário, **Início** na barra superior a abre.
2. **Escolher um modelo ou um formato:** digite "folheto" no campo de pesquisa da página inicial. Clique em um modelo de que goste ou no formato **Panfleto A5** para uma página vazia. Se o TANGENTA perguntar como você quer trabalhar, clique em **Simples**.
3. **Levar um modelo para uma página vazia (se você começou com uma página vazia):** abra a aba **Modelos** à esquerda, clique em um modelo e escolha **Aplicar a esta página**.
4. **Alterar os textos:** clique duas vezes em um texto do modelo e digite o seu texto. Fonte, tamanho, cor e alinhamento são alterados em cima, na barra contextual. Para inserir mais um texto, use a aba **Texto** ou a tecla `T`.
5. **Inserir fotos:** abra a aba **Fotos**, pesquise um motivo e arraste a foto para uma moldura de foto do modelo ou para um espaço livre. As suas próprias fotos você arrasta do Explorer para a página ou insere com **Inserir imagem …**. Um clique duplo na moldura seleciona a foto dentro dela; mova-a ou amplie-a até o enquadramento ficar certo.
6. **Decorar (se quiser):** na aba **Elementos** você encontra adesivos como "Novo" ou "Inauguração", ícones e fundos. Um clique insere o elemento; a cor é alterada na barra contextual.
7. **Verificar a sangria:** clique em um lugar vazio ao lado da página, para que nada fique selecionado. A barra contextual mostra **Sangria:**; digite o valor da gráfica (geralmente 3 mm). Fundos e fotos que vão até a borda precisam ultrapassar a borda da página.
8. **Baixar:** escolha **Arquivo > Baixar …** e depois em **PDF para a gráfica**. Deixe **Todas** as páginas selecionadas e clique em **Baixar**. Salve o arquivo; o TANGENTA sugere "Nome – pronto-para-impressao.pdf".
9. **Salvar:** salve também o folheto com **Arquivo > Salvar** (`Ctrl+S`) como arquivo `.vek`. Só assim você poderá alterá-lo depois.

> **Atenção:** Textos e logotipos importantes precisam de alguns milímetros de distância da borda da página; caso contrário, a gráfica pode cortá-los.

> **Atenção:** Para impressão, as fotos precisam de cerca de 300 dpi no tamanho impresso. Para fotos pequenas demais, aumente a resolução com [Aumentar a resolução de imagens para impressão](#workflow-upscale). Muitas fotos gratuitas exigem a atribuição de autoria: escreva o crédito em letras pequenas no folheto.

Saiba mais: [Trabalhar na perspectiva Simples](21-einfach.md), [A página inicial](21-einfach.md#simple-start), [Baixar](21-einfach.md#simple-download), [PDF pronto para impressão na gráfica](#workflow-print-pdf).

## Aumentar a resolução de imagens para impressão {#workflow-upscale}

Você quer mandar imprimir um documento, mas algumas fotos têm poucos pixels para o tamanho delas na página. Na impressão, elas ficariam borradas. Com a IA, você aumenta a resolução de todas as fotos pequenas demais de uma só vez, sem que o layout mude.

1. **Encontrar as imagens pequenas demais:** escolha **Arquivo > Compartilhar como PDF …**, em **Predefinição de PDF:** escolha **Pré-impressão** e clique em **Configurações …**. A última guia (**Nenhum problema** ou **Problemas**) informa, por exemplo, "2 bitmaps abaixo de 150 dpi" e indica a resolução mais baixa. **Arquivo > Reunir para saída …** lista no relatório as imagens abaixo de 200 dpi. A visão geral exata é dada pela caixa de diálogo do próximo passo.
2. **Abrir a caixa de diálogo:** selecione qualquer foto do documento e abra **Bitmaps > Aumentar resolução com IA …**. Na perspectiva "Simples", clique em **Aumentar resolução** na barra contextual.
3. **Escolher o objetivo:** deixe **Para impressão: 300 dpi**. Para impressões grandes, que são vistas de perto, escolha **Para impressões grandes: 400 dpi**.
4. **Todas as imagens pequenas demais:** em **Imagens:**, escolha **Todas as imagens abaixo de 300 dpi**. A caixa de diálogo informa quantas imagens são (todas as páginas, página mestre e idiomas) e o tamanho aproximado que os arquivos terão depois.
5. **Escolher a qualidade:** com uma placa gráfica dedicada, **Melhor qualidade (fotos)** vem pré-selecionada; caso contrário, **Rápido**. A linha abaixo indica a duração aproximada. Veja na visualização à esquerda o que a IA faz com o centro da imagem (à esquerda sem IA, à direita com IA).
6. **Iniciar:** clique em **Aumentar resolução**. Se os modelos estiverem faltando, baixe-os antes com **Baixar modelos** (uma única vez). Enquanto o TANGENTA calcula, uma janela mostra o andamento; **Cancelar** deixa todas as imagens como estavam.
7. **Verificar e salvar:** aplique zoom de 100 % e verifique as fotos, principalmente rostos e texto na imagem. Se algo não agradar, `Ctrl+Z` desfaz todas as imagens em uma única etapa. Salve o documento e grave o PDF para a gráfica (veja [PDF pronto para impressão na gráfica](#workflow-print-pdf)); a comprovação não informa mais essas imagens.

> **Atenção:** Se você tiver as fotos em uma resolução melhor (por exemplo, o original da câmera em vez de uma imagem reduzida recebida por e-mail), insira essas primeiro. A IA acrescenta detalhes que ela inventa; uma foto realmente maior é sempre melhor.

> **Dica:** No processador, "Melhor qualidade" demora bastante com fotos grandes. Calcule primeiro com **Rápido** e verifique o resultado; para a maioria dos impressos, ele basta. Uma placa gráfica é configurada em [Placa gráfica para os modelos de IA](09-ki.md#ai-gpu).

Saiba mais: [Aumentar resolução com IA](08-bitmaps.md#dlg-ai-upscale), [PDF](12-dateien.md#dlg-pdf), [Reunir para saída](12-dateien.md#collect-output).

## Gráfico a partir de uma tabela do Excel ou do Calc {#workflow-chart}

Você tem números no Microsoft Excel ou no LibreOffice Calc, por exemplo o faturamento por trimestre, e quer transformá-los em um gráfico para um relatório ou um cartaz.

1. **Preparar a tabela:** escreva na primeira linha os nomes das séries (por exemplo "2025", "2026") e na primeira coluna as categorias (por exemplo "T1" a "T4"). As células contêm apenas números, sem unidade como "CHF".
2. **Copiar:** no Excel ou no Calc, selecione a tabela inteira, incluindo a primeira linha e a primeira coluna, e copie-a (`Ctrl+C`).
3. **Abrir a caixa de diálogo:** no TANGENTA, escolha **Inserir > Gráfico > Gráfico …**. Na perspectiva "Simples", insira um tipo na aba **Elementos**, em **Gráficos**, e depois clique em **Editar dados …** na barra contextual.
4. **Escolher o tipo:** clique no tipo em cima, por exemplo **Gráfico de colunas**.
5. **Colar:** clique na tabela da caixa de diálogo e pressione `Ctrl+V` (ou o botão **Usar a tabela da área de transferência (Excel, LibreOffice Calc)**). A visualização mostra o gráfico imediatamente. Abaixo da tabela aparece quantas categorias e séries foram reconhecidas. Células vermelhas não contêm número.
6. **Em vez de copiar, ler o arquivo:** **Importar tabela (CSV, Excel, Calc) …** lê diretamente um arquivo `.xlsx`, `.ods` ou `.csv`.
7. **Formatar:** na guia **Aparência**, digite o **Título:**, escolha a **Legenda:** e ative **Mostrar valores**; em **Unidade:**, escolha, por exemplo, CHF ou %. Na guia **Cores e fonte**, escolha a **Paleta:**; se houver um pacote de CI vinculado, as cores da marca aparecem ali.
8. **Inserir:** clique em **Inserir** (ou **OK**). Mova e dimensione o gráfico como qualquer objeto.

> **Atenção:** O gráfico copia os números; ele não fica vinculado ao arquivo do Excel ou do Calc. Se os números mudarem, clique duas vezes no gráfico e cole a tabela novamente.

> **Atenção:** Os gráficos de pizza e de rosca mostram apenas a primeira série. Para comparar vários anos, use colunas ou barras.

> **Dica:** Se o documento também tiver de abrir em uma versão mais antiga do TANGENTA (até a 0.95) ou se você quiser formatar colunas individuais livremente, converta no final o gráfico em formas e textos com **Organizar > Converter em curvas** (`Ctrl+Q`).

Saiba mais: [Gráficos](04-objekte.md#charts), [Dados do gráfico](04-objekte.md#dlg-chart).

## Outros procedimentos {#workflow-more}

- **Criar uma fatura QR:** como criar uma fatura com parte de pagamento QR suíça e vinculá-la a uma tabela está descrito em [Fatura QR suíça](07-effekte.md#dlg-qrbill).
- **Identidade visual e projetos:** como criar as cores, as fontes e os logotipos de uma empresa como identidade visual (CI) e usá-los em documentos está descrito no capítulo [Projetos de CI](17-ci-projekte.md).

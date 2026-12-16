# CI e projetos

Um CI (Corporate Identity, identidade visual) define a aparência dos impressos de um cliente: cores da marca, fontes, estilos de parágrafo, logotipos, textos fixos e o formato de página. O TANGENTA guarda o CI em um arquivo próprio, o **pacote de CI**, e vincula documentos a ele. Os projetos reúnem os documentos de um trabalho em uma pasta com CI próprio.

## Do que se trata {#ci-overview}

Imagine o CI como um livro de regras que o departamento gráfico (em empresas maiores, o departamento "Intake") cria e mantém uma vez. Quem depois cria um folheto, um cartão de visita ou um anúncio vincula o seu documento a esse livro de regras. O TANGENTA adota dele os estilos e as cores e cuida para que as regras sejam respeitadas.

- **Pacote de CI** (extensão **.vci**): um arquivo com cores, estilos de parágrafo e de caractere, fontes permitidas, logotipos, variáveis de texto (por exemplo, um expediente), formato de página com mancha gráfica e grade, opcionalmente uma página mestre e referências a modelos. Cada elemento tem um nome ou uma função, por exemplo a cor "Vermelho da marca", o estilo de parágrafo "Título" ou o logotipo "Logotipo principal colorido".
- **Três níveis**: Cliente → Projeto → Publicação. O CI do cliente vale para tudo; um CI do projeto complementa ou altera elementos individuais para uma campanha; uma publicação (por exemplo, o cartão de visita) pode divergir mais uma vez.
- **Bloqueios**: um elemento bloqueado não pode ser alterado nem em um nível inferior nem no documento.
- **Vinculado em vez de copiado**: o documento memoriza com qual pacote e em qual versão está trabalhando. Se a Intake alterar o CI, o TANGENTA pergunta na próxima abertura: "CI atualizado – aplicar?".
- O próprio documento guarda o estado adotado: ele continua utilizável mesmo sem acesso ao pacote, e os bloqueios continuam valendo.

## Níveis e cascata {#ci-cascade}

Cada pacote de CI pertence a um nível e faz referência ao seu CI superior. Para um documento, o TANGENTA combina os níveis de cima para baixo:

| Caso | Resultado |
|---|---|
| Um nível inferior tem um elemento que não existe acima | O elemento é acrescentado (complementar). |
| Um nível inferior tem um elemento de mesmo nome e do mesmo tipo | Ele substitui o de cima (redefinir). |
| O elemento de cima está bloqueado | Ele permanece como está. A divergência abaixo não vale; o Editor de CI a mostra em vermelho com "bloqueado em … – não é aplicado". |
| Um nível proíbe cores ou fontes fora do CI | A proibição vale também para todos os níveis abaixo. |

Cada elemento indica a sua **Origem**, por exemplo "Cliente Torrefação Talwind, bloqueado" ou "Projeto Campanha de outono (redefine Cliente)". O formato de página que um documento recebe é o do nível mais baixo.

O TANGENTA procura o CI superior primeiro no local salvo (relativo ao pacote), depois na pasta global de CI pelo nome do arquivo e, por último, pelo identificador do pacote. Se ele estiver faltando, ou se dois pacotes fizerem referência um ao outro em círculo, o TANGENTA informa isso em vez de usar um CI pela metade.

## Bloqueios e regras {#ci-rules}

Os elementos bloqueados aparecem no documento marcados com um **cadeado** e não podem ser alterados nem excluídos:

- Na janela de encaixe **Estilos**, **Redefinir**, **Renomear …** e **Excluir** ficam acinzentados, e a dica de ferramenta indica o motivo: "Bloqueado pelo CI “Nome”". **Editar …** abre o estilo somente para visualização.
- Na **paleta do documento**, as cores bloqueadas levam um pequeno cadeado; **Editar cor …** e **Remover da paleta** ficam acinzentados.
- Na **barra de propriedades** (sem seleção), o tamanho do papel, a largura, a altura e os botões Retrato e Paisagem ficam acinzentados quando o CI bloqueia o formato de página.

O que mesmo assim for tentado (por exemplo, por um script) é recusado pelo TANGENTA e informado na barra de status.

Cada CI define no Editor de CI se **cores fora do CI** e **fontes fora do CI** são permitidas. Se estiverem proibidas:

- a escolha de cor passa a oferecer só as cores do CI (uma pequena janela com as amostras de cor e os nomes delas),
- o TANGENTA recusa cores fora do CI vindas da paleta de cores,
- a lista de fontes mostra só as fontes do CI e as fontes dos estilos dele.

O que entra no documento por outro caminho (colado, importado) é encontrado pela [verificação de CI](#dlg-ci-check).

### Textos e objetos novos no documento com CI {#ci-defaults}

Em um documento com CI, o que é novo já começa no CI:

- **Texto novo** (ferramenta Texto, número de página, texto colado) recebe o **estilo base** do CI: fonte, tamanho e cor desse estilo de parágrafo, e o parágrafo fica vinculado ao estilo. O CI define no Editor de CI qual é esse estilo de parágrafo (**Estilo base para texto novo**); sem essa indicação, o TANGENTA usa o estilo "Grundtext", "Standard", "Fliesstext" ou "Text" (nomes de estilo usuais em alemão para o texto corrido) e, se não houver nenhum, o primeiro estilo de parágrafo do CI.
- Se o CI proibir cores fora do CI, as **formas novas** não recebem preenchimento fora do CI e ganham um contorno na cor mais escura do CI em vez de preto; o texto novo sem cor própria do estilo também usa essa cor.

### Cores como referência {#ci-color-links}

Um estilo de parágrafo ou um logotipo do CI pode ter a sua cor como **referência** a uma cor do CI, por exemplo "Título" em "Vermelho Talwind". Se a Intake alterar a cor "Vermelho Talwind", depois que a atualização for aplicada acompanham o estilo de título, todos os textos com esse estilo e cada logotipo do documento, inclusive os já colocados. As referências surgem assim:

- **Copiar do documento atual …** transforma em referências as cores que correspondem a um estilo de cor do documento (em estilos, logotipos e na página mestre).
- Um logotipo **a partir da seleção no documento** faz referência às cores do CI cujo valor ele contém.
- Na caixa de diálogo Estilo, o menu do botão **Cor do texto** oferece os estilos de cor ("Estilo de cor “Nome”"); uma cor que corresponda exatamente a um estilo de cor também vira referência. A descrição embaixo mostra então "Cor “Nome” (#valor)".

O mesmo vale no próprio documento: se um estilo de cor mudar, acompanham todos os estilos e textos que fazem referência a ele. Se, ao escrever, você mudar à mão a cor de um texto desses, passa a valer ali o novo valor, e não há mais referência.

### Escolha de cor com as cores do CI {#dlg-ci-colors}

Se o CI proibir cores fora do CI, toda escolha de cor (preenchimento, contorno, cor do texto …) abre, em vez da caixa de diálogo de cores habitual, uma pequena janela. No alto aparece "O CI “Nome” só permite as próprias cores." e, abaixo, para cada cor do CI, um botão com a amostra de cor, o nome e o valor da cor (por exemplo, "Vermelho da marca  #c8102e"). A cor atual aparece pressionada quando pertence ao CI. Clique em uma cor e confirme com **OK**; sem uma cor escolhida, a janela continua aberta. **Cancelar** deixa tudo como estava.

## O Editor de CI {#dlg-ci-editor}

**Layout > CI > Editor de CI …** (também **Editor de CI …** na janela de encaixe Projeto/CI) abre o editor com o qual os designers ou a Intake criam e mantêm pacotes de CI. No alto ficam os comandos:

| Comando | Efeito |
|---|---|
| **Novo** | CI vazio do nível Cliente |
| **Abrir …** | abre um pacote de CI (.vci) |
| **Salvar**, **Salvar como …** | salva o pacote; cada salvamento aumenta a **Versão** em um |
| **Copiar do documento atual …** | traz para o CI as cores (estilos de cor e paleta do documento), os estilos de parágrafo e de caractere, as fontes dos estilos, o formato de página com mancha gráfica e grade, a página mestre e a seleção como logotipo; elementos com o mesmo nome são substituídos |
| **Salvar assinado …** | assina com a chave privada e salva (veja [Assinar](#ci-signing)) |
| **Gerar par de chaves …** | cria uma nova chave para a Intake |

Abaixo, um cabeçalho mostra o nome, o nível (campo colorido), a versão, o estado da assinatura e o CI superior.

**Aba Geral**: Nome, Nível (Cliente, Projeto, Publicação), Descrição e Identificador; **CI superior** com **Escolher …** e **Nenhum CI superior**; as regras **Cores fora do CI permitidas** e **Fontes fora do CI permitidas** e o **Estilo base para texto novo** (veja [Textos e objetos novos](#ci-defaults)); a assinatura e as **Chaves confiáveis para os níveis abaixo**.

**Abas Cores, Estilos, Fontes, Logotipos, Variáveis de texto e Página**: à esquerda, a lista com **Nome**, **Valor**, **Origem** e **Bloqueio**; à direita, uma visualização (amostra de cor, amostra da fonte, logotipo, página com mancha gráfica). Os elementos próprios aparecem em preto; os herdados, em cinza com a sua origem.

- **Novo …** cria um elemento. As cores recebem um nome e uma cor, os estilos abrem a caixa de diálogo de estilo habitual, as fontes recebem uma função (por exemplo, "Fonte da marca") e uma família. Um logotipo é criado **a partir da seleção no documento** ou **a partir de um arquivo de imagem**; na aba Página, você escolhe entre **Página e mancha gráfica**, **Página mestre** (do documento atual) e **Modelo** (um arquivo .vte).
- **Editar …** (ou clique duplo) altera um elemento próprio.
- **Redefinir** traz um elemento herdado para este CI, para que você possa alterá-lo aqui. Em um elemento bloqueado acima, o botão fica acinzentado.
- **Remover** exclui um elemento próprio; um herdado volta a aparecer com a sua origem.
- A marca na coluna **Bloqueio** bloqueia um elemento para todos os níveis abaixo e para os documentos.

Na aba **Página**, todas as medidas são em milímetros; 0 significa "não definido". No documento, as margens viram linhas-guia (mancha gráfica), assim como as colunas com o espaço entre colunas; a grade de linha de base e a grade do documento são configuradas pelo TANGENTA nas opções do documento.

### Fonte de CI {#dlg-ci-font}

**Novo …** ou **Editar …** na aba **Fontes** do Editor de CI:

| Campo | Efeito |
|---|---|
| **Função:** | o que a fonte representa, por exemplo "Fonte da marca" ou "Destaque"; vazio = o nome da fonte |
| **Fonte:** | a família de fontes (lista com pesquisa, como na barra de propriedades) |

Sem uma fonte escolhida, **OK** não cria nada.

### Variável de texto {#dlg-ci-variable}

**Novo …** ou **Editar …** na aba **Variáveis de texto**: um texto fixo que todos os documentos do CI usam igualmente.

| Campo | Efeito |
|---|---|
| **Nome:** | nome da variável, por exemplo "Expediente", "Remetente" ou "Slogan"; sem nome, **OK** não cria nada |
| **Texto:** | o texto, também em várias linhas |

### Página e mancha gráfica {#dlg-ci-page}

**Novo …** na aba **Página** com a opção **Página e mancha gráfica** (ou **Editar …** de uma página desse tipo). Todas as medidas em mm; 0 significa "não definido".

| Campo | Efeito |
|---|---|
| **Nome:** | nome do formato de página, por exemplo "Carta A4" |
| **Largura:**, **Altura:** | tamanho da página (no mínimo 1 mm) |
| **Margem superior:**, **Margem inferior:** | mancha gráfica em cima e embaixo |
| **Margem interna (esquerda):**, **Margem externa (direita):** | mancha gráfica à esquerda (interna) e à direita (externa) |
| **Colunas:** | número de colunas na mancha gráfica (1 a 12) |
| **Espaço entre colunas:** | espaço entre as colunas |
| **Grade de linha de base:** | distância entre as linhas de base |
| **Primeira linha de base:** | onde fica a primeira linha de base |
| **Grade do documento:** | espaçamento da grade do documento |

No documento, as margens e as colunas viram linhas-guia (mancha gráfica).

### Copiar do documento atual {#dlg-ci-take-over}

**Copiar do documento atual …** na barra do Editor de CI traz para o CI elementos do documento que está aberto no momento. Elementos com o mesmo nome são substituídos. Os números entre parênteses indicam quanto o documento contém.

| Campo | Efeito | Padrão |
|---|---|---|
| **Cores (estilos de cor e paleta do documento, n)** | todos os estilos de cor e as cores da paleta do documento | ativado, se houver |
| **Estilos de parágrafo e de caractere (n)** | todos os estilos de parágrafo e de caractere | ativado, se houver |
| **Fontes dos estilos** | as fontes que esses estilos usam, como fontes de CI | como os estilos |
| **Formato de página, mancha gráfica e grade** | formato de página, mancha gráfica e grade do documento | ativado |
| **Página mestre** | os objetos da página mestre | desativado |
| **Seleção como logotipo (n objetos)** e nome (padrão "Logotipo principal") | os objetos selecionados como logotipo; só quando há algo selecionado | desativado |

**Aplicar** traz tudo o que está marcado de uma só vez. As cores em estilos, logotipos e na página mestre que correspondem a um estilo de cor do documento entram no CI como [referência](#ci-color-links) e, assim, acompanham toda alteração posterior da cor.

## Assinar {#ci-signing}

Os bloqueios protegem contra descuidos. Contra a intenção, só a **assinatura** protege: a Intake assina o pacote com uma chave privada, e o TANGENTA recusa todo pacote assinado que tenha sido alterado depois, seja uma cor, um estilo ou um logotipo.

1. **Gerar par de chaves …**: digite um nome para a assinatura (por exemplo, "Intake Exemplo Ltda.") e salve a **chave privada** como arquivo (.vcikey). Esse arquivo fica com a Intake; ele nunca vai para o pacote de CI nem para uma unidade de rede acessível a todos. Em seguida, a **chave pública** fica na área de transferência, junto com a sua impressão digital.
2. A Intake entrega a chave pública à TI. A TI a registra como `TrustedCiKeys` (veja [Pasta global de CI](#ci-global-folder)).
3. Use **Salvar assinado …** e escolha o arquivo da chave. Na aba Geral aparece então "Assinado por … em …" com a impressão digital e a indicação de se a chave é conhecida.

Se uma agência puder manter o CI do projeto por conta própria, a Intake registra a chave pública dela no CI do cliente, em **Chaves confiáveis para os níveis abaixo**. Os pacotes abaixo assinados com essa chave passam então a ser considerados confiáveis.

| Pacote | sem política | com `RequireSignedCi = 1` |
|---|---|---|
| não assinado | permitido | recusado |
| assinado, chave conhecida | permitido | permitido |
| assinado, chave desconhecida | permitido ("chave desconhecida") | recusado |
| assinado e alterado depois | **recusado** | **recusado** |

Quem altera um pacote assinado e o salva sem a chave remove com isso a assinatura.

## Pasta global de CI para a TI {#ci-global-folder}

O ideal é que os CIs dos clientes fiquem em um local central, por exemplo em uma unidade de rede na qual só a Intake possa gravar. O TANGENTA procura ali ao vincular e ao criar projetos e encontra ali também CIs superiores cujo caminho salvo não esteja mais correto. A pasta é definida em **Ferramentas > Opções … > Global > Modelos**, na seção **Pacotes de CI para todos os usuários (global)**; vazio significa a pasta `CI` ao lado da pasta global de modelos, no Windows `C:\ProgramData\Tangenta\CI`.

A TI pode definir a pasta e as regras de assinatura nos mesmos lugares que a [pasta de modelos](12-dateien.md#template-folders):

| Chave | Valor | Significado |
|---|---|---|
| `GlobalCiFolder` | texto | pasta global de CI |
| `GlobalCiFolderHasPriority` | `1` | a pasta vale sempre; o campo nas opções fica bloqueado |
| `TrustedCiKeys` | texto | chaves públicas da Intake, separadas por vírgula, ponto e vírgula ou espaço |
| `RequireSignedCi` | `1` | só pacotes assinados com chave conhecida |

- **Windows**: em `HKLM\Software\TANGENTA` (política de grupo ou arquivo .reg); `GlobalCiFolderHasPriority` e `RequireSignedCi` como DWORD.
- **Linux**: em `/etc/tangenta/tangenta.ini`, na seção `[Ci]`; se houver uma pasta registrada ali, ela vale como obrigatória sem mais nenhuma indicação.
- **macOS**: no perfil ou em `ch.tangenta.Tangenta.plist`, chaves no nível superior.

```ini
# /etc/tangenta/tangenta.ini
[Ci]
GlobalCiFolder=/srv/company/ci
TrustedCiKeys=Base64-key-from-Intake
RequireSignedCi=1
```

## Projetos {#ci-projects}

Um projeto é uma pasta com o arquivo `project.json`, um CI próprio e as subpastas **Dokumente** (documentos), **Bilder** (imagens) e **Ausgabe** (saída); esses nomes de pasta são sempre os mesmos, em qualquer idioma:

```
Campanha de outono 2027/
  project.json
  CI/Campanha de outono 2027.vci    CI do projeto (herda do CI do cliente)
  Dokumente/
  Bilder/
  Ausgabe/
```

### Novo projeto {#dlg-new-project}

**Arquivo > Novo projeto …** pede o **Nome**, o **Local** (padrão: "TANGENTA-Projekte" em Documentos) e o **CI do cliente** (da pasta global de CI, "Outro arquivo …" ou "(sem CI do cliente)"). **Criar** cria a pasta com tudo o que há dentro e um CI do projeto vazio, que herda tudo do CI do cliente. **Arquivo > Abrir projeto …** abre um projeto existente pelo seu `project.json`.

Enquanto um projeto estiver aberto:

- todo **documento novo** recebe o CI do projeto, inclusive um documento novo **a partir de um modelo**;
- **Salvar como** sugere a pasta **Dokumente** do projeto;
- a janela de encaixe Projeto/CI mostra os documentos do projeto.

**Arquivo > Compartilhar como PDF …**, **Arquivo > Exportar …** e **Arquivo > Publicar na web: HTML …** sugerem, para um documento na pasta do projeto, a pasta **Ausgabe** (saídas) do projeto com o nome do documento (por exemplo, "Folheto outono.pdf"), mesmo que o projeto não esteja aberto no momento.

### Janela de encaixe Projeto/CI {#docker-project-ci}

**Janela > Janelas de encaixe > Projeto/CI** (ou **Layout > CI > Janela de encaixe Projeto/CI**):

- No alto, o projeto aberto com os botões **Novo projeto …**, **Abrir projeto …** e **Fechar projeto**; abaixo, os documentos (um clique duplo abre), **Novo documento** e **Pasta** (abre a pasta do projeto no gerenciador de arquivos).
- Abaixo, o CI do documento ativo com nome, nível, versão e a cadeia ("Torrefação Talwind → Campanha de outono 2027"), com **Vincular …**, **Editor de CI …** e **Verificar …**. Se o documento ainda não estiver vinculado, aparece ali o CI do projeto.
- Os elementos ordenados por tipo, cada um com visualização, **Origem** e cadeado.

Um clique duplo usa um elemento: uma **cor** preenche a seleção, um **estilo** é aplicado, uma **fonte** é aplicada ao texto selecionado, uma **variável de texto** é inserida no cursor (para isso, clique no texto com a ferramenta Texto), um **logotipo** é colocado no centro da página e um **modelo** é aberto como documento novo. Logotipos e cores também podem ser arrastados para a área de desenho.

Um clique duplo em um **estilo de parágrafo ou de caractere** enquanto você escreve com a ferramenta Texto vale para o parágrafo em que está o cursor ou para os caracteres selecionados; caso contrário, para os textos selecionados. As variáveis de texto e os campos do parágrafo continuam sendo variáveis. Depois de cada clique duplo, a área de desenho fica pronta de novo: você continua escrevendo direto.

Uma variável de texto do CI continua sendo uma variável no texto: se a Intake alterar o expediente, ele muda em todos os documentos depois que a atualização for aplicada. Durante a edição do texto, aparece ali o nome dela entre sinais angulares, por exemplo "‹Expediente›"; a verificação ortográfica não verifica esses marcadores.

## Vincular um documento a um CI {#dlg-ci-link}

Sem projeto, você mesmo vincula um documento: **Layout > CI > Vincular CI …** mostra os pacotes da pasta global de CI com nível, versão e local; **Outro arquivo …** escolhe um pacote em outro lugar. Abaixo da lista aparece a cadeia do pacote escolhido, com o número de elementos e de elementos bloqueados. **Vincular** adota o CI em um único passo de desfazer:

- Os estilos de parágrafo, de caractere e de cor do CI substituem os estilos de mesmo nome do documento; os textos com esses estilos acompanham.
- As cores do CI ficam no início da paleta do documento.
- O formato de página vale para todas as páginas; as margens e as colunas viram linhas-guia, e a grade de linha de base é configurada.
- Uma página mestre do CI vai como camada "CI: …" para a posição mais baixa da página mestre (bloqueada, se o elemento estiver bloqueado no CI).

A referência ao pacote é salva relativa ao documento; assim, ela continua válida quando você move a pasta do projeto inteira. **Layout > CI > Desvincular CI** separa o documento do CI: os estilos e as cores permanecem como próprios, e os bloqueios e as atualizações deixam de valer.

## Atualizar CI {#ci-update}

Ao abrir um documento vinculado, o TANGENTA lê novamente o pacote (e os seus CIs superiores). Se houver um estado mais recente, aparece acima da área de desenho a barra **CI atualizado – aplicar?**. Ela indica o CI da cadeia que foi alterado, com as suas versões, por exemplo "Torrefação Talwind (Cliente), versão 1 → 2", mesmo que o documento esteja vinculado ao CI do projeto, e o número de alterações:

- **Aplicar** atualiza os estilos, as cores e o formato de página para o novo estado (um passo de desfazer). Uma cor de CI que não existe mais dessa forma (por exemplo, o antigo Vermelho Talwind) desaparece das cores próprias da paleta do documento; se um objeto ainda a usa, ela aparece entre as cores usadas.
- **Alterações …** mostra a visão geral: cada alteração como **Novo**, **Alterado** ou **Removido**, com o valor antes e depois.
- **Mais tarde** oculta a barra; o documento mantém o seu estado. **Layout > CI > Atualizar CI** pergunta novamente a qualquer momento.

### Visão geral das alterações {#dlg-ci-update}

**Alterações …** na barra abre a janela **CI atualizado**. No alto aparece "Alterado:" com cada CI alterado da cadeia e as suas versões (por exemplo, "Torrefação Talwind (Cliente), versão 1 → 2"); abaixo, o CI ao qual o documento está vinculado e o número de alterações. A lista mostra para cada alteração:

| Coluna | Conteúdo |
|---|---|
| **Alteração** | **Novo**, **Alterado** ou **Removido** |
| **Elemento** | qual cor, qual estilo, qual fonte ou qual formato de página |
| **Antes**, **Depois** | o valor anterior e o novo |

**Aplicar** atualiza os estilos, as cores e o formato de página do documento para o novo estado (um passo de desfazer); **Mais tarde** fecha a janela sem alterar nada.

Se o pacote estiver faltando ou se o TANGENTA o recusar (alterado, chave desconhecida), a barra informa isso, e o documento continua trabalhando com o estado salvo. Um elemento que foi removido do CI permanece no documento como estilo próprio.

## Verificação de CI {#dlg-ci-check}

**Layout > CI > Verificação de CI …** (ou **Verificar …** na janela de encaixe) lista todas as cores e fontes do documento que o CI proíbe: cores de preenchimento, cores de contorno, cores de texto e fontes, cada uma com página e objeto ("Texto", "Curva", "Retângulo" ou o nome do objeto). A janela fica aberta ao lado do documento: **Ir para** (ou clique duplo) muda para a página e seleciona o objeto, você o corrige e clica em **Verificar novamente**. O TANGENTA não verifica imagens; as cores delas fazem parte da imagem.

Só é informado o que está visível. O preenchimento de um texto cujos caracteres têm todos uma cor própria, um texto vazio ou um contorno de largura 0 não aparecem na lista.

Antes de **Arquivo > Compartilhar como PDF …**, o TANGENTA verifica automaticamente. Se houver violações, a mesma lista aparece como aviso: **Exportar mesmo assim** grava o PDF, **Fechar** cancela. **Ir para** também cancela a exportação e seleciona o objeto ("Exportação cancelada" na barra de status); depois de corrigir, exporte novamente.

## Passo a passo {#ci-howto}

### Quando quero disponibilizar o CI da empresa a todos os funcionários, procedo assim {#ci-howto-company}

1. Abra um documento-modelo com as cores da marca (como estilos de cor), os estilos de parágrafo, o logotipo e o formato de página, e selecione o logotipo.
2. **Layout > CI > Editor de CI …**, **Copiar do documento atual …**, marque tudo, **Seleção como logotipo** com o nome "Logotipo principal colorido", **Aplicar**.
3. Na aba **Geral**, preencha o nome e o nível **Cliente**; se necessário, desative **Cores fora do CI permitidas** e **Fontes fora do CI permitidas**.
4. Nas abas, bloqueie os elementos obrigatórios (logotipo, cores da marca, estilo de título, expediente) com a marca **Bloqueio**.
5. **Gerar par de chaves …** (só uma vez) e depois **Salvar assinado …** na pasta global de CI, por exemplo `\\server\ci\Exemplo Ltda.vci`.
6. A TI registra `GlobalCiFolder`, `GlobalCiFolderHasPriority = 1`, `TrustedCiKeys` (a chave pública do passo 5) e, se desejado, `RequireSignedCi = 1` (veja [Pasta global de CI](#ci-global-folder)).

### Quando quero criar um projeto com o CI do cliente, procedo assim {#ci-howto-project}

1. **Arquivo > Novo projeto …**, digite o nome (por exemplo, "Campanha de outono 2027") e o local, escolha em **CI do cliente** o pacote do cliente, **Criar**.
2. A janela de encaixe **Projeto/CI** abre com o projeto.
3. **Novo documento** na janela de encaixe (ou **Arquivo > Novo**): o documento recebe imediatamente os estilos, as cores e o formato de página do cliente.
4. Salvar: o TANGENTA sugere a pasta **Dokumente** do projeto.

### Quando uma publicação deve divergir do CI, procedo assim {#ci-howto-publication}

1. **Layout > CI > Editor de CI …**, **Novo**; na aba **Geral**, o nome (por exemplo, "Cartão de visita") e, em **CI superior** > **Escolher …**, o CI do projeto na pasta `CI` do projeto. O nível passa a ser **Publicação**.
2. Na aba **Página**, **Novo …** > **Página e mancha gráfica …** com 85 × 55 mm; altere um elemento herdado com **Redefinir** ou acrescente um novo com **Novo …**. Os elementos bloqueados do cliente não podem ser redefinidos.
3. **Salvar como …** na pasta `CI` do projeto.
4. No documento, **Layout > CI > Vincular CI …**, **Outro arquivo …**, escolha o novo pacote, **Vincular**.

Se o projeto como um todo tiver de divergir (por exemplo, uma cor de outono em vez da cor de destaque), clique em **Editor de CI …** na janela de encaixe: ele abre o CI ao qual o documento está vinculado ou o CI do projeto. Ali você redefine a cor de destaque e salva.

### Quando quero alterar o CI e atualizar os documentos, procedo assim {#ci-howto-update}

1. **Layout > CI > Editor de CI …**, **Abrir …** o pacote, altere, acrescente ou remova elementos.
2. **Salvar** ou **Salvar assinado …**: a versão aumenta em um.
3. Todo documento que usa o CI mostra na próxima abertura **CI atualizado – aplicar?**. Com **Alterações …**, você vê o que é novo, foi alterado ou removido; **Aplicar** atualiza o documento.
4. Depois, use **Layout > CI > Verificação de CI …** para ver se ainda há no documento cores ou fontes que o CI não permite mais.

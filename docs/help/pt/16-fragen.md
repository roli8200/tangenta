# Perguntas frequentes

Aqui você encontra respostas para perguntas comuns e ajuda quando algo não funciona como esperado.

## Instalação e inicialização

### O Windows informa "O Windows protegeu o computador"

Os pacotes de instalação do TANGENTA ainda não são assinados. Por isso, o Windows SmartScreen mostra um aviso na primeira vez que você executa o instalador.

1. Na mensagem, clique em **Mais informações**.
2. Clique em **Executar assim mesmo**.

Baixe o TANGENTA somente de https://tangenta.ch ou da página do projeto no GitHub. Você pode usar o arquivo `SHA256SUMS-<version>.txt` para verificar se o arquivo baixado não foi alterado.

### O macOS não abre o TANGENTA

A versão para Mac ainda não foi autenticada (notarizada) pela Apple. Por isso, o macOS recusa a primeira inicialização.

1. Abra **Ajustes do Sistema > Privacidade e Segurança**.
2. Role para baixo e clique em **Abrir Mesmo Assim** ao lado do aviso sobre o TANGENTA.

Como alternativa, remova o sinalizador de quarentena no Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Depois disso, o TANGENTA inicia normalmente. A instalação está descrita no capítulo [Primeiros passos](01-erste-schritte.md).

### A interface aparece no idioma errado

O TANGENTA segue o idioma do seu sistema; se não suportar esse idioma, ele aparece em inglês. Escolha o idioma em **Exibir > Idioma** (em alemão: Ansicht > Sprache). A alteração passa a valer na próxima vez que você iniciar o programa. Veja [Personalização](13-anpassen.md).

### Ícones e barras estão pequenos ou grandes demais

Defina outro nível em **Exibir > Tamanho da interface** (70% a 200%) ou escolha "Ajustar ao tamanho da tela". A alteração passa a valer após reiniciar.

### Como fico sabendo de novas versões?

**Ajuda > Procurar nova versão …** consulta o GitHub (`api.github.com`) sobre a versão mais recente. Se a opção "Procurar novas versões ao iniciar" em **Ferramentas > Opções > Área de trabalho > Geral** estiver ativada, o TANGENTA verifica isso a cada inicialização. Só a versão do programa é enviada; como em qualquer acesso, o GitHub vê o seu endereço IP. Se o TANGENTA procura por conta própria, você escolhe no setup; sem essa escolha, o TANGENTA pergunta uma vez após a primeira inicialização (veja [Novas versões](01-erste-schritte.md#setup-updatecheck)). **Ajuda > Sobre o TANGENTA …** mostra a versão instalada.

### Como altero depois as fontes, os modelos ou os modelos de IA? (Windows)

Abra **Configurações > Aplicativos > TANGENTA > Modificar** e escolha **Alterar** no setup. As abas **Modelos IA**, **Fontes** e **Modelos** mostram o que está instalado; marque ou desmarque as caixas e clique em **Aplicar**. Se o setup não tiver guardado uma cópia de si mesmo, ele pede o setup da versão instalada ou o baixa. Veja [Alterar, reparar ou remover depois](01-erste-schritte.md#setup-maintenance).

## IA

### O campo de acesso à IA está acinzentado

Isso se refere ao diálogo **Bitmaps > Otimizar imagem com IA …**. A seleção de acesso e o botão de solicitação estão acinzentados, e abaixo deles aparece "Ainda não há um acesso de IA adequado."

Causa: você configurou apenas o acesso "Claude (assinatura via Claude Code)". Esse acesso funciona com o Assistente de IA, mas não consegue transmitir imagens. A edição de imagens exige um acesso com chave de API própria:

- Para "A IA edita a imagem", um acesso à OpenAI ou ao Google Gemini.
- Para "A IA sugere valores para os controles", qualquer acesso com chave de API (por exemplo Claude, OpenAI, Gemini ou Ollama).

Para configurar um:

1. No diálogo, clique em **Configurar …**. Isso abre **Ferramentas > Opções > Global > IA**.
2. Clique em **Novo …**, escolha o provedor e digite sua chave de API.
3. Verifique o acesso com **Testar** e feche as opções com OK.

O provedor cobra de acordo com o uso. Os detalhes estão nos capítulos [Assistente de IA](09-ki.md#dlg-ai-accounts) e [Bitmaps](08-bitmaps.md#dlg-ai-image).

> **Dica:** O recorte local no **Assistente de recorte** (**Recortar com IA**, "Local, com precisão de pixel (offline)") não exige acesso à IA.

### O Assistente de IA informa que o Claude Code não está instalado ou não está conectado

O acesso "Claude (assinatura via Claude Code)" usa o programa Claude Code com a sua assinatura do Claude (Pro ou Max).

1. Instale o Claude Code (claude.com/claude-code).
2. Abra **Ferramentas > Opções > Global > IA**, selecione o acesso e clique em **Entrar**. O login acontece em uma janela separada e no navegador.
3. Em seguida, clique em **Testar**.

Se o TANGENTA não encontrar o Claude Code, informe o caminho no campo "Caminho para o Claude Code:". Se o campo estiver vazio, o TANGENTA procura por conta própria (PATH, npm, `~/.local/bin`).

[Vídeo: Configurando e usando a IA no TANGENTA – logotipo, texto e foto sob pedido](https://www.youtube.com/watch?v=38FLp_RBsBg)

### Posso desfazer o que a IA alterou?

Sim. Um único `Ctrl+Z` desfaz tudo o que o Assistente de IA altera em uma resposta. Se você não quiser que ele faça alterações, desmarque a caixa de seleção "pode editar" na janela de IA. O padrão para isso fica em **Ferramentas > Opções > Global > IA**: "A IA pode alterar o documento (padrão na janela de IA)".

## Imagens

### O recorte local informa "O ONNX Runtime não foi encontrado"

O recorte local exige a biblioteca ONNX Runtime (versão 1.16 ou posterior). A partir da versão 0.93, ela está incluída nos pacotes para Windows, Linux (.deb e Flatpak) e Macs com Apple silicon. Se mesmo assim ela estiver faltando, o TANGENTA informa: "O ONNX Runtime não foi encontrado." Isso afeta:

- **Macs com processador Intel**: o pacote oficial do ONNX Runtime não inclui uma compilação para eles. Instale o ONNX Runtime você mesmo, por exemplo via Homebrew, para que `libonnxruntime.dylib` possa ser encontrada.
- **Versões compiladas por você**: instale o ONNX Runtime pelo seu gerenciador de pacotes, para que `libonnxruntime.so.1` possa ser encontrada.
- **Outro local**: defina a variável de ambiente `VEK_ONNXRUNTIME` com o caminho completo da biblioteca antes de iniciar o TANGENTA.

O Assistente de recorte e a edição de imagens com IA também funcionam sem o ONNX Runtime.

Na primeira vez que você usa o recorte local, o TANGENTA também baixa uma única vez o modelo de recorte (cerca de 224 MB) e pergunta antes. Veja [Bitmaps](08-bitmaps.md#dlg-cutout).

### Arquivos EPS ou PostScript não podem ser abertos

Para arquivos EPS, PS e arquivos AI mais antigos, o TANGENTA usa o programa Ghostscript. Ele está incluído nos pacotes para Windows. No Linux e no macOS, instale o Ghostscript você mesmo, por exemplo com `sudo apt install ghostscript` ou via Homebrew. Se o TANGENTA informar "Não foi possível iniciar o Ghostscript.", ele está faltando ou não está no caminho de pesquisa.

### Remover o fundo ou aumentar a resolução demora muito

Esses modelos de IA calculam no seu computador. Em uma placa gráfica, eles são muitas vezes mais rápidos do que no processador. Verifique, em **Ferramentas > Opções > Global > IA**, o campo **Placa gráfica para os modelos de IA:**; **Automático** escolhe a placa gráfica dedicada com mais memória (veja [Placa gráfica para os modelos de IA](09-ki.md#ai-gpu)). Se a barra de status informar que um modelo continua calculando no processador, a memória da placa não basta para esse modelo. Em **Aumentar resolução com IA**, sem placa gráfica, escolha **Rápido**: é cerca de dez vezes mais rápido do que **Melhor qualidade (fotos)**.

### Uma captura de tela colada fica menor do que o esperado

O TANGENTA reduz imagens grandes da área de transferência ao tamanho da página ao colá-las. Depois, dimensione a imagem para o tamanho desejado. Veja [Área de transferência](02-oberflaeche.md#clipboard).

## Operação

### Uma tecla como Espaço ou as teclas de seta não funciona

Essas teclas só funcionam quando a área de desenho está em foco. Se o cursor estiver em um campo da barra de propriedades ou de uma janela de encaixe, a tecla pertence a esse campo. Clique uma vez na área de desenho e tente novamente.

Enquanto você digita texto, as teclas também pertencem à ferramenta Texto. Mude antes para a ferramenta Seleção.

### Faltam menus, ferramentas e janelas de encaixe

Você provavelmente está trabalhando na perspectiva "Simples". Ela mostra apenas menus curtos, a barra lateral e a barra contextual. Clique no botão **Simples** no canto superior direito, ao lado dos menus, e escolha **Avançado**, ou clique, em um menu, em **Todos os comandos: mudar para “Avançado”**. O seu documento continua como está. Os atalhos de teclado, aliás, funcionam nas duas perspectivas. Veja [Trabalhar na perspectiva Simples](21-einfach.md#simple-perspectives).

### Uma janela de encaixe desapareceu

Mostre-a novamente em **Janela > Janelas de encaixe**. Se várias janelas de encaixe estiverem empilhadas como guias, clique na guia vertical na borda direita.

### Um campo nas opções está acinzentado

Campos acinzentados pertencem a funções que o TANGENTA ainda não tem. A dica de ferramenta deles diz "Disponível em uma versão futura do TANGENTA".

### A janela principal não responde enquanto as opções estão abertas

Isso é intencional: enquanto **Ferramentas > Opções** está aberto, apenas as barras de ferramentas próprias continuam utilizáveis, para que você possa arrastar comandos para elas. Feche as opções com OK ou Cancelar.

### Quantas etapas posso desfazer?

150 por padrão. Você define o número em **Ferramentas > Opções > Área de trabalho > Geral**, no campo "Normal:".

## Arquivos e configurações

### Onde encontro meus backups automáticos?

O TANGENTA faz backup dos documentos alterados a cada 20 minutos como `AutoBackup_of_<name>.vek`, por padrão na pasta temporária do seu usuário. Ao salvar, ele também coloca a versão anterior ao lado do arquivo como `Backup_of_<file name>`. Você define as duas coisas em **Ferramentas > Opções > Área de trabalho > Salvar**.

### Onde o TANGENTA armazena suas configurações?

As configurações (opções, atalhos, barras de ferramentas próprias, posições das janelas, idioma, tamanho da interface, acesso à IA e chaves de API) são armazenadas por usuário:

| Sistema | Local |
|---|---|
| Windows | Registro do Windows em `HKEY_CURRENT_USER\Software\Tangenta\Tangenta` |
| macOS | `~/Library/Preferences/com.tangenta.Tangenta.plist` |
| Linux | `~/.config/Tangenta/Tangenta.conf` |
| Linux, Flatpak | `~/.var/app/ch.tangenta.Tangenta/config/Tangenta/Tangenta.conf` |

Outros arquivos ficam na pasta de dados do usuário: a pasta de scripts `Skripte`, o dicionário do usuário `benutzerwoerterbuch.txt`, os traços próprios para Mídia artística e o histórico do Assistente de IA.

| Sistema | Pasta de dados |
|---|---|
| Windows | `%APPDATA%\Tangenta\Tangenta` |
| macOS | `~/Library/Application Support/Tangenta/Tangenta` |
| Linux | `~/.local/share/Tangenta/Tangenta` |

O modelo de recorte é armazenado na pasta de dados local, na subpasta `models` (no Windows `%LOCALAPPDATA%\Tangenta\Tangenta\models`).

> **Atenção:** As chaves de API são armazenadas nessas configurações. Não compartilhe os arquivos de configuração.

### Como redefino o TANGENTA para os valores padrão?

Saia do TANGENTA e exclua a entrada do registro ou o arquivo de configurações mencionados acima. Na próxima inicialização, o TANGENTA começa com os valores padrão. Isso também exclui atalhos, barras de ferramentas e acessos à IA personalizados.

Redefinir apenas os atalhos é mais fácil: **Ferramentas > Opções > Área de trabalho > Personalização > Comandos**, guia Teclas de atalho, **Redefinir tudo**.

### Arquivos .vek não abrem com um clique duplo?

No Windows, você associa os tipos de arquivo em **Ferramentas > Opções > Global > Filtros > Associar**. Marcar "VEK (TANGENTA)" torna o TANGENTA o programa padrão para arquivos `.vek`. SVG, NEF e PNG aparecem no Explorer em "Abrir com", sem substituir o programa padrão existente. No macOS e no Linux, o pacote do aplicativo ou o arquivo desktop atribui os tipos de arquivo.

### O Explorer não mostra a visualização de arquivos .vek?

No Windows, o setup configura as miniaturas e o painel de visualização (no Explorer, `Alt+P`) para desenhos `.vek` e modelos `.vte`. Ambos mostram a imagem de visualização que o TANGENTA grava no arquivo ao salvar. Arquivos sem imagem de visualização, como os gerados por scripts, mostram no painel de visualização "Nenhuma visualização salva"; abra-os e salve-os uma vez com o TANGENTA.

### Quais opções de linha de comando existem?

`tangenta --help` mostra as opções sem abrir uma janela:

| Chamada | Efeito |
|---|---|
| `tangenta file …` | abre os arquivos (também links `tangenta:`) |
| `tangenta --mcp` ou `--mcp=PORT` | ativa a [interface MCP](09-ki.md#dlg-mcp) |
| `tangenta --template-refresh …` | ferramenta para modelos: recalcula a imagem de visualização e grava um relatório; sem janela |
| `tangenta --install-fonts`, `--remove-fonts`, `--apply-fonts` | instala ou remove fontes (para o setup) |

Uma opção desconhecida é informada pelo TANGENTA, que então se encerra, em vez de tratá-la como nome de arquivo.

### Posso abrir arquivos do CorelDRAW?

Sim. **Arquivo > Abrir …** lê arquivos CDR e CMX como curvas e texto editáveis. Veja [Arquivos](12-dateien.md#cdr).

## Mais ajuda

- Vídeos tutoriais: https://tangenta.ch/tutorials.html
- Relatar erros e fazer sugestões: **Ajuda > Enviar feedback …** (veja [Enviar feedback](00-index.md#dlg-feedback)), https://tangenta.ch/feedback.html ou https://github.com/roli8200/tangenta/issues

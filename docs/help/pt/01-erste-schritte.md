# Primeiros passos

Este capítulo leva você da instalação até o seu primeiro desenho salvo: configurar o TANGENTA, criar um documento, desenhar uma forma, salvá-la, abri-la novamente e desfazer passos.

## Instalação

Você encontra os pacotes de instalação na página de download (https://tangenta.ch/download.html) e no GitHub (https://github.com/roli8200/tangenta/releases/latest). Nos exemplos a seguir, `0.95` representa o número da versão; use o número do seu arquivo.

Em todos os sistemas, o TANGENTA traz três extras que você pode instalar ou deixar de fora:

| Extra | Conteúdo |
|---|---|
| Modelos | 156 modelos para folhetos, cartões, calendários, cartas e mais, cada um em alemão, inglês, francês e italiano; você instala um ou mais idiomas (veja [Modelos](12-dateien.md#templates)) |
| Fontes | 226 famílias de fontes gratuitas usadas pelos modelos; no Windows, você escolhe após a instalação quais serão instaladas |
| Modelos de IA | modelos para "Remover fundo" e para os estilos de desenho; sem eles, o TANGENTA os baixa da internet na primeira vez que forem usados |

A transferência de estilo sempre faz parte do programa.

### Windows 10 e 11

| Arquivo | Finalidade |
|---|---|
| `TANGENTA-0.95-x64-setup.exe` | Instalação com assistente; baixa os modelos de IA durante a instalação |
| `TANGENTA-0.95-x64-setup-offline.exe` | o mesmo com os modelos de IA incluídos, sem necessidade de internet |
| `TANGENTA-0.95-x64.msi` | Distribuição em rede, por exemplo via GPO, Intune ou script; contém os modelos de IA |

1. Baixe `TANGENTA-0.95-x64-setup.exe`.
2. Clique duas vezes no arquivo e siga o assistente.
3. Ao final, o setup abre a seleção das fontes incluídas. Marque as fontes que deseja instalar e clique em **Aplicar** (veja [Instalar as fontes incluídas](06-text.md#dlg-fonts)). Você também pode fechar a seleção e fazê-la depois em **Ferramentas > Instalar fontes**.
4. Inicie o TANGENTA pelo menu Iniciar.

O setup associa os desenhos `.vek` e os modelos `.vte` ao TANGENTA. O Explorer mostra ambos como **miniaturas** e no **painel de visualização** (no Explorer, `Alt+P`); assim você reconhece um desenho sem abri-lo.

**Idioma dos modelos:** o setup instala os modelos no idioma de exibição do Windows: alemão, francês ou italiano; com qualquer outro idioma, inglês. Em uma atualização, são mantidos os idiomas da versão instalada. Para escolher outros idiomas ou vários, use `TemplateLang` (setup) ou `TEMPLATELANG` (MSI), veja abaixo. Os modelos ficam na pasta global de modelos, em `C:\ProgramData\Tangenta\Vorlagen\<language>\<category>`; o TANGENTA mostra os modelos no idioma da interface.

Os pacotes ainda não são assinados. Se o Windows mostrar a mensagem "O Windows protegeu o computador", clique em **Mais informações** e depois em **Executar assim mesmo**.

Instalação silenciosa para administradores:

| Tarefa | Comando |
|---|---|
| Setup sem perguntas | `TANGENTA-0.95-x64-setup.exe /quiet` |
| Setup com exibição do progresso | `TANGENTA-0.95-x64-setup.exe /passive` |
| Pasta de destino e atalho na área de trabalho | `TANGENTA-0.95-x64-setup.exe /quiet InstallFolder="D:\Programme\TANGENTA" DesktopShortcut=1` |
| Setup sem modelos de desenho nem de remoção de fundo | `TANGENTA-0.95-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| Setup apenas com determinadas fontes | `TANGENTA-0.95-x64-setup.exe /quiet FONTS=Sans,Serif` |
| Setup com modelos em todos os idiomas | `TANGENTA-0.95-x64-setup.exe /quiet TemplateLang=All` |
| Remover o setup | `TANGENTA-0.95-x64-setup.exe /uninstall /quiet` |
| MSI sem perguntas | `msiexec /i TANGENTA-0.95-x64.msi /qn` |
| MSI com pasta de destino | `msiexec /i TANGENTA-0.95-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI sem modelos de IA | `msiexec /i TANGENTA-0.95-x64.msi /qn MODELS=None` |
| MSI apenas com determinadas fontes | `msiexec /i TANGENTA-0.95-x64.msi /qn FONTS=Sans,Serif` |
| MSI com modelos em francês e italiano | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI sem modelos | `msiexec /i TANGENTA-0.95-x64.msi /qn TEMPLATELANG=None` |
| MSI com arquivo de log | `msiexec /i TANGENTA-0.95-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remover o MSI | `msiexec /x TANGENTA-0.95-x64.msi /qn` |

Valores para **MODELS**: `All` (padrão), `None`, `Drawing` (modelos de desenho), `Matting` (remoção de fundo) ou `Drawing,Matting`. Valores para **FONTS** (também para o setup): `Default` (padrão na instalação silenciosa: todas, enquanto nunca tiver sido feita uma seleção no computador; em uma atualização, a seleção anterior é mantida), `All`, `None`, `Ask` (seleção de fontes após a instalação; padrão quando o setup ou o MSI são executados com interface) ou uma lista dos grupos `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`. Todos os arquivos de fontes ficam na pasta do programa, em `fonts`; somente as escolhidas são instaladas, e para todos os usuários. O TANGENTA ignora as fontes que já existem no computador. Ao remover o TANGENTA, as fontes que o TANGENTA instalou para todos os usuários também são removidas.

Valores para **TEMPLATELANG** (MSI) ou **TemplateLang** (setup):

| Valor | Efeito |
|---|---|
| vazio (padrão) | em uma atualização, os idiomas da versão instalada; caso contrário, o idioma de exibição do Windows: `de`, `fr`, `it`; qualquer outro idioma, `en` |
| `de`, `en`, `fr` ou `it` | modelos nesse idioma |
| lista, p. ex. `de,fr` | modelos nesses idiomas |
| `All`, `None` | os quatro idiomas ou nenhum modelo |

> **Atenção:** Se a instalação for executada com a conta do sistema (Intune, política de grupo), vale o idioma dessa conta, em geral o idioma com que o Windows foi instalado. Nesse caso, informe `TEMPLATELANG` explicitamente. Os idiomas escolhidos ficam em `HKLM\Software\TANGENTA`, no valor `TemplateLanguages`. Uma atualização a partir da versão 0.94 (modelos ainda sem pastas de idioma) substitui os modelos incluídos antigos; os arquivos adicionados pela TI são mantidos.

### macOS 13 ou posterior

Os dois arquivos funcionam em Macs com Apple silicon e com processadores Intel:

| Arquivo | Finalidade |
|---|---|
| `TANGENTA-0.95-macos.pkg` | Instalador; em **Personalizar** você escolhe modelos, fontes e modelos de IA |
| `TANGENTA-0.95-macos.dmg` | apenas o programa, para arrastar para a pasta **Aplicativos** |

Com o `.pkg`, clique duas vezes no arquivo e siga o instalador. Com o `.dmg`, abra a imagem de disco, arraste o TANGENTA para a pasta **Aplicativos** e inicie-o a partir dali.

A versão para Mac ainda não foi autenticada (notarized) pela Apple. Por isso, o macOS se recusa a abri-la na primeira vez:

1. Abra **Ajustes do Sistema > Privacidade e Segurança**.
2. Role para baixo e clique em **Abrir Mesmo Assim** ao lado do aviso sobre o TANGENTA.

Como alternativa, remova a marca de quarentena no Terminal:

```sh
xattr -dr com.apple.quarantine /Applications/TANGENTA.app
```

Instalação silenciosa para a equipe de TI, com todas as partes:

```sh
sudo installer -pkg TANGENTA-0.95-macos.pkg -target /
```

A parte de modelos (**Vorlagen**) contém os quatro idiomas; o TANGENTA mostra os modelos no idioma da interface. Para uma seleção, grave as partes em um arquivo com `installer -showChoiceChangesXML -pkg TANGENTA-0.95-macos.pkg > choices.xml`, ajuste-o e instale com `-applyChoiceChangesXML choices.xml`. As fontes vão para `/Library/Fonts/TANGENTA`, os modelos e os modelos de IA para `/Library/Application Support/Tangenta`.

### Debian e Ubuntu

Há um pacote do programa para cada um dos sistemas Debian 12, Debian 13, Ubuntu 24.04 e Ubuntu 26.04, além de pacotes extras para todos eles: os modelos por idioma (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` e `tangenta-models`. O Qt 6.10 está incluído no pacote do programa. Coloque os pacotes em uma pasta e instale-os em um terminal, por exemplo com os modelos em alemão:

```sh
sudo apt install ./tangenta_0.95-1~debian13_amd64.deb ./tangenta-templates-de_0.95-1_all.deb \
     ./tangenta-fonts_0.95-1_all.deb ./tangenta-models_0.95-1_all.deb
```

Deixe de fora qualquer extra que você não quiser. Vários idiomas de modelos podem ser instalados lado a lado; o TANGENTA mostra os modelos no idioma da interface (caso contrário, em inglês). Remover: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Até a versão 0.94, havia um único pacote `tangenta-templates` com os modelos em alemão. Em uma atualização (`apt upgrade`), o pacote de transição vazio de mesmo nome instala os modelos em alemão como antes; depois disso, você pode removê-lo.

### Fedora, AlmaLinux, Rocky Linux, RHEL e openSUSE

Há um pacote do programa para cada um dos sistemas Fedora 43 (`fc43`), AlmaLinux, Rocky Linux e RHEL 9 e 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) e openSUSE Leap 16 (`suse.lp160`), além dos mesmos pacotes extras do Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.95-1.fc43.x86_64.rpm ./tangenta-templates-de-0.95-1.noarch.rpm \
     ./tangenta-fonts-0.95-1.noarch.rpm ./tangenta-models-0.95-1.noarch.rpm
```

No openSUSE, use `sudo zypper install` com os mesmos arquivos. Remover: `sudo dnf remove tangenta` ou `sudo zypper remove tangenta` (e os pacotes extras da mesma forma).

A partir de um repositório de pacotes, o dnf e o zypper escolhem sozinhos o idioma dos modelos: o dnf instala os modelos de cada idioma cujo pacote de idioma (`langpacks-de` etc.) esteja no sistema; o zypper, os dos idiomas do sistema e, além deles, o inglês. Uma atualização a partir da versão 0.94 mantém os modelos em alemão no novo local.

### Outros sistemas Linux (Flatpak)

Para Arch, Mint e todos os outros sistemas com Flatpak. Modelos (nos quatro idiomas), fontes e transferência de estilo estão incluídos no pacote; as fontes ficam visíveis apenas para o TANGENTA. Há dois pacotes; instale um ou outro:

| Arquivo | Conteúdo |
|---|---|
| `TANGENTA-0.95-x86_64.flatpak` | baixa os demais modelos de IA da internet quando necessário |
| `TANGENTA-0.95-x86_64-models.flatpak` | com todos os modelos de IA, sem necessidade de internet |

Durante a instalação, o Flatpak obtém o runtime do KDE (Qt 6.10) do Flathub.

```sh
flatpak install --user TANGENTA-0.95-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Como a equipe de TI define uma pasta de modelos compartilhada no Linux e no macOS está descrito em [Pastas de modelos](12-dateien.md#template-folders-linux-mac).

> **Dica:** Para verificar se os arquivos baixados não foram alterados, use o arquivo de somas de verificação `SHA256SUMS-0.95.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.95.txt`

## A primeira inicialização {#first-start}

Ao iniciar, o TANGENTA mostra brevemente uma tela de abertura com o número da versão. Em seguida, a janela principal abre com um documento A4 vazio em formato retrato.

A interface segue o idioma do seu sistema. Para escolher outro idioma, use **Exibir > Idioma**; a alteração vale a partir da próxima inicialização (veja [Personalizar](13-anpassen.md)).

O que acontece na inicialização é definido em **Ferramentas > Opções > Área de trabalho > Geral**, no campo "Ao iniciar o TANGENTA:":

| Configuração | Efeito |
|---|---|
| Novo documento | documento vazio (padrão) |
| Novo documento a partir de modelo | mostra a caixa de diálogo de modelos e abre o modelo escolhido como um documento novo, sem título |
| Abrir documento | mostra a caixa de diálogo Abrir |
| Abrir o último documento editado | abre o arquivo salvo ou aberto mais recentemente |
| Nada / Tela de boas-vindas | página inicial sem documento: **Novo documento**, **Abrir** e os arquivos abertos recentemente |

Se você abrir um arquivo clicando duas vezes nele no Explorer, o TANGENTA mostra o nome do arquivo e o progresso até terminar de carregá-lo, nunca uma página vazia.

<!-- Image: main window right after the first start -->

Para uma visão geral dos menus, barras e janelas de encaixe, veja o capítulo [A interface](02-oberflaeche.md).

## Criar um novo documento {#dlg-new-document}

Escolha **Arquivo > Novo** (`Ctrl+N`). O TANGENTA cria um novo documento com uma página A4 em uma janela de documento própria.

Se quiser escolher o tamanho e o número de páginas ao criar o documento, ative a opção "Mostrar a caixa de diálogo 'Novo documento'" em **Ferramentas > Opções > Área de trabalho > Geral**. **Arquivo > Novo** abre então a caixa de diálogo "Criar um novo documento":

| Campo | Significado |
|---|---|
| Tamanho da página | A3, A4, A5, A6, Letter, Legal ou Personalizado |
| Largura, Altura | tamanho da página em mm; os campos fazem cálculos (`297/2`) |
| Paisagem | troca largura e altura |
| Número de páginas | número de páginas do novo documento |
| Exibição de páginas | **Exibição de página única**, **Exibição de várias páginas** (todas as páginas lado a lado) ou **Visualização de livro (livro, livreto)** (páginas duplas como em um livreto aberto, veja [Visualização de livro](11-seiten-ebenen.md#book-view)) |
| Sempre mostrar esta caixa de diálogo | se desativada, a caixa de diálogo não aparece mais na próxima vez |

## Alterar o tamanho da página

Você pode alterar o tamanho da página a qualquer momento na barra de propriedades:

1. Escolha a ferramenta Seleção e clique em uma área vazia, de modo que nada fique selecionado.
2. A barra de propriedades mostra agora os campos da página: "Tamanho do papel", "Largura da página", "Altura da página", os botões "Retrato" e "Paisagem" e "Todas as páginas" ou "Página atual".
3. Escolha um tamanho ou digite a largura e a altura e confirme com `Enter`. A página cresce ou diminui igualmente em todos os lados; o conteúdo fica no centro.

Nesse mesmo estado, defina em "Unidades:" a unidade de medida das réguas e de todos os campos de comprimento. Se você digitar uma unidade em um campo de comprimento (`10 pt`, `2 in`, `3 cm`), o TANGENTA converte o valor.

Outras formas:

- **Layout > Alternar orientação da página** alterna a página atual entre retrato e paisagem.
- **Ferramentas > Opções > Documento > Tamanho da página** contém tamanho, orientação, sangria e resolução.

Para mais informações sobre páginas, veja o capítulo [Páginas e camadas](11-seiten-ebenen.md#pages).

## Desenhar a sua primeira forma

1. Pressione `F6` ou clique no retângulo na caixa de ferramentas à esquerda.
2. Mantenha o botão do mouse pressionado e arraste um retângulo na página.
    - Com `Ctrl`, ele vira um quadrado.
    - Com `Shift`, ele cresce a partir do centro.
3. Solte o botão do mouse. O retângulo permanece selecionado.
4. Clique com o botão esquerdo em uma amostra de cor na paleta de cores na borda direita: o retângulo recebe esse preenchimento.
5. Clique com o botão direito em uma amostra de cor: isso altera a cor do contorno.
6. Pressione `Space` para mudar para a ferramenta Seleção. Agora você pode mover o retângulo ou dimensioná-lo com as alças. Pressionando `Space` novamente, você volta à ferramenta Retângulo.

Use `F7` para desenhar elipses, `Y` para polígonos e `F5` para mão livre. O capítulo [Ferramentas](03-werkzeuge.md) explica todas as ferramentas.

<!-- Image: rectangle with selection handles, color palette next to it -->

[Vídeo: Noções básicas do TANGENTA para iniciantes – todas as ferramentas importantes em um curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

## Salvar

O TANGENTA salva os desenhos em seu próprio formato "Documento TANGENTA", com a extensão `.vek`.

1. Escolha **Arquivo > Salvar** (`Ctrl+S`).
2. Na primeira vez que você salva, o TANGENTA pede uma pasta e um nome de arquivo. A extensão `.vek` é adicionada se você não digitar uma.
3. Depois disso, `Ctrl+S` salva no mesmo arquivo sem perguntar. A barra de status informa "Salvo: …".

Use **Arquivo > Salvar como …** (no Linux e no macOS `Ctrl+Shift+S`) para salvar com um novo nome ou em outro local.

### Cópias de backup

O TANGENTA protege o seu trabalho de duas formas. Você define ambas em **Ferramentas > Opções > Área de trabalho > Salvar**.

- **Criar cópia de backup ao salvar** (ativada): antes de sobrescrever, o TANGENTA coloca a versão anterior como `Backup_of_<file name>` na mesma pasta.
- **Fazer backup automaticamente** (ativada, a cada 20 minutos): os documentos modificados são salvos como `AutoBackup_of_<name>.vek`, por padrão na pasta temporária do usuário. Em "Pasta padrão:", você pode escolher uma pasta específica.

> **Dica:** Para criar outros formatos, como PDF, SVG ou PNG, use **Arquivo > Exportar …** (`Ctrl+E`). Veja [Arquivos](12-dateien.md).

## Abrir

1. Escolha **Arquivo > Abrir …** (`Ctrl+O`).
2. Escolha o arquivo. A lista "Todos os arquivos compatíveis" mostra documentos do TANGENTA, desenhos de outros programas (CDR, CMX), PDF e Illustrator, SVG, PostScript e DXF, além de imagens.

Cada arquivo aberto aparece em sua própria janela de documento. Se o documento atual ainda estiver vazio e sem alterações, o arquivo aberto o substitui. Para alternar entre documentos abertos, use `Ctrl+F6` ou o menu **Janela** (veja [Vários documentos](02-oberflaeche.md#windows)).

- Se você abrir um arquivo de imagem, o TANGENTA cria um novo documento e coloca a imagem nele.
- Formatos de outros programas, como CDR, PDF ou SVG, são convertidos em objetos editáveis. Cada página do arquivo vira uma página do documento. Se faltarem fontes, o TANGENTA pergunta como substituí-las.
- Use **Arquivo > Importar …** (`Ctrl+I`) para trazer imagens e gráficos vetoriais para o documento atual, em vez de abrir um novo.
- Você pode arrastar imagens do gerenciador de arquivos ou do navegador diretamente para a área de desenho.

No Windows, você pode associar os arquivos `.vek` ao TANGENTA para que abram com um clique duplo: **Ferramentas > Opções > Global > Filtros > Associar**.

Para mais informações sobre formatos, importação e exportação, veja o capítulo [Arquivos](12-dateien.md#formats).

## Editar no ThurWiki ou em um servidor SharePoint {#remote}

O TANGENTA pode editar um desenho diretamente do **ThurWiki**, de um **servidor SharePoint local** ou de outro armazenamento WebDAV e salvá-lo de volta lá – assim como o Word e o Excel.

- **A partir do ThurWiki**: na biblioteca, escolha **Editar no TANGENTA** no documento. Na primeira vez, o navegador pergunta se pode abrir o TANGENTA.
- **Com o endereço**: **Arquivo > Abrir a partir de endereço …** e cole o endereço do documento (por exemplo, copiado do SharePoint).

Enquanto você trabalha, o desenho fica **bloqueado** para os outros; a barra de título mostra o servidor. **Salvar** (Ctrl+S) grava o desenho de volta; no ThurWiki, cada salvamento cria uma nova versão ("Salvo com o TANGENTA"). Quando você o fecha, o TANGENTA libera o bloqueio.

- **Login**: na rede da empresa, o TANGENTA geralmente faz login no servidor SharePoint automaticamente com a sua conta do Windows. Caso contrário, ele pede nome de usuário e senha (veja abaixo).
- **Se outra pessoa estiver editando** o desenho, o TANGENTA oferece abri-lo somente para leitura. Guarde as suas alterações com **Salvar como** em um arquivo separado.
- **Salvar como** transforma o desenho em um arquivo separado no seu computador e libera o bloqueio no servidor.
- **Abertos recentemente** lista o endereço; um clique nele abre o desenho novamente a partir do servidor.

### Entrar {#dlg-remote-login}

Se o servidor exigir login, o TANGENTA abre a caixa de diálogo **Entrar**. Na parte superior, ela indica qual servidor está pedindo o login e para qual desenho.

| Campo | Efeito |
|---|---|
| **Usuário:** | o seu nome de usuário no servidor |
| **Senha:** | a senha. No ThurWiki: o seu nome de usuário e uma **senha de aplicativo** do seu perfil, não a senha da sua conta |
| **Lembrar o login neste computador** | guarda o usuário e a senha no Gerenciador de Credenciais do Windows; na próxima vez, o TANGENTA não pergunta mais |

**Entrar** envia os dados. Se estiverem incorretos, a caixa de diálogo abre de novo, com o aviso "O usuário ou a senha estavam incorretos."

## Desfazer

- **Editar > Desfazer** (`Ctrl+Z`) reverte o último passo. O item de menu indica o passo, por exemplo "Desfazer: Preenchimento".
- `Ctrl+Shift+Z` restaura o passo desfeito (segundo item do menu **Editar**).
- **Editar > Repetir** (`Ctrl+R`) aplica o último comando novamente à seleção atual.

Você também encontra os botões Desfazer e Refazer na barra padrão. Para definir quantos passos o TANGENTA guarda, use o campo "Normal:" em **Ferramentas > Opções > Área de trabalho > Geral** (padrão: 150).

> **Dica:** Tudo o que o Assistente de IA altera em uma resposta ou o que um script faz em uma execução é revertido com um único `Ctrl+Z`.

## Fechar um documento e sair

- **Arquivo > Fechar** (`Ctrl+F4`) fecha o documento atual, **Arquivo > Fechar tudo** fecha todos os documentos.
- Quando o último documento é fechado, o TANGENTA mostra a página inicial: **Novo documento**, **Abrir**, **Primeiros passos**, **Vídeos tutoriais** e os arquivos abertos recentemente para clicar. Você também pode arrastar arquivos para essa área. Ferramentas, barras e janelas de encaixe reaparecem assim que um documento é aberto.
- **Arquivo > Sair** (`Alt+F4`) encerra o TANGENTA.

Se um documento tiver alterações não salvas, o TANGENTA pergunta primeiro: "O documento foi modificado. Salvar as alterações?" Escolha Salvar, Descartar ou Cancelar.

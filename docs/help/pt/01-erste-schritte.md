# Primeiros passos

Este capítulo leva você da instalação até o seu primeiro desenho salvo: configurar o TANGENTA, criar um documento, desenhar uma forma, salvá-la, abri-la novamente e desfazer passos.

## Instalação

Você encontra os pacotes de instalação na página de download (https://tangenta.ch/download.html) e no GitHub (https://github.com/roli8200/tangenta/releases/latest). Nos exemplos a seguir, `0.96` representa o número da versão; use o número do seu arquivo.

Em todos os sistemas, o TANGENTA traz três extras que você pode instalar ou deixar de fora:

| Extra | Conteúdo |
|---|---|
| Modelos | 156 modelos para folhetos, cartões, calendários, cartas e mais, cada um em alemão, inglês, francês e italiano; você instala um ou mais idiomas (veja [Modelos](12-dateien.md#templates)) |
| Fontes | 226 famílias de fontes gratuitas usadas pelos modelos; no Windows, você as escolhe já no setup, e o setup as instala diretamente no Windows |
| Modelos de IA | modelos para "Remover fundo", para os estilos de desenho e para "Aumentar resolução com IA"; sem eles, o TANGENTA os baixa da internet na primeira vez que forem usados |

A transferência de estilo sempre faz parte do programa.

### Windows 10 e 11 {#setup-windows}

| Arquivo | Finalidade |
|---|---|
| `TANGENTA-0.96-x64-setup.exe` | Setup com assistente; baixa os modelos de IA durante a instalação |
| `TANGENTA-0.96-x64-setup-offline.exe` | o mesmo com os modelos de IA incluídos, sem necessidade de internet |
| `TANGENTA-0.96-x64.msi` | Distribuição em rede, por exemplo via GPO, Intune ou script; contém os modelos de IA |

1. Baixe `TANGENTA-0.96-x64-setup.exe` e clique duas vezes no arquivo.
2. Siga as páginas do setup (veja abaixo). O Windows pede uma vez direitos de administrador quando a instalação começa.
3. No final, deixe **Iniciar o TANGENTA** ativado ou inicie o TANGENTA mais tarde pelo menu Iniciar.

Os pacotes ainda não são assinados. Se o Windows mostrar a mensagem "O Windows protegeu o computador", clique em **Mais informações** e depois em **Executar assim mesmo**.

O setup associa os desenhos `.vek` e os modelos `.vte` ao TANGENTA. O Explorer mostra ambos como **miniaturas** e no **painel de visualização** (no Explorer, `Alt+P`); assim você reconhece um desenho sem abri-lo.

#### As páginas do setup

1. **Licença:** o TANGENTA é software livre sob a GNU General Public License, versão 3. Você pode usar o programa para qualquer finalidade, repassá-lo e modificá-lo. Marque **Li os termos da licença** e clique em **Avançar**. Você não precisa aceitar nada: a GPL apenas define em que condições você pode repassar e modificar o TANGENTA.
2. **Como você deseja instalar o TANGENTA?** Escolha **Instalação típica** (recomendada) ou **Instalação personalizada …**. Abaixo aparece quanto espaço o programa, os modelos de IA, as fontes e os modelos ocupam e quanto espaço está livre na unidade.
3. **Instalação personalizada** (somente se escolhida): as abas **Modelos de IA**, **Fontes** e **Idiomas e modelos**, veja abaixo.
4. **Pasta de destino e opções:** **Instalar em:** (padrão `C:\Program Files\TANGENTA`; **Procurar …** escolhe outra pasta), **Atalho na área de trabalho**, **Abrir desenhos (.vek) e modelos (.vte) com o TANGENTA**, **Manter os arquivos de instalação para alterações posteriores** (com o tamanho em MB, veja abaixo) e **Procurar novas versões automaticamente** (ativado por padrão, veja [Novas versões](#setup-updatecheck)).
5. **Instalação:** uma sequência de imagens mostra o que o TANGENTA sabe fazer; com os pontos abaixo dela, você mesmo pode folhear. Abaixo aparecem o arquivo que está sendo instalado ("Instalando: …", "Instalando a fonte: …", "Baixando: …") e uma barra com a porcentagem. **Cancelar** desfaz todas as alterações.
6. **Conclusão:** **Iniciar o TANGENTA** inicia o programa com os seus direitos normais; **Ver os tutoriais em vídeo** abre os tutoriais.

**Instalação típica** significa:

| Parte | O que é instalado |
|---|---|
| Programa | em `C:\Program Files\TANGENTA` |
| Modelos de IA | todos; o setup os baixa durante a instalação (o setup "offline" já os traz) e verifica cada arquivo pela sua soma de verificação |
| Fontes | todas as 226 famílias, no Windows (`C:\Windows\Fonts`), para todos os programas, por exemplo também para o Word |
| Modelos | no idioma de exibição do Windows: alemão, francês ou italiano; com qualquer outro idioma, inglês; para todos os usuários, em `C:\ProgramData\Tangenta\Vorlagen` |
| DirectML para a placa gráfica | só com placa gráfica: o setup baixa o `DirectML.dll` da Microsoft (cerca de 9 MB) do nuget.org, veja [DirectML](#setup-directml) |

#### Instalação personalizada: Modelos de IA, Fontes, Modelos {#setup-custom}

Cada aba tem, embaixo, os botões **Todos**, **Nenhum** e **Recomendados**. No canto inferior direito aparece quanto espaço a seleção ocupa na unidade de destino e quanto está livre. **Redefinir** (no canto inferior esquerdo) restaura a seleção da instalação típica; em **Alterar**, a seleção que está instalada no momento.

| Aba | Conteúdo | Recomendados |
|---|---|---|
| **Modelos de IA** | cada modelo de IA com **Modelo**, **Uso**, **Licença** e **Tamanho**. Os modelos rodam no seu computador, sem enviar dados. A transferência de estilo aparece como "sempre incluído". Com placa gráfica, aparece abaixo **Usar a placa de vídeo: baixar o DirectML da Microsoft** (veja [DirectML](#setup-directml)). | todos os modelos |
| **Fontes** | as famílias de fontes por grupo (Sem serifa, Com serifa, Títulos e cartazes, Manuscritas e pincel, Técnicas e máquina de escrever, Decorativas, Históricas). Cada nome aparece na sua própria fonte; a dica de ferramenta indica a licença e os estilos. **Pesquisar …** encontra uma família. | cerca de 30 famílias populares de todos os grupos |
| **Idiomas e modelos** | em cima, os **Idiomas do programa** (Deutsch está sempre incluído, além de English, Français, Italiano, Español, Português, 简体中文; cerca de 6 MB no total); abaixo, separados deles, os **Idiomas dos modelos** (Deutsch, English, Français, Italiano) e as **Categorias**, com quantidade e tamanho. As duas escolhas de idioma são independentes, por exemplo o programa em francês com modelos em alemão e francês. | todos os idiomas do programa; modelos no idioma do Windows, todas as categorias |

O setup instala no Windows as fontes escolhidas; elas ficam disponíveis para todos os programas. As fontes não escolhidas não são instaladas, nem mesmo na pasta do programa. Se você abrir um modelo que usa uma dessas fontes, o TANGENTA mostra uma fonte semelhante no lugar dela. As fontes que já estão no computador vindas de outra origem não são tocadas pelo setup. Ao remover o TANGENTA, são removidas exatamente as fontes que o setup instalou.

#### Alterar, reparar ou remover depois {#setup-maintenance}

Inicie o setup novamente ou escolha, no Windows, **Configurações > Aplicativos > TANGENTA > Modificar**. O setup reconhece a instalação e pergunta "O que você deseja fazer?":

| Opção | Efeito |
|---|---|
| **Atualizar para a versão …** | somente com o setup de uma versão mais recente: instala essa versão com a sua seleção atual |
| **Alterar** | adicionar ou remover modelos de IA, fontes e modelos, com as mesmas abas da instalação personalizada; aqui também é possível alterar a opção "Manter os arquivos de instalação" |
| **Reparar** | restaura arquivos que faltam ou estão danificados, inclusive as fontes. Se o Windows estiver com uma fonte aberta no momento, o setup pede no final: "Reinicie o computador antes de usar o TANGENTA." |
| **Remover** | remove o TANGENTA do computador. Seus desenhos e configurações são mantidos. |

Se uma versão mais recente já estiver instalada, o setup informa isso e não altera nada.

**Manter os arquivos de instalação para alterações posteriores:** ativada (padrão), o setup guarda uma cópia de si mesmo em `C:\ProgramData\TANGENTA-Setup`. Desativada, esse espaço é poupado. Nesse caso:

- **Remover** sempre funciona, também por **Configurações > Aplicativos**; o Windows não precisa do setup para isso.
- **Alterar** e **Reparar** precisam do setup da versão instalada. O TANGENTA pede esse arquivo: escolha **Selecionar arquivo de instalação …** (por exemplo, na pasta "Downloads") ou deixe que ele seja baixado. O arquivo é verificado pela sua soma de verificação (SHA-256); um arquivo diferente é recusado pelo TANGENTA.

> **Dica:** Quais fontes o Windows disponibiliza também pode ser alterado depois com **Alterar**, aba **Fontes**. **Ferramentas > Instalar fontes …** no programa leva diretamente até lá com **Abrir o instalador**.

#### Novas versões {#setup-updatecheck}

O TANGENTA só procura novas versões por conta própria se você quiser. O setup pergunta na página **Pasta de destino e opções**: **Procurar novas versões automaticamente** (ativado por padrão). Quando ativado, o TANGENTA consulta o GitHub (`api.github.com`) após cada inicialização para saber se há uma versão mais nova; só a versão do programa é enviada. Você pode mudar isso depois em **Ferramentas > Opções > Área de trabalho > Geral** ("Procurar novas versões ao iniciar"). Com o MSI, você escolhe com `UPDATECHECK=0` ou `1`.

Sem essa escolha (versão portátil, macOS, Linux ou uma instalação anterior à 0.96), o TANGENTA pergunta uma vez após a primeira inicialização: "Procurar novas versões automaticamente?" com **Sim** e **Não**. Até você responder, o TANGENTA não procura. **Ajuda > Procurar nova versão …** sempre funciona.

#### DirectML para a placa gráfica {#setup-directml}

No Windows, os modelos de IA calculam mais rápido com o **DirectML** da Microsoft. O `DirectML.dll` está sob uma licença da Microsoft e não é código aberto; por isso não vem no pacote. Com placa gráfica, o setup o baixa do nuget.org durante a instalação, do pacote "Microsoft.AI.DirectML" 1.15.4: só o próprio arquivo (cerca de 9 MB), verificado pela sua soma de verificação (SHA-256), e o coloca ao lado do programa junto com o texto da licença da Microsoft (`DirectML-LICENSE.txt`). Se isso falhar, a instalação continua mesmo assim.

Sem o DirectML, os modelos calculam com **WebGPU** na placa gráfica ou no processador. Se o DirectML estiver faltando (setup "offline", MSI sem internet), o TANGENTA oferece uma vez baixá-lo no primeiro cálculo na placa gráfica e diz antes o que vai baixar e de onde. O MSI baixa o DirectML por conta própria com `DIRECTML=1` (padrão); `DIRECTML=0` o deixa de fora. Ao remover o TANGENTA, o arquivo baixado também é removido.

#### Instalação silenciosa para administradores {#setup-silent}

| Tarefa | Comando |
|---|---|
| Setup sem perguntas | `TANGENTA-0.96-x64-setup.exe /quiet` |
| Setup apenas com exibição do progresso | `TANGENTA-0.96-x64-setup.exe /passive` |
| Pasta de destino e atalho na área de trabalho | `TANGENTA-0.96-x64-setup.exe /quiet INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| sem modelos de desenho nem de remoção de fundo | `TANGENTA-0.96-x64-setup.exe /quiet InstallDrawingModels=0 InstallMattingModel=0` |
| somente as fontes recomendadas | `TANGENTA-0.96-x64-setup.exe /quiet FONTS=Recommended` |
| modelos em todos os idiomas | `TANGENTA-0.96-x64-setup.exe /quiet TEMPLATELANG=All` |
| programa só em alemão e francês, modelos em alemão e francês | `TANGENTA-0.96-x64-setup.exe /quiet UILANG=fr TEMPLATELANG=de,fr` |
| para uma escola: "Simples", sem pergunta | `TANGENTA-0.96-x64-setup.exe /quiet PERSPECTIVE=Simple ASKPERSPECTIVE=0` |
| Remover o setup | `TANGENTA-0.96-x64-setup.exe /uninstall /quiet` |
| MSI sem perguntas | `msiexec /i TANGENTA-0.96-x64.msi /qn` |
| MSI com pasta de destino | `msiexec /i TANGENTA-0.96-x64.msi /qn INSTALLFOLDER="D:\Programme\TANGENTA" DESKTOPSHORTCUT=1` |
| MSI sem modelos de IA | `msiexec /i TANGENTA-0.96-x64.msi /qn MODELS=None` |
| MSI sem busca de novas versões e sem DirectML | `msiexec /i TANGENTA-0.96-x64.msi /qn UPDATECHECK=0 DIRECTML=0` |
| MSI com modelos em francês e italiano | `msiexec /i TANGENTA-0.96-x64.msi /qn TEMPLATELANG=fr,it` |
| MSI com o programa só em alemão e inglês | `msiexec /i TANGENTA-0.96-x64.msi /qn UILANG=en` |
| MSI com arquivo de log | `msiexec /i TANGENTA-0.96-x64.msi /qn /l*v C:\Temp\tangenta.log` |
| Remover o MSI | `msiexec /x TANGENTA-0.96-x64.msi /qn` |

Outras opções do setup: `/lang 1033` escolhe o idioma do setup (1031 alemão, 1033 inglês, 1036 francês, 1040 italiano, 3082 espanhol, 2070 português, 2052 chinês); `--modify`, `--repair` e `--uninstall` iniciam diretamente com essa opção. O setup aceita todas as propriedades da tabela abaixo e repassa ao MSI, sem alteração, qualquer outra `PROPRIEDADE=valor`. O setup também entende as propriedades da tabela escritas em minúsculas (`InstallFolder` = `INSTALLFOLDER`); as propriedades que só o MSI conhece devem ser escritas em maiúsculas.

| Propriedade | Valores | Padrão |
|---|---|---|
| `INSTALLFOLDER` | pasta de destino | `C:\Program Files\TANGENTA` |
| `DESKTOPSHORTCUT` | `1` cria um atalho na área de trabalho | `0` |
| `ASSOCIATE` | `0`: não associar `.vek` e `.vte` ao TANGENTA | `1` |
| `FONTS` | `All`, `None`, `Recommended` (cerca de 30 famílias populares), os grupos `Sans`, `Serif`, `Display`, `Script`, `Mono`, `Decorative`, `Historic`, nomes de famílias (`Open Sans,Lora`, também misturados com grupos, separados por `,` ou `;`) ou `@C:\Caminho\fontes.txt` (uma entrada por linha) | vazio ou `Default`: em uma atualização, a seleção anterior; caso contrário, todas |
| `MODELS` | `All`, `None` ou grupos: `Drawing` (desenho, esboço e profundidade), `Matting` (remover o fundo da imagem), `Upscale` (aumentar resolução com IA), também combinados, como `Drawing,Matting`. A transferência de estilo está sempre incluída. No setup, também funcionam `InstallDrawingModels=0`, `InstallMattingModel=0` e `InstallUpscaleModels=0`. | `All` |
| `TEMPLATELANG` | `de`, `en`, `fr`, `it`, uma lista como `de,fr`, `All` ou `None` | vazio: em uma atualização, os idiomas da versão instalada; caso contrário, o idioma de exibição do Windows (`de`, `fr`, `it`; qualquer outro idioma, `en`) |
| `UILANG` | idiomas do programa: `en`, `fr`, `it`, `es`, `pt`, `zh`, uma lista como `fr,it`, `All` ou `None` (somente alemão). O alemão está sempre incluído: idioma de origem e alternativa da ajuda. Independente de `TEMPLATELANG`. Se o idioma escolhido por um usuário estiver faltando, o TANGENTA inicia no idioma do Windows, senão em inglês, senão em alemão; o menu **Idioma** mostra apenas os idiomas instalados. | vazio: em uma atualização e em **Alterar**, a seleção anterior; caso contrário `All` |
| `TEMPLATECATS` | categorias com os seus nomes de pasta em inglês, por exemplo `Flyers,Business-Cards,Calendars`; também existem Brochures, Cards, Clubs, Household, Invitations, Labels, Menus, Office, Posters, School, Social-Media e Vouchers-and-Certificates | vazio ou `All`: todas (em uma atualização, as anteriores) |
| `PERSPECTIVE` | `Simple`, `Advanced`, `Illustrator` ou `InDesign`: perspectiva com que o TANGENTA inicia para cada usuário que ainda não tenha usado nenhuma (veja [Duas formas de trabalhar](21-einfach.md#simple-perspectives) e [Para quem está mudando](21-einfach.md#perspective-adobe)) | vazio: nenhum padrão |
| `ASKPERSPECTIVE` | `0` ou `1`: padrão para "Perguntar pela perspectiva ao criar e abrir" | vazio: perguntar |
| `UPDATECHECK` | `1` ou `0`: o TANGENTA procura ou não automaticamente novas versões após iniciar (só a versão do programa vai para `api.github.com`); o TANGENTA então não pergunta mais (veja [Novas versões](#setup-updatecheck)) | `1`; numa atualização, a escolha anterior |
| `DIRECTML` | `1` ou `0`: baixar ou não o `DirectML.dll` para a placa gráfica do nuget.org (veja [DirectML](#setup-directml)); só com placa gráfica, um erro não interrompe a instalação | `1` |
| `KEEPSETUP` | somente setup: `0` não guarda nenhuma cópia do setup; **Alterar** então pede o setup ou o baixa | `1` |
| `SETUPURL` | somente setup: endereço web (`https://…`) de onde **Alterar**, sem cópia guardada, baixa o setup, por exemplo um servidor próprio na rede da empresa | a publicação desta versão no GitHub |

Os valores escolhidos ficam em `HKLM\Software\TANGENTA` (por exemplo `TemplateLanguages`, `UiLanguages`, `TemplateCategories`, `DefaultPerspective`, `AskPerspective`, `UpdateCheck`). O log do setup fica em `C:\Windows\Logs\TANGENTA`.

> **Atenção:** Se a instalação for executada com a conta do sistema (Intune, política de grupo), vale o idioma dessa conta, em geral o idioma com que o Windows foi instalado. Nesse caso, informe `TEMPLATELANG` explicitamente. Uma atualização a partir da versão 0.94 (modelos ainda sem pastas de idioma) substitui os modelos incluídos antigos; os arquivos adicionados pela TI são mantidos.

### macOS 13 ou posterior

Os dois arquivos funcionam em Macs com Apple silicon e com processadores Intel:

| Arquivo | Finalidade |
|---|---|
| `TANGENTA-0.96-macos.pkg` | Instalador; em **Personalizar** você escolhe modelos, fontes e modelos de IA |
| `TANGENTA-0.96-macos.dmg` | apenas o programa, para arrastar para a pasta **Aplicativos** |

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
sudo installer -pkg TANGENTA-0.96-macos.pkg -target /
```

A parte de modelos (**Vorlagen**) contém os quatro idiomas; o TANGENTA mostra os modelos no idioma da interface. Para uma seleção, grave as partes em um arquivo com `installer -showChoiceChangesXML -pkg TANGENTA-0.96-macos.pkg > choices.xml`, ajuste-o e instale com `-applyChoiceChangesXML choices.xml`. As fontes vão para `/Library/Fonts/TANGENTA`, os modelos e os modelos de IA para `/Library/Application Support/Tangenta`.

### Debian e Ubuntu

Há um pacote do programa para cada um dos sistemas Debian 12, Debian 13, Ubuntu 24.04 e Ubuntu 26.04, além de pacotes extras para todos eles: os modelos por idioma (`tangenta-templates-de`, `tangenta-templates-en`, `tangenta-templates-fr`, `tangenta-templates-it`), `tangenta-fonts` e `tangenta-models`. O Qt 6.10 está incluído no pacote do programa. Coloque os pacotes em uma pasta e instale-os em um terminal, por exemplo com os modelos em alemão:

```sh
sudo apt install ./tangenta_0.96-1~debian13_amd64.deb ./tangenta-templates-de_0.96-1_all.deb \
     ./tangenta-fonts_0.96-1_all.deb ./tangenta-models_0.96-1_all.deb
```

Deixe de fora qualquer extra que você não quiser. Vários idiomas de modelos podem ser instalados lado a lado; o TANGENTA mostra os modelos no idioma da interface (caso contrário, em inglês). Remover: `sudo apt remove tangenta tangenta-templates-de tangenta-fonts tangenta-models`

Até a versão 0.94, havia um único pacote `tangenta-templates` com os modelos em alemão. Em uma atualização (`apt upgrade`), o pacote de transição vazio de mesmo nome instala os modelos em alemão como antes; depois disso, você pode removê-lo.

### Fedora, AlmaLinux, Rocky Linux, RHEL e openSUSE

Há um pacote do programa para cada um dos sistemas Fedora 43 (`fc43`), AlmaLinux, Rocky Linux e RHEL 9 e 10 (`el9`, `el10`), openSUSE Tumbleweed (`suse.tw`) e openSUSE Leap 16 (`suse.lp160`), além dos mesmos pacotes extras do Debian (`tangenta-templates-de`, `-en`, `-fr`, `-it`, `tangenta-fonts`, `tangenta-models`):

```sh
sudo dnf install ./tangenta-0.96-1.fc43.x86_64.rpm ./tangenta-templates-de-0.96-1.noarch.rpm \
     ./tangenta-fonts-0.96-1.noarch.rpm ./tangenta-models-0.96-1.noarch.rpm
```

No openSUSE, use `sudo zypper install` com os mesmos arquivos. Remover: `sudo dnf remove tangenta` ou `sudo zypper remove tangenta` (e os pacotes extras da mesma forma).

A partir de um repositório de pacotes, o dnf e o zypper escolhem sozinhos o idioma dos modelos: o dnf instala os modelos de cada idioma cujo pacote de idioma (`langpacks-de` etc.) esteja no sistema; o zypper, os dos idiomas do sistema e, além deles, o inglês. Uma atualização a partir da versão 0.94 mantém os modelos em alemão no novo local.

### Outros sistemas Linux (Flatpak)

Para Arch, Mint e todos os outros sistemas com Flatpak. Modelos (nos quatro idiomas), fontes e transferência de estilo estão incluídos no pacote; as fontes ficam visíveis apenas para o TANGENTA. Há dois pacotes; instale um ou outro:

| Arquivo | Conteúdo |
|---|---|
| `TANGENTA-0.96-x86_64.flatpak` | baixa os demais modelos de IA da internet quando necessário |
| `TANGENTA-0.96-x86_64-models.flatpak` | com todos os modelos de IA, sem necessidade de internet |

Durante a instalação, o Flatpak obtém o runtime do KDE (Qt 6.10) do Flathub.

```sh
flatpak install --user TANGENTA-0.96-x86_64.flatpak
flatpak run ch.tangenta.Tangenta
```

Como a equipe de TI define uma pasta de modelos compartilhada no Linux e no macOS está descrito em [Pastas de modelos](12-dateien.md#template-folders-linux-mac).

> **Dica:** Para verificar se os arquivos baixados não foram alterados, use o arquivo de somas de verificação `SHA256SUMS-0.96.txt`: `sha256sum --ignore-missing -c SHA256SUMS-0.96.txt`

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

**Simples ou Avançado:** o TANGENTA tem duas formas de trabalhar. "Simples" mostra à esquerda uma barra com modelos, formas, texto e fotos e, em cima, só o essencial; "Avançado" mostra todas as ferramentas, menus e janelas de encaixe. Você alterna a qualquer momento no canto superior direito, ao lado dos menus. Ao criar ou abrir um documento, o TANGENTA pergunta como você quer trabalhar nele. É novo no TANGENTA? Comece com "Simples" e leia o capítulo [Trabalhar na perspectiva Simples](21-einfach.md).

<!-- Image: main window right after the first start -->

Para uma visão geral dos menus, barras e janelas de encaixe, veja o capítulo [A interface](02-oberflaeche.md).

## Criar um novo documento {#dlg-new-document}

Escolha **Arquivo > Novo** (`Ctrl+N`). O TANGENTA cria um novo documento com uma página A4 em uma janela de documento própria. Nesse momento, o TANGENTA pergunta se você quer trabalhar em "Simples" ou em "Avançado" (veja [A pergunta ao criar e abrir](21-einfach.md#simple-perspectives)).

Para um cartaz, um folheto, um cartão de visita ou uma publicação para redes sociais, também é possível usar a [página inicial](21-einfach.md#simple-start): um clique em um formato ou em um modelo cria o documento diretamente no tamanho certo.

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

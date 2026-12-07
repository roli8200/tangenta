## TANGENTA 0.94

O TANGENTA 0.94 é sobre **documentos com mais de uma página**: **documentos multilíngues** com tradução por IA,
uma **visualização de livro** que mostra o seu folheto como um livreto sobre a mesa, tudo para **documentos longos**
(índice, notas de rodapé, referências cruzadas, cabeçalhos dinâmicos, composição tipográfica limpa), **156 modelos**
com campos de data e uma nova **caixa de diálogo de estilos**. Os traços artísticos agora **observam antes de
desenhar**, a IA pode **expandir imagens** e **desenhar para você**, documentos do **ThurWiki, SharePoint ou WebDAV**
são abertos e salvos de volta, e o TANGENTA se instala do jeito que os departamentos de TI querem no **Windows, macOS
e Linux** – agora também como **RPM** e com a **ajuda em sete idiomas**.

### Novo: documentos multilíngues
- **Versões de idioma por página**: adicione idiomas a um documento; cada página existe uma vez por idioma e
  compartilha imagens e layout com o original.
- **Traduzir com IA**: uma página ou o documento inteiro, mantendo fontes, estilos e layout.
- **O que mudou no original**: o texto alterado é marcado (comparação palavra por palavra com setas), e somente as
  partes alteradas são traduzidas novamente.
- **Idiomas lado a lado** na tela e na visualização de livro; PDF e impressão de um ou de todos os idiomas.
- Seletor de idioma na parte inferior da janela: uma pílula com código e nome; a lista mostra o estado de cada idioma.

### Novo: visualização de livro
- O documento como um **livreto sobre a mesa**: capa à direita, vire as páginas pela **orelha**, páginas duplas como
  um todo, objetos atravessando a lombada.
- A **mesa é uma área de trabalho**: esboços e anotações ao lado do livreto continuam visíveis, nunca são impressos e
  ficam onde estão quando você vira a página.
- **Preparar para impressão**: o livreto como folhas de impressão para grampeamento a cavalo, com sangria e marcas
  de corte.

### Novo: documentos longos
- **Variáveis de texto**: número de página, total de páginas ("página 3 de 12"), **cabeçalhos dinâmicos** a partir de
  um estilo de parágrafo, data e nome do arquivo – elas se atualizam sozinhas.
- **Índice** a partir de estilos de parágrafo, com níveis, **pontos de preenchimento** e números de página que se
  mantêm atualizados; última tabulação alinhada à direita na margem com caracteres de preenchimento (listas de preços,
  cardápios).
- **Notas de rodapé** na parte inferior do quadro de texto, numeradas continuamente, e **referências cruzadas**
  ("veja a página 12").
- **Viúvas e órfãs** são evitadas, inclusive uma única palavra na última linha de um parágrafo.
- **Grade de linha de base por estilo de parágrafo**, como no InDesign; **Texto > Inserir** e o menu de contexto
  durante a digitação oferecem campos, notas de rodapé e referências cruzadas.
- Nova **caixa de diálogo de estilos** para estilos de parágrafo e de caractere, com "Estilo do parágrafo seguinte",
  inspirada no Word: abas para fonte, espaçamento e recuos, espaçamento entre linhas 1/1,5/2 com um clique.

### Novo: modelos
- **Modelos (.vte)** funcionam como os modelos do Word: abrir um deles gera um documento novo, sem título; salvar
  nunca sobrescreve o modelo.
- **156 modelos** em 15 categorias – folhetos, convites, cartões de visita, calendários, livretos, cartas, cardápios,
  vales e certificados, cartazes, etiquetas, redes sociais e mais – com imagens de visualização e
  **226 famílias de fontes gratuitas**.
- **Escolher fontes** (Windows): o instalador coloca as fontes incluídas na pasta do programa e, ao final, abre uma
  seleção por grupos com visualização de todos os estilos; a instalação é feita para todos os usuários ou só para
  você. Depois em **Ferramentas > Instalar fontes**, também para removê-las. Os modelos aparecem corretamente no
  TANGENTA mesmo sem instalar suas fontes.
- **Campos de data** como `[DD]. [MMM] [YYYY]` ou `[YYYY+1]` são preenchidos com a data de hoje quando você abre um
  modelo, no idioma da página.
- **Pastas de modelos globais e próprias**: a equipe de TI pode definir uma pasta compartilhada (também uma unidade de
  rede) no Windows (registro/GPO), no Linux (`/etc/tangenta/tangenta.ini`) e no macOS (perfil de configuração) e
  bloqueá-la, se desejar.
- **Miniaturas no Explorer** para arquivos .vek e .vte no Windows.

### Novo: desenho, imagens e IA
- **Os traços artísticos observam antes de desenhar**: um modelo de profundidade e o motivo decidem o que é desenhado
  em detalhe e o que é apenas sugerido. **Lápis e carvão** adotam a textura de desenhos reais por transferência de
  estilo, e o **Impressionismo** no estilo **Monet** pinta à maneira de "Impression, soleil levant" com as cores da
  sua foto.
- **Desenhar com IA** como segunda opinião ao lado dos **Traços artísticos**, com controles deslizantes por estilo.
- **Expandir a imagem com IA**: preencher uma moldura, estender até a borda da página incluindo a sangria, até uma
  proporção escolhida ou livremente; o resultado é alinhado ao original e as emendas são ajustadas.
- **Imagens como máscaras**: imagens recortadas aparam ou vazam outros objetos com o seu motivo, e não com o retângulo
  da imagem; **Aparar** e **Interseção** com **Espaçamento** (por exemplo, texto sobre uma forma com 2 mm de espaço em
  volta das letras).
- **Janela de encaixe Ajustes** para cor e tom, agindo sobre todos os objetos selecionados em um único passo de
  desfazer; **paleta do documento** na parte inferior com as suas próprias cores.
- **Colar células do Excel ou do Calc**: reconhecidas como tabela; em tabelas formatadas, apenas os valores.
- Marcadores de **impressão em série** entre chaves: `{Name}`.
- As sombras em perspectiva de imagens recortadas começam nos pés.

### Novo: trabalhar com documentos
- **Editar documentos do ThurWiki, SharePoint ou WebDAV** e salvá-los de volta – com bloqueio, para que duas pessoas
  não sobrescrevam o trabalho uma da outra.
- **Trabalhar sem documento**, um indicador de carregamento em vez de uma página vazia, e progresso para cada tarefa
  longa.
- O **texto artístico** mantém a sua âncora: o texto centralizado cresce para os dois lados enquanto você digita, o
  texto alinhado à direita, para a esquerda.
- **Ajuste**: ao redimensionar proporcionalmente por um canto, o canto se ajusta às linhas-guia; a ferramenta
  **Forma** ajusta nós, pontos de controle e molduras de imagem; com Ctrl (somente horizontal/vertical), a direção
  livre continua se ajustando.
- **Editar > Desmarcar tudo**; tamanho da interface de 70 % e 75 % para telas 4K com escala do sistema alta.

### Idiomas
- A **ajuda** agora está disponível em alemão, inglês, francês, italiano, espanhol, português (Brasil) e
  chinês (simplificado) – 17 capítulos cada, com os mesmos nomes de menus e caixas de diálogo do programa.
- Todas as mensagens do programa estão traduzidas, inclusive as descrições que o assistente de IA recebe sobre as
  suas ferramentas; o português é sempre o português do Brasil.

### Instalação e distribuição
- **Windows**: novo instalador em sete idiomas, como instalador online (baixa os modelos de IA) e instalador offline
  (modelos incluídos). O **MSI** contém os modelos de IA e aceita `MODELS=All|None|Drawing|Matting` e
  `FONTS=Default|All|None|Ask|Sans,Serif,Display,Script,Mono,Decorative,Historic`.
- **macOS**: além da imagem de disco, um **pacote de instalação (.pkg)** no qual você escolhe modelos, fontes e
  modelos de IA; instalação silenciosa para a TI com `installer`.
- **Linux**: pacotes para Debian e Ubuntu, agora também **RPM** para Fedora 43, AlmaLinux/Rocky Linux/RHEL 9 e 10 e
  openSUSE Tumbleweed e Leap 16. Modelos, fontes e modelos de IA vêm como pacotes separados
  (`tangenta-templates`, `tangenta-fonts`, `tangenta-models`), que são instalados junto por padrão.
- **Flatpak** em duas variantes: com modelos, fontes e transferência de estilo, ou adicionalmente com todos os
  modelos de IA para computadores sem acesso à internet.

### Corrigido
- **Texto no caminho após copiar**: arquivos com números de objeto duplicados (por exemplo, gerados por scripts)
  moviam o texto em um caminho para outro objeto, inclusive em outra página. O TANGENTA agora repara esses arquivos ao
  abri-los e informa isso; cópias feitas com **Duplicar**, **Colar** ou **Duplicar página** seguem o seu próprio
  caminho, clone ou conector copiado.
- **Telas 4K**: fotos grandes eram mostradas de forma incompleta ao aplicar zoom (faltava uma faixa embaixo ou na
  lateral) e eram carregadas em uma resolução desnecessariamente alta.
- Exportação PDF/A no Fedora e no RHEL, o **Assistente de recorte** com fontes do sistema largas, negrito em fontes
  variáveis, nomes de fontes com peso ("Sniglet ExtraBold").
- Exportação de PDF no formato exato da página; o SuperTrace mantém textos pequenos na sua própria cor.
- Muitas correções encontradas durante a gravação dos vídeos tutoriais e pelos testes automáticos de versão, que
  agora também rodam em todas as distribuições Linux suportadas e em uma tela 4K simulada.

### Pacotes
| Arquivo | Sistema |
|---|---|
| `TANGENTA-0.94-x64-setup.exe` | Windows 10/11, assistente de instalação, baixa os modelos de IA (`/quiet`, `/passive`) |
| `TANGENTA-0.94-x64-setup-offline.exe` | Windows 10/11, assistente de instalação com modelos de IA incluídos |
| `TANGENTA-0.94-x64.msi` | Windows, distribuição em rede (`msiexec /i … /qn MODELS=… FONTS=…`) |
| `TANGENTA-0.94-macos.pkg` | macOS 13 ou mais recente, instalador com modelos, fontes e modelos de IA à escolha |
| `TANGENTA-0.94-macos.dmg` | macOS 13 ou mais recente, somente o programa |
| `tangenta_0.94-1.debian13_amd64.deb` etc. | Debian 12/13, Ubuntu 24.04/26.04, além de `tangenta-templates`, `tangenta-fonts`, `tangenta-models` |
| `tangenta-0.94-1.fc43.x86_64.rpm` etc. | Fedora 43, AlmaLinux/Rocky/RHEL 9 e 10, openSUSE Tumbleweed/Leap 16, além dos três pacotes adicionais |
| `TANGENTA-0.94-x86_64.flatpak` | qualquer sistema Linux com Flatpak |
| `TANGENTA-0.94-x86_64-models.flatpak` | o mesmo, com todos os modelos de IA |

Os **recursos de IA** precisam da sua própria chave de API (OpenAI ou Google Gemini para editar e expandir imagens,
qualquer provedor suportado para traduzir) ou de uma assinatura do Claude para o assistente; os custos são cobrados
pelo provedor.

**macOS:** a versão para Mac ainda não foi autenticada (notarized) pela Apple. Na primeira inicialização, abra
*Ajustes do Sistema → Privacidade e Segurança* e clique em *Abrir Mesmo Assim*, ou execute
`xattr -dr com.apple.quarantine /Applications/TANGENTA.app`.

**Windows:** os pacotes ainda não são assinados. Se o Windows mostrar "O Windows protegeu o computador", clique em
*Mais informações* → *Executar assim mesmo*.

Somas de verificação: `SHA256SUMS-0.94.txt` (`sha256sum --ignore-missing -c SHA256SUMS-0.94.txt`).

### Uma alternativa gratuita ao CorelDRAW
Procurando uma **alternativa gratuita ao CorelDRAW** para Windows, macOS ou Linux? O TANGENTA funciona do jeito a que
os usuários do CorelDRAW estão acostumados – menus, atalhos, janelas de encaixe, SuperClip no estilo do PowerClip,
SuperTrace no estilo do PowerTRACE –, abre arquivos **CDR e CMX** e vai muito além: documentos multilíngues com
tradução por IA, visualização de livro, 3D real com path tracer, um assistente de IA que desenha vetores no seu
documento, edição de imagens com IA e remoção de fundo local, tabelas com importação do Excel – e tudo isso gratuito
e de código aberto sob a GPL.

*CorelDRAW, PowerClip e PowerTRACE são marcas registradas da Corel Corporation. O TANGENTA é um projeto independente e
não é afiliado à Corel Corporation nem endossado por ela.*

# Personalização

Você pode adaptar o TANGENTA à sua maneira de trabalhar: configurações no diálogo Opções, barras de ferramentas próprias, atalhos próprios, o idioma da interface, um esquema de cores claro ou escuro e o tamanho de ícones e barras.

## O diálogo Opções {#dlg-options}

Cada página do diálogo, com todos os campos, está descrita no capítulo [Opções em detalhe](20-optionen.md); `F1` e **?** levam até lá.

Abra **Ferramentas > Opções …** (`Ctrl+J`). À esquerda há uma árvore de páginas; à direita, a página selecionada com um título azul. Na parte inferior ficam os botões OK, Cancelar e Ajuda.

- **OK** aplica todas as alterações; **Cancelar** as descarta.
- Campos acinzentados pertencem a funções que o TANGENTA ainda não tem. A dica de ferramenta deles diz "Disponível em uma versão futura do TANGENTA".
- Muitos lugares do programa abrem as opções diretamente na página correspondente, por exemplo **Exibir > Ajustar a > Configurações …**, um clique duplo no canto entre as réguas ou o botão ⚙ na janela de IA.

<!-- Image: Options dialog with the tree expanded, Workspace > General page -->

A árvore tem três áreas principais.

### Área de trabalho

Configurações que valem para o seu trabalho com o TANGENTA, independentemente do documento.

| Página | Conteúdo |
|---|---|
| Geral | comportamento ao iniciar, caixa de diálogo 'Novo documento', número de níveis de desfazer, Idioma, Esquema de cores (claro ou escuro), centralizar caixas de diálogo, procurar novas versões ao iniciar |
| Exibição | dicas de ferramenta, visualização em tela cheia com borda da página, ação padrão da roda do mouse (zoom ou rolagem) |
| Editar | restrição de ângulo (padrão 15 graus), editar bitmaps com clique duplo, comportamento de novos quadros SuperClip |
| Ajustar aos objetos | ajuste ativado e desativado (`Alt+Z`), raio de ajuste, marcadores, dica na tela, ajustar à página, modos de ajuste nó, borda e centro |
| Guias dinâmicas | ativadas e desativadas (`Alt+Shift+D`), marcas de escala, espaçamento, lista de ângulos |
| Guias de alinhamento | ativadas e desativadas (`Alt+Shift+A`), cor, grupos ou objetos individuais, margens |
| Avisos | lista de mensagens de aviso |
| Scripts | pasta de scripts e tempo limite para scripts (veja [Scripts](14-skripte.md)) |
| Salvar | backup automático e intervalo, pasta para backups, cópia de backup ao salvar |
| SuperTrace | tipo de imagem para o traçado rápido, desempenho ou qualidade, mesclar cores (veja [Bitmaps](08-bitmaps.md#dlg-trace)) |
| Plug-ins | reservado para pastas de plug-ins |
| Texto | quadros de texto de parágrafo, fontes, verificação ortográfica, Correção rápida (veja [Texto](06-text.md)) |
| Caixa de ferramentas | configurações das ferramentas: Cota, Reconhecimento de formas, Mão livre/Bézier, Ferramenta Seleção, Ferramenta Elipse, Ferramenta Borracha, Ferramenta Retângulo, Ferramenta Tabela, Ferramenta Conector, Preenchimento de malha, Faca, Papel milimetrado, Espiral, Cota angular, Zoom/Panorâmica |
| Personalização | Barras de comandos, Comandos (atalhos), Paleta de cores, Aplicativo |

> **Dica:** Em **Caixa de ferramentas > Ferramenta Seleção**, você escolhe como `Ctrl` e `Shift` se comportam ao arrastar: "Clássico" (Ctrl = restringir, Shift = a partir do centro) ou "Padrão do Windows" (Ctrl = duplicar o original, Shift = restringir).

### Documento

Configurações que pertencem ao documento atual.

| Página | Conteúdo |
|---|---|
| Geral | preencher curvas abertas, modo de exibição, distância de duplicação |
| Tamanho da página | tamanho e orientação, borda da página, resolução de renderização, sangria |
| Layout | Página inteira, Livro, Livreto, Cartão de mesa, Dobra lateral ou Dobra superior, Dobra paralela; páginas lado a lado |
| Etiqueta | papel normal ou folha de etiquetas (veja [Etiquetas](12-dateien.md#labels)) |
| Fundo | sem fundo, cor sólida ou bitmap |
| Linhas-guia | mostrar linhas-guia e ajustar a elas, cores; subpáginas Horizontal, Vertical, Linhas-guia (inclinadas) e Predefinições |
| Grade | grade do documento, grade de linhas de base, grade de pixels |
| Réguas | distância de deslocamento das teclas de seta (maior com `Shift`, menor com `Ctrl`), unidades, origem, divisões da escala, escala do desenho |
| Salvar | otimização do arquivo salvo |
| Exportação HTML | configurações para **Arquivo > Publicar na web: HTML …** |

Para mais informações, veja os capítulos [Páginas e camadas](11-seiten-ebenen.md) e [Arquivos](12-dateien.md).

### Global

Configurações para o programa inteiro.

| Página | Conteúdo |
|---|---|
| Imprimir | estilo de impressão padrão, imprimir somente a página atual; subpágina Compatibilidade de driver |
| Efeitos de bitmap | método de visualização dos efeitos de bitmap, últimos valores usados |
| Fatura QR | beneficiário (conta e endereço) para a fatura QR suíça, moeda e idioma das novas faturas QR (veja [abaixo](#dlg-options-qrbill)) |
| Filtros | formatos de imagem suportados; subpágina Associar (associar tipos de arquivo ao TANGENTA, no Windows) |
| Cor | cores especiais (planejado) |
| Pesquisa de imagens | chaves de API para os acervos de imagens, com teste (veja [Pesquisa de imagens](10-bildersuche.md)) |
| IA | acessos à IA, padrão para "pode alterar", caminho para o Claude Code (veja [Assistente de IA](09-ki.md#dlg-ai-accounts)) |
| Pesquisa na web | o serviço de pesquisa da IA: SearXNG ou Brave Search |

### Meu endereço {#opt-global-me}

A página **Global > Meu endereço** contém o seu endereço de remetente (nome ou empresa, rua e número, CEP e cidade). Ele aparece nas etiquetas de remetente em "Simples" (veja [Etiquetas](21-einfach.md#simple-labels)). Sem dados aqui, vale o beneficiário da fatura QR.

### Fatura QR {#dlg-options-qrbill}

A página **Global > Fatura QR** contém os dados de que uma fatura QR suíça precisa sobre você como beneficiário. Eles valem para toda fatura QR com **Beneficiário das opções** – as recém-inseridas e as de modelos como **Invoice and quotation (Swiss QR bill)**. Como a própria fatura QR funciona está descrito em [Fatura QR suíça](07-effekte.md#dlg-qrbill).

| Campo | Conteúdo |
|---|---|
| **Conta (IBAN ou QR-IBAN):** | IBAN da Suíça ou do Liechtenstein, 21 caracteres; digitado com ou sem espaços, em blocos de quatro ao sair do campo |
| **Nome:** | titular da conta (empresa ou nome), no máximo 70 caracteres |
| **Rua e número:** | separados, como exigido desde novembro de 2025 (endereço estruturado) |
| **Código postal e localidade:** | código postal sem o código do país (8000, não CH-8000), localidade com no máximo 35 caracteres |
| **País:** | código de duas letras, p. ex. CH, LI ou DE (padrão CH) |
| **Moeda:** | CHF ou EUR para as faturas QR recém-inseridas |
| **Idioma da parte de pagamento:** | **Idioma da página** ou fixo: alemão, francês, italiano, inglês, romanche – para as faturas QR recém-inseridas |

O TANGENTA verifica durante a digitação, com as mesmas regras da fatura QR: um campo errado ou vazio recebe uma moldura vermelha, e os motivos aparecem abaixo (por exemplo, "O dígito verificador do IBAN está errado"). "✔ Completo e válido" significa que está tudo certo. Com um **QR-IBAN**, aparece uma observação: as faturas com ele precisam de uma referência QR e da moeda CHF; por isso, as novas faturas QR já definem o tipo de referência como referência QR.

- Os dados só valem depois de **OK**. A partir daí, todas as faturas QR com **Beneficiário das opções** acompanham imediatamente, também em documentos abertos.
- Eles ficam armazenados localmente no seu usuário. Os documentos salvos contêm uma cópia, para que outro computador sem dados próprios mostre a mesma fatura; se ele tiver dados próprios, valem os dele.
- As faturas QR existentes mantêm a moeda e o idioma; esses dois padrões só valem ao inserir.
- O botão **Salvar nas opções** no diálogo da fatura QR também preenche esta página.

## Barras de ferramentas próprias {#dlg-customize-toolbars}

Coloque os comandos usados com frequência em barras de ferramentas próprias. Qualquer comando de menu pode ser colocado ali, inclusive as ferramentas.

[Vídeo: Noções básicas do TANGENTA para iniciantes – todas as ferramentas importantes em um curso](https://www.youtube.com/watch?v=Gho-_xoUqXM)

### Criando uma barra de ferramentas

1. Abra **Ferramentas > Opções > Área de trabalho > Personalização > Barras de comandos**.
2. Na área "Barras de ferramentas personalizadas", clique em **Novo …**.
3. Digite um nome e confirme com OK.

A nova barra aparece no alto da janela principal, em uma linha própria. Enquanto estiver vazia, ela mostra a indicação "Arraste comandos para cá".

Na área "Barras de ferramentas personalizadas", você também pode:

- mostrar ou ocultar uma barra com a caixa de seleção dela
- renomear uma barra com **Renomear …**
- remover uma barra com **Excluir** (com confirmação)

### Adicionando comandos

1. Com as opções abertas, vá para a página **Área de trabalho > Personalização > Comandos**.
2. No canto superior esquerdo, escolha o grupo: um menu como "Arquivo" ou "Organizar", "Caixa de ferramentas" para as ferramentas, ou "Deslocamento" para os comandos das teclas de seta.
3. Arraste um comando da lista para a sua barra de ferramentas. Uma linha preta mostra onde ele será inserido.

Um comando aparece no máximo uma vez na mesma barra. Se você o arrastar uma segunda vez, o TANGENTA apenas o move.

![Opções, página Comandos, um comando sendo arrastado para uma barra de ferramentas própria](img/dlg-options-commands.png)

### Organizando, separadores, removendo

Enquanto o diálogo Opções está aberto, as barras de ferramentas próprias ficam no modo de edição e são contornadas por uma borda azul tracejada. O restante da janela principal fica bloqueado durante esse tempo.

- **Mover**: arraste um botão para outra posição na mesma barra ou para outra barra própria.
- **Remover**: arraste o botão para fora da barra e solte-o em qualquer lugar.
- **Clique com o botão direito em um botão**: "Inserir separador antes" ou "Remover da barra".
- **Clique com o botão direito em uma área vazia da barra**: "Adicionar separador".

Quando as opções não estão abertas, os botões funcionam normalmente. Mantenha `Alt` pressionado para mover um botão ou arrastá-lo para fora.

### Movendo barras

Cada barra de ferramentas própria tem uma alça no início. Arraste a alça para encaixar a barra em outra borda da janela ou para deixá-la flutuar livremente. O TANGENTA memoriza o conteúdo e a posição das barras.

## Alterando atalhos {#dlg-shortcuts}

Cada comando de menu, cada ferramenta e os comandos de deslocamento com as teclas de seta podem ter seu próprio atalho. As atribuições padrão estão listadas no capítulo [Atalhos de teclado](15-tastenkuerzel.md).

1. Abra **Ferramentas > Opções > Área de trabalho > Personalização > Comandos**.
2. No canto superior esquerdo, escolha o grupo e, em seguida, o comando na lista.
3. À direita, vá para a guia **Teclas de atalho**.
4. Clique no campo "Nova tecla de atalho:" e pressione a combinação de teclas desejada.
5. Em "Atribuído atualmente a:", você vê se o atalho já pertence a outro comando.
6. Clique em **Atribuir**.
7. Feche as opções com OK.

Um atalho sempre pertence a um único comando. Se você atribuir um atalho que já está em uso, o comando anterior o perde.

Outros botões na guia Teclas de atalho:

- **Excluir** remove o atalho do comando selecionado. A lista "Teclas de atalho atuais:" mostra o atalho atual.
- **Redefinir tudo** restaura todos os atalhos aos valores padrão.

As outras guias:

- **Geral** mostra a descrição breve do comando ("Ajuda de dica de ferramenta:") e onde ele pode ser encontrado ("Disponível atualmente em:"), inclusive nas suas barras de ferramentas próprias.
- **Aparência** mostra o título e o ícone do comando.

> **Atenção:** Atalhos da área de desenho, como `Space` e as teclas de seta, só funcionam quando a área de desenho está em foco. Nos campos e nas listas das janelas de encaixe, essas teclas mantêm seu significado normal.

## Idioma da interface

O TANGENTA fala Deutsch, English, Français, Italiano, Español, Português e 简体中文 (chinês simplificado). A menos que você escolha outra coisa, ele segue o idioma do sistema; se o TANGENTA não suportar esse idioma, ele aparece em inglês.

1. Escolha **Exibir > Idioma**. Em todos os idiomas, o nome do menu inclui também "(Language)", para que você o encontre mesmo em um idioma desconhecido.
2. Escolha um idioma ou "Igual ao sistema".
3. O novo idioma passa a valer na próxima vez que você iniciar o programa. O TANGENTA pergunta se deve reiniciar imediatamente. Se houver alterações não salvas, ele pergunta antes de reiniciar.

Você encontra a mesma escolha em **Ferramentas > Opções > Área de trabalho > Geral**, no campo "Idioma (Language):".

> **Dica:** O idioma da verificação ortográfica é independente disso. Ele é definido em **Ferramentas > Opções > Área de trabalho > Texto > Correção rápida**, no campo "Idioma:".

## Esquema de cores: claro ou escuro {#color-scheme}

O TANGENTA pode mostrar a sua interface clara (como até agora) ou escura. O esquema escuro poupa os olhos com pouca luz e faz o desenho se destacar mais.

1. Abra **Ferramentas > Opções > Área de trabalho > Geral**.
2. No campo "Esquema de cores:", escolha uma das opções:

| Opção | Efeito |
|---|---|
| Igual ao sistema | segue a configuração do sistema operacional (no Windows: **Configurações > Personalização > Cores > Escolha o modo de aplicativo padrão**) e muda junto quando você a altera |
| Claro | interface clara (padrão) |
| Escuro | menus, barras, janelas de encaixe, diálogos, ajuda e barras de título escuros; a área em torno da página fica cinza-escura |

3. Clique em OK. O esquema de cores muda imediatamente, sem reiniciar.

A página e tudo o que você desenha mantêm as suas cores reais no esquema escuro: uma página branca continua branca, e as imagens de visualização nos diálogos mostram o desenho como no papel. No esquema escuro, os ícones são desenhados em cores claras para que fiquem bem visíveis nas barras escuras. Nos dois esquemas, o texto tem contraste suficiente com o seu fundo (no mínimo 4,5:1).

## Tamanho da interface

Se ícones, barras e texto estiverem pequenos ou grandes demais, defina o tamanho em **Exibir > Tamanho da interface**:

| Entrada | Efeito |
|---|---|
| 70% a 200% | aumenta ou reduz a interface inteira em etapas (70, 75, 80, 90, 100, 110, 125, 150, 175, 200%) |
| Ajustar ao tamanho da tela (agora …%) | ícones, barras e a paleta de cores têm o mesmo tamanho em qualquer tela, independentemente da escala do sistema |

O padrão é 100% sem ajuste ao tamanho da tela; o TANGENTA segue então a escala do sistema como os outros programas. Se a interface ocupar espaço demais em uma tela 4K com escala do sistema alta, escolha 90%, 80% ou 75%: a página e a área de desenho ganham mais espaço e o texto continua nítido. O novo tamanho passa a valer na próxima vez que você iniciar o programa; o TANGENTA oferece reiniciar imediatamente.

## Outras personalizações

- **Mostrar e ocultar barras**: **Ferramentas > Opções > Área de trabalho > Personalização > Barras de comandos**: Barra de menus, Barra de status, Padrão, Barra de propriedades, Caixa de ferramentas, Réguas.
- **Janelas de encaixe**: mostre-as e oculte-as em **Janela > Janelas de encaixe** e mova-as pela barra de título (veja [A interface](02-oberflaeche.md)).
- **Posições das janelas**: ao sair, o TANGENTA memoriza o tamanho e a posição da janela principal, das janelas de encaixe e das barras de ferramentas próprias.
- **Réguas calibradas**: em **Ferramentas > Opções > Área de trabalho > Caixa de ferramentas > Zoom/Panorâmica**, **Calibrar réguas …** ajusta a régua da tela a uma régua real, para que o zoom de 100% corresponda ao tamanho real.

# Pesquisa de imagens

Com a Pesquisa de imagens, você encontra fotos e ícones gratuitos em vários acervos online e os insere diretamente no documento, com o autor e a licença no nome do objeto.

## Pesquisa de imagens {#dlg-image-search}

Abra a pesquisa com **Arquivo > Pesquisa de imagens …** ou **Bitmaps > Pesquisa de imagens …**.

<!-- Image: Image Search with tiles, author and license below the images -->

### Pesquisando

1. Descreva no campo de pesquisa o motivo, não a finalidade. Duas ou três palavras bastam, por exemplo "server rack". Termos em inglês costumam trazer mais resultados.
2. Escolha se você está procurando **Fotos e ícones**, **Somente fotos** ou **Somente ícones**.
3. Marque os acervos que você quer consultar.
4. Clique em **Pesquisar** ou pressione `Enter`. **Carregar mais** busca mais resultados.

Se **somente de uso livre** estiver marcado, aparecem apenas imagens que você tem permissão para inserir. Sem a marca de seleção, a pesquisa também mostra visualizações da Getty, iStock, Adobe Stock e resultados premium: elas ajudam você a encontrar um motivo, mas você não pode inseri-las.

Depois de uma pesquisa em vários acervos, você pode restringir a exibição a acervos individuais em **Mostrar**; **Todos** volta a mostrar tudo. A pesquisa em si não muda.

### Vendo os resultados

- Clicar em um bloco mostra abaixo dele o título, o acervo, o **Autor**, a **Licença**, o tamanho e os termos da licença, além de um link **Página no provedor**.
- Um clique duplo abre uma visualização maior, veja abaixo.

### Visualização ampliada {#dlg-image-viewer}

Um clique duplo em um bloco abre a imagem em uma janela própria; a imagem se ajusta ao tamanho da janela. Abaixo dela aparecem as mesmas informações que sob os blocos (título, acervo, autor, licença).

| Botão | Efeito |
|---|---|
| **◀**, **▶** | resultado anterior ou seguinte (também com as teclas de seta para a esquerda e para a direita) |
| **Abrir no navegador** | mostra a página da imagem no provedor |
| **Inserir** | insere a imagem no documento, como **Inserir** na pesquisa de imagens |
| **Fechar** | fecha a visualização (também `Esc`) |

### Inserindo e resolução

1. Escolha um bloco.
2. Em **Resolução**, escolha qual versão será inserida. O original é o melhor, mas também o maior arquivo; dependendo do acervo, há níveis menores disponíveis. Alguns ícones estão disponíveis como **SVG (vetor)**: eles entram no documento como curvas editáveis.
3. Clique em **Inserir**.

### Crédito no nome do objeto

O TANGENTA escreve o crédito no nome do objeto inserido, por exemplo "Matterhorn by Max Muster (Wikimedia Commons, CC BY-SA 4.0)". Você o encontra no Gerenciador de objetos. Após a inserção, a barra de status também mostra os termos da licença.

> **Atenção:** Muitas licenças livres exigem atribuição. Inclua o crédito no seu trabalho final conforme a licença exige.

[Vídeo: Pesquisa de imagens: encontrar fotos e ícones gratuitos, configurar chaves de API](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Acervos e chaves

Alguns acervos funcionam sem chave; para os demais, você informa uma chave de API para cada um em **Ferramentas > Opções > Global > Pesquisa de imagens**. O botão **Chaves …** no diálogo de pesquisa leva você diretamente para lá. Acervos sem chave aparecem acinzentados no diálogo de pesquisa; a dica de ferramenta informa onde obter a chave.

| Acervo | Chave | Observação |
|---|---|---|
| **Wikimedia Commons** | não necessária | imagens livres, geralmente com atribuição obrigatória |
| **Openverse** | não necessária | reúne imagens livres de muitos acervos, inclusive do Flickr; sem chave, 20 pesquisas por minuto, 200 por dia |
| **Icons8** | opcional | sem chave, apenas PNGs pequenos (100 pixels) com link obrigatório para icons8.com; com chave (developers.icons8.com) como SVG |
| **Flaticon** | chave do Magnific | funciona pela interface do Magnific; ícones gratuitos como SVG com atribuição |
| **Magnific (antes Freepik)** | magnific.com/developers/dashboard | o maior catálogo; a interface é cobrada separadamente da assinatura |
| **Pixabay** | na sua conta Pixabay, em "Documentation → API" | |
| **Unsplash** | "Access Key" de um aplicativo em unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | apenas visualizações com marca d'água |
| **Getty Images** | developers.gettyimages.com | apenas visualizações com marca d'água |
| **iStock** | chave separada, mesma interface da Getty | apenas visualizações com marca d'água |

Ao lado de cada campo de chave, **Testar** verifica a chave com uma pequena pesquisa de teste, sem baixar nada. Campos vazios significam: o acervo não é consultado. As chaves ficam armazenadas localmente nas suas configurações e permanecem ocultas mesmo enquanto você digita.

> **Dica:** O [Assistente de IA](09-ki.md#docker-ai) também usa a Pesquisa de imagens quando você pede uma foto a ele.

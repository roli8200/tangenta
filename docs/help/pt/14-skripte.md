# Scripts em JavaScript

Com scripts em JavaScript, você automatiza tarefas repetitivas: criar formas em grades, alterar muitos objetos de uma vez, calcular valores. Este capítulo mostra a janela de encaixe Scripts, a pasta de scripts e a interface de scripts.

## Janela de encaixe Scripts {#docker-script}

Abra a janela de encaixe com **Ferramentas > Scripts > Editor de scripts** ou em **Janela > Janelas de encaixe > Scripts**.

<!-- Image: Scripts docker with a sample script and output -->

| Área | Função |
|---|---|
| Lista suspensa no alto | **(Novo script)** ou um script da pasta de scripts; ao selecionar um, ele é carregado no editor |
| Botão **Executar** | executa o script que está no editor; `Ctrl+Enter` no editor faz o mesmo |
| Botão **Salvar na pasta de scripts** | pede um nome e salva o script como arquivo `.js` |
| Botão **Abrir pasta de scripts** | abre a pasta no gerenciador de arquivos |
| Editor | o código-fonte; na primeira vez que você o abre, ele contém um script de exemplo |
| Saída | tudo o que o script gera com `console.log`; mensagens de erro aparecem em vermelho |

### Escrevendo e executando um script

1. Escolha **(Novo script)** ou um script salvo.
2. Escreva ou altere o código no editor.
3. Pressione `Ctrl+Enter` ou clique em **Executar**.
4. Se você não gostar do resultado, `Ctrl+Z` desfaz a execução inteira.

É bom saber:

- Uma execução é **uma** etapa de desfazer.
- Se ocorrer um erro, o documento permanece inalterado; a mensagem de erro aparece na saída.
- Se um script for executado por mais tempo que o tempo limite (padrão 30 segundos), ele é interrompido.
- Scripts não têm acesso a arquivos, à rede nem a outros programas.

## Pasta de scripts e menu Scripts

Os scripts salvos são armazenados como arquivos `.js` na pasta de scripts. O menu **Ferramentas > Scripts** contém:

- **Editor de scripts**: abre a janela de encaixe.
- **Executar script …**: permite escolher qualquer arquivo `.js` e o executa.
- todos os scripts da pasta de scripts, prontos para serem executados diretamente
- **Abrir pasta de scripts**

Se um script executado pelo menu falhar, a janela de encaixe se abre com a mensagem de erro.

Em **Ferramentas > Opções > Área de trabalho > Scripts**, você define:

| Configuração | Significado |
|---|---|
| **Pasta de scripts:** | pasta para scripts; vazio = pasta `Skripte` na pasta de dados do programa (no Windows `%APPDATA%\Tangenta\Tangenta\Skripte`) |
| **Interromper o script após:** | tempo limite em segundos (1–3600) |

> **Dica:** Guarde na pasta de scripts os scripts que você usa com frequência. Eles aparecem então diretamente no menu **Ferramentas > Scripts**.

## Noções básicas da interface

Os scripts são JavaScript (ECMAScript 7) e trabalham com o documento por meio do objeto `tg`.

- Medidas em **milímetros**, coordenadas da página: (0,0) é o canto superior esquerdo, y aumenta para baixo.
- Cores como `"#rrggbb"`, `"#rrggbbaa"` ou nomes como `"orange"` ou `"royalblue"`; `null` significa sem cor.
- Novos objetos recebem o preenchimento e o contorno padrão. Após a execução, o último objeto criado fica selecionado (ou o que `tg.select` tiver definido).

## O objeto tg

| Propriedade / função | Significado |
|---|---|
| `tg.pageCount` | número de páginas |
| `tg.currentPage` | página atual (a partir de 1), pode ser definida |
| `tg.pageWidth`, `tg.pageHeight` | tamanho da página atual em mm |
| `tg.version` | versão da interface de scripts |
| `tg.rectangle(x, y, w, h, radius?)` | retângulo, opcionalmente com cantos arredondados |
| `tg.ellipse(x, y, w, h)` | elipse |
| `tg.polygon(x, y, w, h, corners?, star?)` | polígono ou estrela (padrão 5 cantos) |
| `tg.line(x1, y1, x2, y2)` | linha |
| `tg.polyline([[x, y], …], closed?)` | linha poligonal |
| `tg.text(x, y, text, pt?, font?)` | texto artístico (padrão 24 pt) |
| `tg.selection()` | objetos selecionados |
| `tg.select(obj)` ou `tg.select([obj, …])` | definir a seleção |
| `tg.objects()` | todos os objetos da página atual |
| `tg.find(id)` | objeto pelo seu número |
| `console.log(…)`, `tg.print(…)` | saída na janela de encaixe |

## Objetos

As funções de `tg` retornam objetos com estas propriedades e funções:

| Propriedade / função | Significado |
|---|---|
| `id`, `type` | número e tipo (`rectangle`, `ellipse`, `polygon`, `curve`, `text`, `table`, `image` …) |
| `x`, `y`, `width`, `height` | retângulo delimitador; defini-los move ou dimensiona o objeto |
| `fill`, `stroke`, `strokeWidth` | cor de preenchimento, cor do contorno, largura do contorno em mm |
| `text` | conteúdo de um objeto de texto |
| `name` | nome no Gerenciador de objetos |
| `move(dx, dy)`, `moveTo(x, y)` | mover, de forma relativa ou para uma posição |
| `rotate(degrees, cx?, cy?)` | girar no sentido anti-horário; sem centro, em torno do meio |
| `scale(sx, sy?)` | dimensionar em torno do centro |
| `duplicate(dx?, dy?)` | copiar; retorna o novo objeto |
| `remove()` | excluir |
| `properties()`, `get(name)`, `set(name, value)` | ler e definir valores da barra de propriedades, p. ex. `points` para um polígono, `rows`/`columns` para uma tabela |

## Exemplos

Grade de círculos, cor por coluna:

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

Mover todos os objetos selecionados 5 mm para a direita e dar a eles um contorno vermelho:

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

Gerar informações da página:

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **Dica:** O [Assistente de IA](09-ki.md#docker-ai) desenha formas simples por conta própria usando scripts como estes.

# Scripts JavaScript

Avec des scripts en JavaScript, vous automatisez les tâches répétitives : créer des formes en grille, modifier de nombreux objets à la fois, calculer des valeurs. Ce chapitre présente le menu fixe Scripts, le dossier des scripts et l'interface de script.

## Menu fixe Scripts {#docker-script}

Ouvrez le menu fixe avec **Outils > Scripts > Éditeur de scripts** ou via **Fenêtre > Menus fixes > Scripts**.

<!-- Image: Scripts docker with a sample script and output -->

| Zone | Fonction |
|---|---|
| Liste déroulante en haut | **(Nouveau script)** ou un script du dossier des scripts ; la sélection le charge dans l'éditeur |
| Bouton **Exécuter** | exécute le script de l'éditeur ; `Ctrl+Enter` dans l'éditeur fait de même |
| Bouton **Enregistrer dans le dossier des scripts** | demande un nom et l'enregistre comme fichier `.js` |
| Bouton **Ouvrir le dossier des scripts** | ouvre le dossier dans le gestionnaire de fichiers |
| Éditeur | le code source ; à la première ouverture, il contient un script d'exemple |
| Sortie | ce que le script affiche avec `console.log` ; les messages d'erreur apparaissent en rouge |

### Écrire et exécuter un script

1. Choisissez **(Nouveau script)** ou un script enregistré.
2. Écrivez ou modifiez le code dans l'éditeur.
3. Appuyez sur `Ctrl+Enter` ou cliquez sur **Exécuter**.
4. Si le résultat ne vous convient pas, `Ctrl+Z` annule toute l'exécution.

Bon à savoir :

- Une exécution constitue **une** étape d'annulation.
- Si une erreur se produit, le document reste inchangé ; le message d'erreur apparaît dans la sortie.
- Si un script dure plus longtemps que la limite de temps (30 secondes par défaut), il est interrompu.
- Les scripts n'ont accès ni aux fichiers, ni au réseau, ni aux autres programmes.

## Dossier des scripts et menu Scripts

Les scripts enregistrés sont stockés sous forme de fichiers `.js` dans le dossier des scripts. Le menu **Outils > Scripts** contient :

- **Éditeur de scripts** : ouvre le menu fixe.
- **Exécuter un script …** : permet de choisir n'importe quel fichier `.js` et l'exécute.
- tous les scripts du dossier des scripts, prêts à être exécutés directement
- **Ouvrir le dossier des scripts**

Si un script lancé depuis le menu échoue, le menu fixe s'ouvre avec le message d'erreur.

Sous **Outils > Options > Espace de travail > Scripts**, vous définissez :

| Paramètre | Signification |
|---|---|
| **Dossier des scripts :** | dossier des scripts ; vide = dossier `Skripte` dans le dossier de données du programme (sous Windows `%APPDATA%\Tangenta\Tangenta\Skripte`) |
| **Interrompre le script après :** | limite de temps en secondes (1–3600) |

> **Astuce :** Enregistrez les scripts que vous utilisez souvent dans le dossier des scripts. Ils apparaissent alors directement dans le menu **Outils > Scripts**.

## Principes de l'interface

Les scripts sont écrits en JavaScript (ECMAScript 7) et agissent sur le document par l'intermédiaire de l'objet `tg`.

- Dimensions en **millimètres**, coordonnées de la page : (0,0) se trouve en haut à gauche, y augmente vers le bas.
- Couleurs sous la forme `"#rrggbb"`, `"#rrggbbaa"` ou de noms comme `"orange"` ou `"royalblue"` ; `null` signifie aucune couleur.
- Les nouveaux objets reçoivent le remplissage et le contour par défaut. Après l'exécution, le dernier objet créé est sélectionné (ou ce que `tg.select` a défini).

## L'objet tg

| Propriété / fonction | Signification |
|---|---|
| `tg.pageCount` | nombre de pages |
| `tg.currentPage` | page active (à partir de 1), modifiable |
| `tg.pageWidth`, `tg.pageHeight` | taille de la page active en mm |
| `tg.version` | version de l'interface de script |
| `tg.rectangle(x, y, w, h, radius?)` | rectangle, éventuellement avec des coins arrondis |
| `tg.ellipse(x, y, w, h)` | ellipse |
| `tg.polygon(x, y, w, h, corners?, star?)` | polygone ou étoile (5 sommets par défaut) |
| `tg.line(x1, y1, x2, y2)` | ligne |
| `tg.polyline([[x, y], …], closed?)` | ligne brisée |
| `tg.text(x, y, text, pt?, font?)` | texte artistique (24 pt par défaut) |
| `tg.selection()` | objets sélectionnés |
| `tg.select(obj)` ou `tg.select([obj, …])` | définir la sélection |
| `tg.objects()` | tous les objets de la page active |
| `tg.find(id)` | objet d'après son numéro |
| `console.log(…)`, `tg.print(…)` | sortie dans le menu fixe |

## Objets

Les fonctions de `tg` renvoient des objets dotés de ces propriétés et fonctions :

| Propriété / fonction | Signification |
|---|---|
| `id`, `type` | numéro et type (`rectangle`, `ellipse`, `polygon`, `curve`, `text`, `table`, `image` …) |
| `x`, `y`, `width`, `height` | rectangle englobant ; les modifier déplace ou met à l'échelle l'objet |
| `fill`, `stroke`, `strokeWidth` | couleur de remplissage, couleur de contour, épaisseur du contour en mm |
| `text` | contenu d'un objet texte |
| `name` | nom dans le Gestionnaire d'objets |
| `move(dx, dy)`, `moveTo(x, y)` | déplacer, de manière relative ou vers une position |
| `rotate(degrees, cx?, cy?)` | faire pivoter dans le sens antihoraire ; sans centre, autour du milieu |
| `scale(sx, sy?)` | mettre à l'échelle autour du centre |
| `duplicate(dx?, dy?)` | copier ; renvoie le nouvel objet |
| `remove()` | supprimer |
| `properties()`, `get(name)`, `set(name, value)` | lire et définir les valeurs de la barre de propriétés, par exemple `points` pour un polygone, `rows`/`columns` pour un tableau |

## Exemples

Grille de cercles, couleur par colonne :

```js
const colors = ["crimson", "orange", "gold", "seagreen", "royalblue"];
for (let r = 0; r < 4; r++)
    for (let c = 0; c < colors.length; c++) {
        const k = tg.ellipse(20 + c * 30, 20 + r * 30, 24, 24);
        k.fill = colors[c];
        k.stroke = null;
    }
```

Déplacer tous les objets sélectionnés de 5 mm vers la droite et leur donner un contour rouge :

```js
for (const o of tg.selection()) {
    o.move(5, 0);
    o.stroke = "red";
}
```

Afficher les informations de la page :

```js
console.log(tg.currentPage, "/", tg.pageCount, "–", tg.pageWidth, "x", tg.pageHeight, "mm");
```

> **Astuce :** L'[Assistant IA](09-ki.md#docker-ai) dessine lui-même des formes simples à l'aide de scripts comme ceux-ci.

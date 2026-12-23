# Recherche d'images

Avec la recherche d'images, vous trouvez des photos et des icônes libres dans plusieurs archives en ligne et les insérez directement dans le document, avec l'auteur et la licence dans le nom de l'objet.

## Recherche d'images {#dlg-image-search}

Ouvrez la recherche avec **Insertion > Image depuis la recherche …** ou **Bitmaps > Recherche d'images …**.

<!-- Image: Image Search with tiles, author and license below the images -->

### Rechercher

1. Décrivez le sujet dans le champ de recherche, pas l'usage prévu. Deux ou trois mots suffisent, par exemple « server rack ». Les termes anglais donnent souvent plus de résultats.
2. Choisissez si vous recherchez des **Photos et icônes**, des **Photos uniquement** ou des **Icônes uniquement**.
3. Cochez les archives que vous voulez interroger.
4. Cliquez sur **Rechercher** ou appuyez sur `Enter`. **Charger plus** récupère d'autres résultats.

Si **libres d'utilisation uniquement** est coché, seules les images que vous avez le droit d'insérer apparaissent. Sans la coche, la recherche affiche aussi des aperçus de Getty, iStock, Adobe Stock et des résultats premium : ils vous aident à trouver un sujet, mais vous ne pouvez pas les insérer.

Après une recherche dans plusieurs archives, vous pouvez restreindre l'affichage à certaines archives sous **Afficher** ; **Tous** affiche de nouveau tout. La recherche elle-même ne change pas.

### Consulter les résultats

- Un clic sur une vignette affiche en dessous le titre, l'archive, l'**Auteur**, la **Licence**, la taille et les conditions de licence, ainsi qu'un lien **Page chez le fournisseur**.
- Un double-clic ouvre une vue agrandie, voir ci-dessous.

### Vue agrandie {#dlg-image-viewer}

Un double-clic sur une vignette ouvre l'image dans une fenêtre distincte ; l'image s'adapte à la taille de la fenêtre. En dessous figurent les mêmes indications que sous les vignettes (titre, archive, auteur, licence).

| Bouton | Effet |
|---|---|
| **◀**, **▶** | résultat précédent ou suivant (également avec les touches fléchées gauche et droite) |
| **Ouvrir dans le navigateur** | affiche la page de l'image chez le fournisseur |
| **Insérer** | insère l'image dans le document, comme **Insérer** dans la recherche d'images |
| **Fermer** | ferme la vue (également `Esc`) |

### Insertion et résolution

1. Choisissez une vignette.
2. Sous **Résolution**, choisissez la version à insérer. L'original est la meilleure, mais aussi le fichier le plus volumineux ; selon l'archive, des niveaux plus petits sont disponibles. Certaines icônes sont disponibles en **SVG (vectoriel)** : elles arrivent dans le document sous forme de courbes modifiables.
3. Cliquez sur **Insérer**.

### Mention de la source dans le nom de l'objet

TANGENTA inscrit la mention de la source dans le nom de l'objet inséré, par exemple « Matterhorn par Max Muster (Wikimedia Commons, CC BY-SA 4.0) ». Vous la trouvez dans le Gestionnaire d'objets. Après l'insertion, la barre d'état affiche aussi les conditions de licence.

> **Attention :** De nombreuses licences libres exigent la mention de l'auteur. Indiquez la source dans votre travail final comme l'exige la licence.

[Vidéo : recherche d'images : trouver des photos et des icônes libres, configurer les clés API](https://www.youtube.com/watch?v=gYRQ35fvKL0)

## Archives et clés

Certaines archives fonctionnent sans clé ; pour les autres, vous saisissez une clé API pour chacune sous **Outils > Options > Global > Recherche d'images**. Le bouton **Clés …** de la boîte de dialogue de recherche vous y mène directement. Les archives sans clé sont grisées dans la boîte de dialogue de recherche ; l'info-bulle indique où obtenir la clé.

| Archive | Clé | Remarque |
|---|---|---|
| **Wikimedia Commons** | non requise | images libres, généralement avec mention de l'auteur obligatoire |
| **Openverse** | non requise | rassemble des images libres de nombreuses archives, dont Flickr ; sans clé, 20 recherches par minute, 200 par jour |
| **Icons8** | facultative | sans clé, seulement de petits PNG (100 pixels) avec lien obligatoire vers icons8.com ; avec une clé (developers.icons8.com) en SVG |
| **Flaticon** | clé Magnific | passe par l'interface Magnific ; icônes libres en SVG avec mention de l'auteur |
| **Magnific (anciennement Freepik)** | magnific.com/developers/dashboard | le plus grand catalogue ; l'interface est facturée séparément de l'abonnement |
| **Pixabay** | dans votre compte Pixabay sous « Documentation → API » | |
| **Unsplash** | « Access Key » d'une application depuis unsplash.com/oauth/applications | |
| **Pexels** | pexels.com/api | |
| **Adobe Stock** | Adobe Developer Console | uniquement des aperçus avec filigrane |
| **Getty Images** | developers.gettyimages.com | uniquement des aperçus avec filigrane |
| **iStock** | clé distincte, même interface que Getty | uniquement des aperçus avec filigrane |

À côté de chaque champ de clé, **Tester** vérifie la clé par une petite recherche de test, sans rien télécharger. Un champ vide signifie : l'archive n'est pas interrogée. Les clés restent en local dans vos paramètres et sont masquées même pendant la saisie.

> **Astuce :** L'[Assistant IA](09-ki.md#docker-ai) utilise aussi la recherche d'images lorsque vous lui demandez une photo.

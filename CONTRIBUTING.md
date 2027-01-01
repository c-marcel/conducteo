# Développer conducteo

Ce document s'adresse à toute personne qui veut compiler, comprendre ou modifier conducteo.

1. [Compiler](#compiler)
2. [Lancer les validations](#lancer-les-validations)
3. [Plan du code](#plan-du-code)
4. [Le trajet d'un calcul](#le-trajet-dun-calcul)
5. [Le format de fichier c2d](#le-format-de-fichier-c2d)
6. [Je veux…](#je-veux)
7. [Proposer une modification](#proposer-une-modification)
8. [Publier une version](#publier-une-version)

## Compiler

Il faut CMake (3.16 ou plus récent), un compilateur C++17 et Qt 6 avec son module SVG.

**Debian, Ubuntu**

```bash
sudo apt install build-essential cmake qt6-base-dev qt6-svg-dev libzip-dev uuid-dev \
                 libtinyxml-dev libeigen3-dev libdxflib-dev nlohmann-json3-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

**Windows, macOS**

Toutes les bibliothèques, sauf Qt, sont fournies dans le dossier `deps`. Il suffit d'indiquer où se trouve Qt :

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<chemin vers Qt 6>
cmake --build build --config Release --parallel
```

L'option `CONDUCTEO_USE_BUNDLED_DEPS` choisit entre les bibliothèques du dossier `deps` (`ON`, par défaut sous Windows et macOS) et celles du système (`OFF`, par défaut sous Linux).

La compilation produit trois programmes :

| Programme | Rôle |
|---|---|
| `conducteo` | le logiciel |
| `conducteo-tests` | les validations automatiques |
| `conducteo-benchmark` | la mesure du temps de calcul sur des fichiers `.c2d` |

## Lancer les validations

```bash
cd build
ctest -C Release --output-on-failure
```

Sur une machine sans écran, ajouter `QT_QPA_PLATFORM=offscreen` devant `ctest`.

Les vérifications portent sur la géométrie, les normes EN 10211, EN 10077-2 et EN 13370, et une série de coefficients ψ de référence. Chaque ligne du rapport indique `PASSED` ou `FAILED`, avec le numéro du cas en échec.

**Une modification n'est acceptée que si toutes les validations passent.**

Pour une optimisation, comparer aussi les résultats et les temps avant et après :

```bash
./conducteo-benchmark ../validations/data > resultats.csv
```

Le fichier donne, pour chaque modèle, le nombre de mailles, le temps de calcul, le flux et le ψ.

## Plan du code

Le cœur du logiciel est dans `src`, avec ses en-têtes dans `include`, rangés de la même façon. Les composants d'interface et les utilitaires sont dans `libs`.

**Calcul et modèle**

| Dossier | Contenu |
|---|---|
| `src/model` | le modèle dessiné : volumes, surfaces, images, DXF. `Model.cpp` contient aussi le maillage et la résolution |
| `src/numeric` | les mailles, et les coefficients entre plusieurs ambiances |
| `src/physics` | matériaux, conditions aux limites, ambiances, cavités d'air (EN 10077-2) |
| `src/geometry` | points, lignes, arcs, intersections, transformations |
| `src/plugins` | calcul des planchers en contact avec le sol (EN 13370) |
| `src/databases` | bases de matériaux, de conditions aux limites et d'ambiances |
| `src/tests` | les validations automatiques |

**Interface et échanges**

| Dossier | Contenu |
|---|---|
| `src` | fenêtre principale, menus, préférences |
| `src/actions` | les actions de l'utilisateur, toutes annulables |
| `src/computation` | lancement du calcul en arrière-plan et affichage de l'avancement |
| `src/reports`, `libs/docx` | rapports PDF et DocX |
| `src/importer`, `libs/dxf` | import des modèles THERM et des fichiers DXF |
| `libs/model-viewer` | la zone de dessin et l'affichage des résultats |
| `libs/lists` | listes des matériaux, des conditions aux limites et des ambiances |
| `libs/states` | l'état du logiciel : modèle ouvert, mode de dessin, vue affichée |
| `libs/linguist` | les traductions |

**Autres dossiers** : `install` (ce qui est livré avec le logiciel), `validations/data` (les modèles de validation), `cmake` (les installeurs), `deps` (les bibliothèques tierces).

Deux classes servent de point d'entrée presque partout :

- `StatesManager` donne le modèle courant et prévient l'interface quand l'état change ;
- `ActionsManager` exécute les actions et gère annuler et rétablir.

## Le trajet d'un calcul

De « Lancer la simulation » au coefficient ψ :

1. **Lancement.** `ComputationThread::run()` appelle `Model::compute()` dans un fil d'exécution séparé, pour ne pas bloquer l'interface.
2. **Flux sans pont thermique.** `Model::compute1dFlux()` calcule le modèle 1D associé, qui est lui-même un `Model`. Cette étape ne concerne que les ponts thermiques et les coefficients U.
3. **Plusieurs ambiances.** Pour un pont thermique, `CouplingCoefficientComputation` refait le calcul en portant tour à tour les ambiances à 1 °C et les autres à 0 °C, puis en déduit les coefficients entre chaque paire d'ambiances. Il accepte de 2 à 4 ambiances.
4. **Maillage.** `Model::createMesh()` découpe chaque volume en mailles carrées, puis recoupe celles que traversent les contours.
5. **Mise en équation.** `Model::createMatrix()` écrit le bilan de chaleur de chaque maille avec ses voisines et avec les conditions aux limites (volumes finis).
6. **Cavités d'air.** S'il y en a, `Model::createCavities()` regroupe leurs mailles et calcule leur conductivité équivalente, puis les équations sont réécrites.
7. **Résolution.** `Model::generateMatrix()`, qui enchaîne les étapes 4 à 7, résout le système avec Eigen (`SimplicialLDLT`, la matrice étant symétrique). Elle en tire la température de chaque maille, puis le flux et les températures extrêmes de chaque surface.
8. **Raffinement.** `Model::compute()` divise la taille des mailles par deux et recommence à l'étape 4, jusqu'à ce que le flux varie de 1 % au plus entre deux maillages.
9. **Résultat.** `Model::computePsiCoefficient()` calcule

   ψ = (flux 2D − flux 1D) / écart de température

   Cette valeur n'existe que si le modèle comporte exactement deux températures. Sinon, on utilise les coefficients de l'étape 3.
10. **Condensation.** Si elle est demandée, `Model::computeHumidity()` résout de la même façon le transfert de vapeur (méthode de Glaser) et compare la pression obtenue à la pression de saturation.

## Le format de fichier c2d

Un fichier `.c2d` est un fichier XML, lu par `Model::fromXml()` et écrit par `Model::toXml_V3()`. Il contient le modèle et, s'ils ont été calculés, les résultats.

Le format est décrit dans le document [Interopérabilité conducteo](documentation/interop/interop_conducteo_v7.pdf), utile aussi pour relier conducteo à un autre logiciel.

Les fichiers des anciennes versions doivent toujours pouvoir être ouverts.

## Je veux…

**… ajouter une action dans l'interface.** Créer une classe dérivée de `UserAction`, avec ses fonctions `exec()` et `undo()`, puis la confier à `ActionsManager`. `AddRectangle` est un bon modèle.

**… ajouter ou corriger un texte.** Dans le code, les textes sont désignés par une clé : `_tr("AboutText1")`. Ajouter la clé et sa traduction dans `install/translations/fr.json` et `en.json`, ainsi que la clé dans `empty.json`. Les noms des matériaux se trouvent dans les mêmes fichiers.

**… ajouter une langue.** Copier `install/translations/empty.json` sous le nom de la langue (`de.json` par exemple) et le remplir, puis déclarer la langue dans `LinguistManager`, `Preferences` et `MainWindow`.

**… ajouter un cas de validation.** Dessiner le cas dans conducteo et ranger le fichier `.c2d` dans `validations/data`. Ajouter ensuite le modèle et la valeur attendue dans `src/tests/Tests.cpp`, en prenant exemple sur `psiCoefficients()`. Indiquer d'où vient la valeur de référence.

**… ajouter un type de calcul.** Compléter `Model::ComputationType`, puis `Model::compute()`, `importComputationType()` et `exportComputationType()` pour qu'il soit enregistré dans les fichiers, et enfin l'interface et les rapports.

**… ajouter une norme donnant un flux par une formule.** S'inspirer de `En13370Plugin`, dérivé de `HeatFlowComputerPlugin`, et de son interface dans `libs/model-viewer`.

## Proposer une modification

1. Pour un changement important, [ouvrir d'abord un ticket](https://github.com/conducteo/conducteo/issues) pour en discuter.
2. Faire une modification par sujet, sans toucher au reste du code.
3. Vérifier que les validations passent, et le dire dans la proposition.
4. Ouvrir une demande de fusion (*pull request*) vers la branche `master`.

Le code suit quelques habitudes simples, visibles dans n'importe quel fichier : 4 espaces par niveau, accolades à la ligne, attributs commençant par `_`, noms et commentaires en anglais. Chaque nouveau fichier reprend l'en-tête de licence des autres.

Les contributions sont publiées sous la licence de conducteo, la GNU GPL version 3 ou ultérieure. Les nouveaux contributeurs sont ajoutés au fichier [AUTHORS](AUTHORS).

## Publier une version

1. Mettre à jour `VERSION` et [CHANGELOG.md](CHANGELOG.md).
2. Lancer les validations.
3. Enregistrer, puis poser l'étiquette : `git tag v5.0.5`.
4. Construire les installeurs :
   - **Windows** : compiler, puis lancer `cpack` dans le dossier de compilation (nécessite NSIS) ;
   - **macOS** : `build-macos.sh` prépare la compilation ;
   - **Linux** : `./build-appimage.sh` produit l'AppImage.
5. Installer et ouvrir chaque version, calculer un exemple et exporter un rapport.
6. Publier la version sur GitHub avec les installeurs et le texte du CHANGELOG.

Le paquet Debian est préparé à part, à partir du dossier `debian`.

# Historique des versions

## 5.0.5 (à paraître)

- **Corrigé** : interface très lente sous Linux avec Wayland (survol, zoom, dessin).
- **Ajouté** : fichiers AUTHORS, CHANGELOG et THIRD-PARTY-LICENSES.
- **Ajouté** : fichier CONTRIBUTING.md.
- **Modifié** : README.

## 5.0.4 (30/12/2026)

- **Amélioré** : calculs environ 10 fois plus rapides en moyenne, à résultats identiques sur les 88 cas-tests.
- **Ajouté** : version AppImage pour Linux.
- **Ajouté** : programme de validation qui mesure aussi les temps de calcul.
- **Modifié** : compilation simplifiée sous Windows et macOS, avec les bibliothèques incluses (avec Arnaud Le Cam, #27).

## 5.0.3 (21/12/2026)

- **Ajouté** : version macOS (Neocle, #20).
- **Ajouté** : icônes qui s'adaptent au thème clair ou sombre (Arnaud Le Cam, #22).
- **Modifié** : la langue du système est utilisée si aucune langue n'est choisie (#5).
- **Modifié** : extensions de fichiers Therm et DXF reconnues en majuscules comme en minuscules (#18).
- **Corrigé** : la langue choisie n'était pas enregistrée.
- **Corrigé** : les conditions aux limites personnalisées n'étaient pas enregistrées.
- **Corrigé** : défauts d'affichage de certaines icônes et images sous Linux.
- **Corrigé** : traductions anglaises (#16).

## 5.0.2 (18/05/2026)

- **Ajouté** : traduction anglaise de la base de matériaux.
- **Modifié** : exemples et documentation rangés selon les règles de Debian.
- **Corrigé** : ouverture du guide de démarrage rapide.

Première version disponible dans Debian. Merci à Wookey, qui a accompagné l'entrée de conducteo dans Debian pour les versions 5.0.1 et 5.0.2.

## 5.0.1 (06/05/2026)

- **Ajouté** : interface et guide de démarrage rapide en anglais, traductions dans des fichiers séparés.
- **Modifié** : nouvelles icônes, sous licence libre (Tabler Icons).
- **Supprimé** : dépendance à Boost, et code source d'Eigen, dxflib, tinyxml et libzip inclus dans le dépôt.

## 5.0.0 (28/04/2026)

- **Modifié** : passage de Qt 5 à Qt 6, mise à jour d'Eigen et de Boost (Jacques Charreyron).
- **Ajouté** : paquet Debian.

## 4.0.1 (25/02/2020)

- **Ajouté** : import de fichiers DXF, avec association de matériaux.

## 4.0.0 (16/01/2019)

- Première version publiée sous licence GPL v3.

## Avant la 4.0.0

conducteo est développé depuis 2009.

# conducteo

*[English version](README.en.md)*

**conducteo est un logiciel libre de simulation numérique des ponts thermiques en deux dimensions**, selon la norme EN 10211. Il est développé depuis 2009 et fonctionne sous Windows, macOS et Linux.

![Champ de températures à la jonction entre un mur isolé et une menuiserie, calculé avec conducteo](documentation/readme/conducteo.png)

## Ce que fait conducteo

- Calcul des flux de chaleur, des températures, des coefficients linéiques ψ, des coefficients U et des conductivités équivalentes, en régime permanent
- Menuiseries (EN 10077-2), planchers en contact avec le sol (EN 13370), coefficients de transmission thermique (EN 6946)
- Ponts thermiques entre plus de deux ambiances
- Risques de condensation par la méthode de Glaser
- Import de fichiers DXF et de modèles THERM
- Rapports de calcul aux formats PDF et DocX

## Installer

Les installeurs pour Windows et macOS, ainsi que l'AppImage pour Linux, se trouvent dans la rubrique « Releases » de cette page.

Sous Debian (testing et sid), conducteo fait partie de la distribution :

```bash
sudo apt install conducteo
```

## Documentation

- [Prise en main](install/documentation/quickstart.pdf)
- [Manuel d'utilisation](install/documentation/documentation.pdf)
- [Tutoriel](install/documentation/tutorial.pdf)

## Validation

Les résultats de conducteo sont comparés à des références publiées ou indépendantes :

- les cas de validation des normes EN 10211 et EN 10077-2 ;
- des calculs réalisés avec THERM et TRISCO ;
- les valeurs tabulées de la RT 2012.

Tout est détaillé dans le [dossier de validation](install/documentation/validations.pdf). Ces vérifications sont aussi automatisées, et chacun peut les relancer.

## Contribuer

**conducteo est maintenu, et cherche des co-mainteneurs** pour continuer à vivre et à évoluer.

Il n'est pas nécessaire de savoir programmer pour aider. Vous pouvez :

- signaler un problème ou proposer une idée ;
- traduire en anglais la documentation ;
- tester les nouvelles versions sous Windows, macOS ou Linux ;
- proposer de nouveaux cas de validation ;
- corriger ou développer, en C++ et Qt.

Le fichier [CONTRIBUTING](CONTRIBUTING.md) explique comment compiler conducteo et comment le code est organisé.

Pour commencer, ou simplement pour en discuter, [ouvrez un ticket](https://github.com/conducteo/conducteo/issues).

## Auteurs et licence

conducteo a été créé par Clément MARCEL, avec l'aide des personnes citées dans le fichier [AUTHORS](AUTHORS). L'historique des versions se trouve dans le fichier [CHANGELOG](CHANGELOG.md).

conducteo est distribué sous licence [GNU GPL version 3](LICENSE) ou ultérieure. Les licences des bibliothèques utilisées figurent dans le fichier [THIRD-PARTY-LICENSES](THIRD-PARTY-LICENSES).

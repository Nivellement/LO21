# Compte Rendu 3 - Projet Codex Naturalis

**Date de rendu :** Semaine du 30 novembre  
**Auteur responsable du livrable :** Victor Pottier<br>
<br>
**Membres du groupe :**<br>
1. Ulysse Virlogeux--Chabaille<br>
2. Hans Vinçon<br>
3. Victor Pottier<br>
4. Zeineb Mokded<br>

---

## 1. Tâches réalisées au cours de cette 3e phase

L'objectif était d’implémenter la  plupart des fonctionnalités à partir de notre UML pour avoir un prototype jouable.
Lors de cette troisième phase, nous avons principalement avancé sur l'implémentation des classes liées au plateau, aux pioches et au déroulement d'une partie. Nous avons également développé le module Tybor pour le mode solo.
Cependant, certaines classes et fonctionnalités restent à terminer ou à intégrer. Nous disposons donc de plusieurs modules développés et testés séparément, mais pas encore d'une version complète du jeu jouable en console.


### 1.1 Tableau récapitulatif des tâches réalisées

| ID | Tâche Macro | Complexité estimée | Durée estimée | Responsable (Affectation a priori) | Date de réalisation
| :--- | :--- | :--- | :--- | :--- | :--- |
| T1 | Déclaration et définition de la class Pioche et de ses classes filles | Moyenne | 4h | Hans Vinçon | 7/11/2026
| T2 | Réflexion sur "papier" des fonctionnalités de plateau et de son implémentation  | Élevée | 4h | Victor Pottier | 13/11/2026
| T3 | Début de l’implémentation de plateau et modification des classes associées| Élevée | 3h | Hans Vinçon | 16/11/2026
| T4 | Réflexion sur "papier" des problématiques rencontrées pour l’implémentation de plateau et l'ajout de cartes dans ce dernier | Élevée | 4h | Victor Pottier - Hans Vinçon | 19/11/2026
| T5 | Déclaration de la class Manager | Élevée | 3h | Ulysse Virlogeux--Chabaille
| T6 | Fin de la déclaration et définition de plateau + gestion de l'affichage de plateau | Élevée | 6h | Hans Vinçon | 27/11/2026 - 01/12/2026
| T7 | Rédaction du troisième compte-rendu | Moyenne | 4h | Hans Vinçon et Zeineb Mokded | 02/12/2026
| T8 | Développement de `IA` et `Tybor` : difficultés, ressources, score et arbre décisionnel du mode solo | Élevée | 5h | Zeineb Mokded | Fin novembre – début décembre |
| T9 | Tests du module Tybor (initialisation, décisions et ordre des colonnes) | Moyenne | 2h | Zeineb Mokded | Tests autonomes réalisés | Début décembre |

## 2. Bilan sur la cohésion de groupe et l'implication

**État de la cohésion :**

Avec les perturbations que nous avons connues à l'UTC, il a été particulièrement difficile de travailler de manière optimale sur le projet. Nous avons eu du mal à trouver des créneaux pour nous voir tous ensemble. Nous avons constaté que ce manque de disponibilités communes nuisait à la qualité de notre communication : les échanges restaient souvent partiels et certaines informations mettaient du temps à circuler entre les membres du groupe. En conséquence, nous avons dû nous restreindre à des réunions de deux ou trois personnes, sans jamais pouvoir réunir le groupe au complet. Cette organisation a ralenti la prise de décisions collectives et nous a obligés à fournir un effort supplémentaire de synchronisation pour que chacun reste informé de l'avancement global du projet.


**Implication des membres :**

* **Ulysse Virlogeux--Chabaille** : Annonce des tâches à réaliser à travers Discord et organisation du projet. L'implication dans la programmation n'as pas non plus été négligé puisqu'il est celui qui s'est chargé de la création du .h de carte et de la plus part de ses dépendances.
* **Hans Vinçon** : A réalisé la class Plateau et de nombreuses modifications à tous les niveaux du code. A également implémenté l'affichage du PLateau d'un joueur. 
* **Victor Pottier** : A réfléchi à la manière de concevoir la class Plateau et aux methodes permettant l'ajout d'une carte dans ce dernier en respectant les règles du jeux.
* **Zeineb Mokded** : A principalement realise l'algor

Bilan : très bonne entente du groupe, la prise de décision a toutefois été ralentie du fait des médians reportés plusieurs fois et des priorités de chacun.

---

## 3. État d'avancement par rapport au Compte Rendu 2

### Avancement de la class Plateau et de ses class associées

Au cours de l’implémentation de la class **Plateau**, nous nous sommes rendus compte que sa réalisation nécessitait de nombreuses modifications dans les class associées telles que **Coin**, **Carte** ainsi que dans leur sous-class. En conséquence, l'UML n'est plus tout à fait représentatif de ce qui a été implémenté au niveau du code. Il reste cependant primordial et systématiquement utilisé comme base lorsque nous déclarons de nouvelles class. 

Le récapitulatif qui suit résume les choix de conception et d'implémentation retenus à l'issue de notre phase de réflexion :

* class **Coin** (abstract) :
   * Pour avoir un affichage unique pour chaque coin d'une carte selon sa position, nous avons choisi de créer des class filles pour chaque coin, c'est-à-dire pour le coin gauche, le coin droit, etc. Mous avons également considéré que le **Milieu** des cartes héritait également de class **Coin**.
   * Un attribut **recouvre** a été ajoute à **Coin**. Il nous permet de savoir si un coin en recouvre un autre. C'est une vérification importante lorsque        l'on veut ajouter une carte dans un plateau et éviter que des cartes se superposent.
   * Chaque coin a son propre affichage

* class **Carte** (abstract) :
  * La classe **CartePlacement** hérite de **Carte** et sert de classe mère aux cartes de placement, comme **CarteDepart** et **CarteRessource**. **CarteDorure** est prévue dans cette hiérarchie, mais son implémentation complète reste à vérifier. **CarteObjectif** hérite directement de **Carte**, indépendamment de **CartePlacement**.

* class **Plateau** :
  * La class Plateau représente le plateau du joueur donc l'espace où le joueur va pouvoir insérer des cartes suivant des règles précises. Nous représentons le plateau d'un joueur par une matrice de **Coin***. Pour le moment nous avons défini une taille fixe à la matrice mais nous prévoyons d'allouer dynamiquement l'espace afin d'avoir une taille de matrice "optimale".
  * Le constructeur de **Plateau** se fait à partir d'une **CarteDepart**
  * Puisque la class Plateau mobilise toutes les class précédentes voici un premier aperçu de ces différentes fonctionnalités :
    * Ci-dessous, nous voyons ce que donne l'affichage d'une instance **Plateau** avec une **CarteDepart** :
    
      <p align="center"><img width="257" height="139" alt="image" src="https://github.com/user-attachments/assets/261b266f-d592-44b4-821c-46cec91f9b00" /></p>
            
    * Lorsque nous ajoutons la "même carte" (seul la couleur de la carte change par rapport à la **CarteDepart**) dans le coin haut-gauche, nous obtenons : 

      <p align="center"><img width="287" height="144" alt="image" src="https://github.com/user-attachments/assets/7b0bf356-f2e3-41b7-96ce-a8e0bc849c78" /></p>
              
      Note : Lorsque nous avons le coin d'une carte sur-laquelle on ne peut rien poser, le symbole **X** sera affiché à son emplacement. Ici ce n'est pas le cas, donc comme nous le voyons dans l'image ci-dessus l'ajout est correcte.

    * Avec un ajout de la "même carte" (sauf la couleur de la carte qui est verte) dans le coin bas droit de la **CarteDepart** nous obtenons logiquement :
   
      <p align="center"><img width="327" height="180" alt="image" src="https://github.com/user-attachments/assets/02c6e1b7-0a71-4f6f-93b5-ccae105f0340" /></p>

    * Enfin, voici un exemple pour vérifier la condition selon laquelle nous ne pouvons pas poser le coin d'une carte sur un emplacement non-vide, comme par exemple à l'emplacement de la **CarteDepart** du **Plateau** : 
    <p align="center"><img width="906" height="98" alt="image" src="https://github.com/user-attachments/assets/ec669c70-ec7f-4524-ac8f-0652c44894a6" /></p>
    
    La méthode de plateau **peutAjouterCarte** renvoie TRUE si l'emplacement renseigné est valide et FALSE sinon. Dans notre cas, sachant que l'emplacement       [50][50] de la matrice de plateau est occupé par un coin non vide d'une des cartes nous obtenons logiquement le message suivant :
    
    <p align="center"><img width="496" height="39" alt="image" src="https://github.com/user-attachments/assets/c11ddb90-3623-471e-be6a-3a4cdd23754f" /></p>

### Avancement du module Tybor (mode solo)

Pour le mode solo, nous avons créé une classe abstraite IA, dont hérite Tybor, ainsi que la classe ColonneTybor, qui regroupe les informations des cartes visibles utiles à ses décisions. Tybor mémorise la couleur de ses cartes, chaque couleur correspondant à une ressource : il sait ainsi s'il peut valider une Dorure.

Son arbre de décision respecte les priorités des règles : valider la Dorure s'il a les ressources, sinon la prendre si elle vaut 5 points ou correspond à un objectif commun, sinon prendre la carte Ressource. jouerTour() traite la colonne de gauche avant celle de droite. Des tests vérifient l'initialisation, chaque décision et le calcul des ressources.

---

## 4. Planification et objectifs pour le livrable final

Pour le troisième livrable, l'objectif serait de pouvoir conclure une première version jouable sur terminal du projet. Nous nous concentrerons donc sur la programmation des fonctionnalités essentielles au bon déroulement d'une partie de Codex Naturalis. Ainsi, nous n'accorderons que peu d'importance à l'interface graphique et à la connexion avec une base de données pendant cette prochaine phase.

Une architecture détaillée ayant été développée au cours de la phase 2, la programmation des classes et de leurs fonctionnalités au cours de la prochaine phase sera nettement facilitée.

On retrouvera ci-dessous un descriptif détaillé des tâches à anticiper au cours de la prochaine phase.

#### Tableau prévisionnel 
!!Il faut remplacer entièrement le dernier tableau,

Actuellement, il présente encore des tâches comme « commencer l'implémentation de Tybor », « rédaction du CR3 » et « réunion de validation du CR3 », alors qu'elles concernent la phase en cours.

| ID | Tâche / Sous-tâche | Priorité | Complexité | Dépendances | Durée estimée | Responsable (Affectation a priori) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **T1** | **Faire la class Player et ses méthodes** <br>• | Indispensable | Moyenne | Aucune | 3h | Victor Pottier |
| **T2** | **Réaliser l'affichage des pioches** <br>• | Indispensable | Moyenne | Aucune | 3h | Hans Vinçon |
| **T3** | **Création de la BDD**<br>• Réfléchir au format de la BDD (fichier Json ou methode responsable de la création) | Indispensable | Haute | Aucune | 5~6h | Ulysse Virlogeux--Chabaille responsable mais tout le groupe impliqué dans la réflexion |
| **T4** | **Fonctionnalités de la classe Manager (responsable du déroulement d'une partie)** <br>• Fonctionnalité de calcul du score particulièrement complexe | Indispensable | Haute | T2 | 5~6h | Ulysse Virlogeux--Chabaille |
| **T5** | **Réaliser l'interface graphique dans le terminal** <br>• Créer une class **Interface** responsable de proposer les différentes fonctionnalités aux joueurs à chaque étape du jeu | Moyenne | Élevée | T1 à T4 | 4h | Tout le monde |
| **T6** | **Tests des différentes fonctionnalités**<br>• Validation du bon fonctionnement des méthodes C++ implémentées, une réunion sera organisée à l'issue de ces tests | Haute | Moyenne | T5 | 2h / membre | Tous les membres |
| **T7** | **Réaliser toute la partie QT** <br> | Importante | Haute | T1 à T5 | 5~6h | Hans responsable mais tous les membres impliqués |
| **T8** | **Vidéo sur le projet**<br> | Indispensable | Moyenne | Finir projet | 4h | Zeineb Mokded responsable et tout le monde impliqué |
| **T9** | **Rédaction du rapport final**<br>• | Indispensable | Moyenne | Finir projet mais peut être commencer| 5~6h | Tout le monde |
| **T10** | **Tests des différentes fonctionnalités**<br>• Validation du bon fonctionnement des méthodes C++ implémentées, une réunion sera organisée à l'issue de ces tests | Moyenne | Moyenne | T7 | 2h / membre | Tous les membres |

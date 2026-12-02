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
| T7 | Rédaction du troisième compte-rendu | Élevée | 3h | Hans Vinçon et Zeineb Mokded | 02/12/2026
| T8 | Développement de `IA` et `Tybor` : difficultés, ressources, score et arbre décisionnel du mode solo | Élevée | 5h | Zeineb Mokded | Fin novembre – début décembre |
| T9 | Tests du module Tybor (initialisation, décisions et ordre des colonnes) | Moyenne | 2h | Zeineb Mokded | Tests autonomes réalisés | Début décembre |

## 2. Bilan sur la cohésion de groupe et l'implication

**État de la cohésion :**

Pour des questions d'organisation, le groupe a mis en place un serveur discord, afin de retrouver au mieux l'information relative aux tâches à effectuer (système d'annonce par ticket), à l'information à inclure dans le compte-rendu, etc....;

L'affectation des tâches s'est réalisée à travers Github comme prévu dans le premier compte-rendu.

Les mouvements sociaux et le report des examens médians ont généré une pression supplémentaire qui nous a contraint à réajuster l'organisation du groupe.

L'architecture du projet étant établie, un travail de programmation considérable reste à faire jusqu'au prochain compte-rendu.

**Implication des membres :**

* **Ulysse Virlogeux--Chabaille** : Annonce des tâches à réaliser à travers Discord et organisation du projet. L'implication dans la programmation n'as pas non plus été négligé puisqu'il est celui qui s'est chargé de la création du .h de carte et de la plus part de ses dépendances.
* **Hans Vinçon** : Développement de l'UML. Déclaration et définition des classes filles de la classe Carte. 
* **Victor Pottier** : Ne disposant pas de Visual Studio ni de CodeBlocks sur son ordinateur personnel, des installations seront à prévoir rapidement en anticipation du fort travail de programmation qui devra être réalisé.
* **Zeineb Mokded** : Après le travail sur l'UML et les classes liées aux objectifs réalisé lors de la phase précédente, développement du module Tybor pour le mode solo. Création des fichiers `iA.h` et `iA.cpp`, puis de `tybor.h` et `tybor.cpp` pour gérer ses ressources, son score et ses décisions selon les règles du jeu. Réalisation de plusieurs tests pour vérifier son fonctionnement. L'intégration avec `ManagerSolo` reste à faire.

Bilan : très bonne entente du groupe, la prise de décision peut toutefois être ralentie du fait des médians reportés plusieurs fois et des priorités de chacun. Une solide base organisationnelle a été posée, ce qui facilitera la programmation plus poussée du projet.

---

## 3. Etat d'avancement par rapport au Compte Rendu 2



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

# Compte rendu n°3 – Projet Codex Naturalis

| | |
|:--|:--|
| **Date de rendu** | Semaine du 30 novembre 2026 |
| **Responsable du livrable** | Vinçon Hans et Zeineb Mokded |
| **Membres** | Ulysse Virlogeux--Chabaille · Hans Vinçon · Victor Pottier · Zeineb Mokded |

---

## 1. Tâches réalisées au cours de cette 3e phase

L'objectif était d'implémenter la plupart des fonctionnalités à partir de notre UML pour avoir un prototype jouable.
Lors de cette troisième phase, nous avons principalement avancé sur l'implémentation des classes liées au plateau, aux pioches et au déroulement d'une partie. Nous avons également développé le module `Tybor` pour le mode solo.
Cependant, certaines classes et fonctionnalités restent à terminer ou à intégrer (`Joueur`, `Manager`, calcul des scores…). Nous disposons donc de plusieurs modules développés et testés séparément, mais pas encore d'une version complète du jeu jouable en console.

### 1.1 Tableau récapitulatif des tâches réalisées

| ID | Tâche Macro | Complexité estimée | Durée estimée | Responsable (Affectation a priori) | Date de réalisation | Statut |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| T1 | Déclaration et définition de la classe `Pioche` et de ses classes filles | Moyenne | 4h | Hans Vinçon | 07/11/2026 | ✅ |
| T2 | Réflexion sur "papier" des fonctionnalités de plateau et de son implémentation | Élevée | 4h | Victor Pottier | 13/11/2026 | ✅ |
| T3 | Début de l'implémentation de plateau et modification des classes associées | Élevée | 3h | Hans Vinçon | 16/11/2026 | ✅ |
| T4 | Réflexion sur "papier" des problématiques rencontrées pour l'implémentation de plateau et l'ajout de cartes dans ce dernier | Élevée | 4h | Victor Pottier - Hans Vinçon | 19/11/2026 | ✅ |
| T5 | Déclaration de la classe `Manager` | Élevée | 3h | Ulysse Virlogeux--Chabaille | À compléter | ✅ |
| T6 | Fin de la déclaration et définition de plateau + gestion de l'affichage de plateau | Élevée | 6h | Hans Vinçon | 27/11/2026 - 01/12/2026 | ✅ |
| T7 | Conception et réalisation de la classe `Manager` (`.h` et `.cpp`) | Élevée | 6h | Ulysse Virlogeux--Chabaille | 01/12/2026 | ✅ |
| T8 | Rédaction du troisième compte-rendu | Moyenne | 4h | Hans Vinçon et Zeineb Mokded | 02/12/2026 | ✅ |
| T9 | Développement de `IA` et `Tybor` : difficultés, ressources, score et arbre décisionnel du mode solo | Élevée | 5h | Zeineb Mokded | Fin novembre – début décembre | ✅ |
| T10 | Tests du module `Tybor` (initialisation, décisions et ordre des colonnes) | Moyenne | 2h30 | Zeineb Mokded | Début décembre | ✅ |
---

## 2. Bilan sur la cohésion de groupe et l'implication

### 2.1 État de la cohésion

Avec les perturbations que nous avons connues à l'UTC, il a été particulièrement difficile de travailler de manière optimale sur le projet. Nous avons eu du mal à trouver des créneaux pour nous voir tous ensemble. Nous avons constaté que ce manque de disponibilités communes nuisait à la qualité de notre communication : les échanges restaient souvent partiels et certaines informations mettaient du temps à circuler entre les membres du groupe. En conséquence, nous avons dû nous restreindre à des réunions de deux ou trois personnes, sans jamais pouvoir réunir le groupe au complet. Cette organisation a ralenti la prise de décisions collectives et nous a obligés à fournir un effort supplémentaire de synchronisation pour que chacun reste informé de l'avancement global du projet.

### 2.2 Implication des membres

* **Ulysse Virlogeux--Chabaille** : Annonce des tâches à réaliser à travers Discord et organisation du projet, bien que beaucoup moins intensive qu'auparavant. Il a surtout ériger le premier véritable .cpp, celui de manager et défini par la même occasion les méthodes des autres classes qui lui serait nécessaire et la structure de travail général du groupe.
* **Hans Vinçon** : A réalisé la classe `Plateau` et de nombreuses modifications à tous les niveaux du code. A également implémenté l'affichage du `Plateau` d'un joueur, ainsi que la classe `Pioche` et ses classes filles.
* **Victor Pottier** : A réfléchi à la manière de concevoir la classe `Plateau` et aux méthodes permettant l'ajout d'une carte dans ce dernier en respectant les règles du jeu.
* **Zeineb Mokded** : A développé le module Tybor pour le mode solo, avec les classes IA, Tybor et ColonneTybor. Elle a programmé la gestion des ressources, du score et les décisions de Tybor, puis réalisé des tests pour vérifier son fonctionnement.

> **Bilan :** bonne entente du groupe malgré des conditions de travail difficiles ; la prise de décision a toutefois été ralentie du fait des examens médians reportés plusieurs fois et des priorités de chacun.

---

## 3. État d'avancement par rapport au Compte Rendu 2


### 3.1 Avancement de la classe `Plateau`

Au cours de l'implémentation de la classe `Plateau`, nous nous sommes rendus compte que sa réalisation nécessitait de nombreuses modifications dans les classes associées telles que `Coin`, `Carte` ainsi que dans leurs sous-classes.

> [!IMPORTANT]
> L'UML n'est plus tout à fait représentatif du code, mais il reste notre base pour chaque nouvelle classe.

Le récapitulatif qui suit résume les choix de conception et d'implémentation retenus à l'issue de notre phase de réflexion :

* classe `Coin` (abstraite) :
  * Pour avoir un affichage unique pour chaque coin d'une carte selon sa position, nous avons choisi de créer des classes filles pour chaque coin, c'est-à-dire pour le coin gauche, le coin droit, etc. Nous avons également considéré que le `Milieu` des cartes hérite lui aussi de `Coin`.
  * Un attribut `recouvre` a été ajouté à `Coin`. Il nous permet de savoir si un coin en recouvre un autre. C'est une vérification importante lorsque l'on veut ajouter une carte dans un plateau et éviter que des cartes se superposent.
  * Chaque coin a son propre affichage.

* classe `Carte` (abstraite) :
  * La classe `CartePlacement` hérite de `Carte` et sert de classe mère aux cartes de placement, comme `CarteDepart` et `CarteRessource`. `CarteDorure` est prévue dans cette hiérarchie, mais son implémentation complète reste à vérifier. `CarteObjectif` hérite directement de `Carte`, indépendamment de `CartePlacement`.

* classe `Plateau` :
  * La classe `Plateau` représente le plateau du joueur donc l'espace où le joueur va pouvoir insérer des cartes suivant des règles précises. Nous représentons le plateau d'un joueur par une matrice de `Coin*`. Pour le moment nous avons défini une taille fixe à la matrice mais nous prévoyons d'allouer dynamiquement l'espace afin d'avoir une taille de matrice "optimale".
  * Le constructeur de `Plateau` se fait à partir d'une `CarteDepart`.
  * Puisque la classe `Plateau` mobilise toutes les classes précédentes voici un premier aperçu de ces différentes fonctionnalités :
    * Ci-dessous, nous voyons ce que donne l'affichage d'une instance `Plateau` avec une `CarteDepart` :

      <p align="center"><img width="257" height="139" alt="Plateau contenant uniquement la carte de départ" src="https://github.com/user-attachments/assets/261b266f-d592-44b4-821c-46cec91f9b00" /></p>
      <p align="center"><em>Figure 1 – Plateau contenant uniquement la `CarteDepart`</em></p>

    * Lorsque nous ajoutons la "même carte" (seule la couleur de la carte change par rapport à la `CarteDepart`) dans le coin haut-gauche, nous obtenons :

      <p align="center"><img width="287" height="144" alt="Plateau après ajout d'une carte dans le coin haut-gauche" src="https://github.com/user-attachments/assets/7b0bf356-f2e3-41b7-96ce-a8e0bc849c78" /></p>
      <p align="center"><em>Figure 2 – Ajout d'une carte dans le coin haut-gauche</em></p>

      > [!NOTE]
      > Lorsqu'un coin ne peut recevoir aucune carte, le symbole `X` s'affiche à son emplacement.
      > Ici ce n'est pas le cas, donc comme nous le voyons dans l'image ci-dessus l'ajout est correct.

    * Avec un ajout de la "même carte" (sauf la couleur de la carte qui est verte) dans le coin bas droit de la `CarteDepart` nous obtenons logiquement :

      <p align="center"><img width="327" height="180" alt="Plateau après ajout d'une carte verte dans le coin bas-droit" src="https://github.com/user-attachments/assets/02c6e1b7-0a71-4f6f-93b5-ccae105f0340" /></p>
      <p align="center"><em>Figure 3 – Ajout d'une carte verte dans le coin bas-droit</em></p>

    * Enfin, voici un exemple pour vérifier la condition selon laquelle nous ne pouvons pas poser le coin d'une carte sur un emplacement non-vide, comme par exemple à l'emplacement de la `CarteDepart` du `Plateau` :

      <p align="center"><img width="906" height="98" alt="Tentative d'ajout d'une carte sur un emplacement non vide" src="https://github.com/user-attachments/assets/ec669c70-ec7f-4524-ac8f-0652c44894a6" /></p>
      <p align="center"><em>Figure 4 – Tentative d'ajout sur un emplacement non vide</em></p>

      La méthode de plateau `peutAjouterCarte()` renvoie `TRUE` si l'emplacement renseigné est valide et `FALSE` sinon. Dans notre cas, sachant que l'emplacement `[50][50]` de la matrice de plateau est occupé par un coin non vide d'une des cartes nous obtenons logiquement le message suivant :

      <p align="center"><img width="496" height="39" alt="Message d'erreur affiché lors d'un ajout invalide" src="https://github.com/user-attachments/assets/c11ddb90-3623-471e-be6a-3a4cdd23754f" /></p>
      <p align="center"><em>Figure 5 – Message affiché lorsque l'ajout est invalide</em></p>

### 3.2 Avancement du module `Tybor` (mode solo)

Pour le mode solo, nous avons créé une classe abstraite `IA`, dont hérite `Tybor`, ainsi que la classe `ColonneTybor`, qui regroupe les informations des cartes visibles utiles à ses décisions. `Tybor` mémorise la couleur de ses cartes, chaque couleur correspondant à une ressource : il sait ainsi s'il peut valider une Dorure.

Ordre de priorité de l'arbre de décision (la colonne de gauche est traitée avant celle de droite, via `jouerTour()`) :
1. Valider la Dorure si `Tybor` a les ressources nécessaires.
2. Sinon, la prendre si elle vaut 5 points ou correspond à un objectif commun.
3. Sinon, prendre la carte Ressource.

Des tests vérifient l'initialisation, chaque décision, le calcul des ressources et l'ordre des colonnes.
<p align="center"><img width="750" alt="Plateau contenant uniquement la carte de départ" src="https://github.com/user-attachments/assets/1f495dea-6306-4c2b-8442-3941d440142e" /></p>
      <p align="center"><em>Figure 6 – Résultat de l'exécution des tests du module Tybor.</em></p>

Pour le moment, le module Tybor fonctionne indépendamment du reste du jeu. Il reste à l'intégrer à `ManagerSolo` pour utiliser les vraies cartes, gérer leur remplacement et permettre le déroulement complet d'une partie solo.

## 4. Planification et objectifs pour le livrable final

Pour le livrable final, notre priorité est de terminer les fonctionnalités principales du jeu et de permettre le déroulement d'une partie complète en console. Il reste notamment à finaliser certaines classes, le calcul des scores et l'intégration du mode solo.

Nous devrons également développer l'interface Qt, réaliser les tests d'intégration et préparer la vidéo ainsi que le rapport final. Les tâches restantes ont été réparties en fonction de leur priorité et des dépendances entre les différentes classes.

On retrouvera ci-dessous un descriptif détaillé des tâches à anticiper au cours de la prochaine phase.

### Tableau prévisionnel

| ID | Tâche / Sous-tâche | Priorité | Complexité | Dépendances | Durée estimée | Responsable (Affectation a priori) |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **T1** | Faire la classe `Joueur` et ses méthodes | Indispensable | Moyenne | Aucune | 3h | Victor Pottier |
| **T2.1** | Affichage des pioches en console : type et nombre de cartes restantes | Indispensable | Moyenne | Classe `Pioche` | 2 h | Hans Vinçon |
| **T2.2** | Affichage en console des cartes Ressource et Dorure visibles, avec tests sur des cartes simulées | Indispensable | Moyenne | Aucune pour les tests ; classes `Carte` et `Jeu` pour l'intégration | 2–3 h | Zeineb Mokded |
| **T3** | Réfléchir et réaliser le calcul du score à partir des cartes objectifs <br>• Repenser la classe `CarteObjectif` | Indispensable | Moyenne | Aucune | 3h | Victor Pottier et Hans Vinçon |
| **T4** | Création de la BDD <br>• Réfléchir au format de la BDD (fichier Json ou méthode responsable de la création) | Indispensable | Élevée | Aucune | 5~6h | Ulysse Virlogeux--Chabaille (réflexion collective) |
| **T5** | Fonctionnalités de la classe `Manager` (responsable du déroulement d'une partie) | Indispensable | Élevée | T2 | 5~6h | Ulysse Virlogeux--Chabaille |
| **T6** | Réaliser l'interface en mode console <br>• Créer une classe `Interface` responsable de proposer les différentes fonctionnalités aux joueurs à chaque étape du jeu | Moyenne | Élevée | T1 à T4 | 4h | Tout le monde |
| **T7** | Tests des différentes fonctionnalités<br>• Validation du bon fonctionnement des méthodes C++ implémentées, une réunion sera organisée à l'issue de ces tests | Haute | Moyenne | T5 | 2h / membre | Tous les membres |
| **T8** | Réaliser toute la partie QT <br> | Haute | Élevée | T1 à T5 | 5~6h | Hans responsable mais tous les membres impliqués |
| **T9** | Vidéo sur le projet<br> | Indispensable | Moyenne | Projet terminé | 4h | Tous les membres |
| **T10** | Rédaction du rapport final | Indispensable | Moyenne | Fin du projet (peut être commencé en amont) | 5~6h | Tout le monde |
| **T11** | Tests finaux de l'ensemble, interface Qt incluse<br>• Validation du bon fonctionnement des méthodes C++ implémentées, une réunion sera organisée à l'issue de ces tests | Moyenne | Moyenne | T7 | 2h / membre | Tous les membres |
| **T12** | Adaptation de Tybor aux vraies cartes du jeu : récupérer les informations des cartes Ressource et Dorure, ainsi que leur correspondance avec les objectifs communs | Indispensable | Moyenne | T3, T4 | 3–4 h | Zeineb Mokded |
| **T13** | Intégration de Tybor dans ManagerSolo : distribution des cartes de départ, déroulement des deux colonnes, remplacement des cartes visibles et gestion de la fin de partie | Indispensable | Élevée | T1, T2, T5, T12 | 5–8 h | Zeineb Mokded |

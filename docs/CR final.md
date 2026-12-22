# Compte rendu n°4 – Projet Codex Naturalis

| | |
|:--|:--|
| **Date de rendu** |  |
| **Responsables du livrable** | Zeineb Mokded et Vinçon Hans |
| **Membres** | Ulysse Virlogeux--Chabaille · Hans Vinçon · Victor Pottier · Zeineb Mokded |

## 1. Introduction

Dans le cadre de LO21, nous avons développé en C++ une application pour jouer à Codex Naturalis, un jeu de cartes de Thomas Dupont édité par Bombyx. Dans ce jeu, chaque joueur construit son manuscrit en posant ses cartes sur les coins des cartes déjà posées, pour récupérer des ressources, marquer des points et remplir des objectifs.

L’application permet de jouer de 1 à 4 joueurs : seul contre Tybor Kwelein, le moine qui sert d’adversaire en mode solo, ou à plusieurs, de 2 à 4. On peut jouer en mode console, ou éventuellement exporter le jeu dans une interface grahique Qt. Le projet se compile avec CMake.

Nous sommes quatre dans le groupe : Ulysse Virlogeux--Chabaille, Hans Vinçon, Victor Pottier et Zeineb Mokded.

Nous présentons d’abord ce que fait l’application, puis son architecture et la façon dont elle peut évoluer. Nous terminons par le planning réel du projet, la contribution de chacun et les responsables des livrables. Certaines parties reprennent et complètent nos trois comptes rendus intermédiaires.

> Note pour le groupe : chaque passage **\[À compléter\]** dit qui doit l’écrire et ce qu’il faut y mettre. Remplacez-le par votre texte, puis supprimez les crochets avant le rendu.

## 2. Ce que permet l’application

En console, on peut jouer une partie complète de Codex Naturalis, seul contre Tybor ou de 2 à 4 joueurs, avec toutes les règles de pose, de score et de fin de partie. **\[À compléter —  une phrase pour dire si la reprise d’une partie est faite ou non.\]**. Une interface graphique Qt dans laquelle on pourrait théoriquement exporter le jeu a également été développée. L'interface Qt permet en particulier de mieux visualiser les mécanismes de choix et placement des cartes.

### 2.1 Ce qui est fait, et ce qui ne l’est pas

| Ce que demande le sujet | Où nous en sommes |
| --- | --- |
| Jouer de 1 à 4 joueurs | Fait : mode solo contre Tybor et mode multijoueur de 2 à 4 |
| Choisir le nombre et le nom des joueurs | Fait : au lancement, avec le mode de jeu et, en solo, la difficulté |
| Reprendre ou abandonner une partie en cours | **\[À compléter — celui qui s’en occupe : soit « Fait : la partie est sauvegardée à chaque tour, et au lancement on choisit de la reprendre ou de l’abandonner », soit « Pas fait », avec la raison en quelques mots\]** |
| Vérifier que les actions sont valides | Fait : seules les poses autorisées sont proposées, et il faut toujours poser puis piocher |
| Détecter la fin de la partie | Fait |
| Compter les points | Fait : cartes, Dorures et les 16 objectifs |
| Désigner le gagnant | Fait, avec le départage des égalités |
| Jouer en console | Fait |
| Jouer avec une interface Qt | Partiellement : les mécanismes de la GUI indépendants du mode console ont été implémentés notamment le choix mode solo / mode multijoueurs ; choix du nombre de joueurs ; choix carte départ ; choix carte objectif secret ; alternance entre chaque joueur ; navigation rapide pour consulter les différents éléments visibles du jeu ; placement dynamique des cartes à un emplacement sélectionné. Le code du projet et la GUI devant encore être connectés, il n'est pas encore possible de jouer une partie sur l'interface Qt. |

### 2.2 Une partie, du début à la fin

Au lancement, on choisit le mode de jeu (solo ou multijoueur), puis on entre le nom des joueurs. En solo, on choisit aussi la difficulté de Tybor.

Chaque joueur reçoit ensuite une carte de départ et choisit sur quelle face la poser. Il reçoit aussi, sans les choisir, les 2 cartes Ressource et la carte Dorure du dessus des pioches, comme dans la règle. Les pioches sont mélangées et le premier joueur est tiré au sort.

À chaque tour, le joueur pose une carte de sa main puis en pioche une, soit parmi les cartes visibles, soit sur le dessus d’une pioche. Une carte doit recouvrir au moins un coin visible du manuscrit. Une Dorure ne peut être posée au recto que si le joueur a les ressources demandées ; au verso, elle se pose sans condition. Le programme ne propose que les emplacements autorisés, donc on ne peut pas jouer un coup interdit.

Quand un joueur atteint 20 points, ou quand il n’y a plus de cartes à prendre, on finit le tour en cours, puis chacun joue une dernière fois. On ajoute ensuite les points des objectifs. Le joueur qui a le plus de points gagne ; en cas d’égalité, c’est celui qui a le plus de points d’objectifs, et sinon la victoire est partagée.

### 2.3 Jouer seul contre Tybor

Tybor ne construit pas de manuscrit : il garde des cartes, et chaque carte lui donne la ressource de sa couleur. Après le tour du joueur, il regarde les deux colonnes de cartes visibles, d’abord celle de gauche puis celle de droite. Pour chacune, il suit l’arbre de décision de la règle solo :

1. s’il a les ressources demandées par la Dorure, il la valide et marque ses points ;
2. sinon, il prend la Dorure si elle vaut 5 points ou si elle correspond à un objectif commun ;
3. sinon, il prend la carte Ressource.

Il y a trois niveaux de difficulté. En facile, Tybor commence avec 2 couleurs, en normal avec 4, et en difficile avec 4 couleurs et 4 points d’avance. Il ne marque pas de points d’objectifs, et pour gagner, le joueur doit finir avec strictement plus de points que lui.

### 2.4 Comment nous avons testé

Pour vérifier que le jeu marche, nous avons écrit de petits programmes de test qui jouent des parties complètes tout seuls : en solo dans les trois difficultés, et à 2, 3 et 4 joueurs. D’autres tests vérifient les règles une par une (pose, coût des Dorures, coins recouverts, main de départ, départage, fin de partie…). Nous les avons compilés avec les options `-fsanitize` de g++, qui détectent les erreurs mémoire, et ils passent tous.


Sur l'interface Qt, on teste directement si on obtient bien les résultats attendus en termes de visuel. Une attention particulière a été portée sur l'alternance entre les tours des joueurs et la mise à jour des widgets propres à chaque joueur (mains et cartes posées notamment). La méthode qDebug() a été utilisée pour effectuer le déboguage.

## 3. Notre architecture

Le but principal de notre architecture est de séparer trois choses : les cartes et leurs règles, le déroulement d’une partie, et l’interface (console ou Qt). Le Manager ne sait pas si le joueur tape au clavier ou clique dans une fenêtre : c’est ce qui nous permet d’utiliser le même moteur pour les deux.

L’architecture a beaucoup évolué depuis l’UML du compte rendu 2. En codant le plateau, puis en intégrant Tybor, nous nous sommes rendu compte que certains choix ne marchaient pas, et nous les avons changés. Ce que nous décrivons ici correspond au code final.

### 3.1 Vue d’ensemble

Nous avons découpé le code en cinq parties, qui reprennent à peu près les modules de notre UML :

- **les cartes** (dossier `carte/`) : ce qu’est une carte, ses coins, et la façon dont elle rapporte des points ;
- **le jeu et les pioches** : toutes les cartes, créées une seule fois, et les quatre pioches ;
- **le joueur et son plateau** : la main, l’objectif secret, le score et le manuscrit ;
- **l’IA** : la classe commune à toutes les IA, et Tybor ;
- **le Manager** : il gère la partie, de la mise en place jusqu’au gagnant.

L’interface ne passe que par le Manager. Tybor, lui, ne touche jamais aux cartes : le Manager lui envoie seulement les informations dont il a besoin pour décider.

### 3.2 Les cartes

Toutes les cartes héritent de la classe abstraite `Carte`. Les cartes qu’on pose sur le plateau (carte de départ, carte Ressource et carte Dorure) héritent de `CartePlacement`, qui contient les coins des deux faces et le centre de la carte. `CarteObjectif` hérite directement de `Carte`, car on ne la pose jamais sur le plateau.

Pour les coins, nous avons fait une classe fille par position : `CoinHG`, `CoinHD`, `CoinBG`, `CoinBD`, et `Milieu` pour le centre. Nous avons fait ce choix au moment du compte rendu 3 : chaque coin s’affiche différemment selon sa position, et le plateau a besoin de savoir de quel côté de la carte il se trouve (nous utilisons `dynamic_cast` pour ça). Un coin peut contenir une ressource, un objet, rien du tout, ou être caché. Nous avons fait hériter le centre d'une carte (Milieu) de Coin, pour pouvoir le ranger dans la même matrice que les coins. Il n'y a pas d'attribut « recouvert » : quand une carte en recouvre une autre, la case du plateau pointe simplement vers le coin de la nouvelle carte. C'est donc la matrice qui sait ce qui est visible, et comme le centre d'une carte n'est jamais recouvert, deux cartes ne peuvent pas s'empiler.

Pour les points, nous avions un vrai problème : les Dorures et les objectifs rapportent des points de façons très différentes (points fixes, points par objet visible, par coin recouvert, par motif de cartes…). Au lieu d’écrire une longue suite de `if` dans le Manager, nous avons créé une classe abstraite `ConditionScore` avec une méthode virtuelle pure `calculerPoints(plateau)`. Chaque façon de compter devient une classe fille :

- `ConditionScoreDirect` : des points fixes, obtenus au moment de poser la carte ;
- `ConditionScoreRessource` : des points par groupe de ressources ou d’objets visibles, par exemple 2 points par plume ;
- `ConditionScoreRecouvrement` : 2 points par coin recouvert ;
- `ConditionScoreMotif` : des points par motif de cartes de couleur, comme une diagonale ou un L.
  

<p align="center"><img src="figure1-cartes-conditions.png" width="700" alt="Hiérarchie des cartes et des conditions de score"></p>
<p align="center"><em>Figure 1 – Hiérarchie des cartes et des conditions de score</em></p>

Toutes les cartes sont créées une seule fois dans la classe `Jeu`, qui les détruit à la fin (composition). Les pioches et les mains ne contiennent que des pointeurs vers ces cartes, et le plateau des pointeurs vers leurs coins (`const Coin*`). Nous avons interdit la copie des cartes (`= delete`), parce qu’une carte alloue ses coins avec `new` : une copie aurait fini par libérer deux fois les mêmes coins.

**Comment chaque condition calcule ses points.**

<p align="center"><img width="700" height="250" alt="image" src="https://github.com/user-attachments/assets/e389d989-0538-4c79-a86c-a18739797ce1" /></p>
<p align="center"><em>Figure 2 – UML et hiérarchie des conditions de score</em></p>


- `ConditionScoreDirect` renvoie simplement son nombre de points.
- `ConditionScoreRessource` regarde, pour chaque ressource demandée, combien de fois on peut la fournir avec ce qui est visible sur le plateau (nombre visible divisé par nombre demandé). Le nombre de lots complets est le plus petit de ces résultats, et on le multiplie par les points de la carte. Par exemple, pour l’objectif « 3 points par lot plume + encrier + manuscrit », avec 3 plumes, 2 encriers et 4 manuscrits, on a 2 lots, donc 6 points.
- `ConditionScoreRecouvrement` multiplie ses points par le nombre de coins que la carte qu’on vient de poser a recouverts. C’est le plateau qui compte ces coins au moment de la pose.
- `ConditionScoreMotif` parcourt tous les centres de cartes du plateau. Pour chaque centre de la bonne couleur, elle regarde si les autres cartes du motif sont aux bons décalages, par exemple (2, 2) pour la carte suivante d’une diagonale. Une carte déjà utilisée dans un motif est marquée, pour qu’elle ne compte pas deux fois pour le même objectif.

`ConditionScoreMotif` s'est avérée la plus compliquée à implémenter. Elle sert aux objectifs du type « des cartes de telles couleurs, disposées de telle façon ». Elle utilise trois attributs :

- `coeff_points` (hérité de `ConditionScore`) : les points obtenus pour un motif ;
- `indicesMotif` : les décalages {ligne, colonne} des centres des autres cartes par rapport au centre d'une carte de référence, appelée **ancre** ;
- `couleurs` : la couleur attendue pour l'ancre, puis pour chaque décalage, dans le même ordre.

Le plateau est parcouru ligne par ligne, de gauche à droite. L'ancre est donc la carte la plus haute du motif (la plus à gauche en cas d'égalité). Pour chaque case, l'algorithme :

1. vérifie que la case contient le centre d'une carte, de la couleur de l'ancre et pas encore utilisée ;
2. applique chaque décalage et vérifie que la case obtenue est dans la matrice, contient un centre, de la bonne couleur et non utilisé ;
3. si toutes les cartes conviennent, les marque comme utilisées et ajoute `coeff_points`.

Raisonner sur les centres a un avantage : un centre n'est jamais recouvert, le résultat ne dépend donc pas des coins qui se superposent.

Une Dorure ou un objectif garde juste un pointeur vers sa condition et lui demande ses points. Grâce au polymorphisme, c’est la bonne version de `calculerPoints` qui est appelée. C’est le design pattern Stratégie vu en cours.

**Exemple : une diagonale de trois cartes vertes.** Prenons l'objectif qui rapporte 2 points pour trois cartes vertes en diagonale (Figure 3). Il est créé ainsi :

```cpp
ConditionScoreMotif(2, {{2,2}, {4,4}}, {Vert, Vert, Vert});
```

Le premier paramètre donne les points d'un motif. Le deuxième donne la position des deux autres cartes par rapport à l'ancre : la deuxième est 2 lignes plus bas et 2 colonnes à droite, la troisième 4 lignes plus bas et 4 colonnes à droite. Le troisième donne la couleur des trois cartes, en commençant par l'ancre.

<p align="center"><img width="600" height="300" alt="Carte objectif diagonale de trois cartes vertes" src="https://github.com/user-attachments/assets/1ca36fc3-93ed-4533-8487-026acb158033" /></p>
<p align="center"><em>Figure 3 – Carte objectif du jeu correspondant à cette ConditionScoreMotif</em></p>

**Le plateau.** Pour bien comprendre le comptage, on pose **quatre** cartes vertes `A`, `B`, `C` et `E` en diagonale, à partir de la carte de départ `d` (la lettre D désigne déjà son centre). Les majuscules sont les centres des cartes, les minuscules leurs coins visibles et `.` une case vide.

```text
     0  1  2  3  4  5  6  7  8  9 10
 0   d  .  d  .  .  .  .  .  .  .  .
 1   .  D  .  .  .  .  .  .  .  .  .
 2   d  .  a  .  a  .  .  .  .  .  .
 3   .  .  .  A  .  .  .  .  .  .  .
 4   .  .  a  .  b  .  b  .  .  .  .
 5   .  .  .  .  .  B  .  .  .  .  .
 6   .  .  .  .  b  .  c  .  c  .  .
 7   .  .  .  .  .  .  .  C  .  .  .
 8   .  .  .  .  .  .  c  .  e  .  e
 9   .  .  .  .  .  .  .  .  .  E  .
10   .  .  .  .  .  .  .  .  e  .  e
```

Les centres sont en (3,3), (5,5), (7,7) et (9,9). Chacun est séparé du suivant par le décalage (2,2).

**Le parcours.** L'algorithme lit le plateau ligne par ligne. La carte de départ n'est pas verte, la première ancre valable est donc `A`.

| Ancre | Cases vérifiées | Résultat | Total |
|---|---|---|---|
| `A` (3,3) | (3,3), (5,5), (7,7) | Trois centres verts libres : motif validé, `A`, `B`, `C` marquées | 2 |
| `B` (5,5) | (5,5) | `B` est déjà utilisée : rejet | 2 |
| `C` (7,7) | (7,7) | `C` est déjà utilisée : rejet | 2 |
| `E` (9,9) | (9,9), (11,11) | (11,11) est hors de la matrice : motif incomplet | 2 |

Le joueur marque donc **2 points** : un seul motif est comptabilisé.

**Pourquoi pas deux motifs ?** Les cartes `B`, `C` et `E` forment elles aussi une diagonale verte. Cependant, `B` et `C` appartiennent déjà au motif commencé en `A`, et une carte ne peut servir qu'une fois pour un même objectif. Sans ce marquage, le programme compterait 4 points au lieu de 2.

Il faudrait **six** cartes vertes en diagonale pour obtenir deux motifs distincts, et donc 4 points.

                      
**Quand les points sont comptés.** Les points d’une Dorure sont calculés juste après sa pose : son propre objet compte donc, et un objet ajouté plus tard ne rapporte rien de plus, comme dans la règle. Les points des objectifs ne sont comptés qu’une fois, à la fin de la partie.

### 3.3 Le plateau

Le manuscrit d’un joueur est une matrice de pointeurs vers des coins. Elle commence en 3×3 avec la carte de départ et s’agrandit quand on pose une carte sur un bord. Une carte occupe un carré de 3×3 cases : ses quatre coins dans les angles et son centre au milieu.

Cette représentation est pratique : poser une carte sur le coin d’une autre revient à décaler son centre de deux cases en diagonale. Du coup, deux cartes ne peuvent pas se retrouver côte à côte, et une carte ne peut pas recouvrir deux coins de la même carte. La structure respecte donc déjà une partie des règles de pose.

Le plateau garde aussi le nombre de chaque ressource et de chaque objet visibles, mis à jour à chaque pose. C’est ce compteur que nous utilisons pour le coût des Dorures et pour les objectifs. Enfin, le plateau peut donner la liste des emplacements où une carte peut être posée : la console les affiche dans un menu, et Qt peut s’en servir pour les surligner.

**Comment on vérifie qu’une carte peut être posée.** C’est le rôle de `peutAjouterCarte(carte, face, i, j)`, où (i, j) est le coin du plateau qu’on veut recouvrir. Elle vérifie dans l’ordre :

1. que (i, j) est bien dans la matrice ;
2. pour une Dorure posée au recto, que les ressources demandées sont visibles (`verifierRessourcesDispo`) ;
3. que la case (i, j) est un coin visible : un coin caché ne peut pas être recouvert ;
4. selon le type de ce coin, trouvé avec `dynamic_cast`, une des quatre méthodes `verifInsereHG`, `verifInsereHD`, `verifInsereBG` ou `verifInsereBD`. Elle vérifie que la place du centre de la nouvelle carte est libre, et que ses trois autres coins ne tombent pas sur des coins cachés.

`emplacementsDisponibles` appelle simplement `peutAjouterCarte` sur toutes les cases de la matrice et garde celles qui marchent.

**Ce qui se passe quand on pose une carte.** `ajouterCarte` commence par agrandir la matrice s’il n’y a pas deux cases libres autour de l’endroit visé : `agrandir` ajoute des lignes ou des colonnes vides et décale les indices. Elle compte ensuite les coins déjà posés que la nouvelle carte recouvre, pour les Dorures « 2 points par coin recouvert ». Enfin, elle place les quatre coins et le centre de la carte, et met à jour le compteur de ressources : la ressource du nouveau coin est ajoutée, et celle du coin recouvert est retirée.

**Illustration du fonctionnement du plateau.** Les captures suivantes montrent trois situations en console : une pose autorisée, un emplacement interdit et la mise à jour des ressources.

Voici la carte de départ dont vont partir les test : [IMAGE]
<p align="center"><em>Figure X – Carte de départ</em></p>
Nous pouvons remarquer que le comptage des ressources est bien réalisé.

*Pose d'une carte.* Si je souhaite ajouter la carte suivante : [IMAGE]
voici les propositions du jeu : [IMAGE]
C'est cohérent puisque je dispose pas de 2 feuilles et donc je ne rempli pas la condition pour poser la carte.

Si je souhaite maintenant ajouter cette carte : [IMAGE]
voici les propositions que me propose le jeu : [IMAGE]
Les propositions sont cohérents car tous les coins de la carte de départ sont visibles et aucune condition n'est présente sur cette face de la carte. 
Après avoir pose la carte en `<0,0>`, voici a quoi ressemble le plateau : [IMAGE]





[Capture du test 1 : avant et après]

*Emplacement interdit.* Une carte ne peut pas recouvrir un coin caché, même si un autre de ses coins repose sur un emplacement valide. Cet emplacement n'est donc pas proposé au joueur.

[Capture du test 4 : plateau et liste des emplacements]

*Ressources recouvertes.* Lorsqu'un coin contenant une ressource est recouvert, elle n'est plus comptée. Les ressources visibles sur le nouveau coin et au centre de la carte sont ajoutées.

[Capture du test 6 : compteurs avant et après]
### 3.4 Le joueur, le jeu et les pioches

Un `Joueur` a un nom, un score, une main (3 cartes au maximum), un objectif secret et son plateau. La classe `Jeu` crée les 102 cartes : 40 cartes Ressource, 40 Dorures, 6 cartes de départ et 16 objectifs.

Pour les pioches, nous avons une classe mère `Pioche` et une classe fille par type de carte. Chaque pioche est mélangée à sa création. On peut piocher la carte du dessus ou remettre une carte au fond : ça sert pour l’objectif secret qu’on ne garde pas, et pour la mise en place de Tybor.

### 3.5 Le Manager

Le `Manager` gère toute la partie. Il possède le jeu, les pioches et les joueurs, et les détruit à la fin (composition). Il garde aussi les cartes visibles, les objectifs communs, le joueur courant et le numéro du tour.

Une partie suit toujours les mêmes étapes : la mise en place, les tours jusqu’à la fin, puis le calcul des scores et l’affichage du gagnant. Nous avons écrit ces étapes une seule fois, dans `jouerPartie()`. Ce qui change selon le mode, c’est le tour : `jouerTour()` est virtuelle pure, `ManagerMulti` fait jouer le joueur courant, et `ManagerSolo` fait jouer le joueur puis Tybor. C’est le pattern Patron de méthode (template method).

Tous les choix du joueur (face de la carte de départ, objectif secret, coup, pioche) passent par des méthodes virtuelles comme `choisirCoup` ou `choisirPioche`. Par défaut, elles lisent au clavier. Pour Qt, ou pour nos tests, il suffit de les redéfinir dans une classe fille, sans toucher aux règles.

Avec Qt, nous avons eu un problème : une fenêtre ne peut pas rester bloquée à attendre une saisie au clavier. Nous avons donc découpé un tour en petites étapes que l’interface appelle une par une : `poserCarte`, `piocher`, `finirTour`, puis `terminerPartie` à la fin. Les trois premières renvoient `false` si l’action est interdite : coup impossible, pioche vide, pioche avant d’avoir posé, deuxième pose dans le même tour, ou tour pas terminé. `terminerPartie` ne renvoie rien : elle calcule les scores finaux, une seule fois même si on l’appelle plusieurs fois. Les règles restent donc dans le Manager, et l’interface n’a qu’à afficher un message. En solo, `finirTour` fait aussi jouer Tybor.

**Une partie en console, étape par étape :**

1. `jouerPartie()` appelle `distribuer()`. L’ordre des joueurs est mélangé pour tirer le premier au sort, et on retourne 2 cartes Ressource et 2 Dorures visibles. Chaque joueur reçoit sa carte de départ (il choisit la face), puis 2 cartes Ressource et 1 Dorure. Viennent ensuite les objectifs : 2 communs, puis 2 cartes par joueur, qui en garde une ; l’autre retourne sous la pioche.
2. Tant que `verifierFinPartie()` renvoie faux, on appelle `jouerTour()`.
3. Dans un tour, `jouerTourJoueur` demande un coup (`choisirCoup`) et le pose (`appliquerCoup`, qui ajoute aussi les points de la carte si elle est au recto). Il demande ensuite où piocher (`choisirPioche`) et pioche (`piocherCarte`). Une carte visible prise est remplacée par le dessus de sa pioche.
4. Après le tour, `majFinDePartie` regarde si le joueur a atteint 20 points ou s’il n’y a plus de cartes à prendre. Si c’est le cas, la fin est déclenchée et on note le dernier tour à jouer : le tour en cours plus un.
5. `passerAuJoueurSuivant` passe au joueur suivant, et augmente le numéro du tour quand on revient au premier joueur. La partie s’arrête quand on dépasse le dernier tour : tout le monde a donc joué le même nombre de tours.
6. À la fin, `calculerScoresFinaux` ajoute les points des objectifs (une seule fois, même si la méthode est rappelée), puis `getGagnants` cherche le meilleur score. En cas d’égalité, on compare les points d’objectifs ; si c’est encore égal, il y a plusieurs gagnants.

### 3.6 Tybor

`IA` est une classe abstraite qui décrit ce que doit savoir faire une IA : se mettre en place, jouer un tour, donner son score et s’afficher. `Tybor` hérite de `IA` et applique l’arbre de décision de la règle solo.

Tybor ne manipule jamais les vraies cartes. À chaque tour, `ManagerSolo` lui prépare une `ColonneTybor` par colonne visible, avec seulement ce qu’il faut pour décider : la couleur et les points de la Dorure, les ressources qu’elle demande, si elle correspond à un objectif commun, et la couleur de la carte Ressource. Tybor renvoie ses deux décisions, et c’est `ManagerSolo` qui enlève les cartes et les remplace.

Avec ce découpage, nous avons pu coder et tester Tybor tout seul, avant que le reste du jeu soit prêt (compte rendu 3). Et on pourrait remplacer Tybor par une autre IA sans toucher aux cartes ni au plateau.

**Le mode solo en détail :**

- **Mise en place.** `ManagerSolo` pioche des cartes Ressource jusqu’à avoir le bon nombre de couleurs différentes : 2 en facile, 4 sinon. Une carte d’une couleur déjà prise retourne sous la pioche. En difficile, Tybor commence avec 4 points.
- **Ressources.** Tybor ne garde que la couleur de ses cartes. Le nombre de cartes d’une couleur donne le nombre de ressources correspondantes : rouge pour le champignon, vert pour la feuille, bleu pour le loup, violet pour l’insecte.
- **Valider une Dorure.** Tybor compte combien de fois chaque ressource est demandée et vérifie qu’il en a assez. S’il valide, il marque le nombre de points imprimé sur la carte, et la Dorure est défaussée.
- **Objectif commun.** Une Dorure « correspond » à un objectif commun si elle montre un objet demandé par l’objectif (plume, encrier, manuscrit), si sa couleur est celle d’une ressource demandée, ou si c’est la couleur principale d’un objectif de motif.
- **Ordre des colonnes.** Tybor joue la colonne de gauche, puis celle de droite : une carte prise à gauche peut donc déjà lui servir à droite.
- **Fin de partie.** Tybor peut lui aussi déclencher la fin, s’il atteint 20 points ou s’il n’y a plus de cartes à prendre.
<p align="center"><img src="figure2-manager-ia.png" width="700" alt="Manager, modes de jeu et IA"></p>
<p align="center"><em>Figure 4 – Manager, modes de jeu et IA (italique : classe abstraite, triangle : héritage, flèche : association)</em></p>

### 3.7 Quelques choix d’implémentation

- Chaque partie du code a sa classe d’exception (`CarteException`, `PlateauException`, `ManagerException`, `TyborException`…). Le `main` attrape celles des cartes, du Manager et de Tybor pour afficher un message au lieu de planter.
- Pendant la partie, on ne copie ni ne modifie jamais une carte : nous passons par des pointeurs constants. Les conditions de score sont des objets `static`, pour qu’une carte ne pointe jamais vers un objet déjà détruit.
- Nous utilisons la STL : des `vector` pour les mains, les pioches et la matrice du plateau, et `std::shuffle` pour mélanger les pioches et tirer le premier joueur au sort.

**Qui crée et qui détruit quoi.** Pour éviter les fuites de mémoire et les doubles libérations, nous avons fixé un propriétaire pour chaque objet :

| Objet | Créé par | Détruit par |
| --- | --- | --- |
| Les 102 cartes | `Jeu`, avec `new` | le destructeur de `Jeu` |
| Les coins d’une carte | le constructeur de `CartePlacement` | le destructeur de `CartePlacement` |
| Les conditions de score | des variables `static` dans `jeu.cpp` | automatiquement, à la fin du programme |
| `Jeu` | attribut du `Manager` | avec le `Manager` |
| Les 4 pioches et les joueurs | le `Manager`, avec `new` | le destructeur du `Manager` |
| Tybor | `ManagerSolo`, avec `new` | le destructeur de `ManagerSolo` |
| Le plateau d’un joueur | attribut de `Joueur` | avec le `Joueur` |

Les pioches, les mains, les plateaux et les cartes visibles ne possèdent rien : ils gardent seulement des pointeurs vers des objets qui appartiennent à quelqu’un d’autre.

**\[À compléter — Victor : ajouter ici une partie « 3.8 L’interface Qt ». Elle donne la liste de tes classes (fenêtre principale, affichage du plateau, de la main, des pioches…) et le rôle de chacune en une phrase. Elle explique comment elles utilisent le Manager : poserCarte, piocher, finirTour, et la redéfinition de choisirFaceDepart et choisirObjectifSecret. Ajouter une capture d’écran ou un petit diagramme UML.\]**

## 4. Une architecture qui peut évoluer

Le sujet demande de montrer que notre architecture permet d’ajouter de nouveaux éléments sans casser le reste du programme. Nous avons pris trois exemples : une nouvelle IA, un nouvel objectif, et l’extension marine de l’article de ludikbazar. Pour chacun, nous expliquons quelles classes il faut créer, où elles se branchent dans notre architecture, et ce qu’il faudrait modifier dans le code existant.

Trois choix nous aident beaucoup :

- tous les calculs de points passent par la classe abstraite `ConditionScore` ;
- le mode solo ne connaît Tybor qu’à travers la classe abstraite `IA` ;
- le Manager fixe l’ordre des étapes d’une partie, mais certaines étapes sont virtuelles et peuvent être redéfinies.

L’idée que nous avons retenue du cours, c’est qu’il vaut mieux ajouter des classes filles que modifier des classes qui marchent déjà. C’est ce que nous avons essayé de faire partout.

### 4.1 Ajouter une nouvelle IA

Le sujet insiste sur ce point : l’architecture doit pouvoir accueillir de nouvelles IA. Chez nous, `ManagerSolo` ne manipule pas un objet `Tybor` mais un pointeur `IA*`, et il ne lui envoie que des `ColonneTybor`.

- **Classe à créer :** une classe qui hérite de `IA`, par exemple `TyborAgressif`, et qui redéfinit `initialiser`, `jouerTour`, `getScore`, `getNbCartesDepart` et `afficher`.
- **Intégration :** grâce au polymorphisme, `ManagerSolo` appelle `jouerTour` sans savoir de quelle IA il s’agit. Les cartes, le plateau, le tour du joueur et l’interface ne changent pas.
- **Code à modifier :** une seule ligne. Aujourd’hui, le constructeur de `ManagerSolo` fait `ia = new Tybor(d)` : il suffit de remplacer `Tybor` par la nouvelle classe. Pour ne plus rien modifier du tout, on pourrait passer l’IA en paramètre du constructeur, ou ajouter une petite fabrique (factory) qui crée la bonne IA selon le choix du joueur.

**\[À compléter seulement si le constructeur qui reçoit l’IA est ajouté avant le rendu : remplacer les deux phrases précédentes par « ManagerSolo reçoit l’IA à utiliser dans son constructeur : ajouter une IA ne demande donc aucune modification du code existant. » Sinon, supprimer ce paragraphe.\]**

### 4.2 Ajouter un nouvel objectif ou une nouvelle Dorure

- **Classe à créer :** une classe fille de `ConditionScore` qui redéfinit `calculerPoints`. Par exemple, pour « 1 point par carte bleue posée », `calculerPoints` parcourt le plateau et compte les centres bleus.
- **Intégration :** on crée la carte dans `Jeu` avec cette condition. Le Manager calcule déjà les points de chaque carte et de chaque objectif en appelant `calculerPoints` : il n’a pas besoin de connaître la nouvelle classe.
- **Code à modifier :** aucun, à part l’ajout de la carte dans `Jeu`.

Nous l’avons d’ailleurs vérifié pendant le projet : `ConditionScoreMotif`, la classe des objectifs en diagonale et en L, a été ajoutée en dernier, et le calcul des scores n’a pas changé.

### 4.3 L’extension marine imaginée par ludikbazar

Le sujet cite un article de ludikbazar qui imagine une extension marine pour Codex Naturalis (elle n’existe pas officiellement). Elle ajouterait un second plateau marin, trois nouvelles ressources (plancton, sel et perles), des cartes marines dont l’effet arrive plus tard, des cartes événement (marée noire, tempête, migration de poissons) et une zone profonde plus risquée. Voici comment nous l’intégrerions, élément par élément.

**Les nouvelles ressources (plancton, sel, perles).** Pas besoin de nouvelle classe : on ajoute trois valeurs dans l’énumération `RessourceType`. Les coins peuvent déjà contenir n’importe quelle ressource, et les conditions de score aussi. Par contre, il faut modifier les `switch` qui donnent le symbole et l’indice d’une ressource, et agrandir le tableau qui compte les ressources du plateau (7 cases aujourd’hui).

**Les cartes marines à effet différé.** On crée `CarteMarine`, fille de `CartePlacement`, qui a un pointeur vers un `Effet`, comme une Dorure a un pointeur vers sa `ConditionScore`. `Effet` est une classe abstraite avec une méthode virtuelle pure `appliquer(joueur)`, et une classe fille par effet : `CourantMarin` (une ressource s’active au tour suivant), `BlocageRessource` (une ressource est bloquée pendant quelques tours)… Pour l’intégration, le joueur garde une liste d’effets en attente, et le Manager déclenche ceux qui arrivent à échéance au début de chaque tour. C’est la seule modification du code existant : un appel au début du tour.

**Les cartes événement.** On crée `CarteEvenement` (fille de `Carte`), `PiocheEvenement` (fille de `Pioche`), et un `ManagerMarin` qui hérite de `Manager` et redéfinit `jouerTour` pour tirer un événement avant que le joueur joue. Comme `jouerPartie` appelle `jouerTour` sans savoir quelle version est utilisée, le reste du Manager ne change pas.

**Le plateau marin et la zone profonde.** Les règles de pose sont les mêmes que sur le plateau normal : on peut réutiliser `Plateau` et en donner un deuxième à chaque joueur. Il faut juste ajouter dans `Coup` (la structure qui décrit un coup) le plateau visé. Pour la zone profonde, on crée `PlateauMarin`, fille de `Plateau`, qui ajoute ses propres conditions de pose. Pour ça, il faut d’abord rendre virtuelle la méthode `peutAjouterCarte` du plateau.

<p align="center"><img src="figure3-extension-marine.png" width="700" alt="Classes à créer pour l'extension marine"></p>
<p align="center"><em>Figure 5 – Classes à créer pour l'extension marine (en couleur : classes à créer)</em></p>

Le schéma montre qu’on ajoute surtout des classes filles de classes qui existent déjà. Les nouvelles ressources n’y apparaissent pas, puisque ce sont seulement de nouvelles valeurs de l’énumération.

### 4.4 Ce qui serait plus compliqué

En écrivant cette partie, nous avons aussi repéré les limites de notre architecture :

- **Les ressources sont listées dans plusieurs `switch`.** En ajouter une oblige à modifier plusieurs fonctions. Une table qui associe chaque ressource à son symbole et à son indice éviterait ça.
- **`peutAjouterCarte` n’est pas virtuelle.** On ne peut donc pas encore créer un plateau avec d’autres règles de pose sans modifier `Plateau`.
- **Les cartes sont écrites en dur dans `Jeu`.** Pour ajouter des cartes, il faut modifier le code et recompiler. Au compte rendu 1, nous avions prévu une base de données ou un fichier JSON. Nous y avons renoncé en décembre : les classes Carte et Coin ont encore changé jusqu'au 18, et figer un format de fichier avant elles nous aurait obligés à le reprendre à chaque modification. Nous avons préféré consacrer le temps restant à rendre une partie complète et jouable puisque, de toute façon, les cartes n'avaient pas lieu de changer.

Ces trois limites restent locales : les corriger ne changerait pas le reste de l’architecture.

## 5. Le planning du projet

Le projet s’est fait en quatre grandes étapes, rythmées par les trois comptes rendus. En septembre et en octobre, nous avons surtout appris à jouer et conçu l’architecture. Le code a vraiment avancé en novembre et en décembre, avec beaucoup de travail d’intégration à la fin.

### 5.1 Ce que nous avons fait, et quand

**Septembre : découvrir le jeu.** Nous avons commencé par jouer plusieurs parties pour bien comprendre les règles. Hans a créé le Google Doc commun, Zeineb a remis les règles au propre et décrit le mode solo avec l’arbre de décision de Tybor, Victor a identifié les cas limites décrits dans les règles, et Ulysse a mis en place le dépôt GitHub et le GitHub Project. Nous avons fait l’analyse conceptuelle ensemble, et elle a été rendue avec le compte rendu 1 (semaine du 21 septembre).

**Octobre et début novembre : l’UML et les premières classes.** Hans et Zeineb ont détaillé l’UML, que nous avons validé ensemble le 26 octobre. Ulysse a ouvert un serveur Discord pour organiser les tâches. Victor a continué à réfléchir sur la conception et la représentations des cartes et coins. Ensuite sont venues les premières classes : `Carte` et ses dépendances (Ulysse et Hans, 30 octobre), puis `CarteObjectif` et `ConditionScore` (Zeineb, 31 octobre). C’est ce que présente le compte rendu 2 (semaine du 3 novembre).

**Novembre : les gros modules.** Hans a codé les pioches (7 novembre), puis le plateau avec Victor, qui avait réfléchi sur papier à la façon d’y ajouter une carte (du 13 novembre au 1er décembre). Ulysse a écrit la première version du Manager (1er décembre), et Zeineb a développé Tybor et ses tests. C’est le contenu du compte rendu 3 (semaine du 30 novembre).

**Décembre : tout assembler.** **\[À compléter — chacun : une phrase sur ce qu’il a fait en décembre, avec les dates. Par exemple : qui a fait la classe `Joueur`, l’affichage des pioches, le calcul des points des objectifs, les objectifs de motif et la création des 102 cartes dans `Jeu`.\]** Du 18 au 20 décembre, Zeineb a intégré Tybor dans le jeu, ajouté les étapes de tour pour Qt, corrigé plusieurs règles et testé des parties complètes. Elle a aussi rédigé un plan de ce qu’il restait à faire, que le groupe s’est réparti.
Ulysse a réécrit le Manager les 12 et 14 décembre, après une première version le 2. Victor a modifié les différentes classes Carte et développé les classes ConditionScore pour les réadapter afin de faciliter le développement de la classe Jeu (instanciation et représentation des 102 cartes) dont il était le responsable.

**Les derniers jours, du 19 au 22 décembre.** Hans et Zeineb ont rédigé le rapport final. **\[À compléter — celui qui s’en occupe : si la reprise d’une partie est faite, qui l’a faite et quand ; sinon, supprimer ce passage.\]** **\[À compléter — responsable de la vidéo : qui a filmé, commenté et monté la vidéo, et quand.\]**. Victor a passé 4 jours à concevoir l'intégralité éléments de la GUI Qt, qu'il fallait construire à partir d'un modèle de base proposé par Hans. Enfin, il a réalisé la démonstration vidéo de l'interface Qt ainsi construite.

### 5.2 Ce qui ne s’est pas passé comme prévu

- **La base de données** prévue aux comptes rendus 1 et 3 n’a pas été faite : les cartes sont créées directement dans `Jeu`. Nous avons préféré assurer une partie jouable et le format de fichier aurait dû être figé avant les classes Carte et Coin, qui ont changé jusqu'à la mi-décembre. Encore une fois, sans raison particulière de changer les cartes nous avons concentré nos efforts ailleurs.
- **Le plateau** nous a pris beaucoup plus de temps que prévu : pour le coder, il a fallu revoir les classes `Coin` et `Carte`.
- **Le mode solo** s’est fait en deux temps : Tybor tout seul en novembre, puis intégré au jeu en décembre. Ça nous a permis d’avancer en parallèle.
- **L’intégration** est arrivée tard. Les modules ont longtemps été développés chacun de leur côté, et la première partie complète en console date de décembre, alors que nous la visions pour le compte rendu 3.
- **L’interface Qt** a commencé tard. **\[À compléter — Victor : quand tu as commencé Qt, et pourquoi pas plus tôt (par exemple, il fallait attendre que le moteur de jeu soit prêt).\]** Nous avions attendu d'avoir un jeu complet en mode console alors que l'interface Qt aurait en réalité pu être développée en parallèle. Ainis, nous n'avions pas pu intégrer dans la GUI Qt le code du jeu développée mode console (conditions de pose, gains de points, IA en mode solo).

Ces retards viennent en partie d’un semestre perturbé à l’UTC et des médians reportés plusieurs fois. Nous avons rarement réussi à nous réunir à quatre, donc nous avons souvent travaillé à deux ou trois.

## 6. Qui a fait quoi

Ici, chaque membre explique ce qu’il a apporté au projet, sur le code comme sur les livrables. À la fin, nous donnons la part de chacun en pourcentage et son nombre d’heures de travail.

### 6.1 Ulysse Virlogeux--Chabaille

Ulysse s’est surtout occupé de l’organisation du groupe : il a mis en place le dépôt GitHub, le GitHub Project et le serveur Discord, et il annonçait les tâches à faire. Il a été responsable du compte rendu 1 et a posé le cadre de l’analyse conceptuelle. Côté code, il a écrit la première version de `Carte` avec Hans, puis le premier Manager, qui a donné sa structure au projet et les méthodes attendues dans les autres classes.

En décembre, Ulysse a repris le Manager en profondeur: après une première version le 2 décembre, il l'a réécrit entièrement le 12, puis allégé le 14. C'est cette version qui est rendue: manager.h en vient pour l'essentiel, ainsi que la mise en place (distribuer, creerJoueurs, initialiserCartesVisibles, distribuerObjectifs), la boucle de jeu (jouerPartie, jouerTourJoueur, passerAuJoueurSuivant, majFinDePartie), la validation des coups (coupValide, appliquerCoup), la pioche (piocherCarte, sourceDisponible, choisirPioche) et le calcul du vainqueur (calculerScoreFin, getGagnants). Il a également relu et déposé le compte rendu 3 les 4 et 5 décembre. Tout au long du projet, il a tenu le dépôt: il a relu et intégré les branches de chacun, en réalisant 9 des 32 fusions pour les autres, ce qui a permis à quatre personnes de travailler en parallèle sans écraser le travail des autres.

### 6.2 Hans Vinçon

Hans a créé et tenu à jour le Google Doc commun, qui nous a servi de référence tout au long du projet. Il a détaillé l’UML avec Zeineb et écrit la première version de `Carte` avec Ulysse. Il a ensuite codé les pioches et surtout le plateau avec son affichage, ce qui a demandé de revoir les classes `Coin` et `Carte`. Avec Zeineb, il a été responsable du compte rendu 3 et du rapport final.

**\[À compléter — Hans : 2 ou 3 phrases sur ce que tu as fait en décembre (affichage des pioches, calcul des objectifs, motifs…), sur les parties du rapport que tu as écrites et sur ta participation à la vidéo.\]**

### 6.3 Victor Pottier

Victor a été responsable du compte rendu 2. L'essentiel de son travail concerne la conception "papier" des algorithmes du jeu, et notamment du plateau, ainsi que la représentation des différentes cartes et coins. Ce travail sur la représentation des cartes lui a permis de développer la classe Jeu.

Comme tâche complexe, il a réfléchi sur le système de pose des cartes sur le plateau en respectant les contraintes imposées par les règles du jeu, puis il a travaillé dessus avec Hans.

Sur les 4 derniers jours, il a développé en accéléré une interface graphique Qt incluant les éléments visuels qui permettrait, après inclusion et intégration des différents modules back-end programmés, de jouer une partie avec une meilleure interactivité. Il a également réalisé la vidéo concernant la démonstration de l'interface Qt.

### 6.4 Zeineb Mokded

Au début du projet, Zeineb a remis les règles au propre dans le Google Doc et décrit le mode solo avec l’arbre de décision de Tybor. Elle a détaillé l’UML avec Hans et écrit la première version de `CarteObjectif` et de `ConditionScore`.

Elle s’est ensuite occupée de tout le mode solo : les classes `IA`, `Tybor` et `ColonneTybor` avec leurs tests, puis leur intégration dans le jeu avec `ManagerSolo`. Elle a aussi ajouté les étapes de tour utilisées par l’interface Qt, vérifié les règles une par une en corrigeant celles qui étaient mal appliquées, et testé des parties complètes. Avec Hans, elle a été responsable du compte rendu 3 et du rapport final.

### 6.5 Répartition

| Membre | Part du projet (%) | Heures de travail |
| --- | --- | --- |
| Ulysse Virlogeux--Chabaille | **15~20% code, 40% organisation\]** | **\[~35h\]** |
| Hans Vinçon | **\[%\]** | **\[h\]** |
| Victor Pottier | **\[%\]** | **\[h\]** |
| Zeineb Mokded | **\[%\]** | **\[h\]** |
| **Total** | **100 %** |  |
*Note Ulysse: C'est les heures sans le CR de ce soir, mais j'ai peur d'oublier si je le fais à la fin donc voilà. Au pire qlq peut me rajouter une bonne heure... voir deux avec le système de sauvegarde*
**\[À compléter — tous ensemble : la part du projet de chacun, décidée ensemble, avec un total de 100 %. Pour les heures, chacun additionne ses heures du semestre : réunions, code, comptes rendus, rapport et vidéo. On peut partir des durées notées dans les comptes rendus et y ajouter décembre. Pour se repérer, le sujet compte 5 à 6 h par semaine pendant 8 à 10 semaines, soit environ 40 à 60 h.\]**

## 7. Les responsables des livrables

| Livrable | Responsable |
| --- | --- |
| Compte rendu 1 (semaine du 21 septembre) | Ulysse Virlogeux--Chabaille |
| Compte rendu 2 (semaine du 3 novembre) | Victor Pottier |
| Compte rendu 3 (semaine du 30 novembre) | Hans Vinçon et Zeineb Mokded |
| Rapport final | Hans Vinçon et Zeineb Mokded |
| Vidéo de présentation | Ulysse |

Nous sommes quatre pour cinq livrables, alors Hans et Zeineb ont partagé la responsabilité du compte rendu 3 et du rapport final.

## 8. Pour conclure

Nous rendons un jeu complet et jouable en console, seul contre Tybor ou à plusieurs, qui respecte les règles du livret, ainsi qu'une interface Qt qui permettrait, après intégration des modules, de jouer une partie de manière plus intuitive. Notre architecture sépare les cartes, le déroulement de la partie et l’interface, ce qui rend les ajouts simples, que ce soit une nouvelle IA ou une extension.

Ce projet n’a pas toujours été simple. Le plateau nous a obligés à revoir plusieurs fois nos classes, et c’est en assemblant les modules, assez tard, que nous avons découvert des détails de règles mal appliqués. Le semestre perturbé a aussi rendu les réunions à quatre très rares.

Si c’était à refaire, nous assemblerions les modules beaucoup plus tôt, même incomplets, pour pouvoir jouer dès le compte rendu 3. Nous écririons aussi des tests au fur et à mesure, comme nous l’avons fait pour Tybor.

Au final, ce projet nous a fait pratiquer concrètement ce que nous avons vu en LO21 : l’héritage, les classes abstraites, le polymorphisme, la programmation générique et évènementielle (Qt), la gestion de la mémoire et plusieurs design patterns. Il nous a surtout appris qu’une architecture se construit petit à petit, et qu’il est normal de la remettre en question en avançant.

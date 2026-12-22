#include "mainwindow.h"
#include <QTimer>

// Constantes désignant la dimension des cartes
#define CARD_WIDTH 100
#define CARD_HEIGHT 67

#define CORNER_SIZE 25


// Position de la carte centrale
#define POS_CENTRE_X 470
#define POS_CENTRE_Y 240

// Constantes désignant le numéro de chaque écran
#define ACCEUIL 0
#define AFFICHE_SCORES 1
#define MODE_SOLO 2
#define MODE_MULTI 3
#define MONTRE_PLATEAU_J1 4
#define MONTRE_PLATEAU_J2 5
#define MONTRE_PLATEAU_J3 6
#define MONTRE_PLATEAU_J4 7
#define MONTRE_MAIN_J1 8
#define MONTRE_CARTE_PIOCHEE 9
#define TRANSITION_OBJECTIFS_COMMUNS 10
#define CHOIX_CARTE_PLACEMENT_RECTO_VERSO 11
#define ANNONCE_DERNIER_TOUR 12
#define TRANSITION_STOP 13
#define ANNONCE_CLASSEMENT 14
#define MONTRE_CLASSEMENT 15
#define CHOIX_PREMIER_JOUEUR 16
#define MONTRE_CENTRE 17
#define CHOIX_CARTE_DEPART_RECTO_VERSO 18
#define CHOIX_OBJECTIF_SECRET 19
#define MONTRE_MAIN_J2 20
#define MONTRE_MAIN_J3 21
#define MONTRE_MAIN_J4 22
#define CHOIX_EMPLACEMENT_J1 23
#define CHOIX_EMPLACEMENT_J2 24
#define CHOIX_EMPLACEMENT_J3 25
#define CHOIX_EMPLACEMENT_J4 26

// Les durées (en secondes) des transitions d'écran
#define DUREE_TRANS_PREMIER_JOUEUR 1
#define DUREE_VUE_PLATEAU 1


// Les chemins relatifs des images utilisées
#define BACK_CHAMPI_RES "champi_res_back.png"
#define BACK_VEGETAL_RES "vegetal_res_back.png"
#define BACK_ANIMAL_DOR "animal_dor_back.png"
#define BACK_INSECTE_DOR "insecte_dor_back.png"

#define DEPART_FRONT "card_depart_front.png"
#define DEPART_BACK "carte_depart_back.png"

#define RES1 "animal_gre1_res.png"
#define RES2 "insecte_saut1_res.png"
#define RES3 "card_front_8.png"
#define RES4 "card_front_9.png"
#define RES5 "card_front_10.png"
#define RES6 "card_front_11.png"
#define RES7 "card_front_12.png"
#define RES8 "card_front_13.png"
#define RES9 "card_front_14.png"
#define RES10 "card_front_15.png"
#define RES11 "card_front_16.png"


#define DOR1 "vegetal_dor_fleur1.png"
#define DOR2 "insecte_dor_ar1.png"
#define DOR3 "card_front_61.png"
#define DOR4 "card_front_62.png"
#define DOR5 "card_front_63.png"
#define DOR6 "card_front_64.png"
#define DOR7 "card_front_65.png"
#define DOR8 "card_front_66.png"
#define DOR9 "card_front_67.png"


#define OBJECTIF1 "obj1.png"
#define OBJECTIF2 "obj2.png"
#define OBJECTIF3 "obj3.png"
#define OBJECTIF4 "obj4.png"
#define OBJECTIF_BACK "objectif_back.png"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // On doit définir toutes les transitions entre les boutons existants

    setButtonTransition(ui->BoutonChoixSolo, MODE_SOLO);
    setButtonTransition(ui->BoutonChoixMulti, MODE_MULTI);

    setButtonTransition(ui->RetourSolo, ACCEUIL);
    setButtonTransition(ui->RetourMulti, ACCEUIL);

    // TODO : Mode solo à configurer plus tard
    setTimerTransitionOnButton(ui->DemarrerSolo, DUREE_TRANS_PREMIER_JOUEUR, CHOIX_PREMIER_JOUEUR, ACCEUIL);


    setDoubleTimerTransitionOnButton(ui->DemarrerMulti, DUREE_TRANS_PREMIER_JOUEUR, DUREE_VUE_PLATEAU, CHOIX_PREMIER_JOUEUR, MONTRE_CENTRE, CHOIX_CARTE_DEPART_RECTO_VERSO, [this]() {this->updateListeNoms();});

    setTimerTransitionOnButton(ui->ChoixCarteDepart1, DUREE_VUE_PLATEAU, [this]() {this->nextPlayerLoop(); if (currentPlayer==nbPlayers) reveleObjectifs(); this->switchEcran(MONTRE_CENTRE);}, [this]() {this->actionChoixCarteDepart(cartesDepart.at(cartesDepart.size() - 2));}  );
    setTimerTransitionOnButton(ui->ChoixCarteDepart2, DUREE_VUE_PLATEAU, [this]() {this->nextPlayerLoop(); if (currentPlayer==nbPlayers) reveleObjectifs(); this->switchEcran(MONTRE_CENTRE);}, [this]() {this->actionChoixCarteDepart(cartesDepart.at(cartesDepart.size() - 1));}  );

    setTimerTransitionOnButton(ui->ChoixSecret1, DUREE_VUE_PLATEAU, [this]() {this->nextPlayerLoop();this->switchEcran(MONTRE_CENTRE);}, [this]() {this->actionChoixCarteObjectif(cartesObjectif.at(cartesObjectif.size() - 2));}  );
    setTimerTransitionOnButton(ui->ChoixSecret2, DUREE_VUE_PLATEAU, [this]() {this->nextPlayerLoop();this->switchEcran(MONTRE_CENTRE);}, [this]() {this->actionChoixCarteObjectif(cartesObjectif.at(cartesObjectif.size() - 1));}  );


    // Affichage dynamique des entrées pour les noms des joueurs en fonction du nombre de joueurs
    connect(ui->ChoixNbJoueurs,
            &QSpinBox::valueChanged,
            this,
            [this](int value) {

                ui->LabelJ3->setEnabled(value >= 3);
                ui->LabelJ3->setVisible(value >= 3);
                ui->EntreeNomJ3->setEnabled(value >= 3);
                ui->EntreeNomJ3->setVisible(value >= 3);

                ui->LabelJ4->setEnabled(value >= 4);
                ui->LabelJ4->setVisible(value >= 4);
                ui->EntreeNomJ4->setEnabled(value >= 4);
                ui->EntreeNomJ4->setVisible(value >= 4);

            });


    setButtonTransition(ui->VoirCentre, MONTRE_CENTRE);
    setButtonTransition(ui->VoirP1, MONTRE_PLATEAU_J1);
    setButtonTransition(ui->VoirP2, MONTRE_PLATEAU_J2);
    setButtonTransition(ui->VoirP3, MONTRE_PLATEAU_J3);
    setButtonTransition(ui->VoirP4, MONTRE_PLATEAU_J4);
    setButtonTransition(ui->VoirScores, AFFICHE_SCORES);


    // Gestion d'un tour de jeu via le bouton jouer (permettant de voir la main)
    connect(ui->VoirMain,
            &QPushButton::clicked,
            this,
            [this]() {

                switchEcran(mainJoueurs.at(currentPlayer));


            });


    // Configuration cartes main J1
    connect(ui->CarteMainGaucheJ1,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ1, ui->CarteMainGaucheJ1);
                switchEcran(CHOIX_EMPLACEMENT_J1);


            });

    connect(ui->CarteMainDroiteJ1,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ1, ui->CarteMainDroiteJ1);
                switchEcran(CHOIX_EMPLACEMENT_J1);


            });

    connect(ui->CarteMainCentreJ1,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ1, ui->CarteMainCentreJ1);
                switchEcran(CHOIX_EMPLACEMENT_J1);


            });



    // Configuration cartes main J2
    connect(ui->CarteMainGaucheJ2,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ2, ui->CarteMainGaucheJ2);
                switchEcran(CHOIX_EMPLACEMENT_J2);


            });

    connect(ui->CarteMainDroiteJ2,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ2, ui->CarteMainDroiteJ2);
                switchEcran(CHOIX_EMPLACEMENT_J2);


            });

    connect(ui->CarteMainCentreJ2,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ2, ui->CarteMainCentreJ2);
                switchEcran(CHOIX_EMPLACEMENT_J2);


            });



    // Configuration cartes main J3
    connect(ui->CarteMainGaucheJ3,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ3, ui->CarteMainGaucheJ3);
                switchEcran(CHOIX_EMPLACEMENT_J3);


            });

    connect(ui->CarteMainDroiteJ3,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ3, ui->CarteMainDroiteJ3);
                switchEcran(CHOIX_EMPLACEMENT_J3);


            });

    connect(ui->CarteMainCentreJ3,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ3, ui->CarteMainCentreJ3);
                switchEcran(CHOIX_EMPLACEMENT_J3);


            });



    // Configuration cartes main J4
    connect(ui->CarteMainGaucheJ4,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ4, ui->CarteMainGaucheJ4);
                switchEcran(CHOIX_EMPLACEMENT_J4);


            });

    connect(ui->CarteMainDroiteJ4,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ4, ui->CarteMainDroiteJ4);
                switchEcran(CHOIX_EMPLACEMENT_J4);


            });

    connect(ui->CarteMainCentreJ4,
            &QPushButton::clicked,
            this,
            [this]() {

                this->copierImageBouton(ui->CardToPlaceJ4, ui->CarteMainCentreJ4);
                switchEcran(CHOIX_EMPLACEMENT_J4);


            });






    resetJeu();

}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::switchEcran(int indice_ecran) {
    ui->stackedWidget->setCurrentIndex(indice_ecran);
}


void MainWindow::copierImageBouton(QPushButton* btn_dest, QPushButton* btn_src) {
    btn_dest->setIcon(btn_src->icon());
    btn_dest->setIconSize(btn_dest->size());
}

void MainWindow::copierImageBouton(QPushButton* btn_dest, QString chemin) {
    updateCardWidget(btn_dest, chemin);
}

// Généralisation de la méthode switchEcranAfterTimer
template<class F> void MainWindow::runAfterTimer(int timerDuration, F traitement) {
    QTimer::singleShot(timerDuration * 1000, this, [this, traitement]() {
        traitement();
    } );
}

void MainWindow::switchEcranAfterTimer(int indice_ecran, int timerDuration) {
    runAfterTimer(timerDuration, [this, indice_ecran]() {switchEcran(indice_ecran);});
}

void MainWindow::retourAccueil() {
    switchEcran(ACCEUIL);
}

void MainWindow::resetMain() {
    mainJoueurs = {MONTRE_MAIN_J1, MONTRE_MAIN_J2, MONTRE_MAIN_J3, MONTRE_PLATEAU_J4};
    cartesMainGauche = {ui->CarteMainGaucheJ1, ui->CarteMainGaucheJ2, ui->CarteMainGaucheJ3, ui->CarteMainGaucheJ4};
    cartesMainCentre = {ui->CarteMainCentreJ1, ui->CarteMainCentreJ2, ui->CarteMainCentreJ3, ui->CarteMainCentreJ4};
    cartesMainDroite = {ui->CarteMainDroiteJ1, ui->CarteMainDroiteJ2, ui->CarteMainDroiteJ3, ui->CarteMainDroiteJ4};
}

void MainWindow::resetMainJoueur(int numJoueur) {

    updateCardWidget(cartesMainGauche.at(numJoueur), piocheRessource.back());
    piocheRessource.pop_back();

    updateCardWidget(cartesMainCentre.at(numJoueur), piocheRessource.back());
    piocheRessource.pop_back();

    updateCardWidget(cartesMainDroite.at(numJoueur), piocheDorure.back());
    piocheDorure.pop_back();


}

void MainWindow::updateScores() {
    for (int i = 0; i < nbPlayers; i++) {
        etiquettesScore.at(i)->setText( joueurs.at(i) + " : " + QString::number(scoreJoueurs.at(i)));
    }
}

void MainWindow::resetScores() {
    etiquettesScore = {ui->ScoreJ1, ui->ScoreJ2, ui->ScoreJ3, ui->ScoreJ4};
    scoreJoueurs = {0, 0, 0, 0};

    for (int i = 0; i < 4; i++) {
        etiquettesScore.at(i)->setText("");
    }
}


void MainWindow::resetPioches() {
    piocheCarteDepart = {};
    piocheDorure = {DOR3, DOR4, DOR5, DOR6, DOR7, DOR8, DOR9};
    piocheRessource = {RES3, RES4, RES5, RES6, RES7, RES8, RES9, RES10, RES11};
    piocheCarteObjectif = {};
}

void MainWindow::resetEcranMulti() {
    ui->ChoixNbJoueurs->setValue(3);
    ui->ChoixNbJoueurs->setValue(2);
    currentPlayer = -1;
    nbPlayers = 0;
}


void MainWindow::activerBouton(QPushButton* btn) {
    btn->setEnabled(true);
    btn->setVisible(true);
}

void MainWindow::desactiverBouton(QPushButton* btn) {
    btn->setEnabled(false);
    btn->setVisible(false);
}

void MainWindow::resetMenuNavigation() {
    desactiverBouton(ui->VoirCentre);
    desactiverBouton(ui->VoirMain);
    desactiverBouton(ui->VoirP1);
    desactiverBouton(ui->VoirP2);
    desactiverBouton(ui->VoirP3);
    desactiverBouton(ui->VoirP4);
    desactiverBouton(ui->VoirScores);
}

void MainWindow::setMenuNavigation() {
    activerBouton(ui->VoirCentre);
    activerBouton(ui->VoirMain);
    activerBouton(ui->VoirP1);
    activerBouton(ui->VoirP2);

    ui->VoirP3->setEnabled(nbPlayers > 2);
    ui->VoirP3->setVisible(nbPlayers > 2);
    ui->VoirP4->setEnabled(nbPlayers > 3);
    ui->VoirP4->setVisible(nbPlayers > 3);


    activerBouton(ui->VoirScores);
}

void MainWindow::resetCentre() {
    // TODO : récuper les 2 cartes découvertes initiales
    updateCardWidget(ui->PiocheDorure, BACK_ANIMAL_DOR);
    updateCardWidget(ui->PiocheRessource, BACK_CHAMPI_RES);
    updateCardWidget(ui->ResDecouverte1, RES1);
    updateCardWidget(ui->ResDecouverte2, RES2);
    updateCardWidget(ui->DorureDecouverte1, DOR1);
    updateCardWidget(ui->DorureDecouverte2, DOR2);

    updateCardWidget(ui->ChoixCarteDepart1, DEPART_FRONT);
    updateCardWidget(ui->ChoixCarteDepart2, DEPART_BACK);

    updateCardWidget(ui->PiocheObjectif, OBJECTIF_BACK);
}

void MainWindow::resetObjectifs() {
    ui->ObjCommun1->setVisible(false);
    ui->ObjCommun2->setVisible(false);

    ui->ObjCommun1->setEnabled(false);
    ui->ObjCommun2->setEnabled(false);

    // TO FIX : 2 CARTES EN SURPLUS ONT DU ETRE AJOUTEES POUR RESOUDRE UN INDEX ERROR
    cartesObjectif = {QString(OBJECTIF3), QString(OBJECTIF4), QString(OBJECTIF3), QString(OBJECTIF4), QString(OBJECTIF3), QString(OBJECTIF4), QString(OBJECTIF3), QString(OBJECTIF4), QString(OBJECTIF3), QString(OBJECTIF4)};
    cartesObjectifSelectionnees = {ui->ObjectifSecretGardeJ1, ui->ObjectifSecretGardeJ2, ui->ObjectifSecretGardeJ3, ui->ObjectifSecretGardeJ4};


}

void MainWindow::resetCartesDepart() {
    // TO FIX : 2 CARTES EN SURPLUS ONT DU ETRE AJOUTEES POUR RESOUDRE UN INDEX ERROR
    cartesDepart.append(QString(DEPART_FRONT));
    cartesDepart.append(QString(DEPART_BACK));
    cartesDepart.append(QString(DEPART_FRONT));
    cartesDepart.append(QString(DEPART_BACK));
    cartesDepart.append(QString(DEPART_FRONT));
    cartesDepart.append(QString(DEPART_BACK));
    cartesDepart.append(QString(DEPART_FRONT));
    cartesDepart.append(QString(DEPART_BACK));
    cartesDepart.append(QString(DEPART_FRONT));
    cartesDepart.append(QString(DEPART_BACK));
    //cartesDepart = {DEPART_FRONT, DEPART_BACK, DEPART_FRONT, DEPART_BACK,DEPART_FRONT, DEPART_BACK,DEPART_FRONT, DEPART_BACK};
    //cartesDepartSelectionnees = {ui->CarteDepartChoisieJ1, ui->CarteDepartChoisieJ2, ui->CarteDepartChoisieJ3, ui->CarteDepartChoisieJ4};

    updateCartesDepart();
}

void MainWindow::resetPlateaux() {
    plateauxFixes = {ui->MontrePlateauJ1, ui->MontrePlateauJ2, ui->MontrePlateauJ3, ui->MontrePlateauJ4};
    plateauxDynamiques = {ui->AfficherEmplacementsJ1, ui->AfficherEmplacementsJ2, ui->AfficherEmplacementsJ3, ui->AfficherEmplacementsJ4};
}

void MainWindow::resetJeu() {
    resetEcranMulti();
    resetCentre();
    resetObjectifs();
    resetCartesDepart();
    resetMenuNavigation();
    resetMain();
    resetPioches();
    resetScores();
    resetPlateaux();
    retourAccueil();
}

void MainWindow::lancerBouclePartie() {
    ;
}

void MainWindow::reveleObjectifs() {

    ui->ObjCommun1->setVisible(true);
    ui->ObjCommun2->setVisible(true);

    ui->ObjCommun1->setEnabled(true);
    ui->ObjCommun2->setEnabled(true);

    updateCardWidget(ui->ObjCommun1, OBJECTIF1);
    updateCardWidget(ui->ObjCommun2, OBJECTIF2);
    updateCardWidget(ui->ChoixSecret1, OBJECTIF3);
    updateCardWidget(ui->ChoixSecret2, OBJECTIF4);

}

void MainWindow::updateListeNoms() {
    joueurs.clear();
    addNomFromInput(ui->EntreeNomJ1);
    addNomFromInput(ui->EntreeNomJ2);
    addNomFromInput(ui->EntreeNomJ3);
    addNomFromInput(ui->EntreeNomJ4);
    // TODO : le premier joueur devra être choisi de manière aléatoire
    ui->NomPremierJoueur->setText(joueurs.at(0));
    fetchNbPlayers();

    for (int i = 0; i < nbPlayers; i++) {
        resetMainJoueur(i);
    }

    updateScores();


    nextPlayerLoop();
}

void MainWindow::addNomFromInput(QLineEdit* entree_source) {
    if (entree_source->isEnabled()) {
        // TODO : vérifier si nom non vide et pas une suite d'espaces (facultatif mais conseillé)
        joueurs.append(entree_source->text());
    }
}

void MainWindow::setButtonTransition(QPushButton* bouton, int indice_ecran) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, indice_ecran]() {
                switchEcran(indice_ecran);
            });

}


void MainWindow::setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, int ecran_final) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, ecran_intermediaire, timerDuration, ecran_final]() {
                switchEcran(ecran_intermediaire);

                // On set un timer après clic du bouton
                switchEcranAfterTimer(ecran_final, timerDuration);

            });
}


// Programmation générique permettant un traitement intermédiaire lors de l'appui du bouton
template<class F> void MainWindow::setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, int ecran_final, F traitement_intermediaire) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, ecran_intermediaire, timerDuration, ecran_final, traitement_intermediaire]() {
                switchEcran(ecran_intermediaire);
                traitement_intermediaire();

                // On set un timer après clic du bouton
                switchEcranAfterTimer(ecran_final, timerDuration);

            });
}

template<class F> void MainWindow::setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, F traitement_final) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, ecran_intermediaire, timerDuration, traitement_final]() {
                switchEcran(ecran_intermediaire);

                // On set un timer après clic du bouton
                runAfterTimer(timerDuration, traitement_final);

            });
}


// Version la plus générique possible
template<class F, class G> void MainWindow::setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, F traitement_intermediaire, G traitement_final) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, traitement_intermediaire, timerDuration, traitement_final]() {
                traitement_intermediaire();

                // On set un timer après clic du bouton
                runAfterTimer(timerDuration, traitement_final);

            });
}


template<class F> void MainWindow::setDoubleTimerTransitionOnButton(QPushButton* bouton, int timer1Duration, int timer2Duration, int ecran_intermediaire, int ecran_pre_timer, int ecran_post_timer, F traitement_intermediaire) {
    connect(bouton,
            &QPushButton::clicked,
            this,
            [this, ecran_intermediaire, timer1Duration, timer2Duration, ecran_pre_timer, ecran_post_timer, traitement_intermediaire]() {
                switchEcran(ecran_intermediaire);
                traitement_intermediaire();

                // On set un timer après clic du bouton
                QTimer::singleShot(timer1Duration * 1000, this, [this, timer2Duration, ecran_pre_timer, ecran_post_timer]() {
                    switchEcran(ecran_pre_timer);

                    // Deux timers consécutifs
                    switchEcranAfterTimer(ecran_post_timer, timer2Duration);

                } );
            });
}


// Mets à jour l'affichage d'une carte (càd son image)
void MainWindow::updateCardWidget(QPushButton* carte, QString nom_fichier_img) {
    QIcon icon(":/img/img/" + nom_fichier_img);
    carte->setIcon(icon);
    carte->setIconSize(carte->size());
}


void MainWindow::updateCartesDepart() {
    updateCardWidget(ui->ChoixCarteDepart2, cartesDepart.back());
    cartesDepart.pop_back();
    updateCardWidget(ui->ChoixCarteDepart1, cartesDepart.back());
    cartesDepart.pop_back();
}

void MainWindow::updateCartesObjectif() {
    updateCardWidget(ui->ChoixSecret2, cartesObjectif.back());
    cartesObjectif.pop_back();
    updateCardWidget(ui->ChoixSecret1, cartesObjectif.back());
    cartesObjectif.pop_back();
}

void MainWindow::nextPlayerLoop() {
    currentPlayer = currentPlayer+1;
    ui->NomJoueurCourant->setText(joueurs.at(currentPlayer % nbPlayers));
}


void MainWindow::fetchNbPlayers() {
    nbPlayers = ui->ChoixNbJoueurs->value();
}


void MainWindow::actionChoixCarteDepart(QString img_carte_selectionnee) {

    //updateCardWidget(cartesDepartSelectionnees.at(currentPlayer - 1), img_carte_selectionnee);
    placerSurPlateau(currentPlayer - 1, img_carte_selectionnee, POS_CENTRE_X, POS_CENTRE_Y);



    if (currentPlayer == nbPlayers) {
        currentPlayer = 0;
        updateCartesObjectif();
        switchEcran(CHOIX_OBJECTIF_SECRET);

    }

    else {
        updateCartesDepart();
        switchEcran(CHOIX_CARTE_DEPART_RECTO_VERSO);
    }

}

void MainWindow::actionChoixCarteObjectif(QString img_carte_selectionnee) {

    updateCardWidget(cartesObjectifSelectionnees.at(currentPlayer - 1), img_carte_selectionnee);

    if (currentPlayer == nbPlayers) {
        switchEcran(MONTRE_PLATEAU_J1);
        setMenuNavigation();
        currentPlayer = 0;

    }

    else {
        updateCartesObjectif();
        switchEcran(CHOIX_OBJECTIF_SECRET);
    }
}


void MainWindow::jouerTour() {
    ;
}


void MainWindow::placerSurPlateau(int numJoueur, QPushButton* carte, double x, double y) {


    QPushButton* newCardFixe = new QPushButton(plateauxFixes.at(numJoueur));
    newCardFixe->resize(CARD_WIDTH, CARD_HEIGHT);
    newCardFixe->move(x, y);
    copierImageBouton(newCardFixe, carte);
    newCardFixe->show();


    QPushButton* newCardInteractive = new QPushButton(plateauxDynamiques.at(numJoueur));
    newCardInteractive->resize(CARD_WIDTH, CARD_HEIGHT);
    newCardInteractive->move(x, y);
    copierImageBouton(newCardInteractive, carte);
    newCardInteractive->show();

    // Generation des 4 boutons des coins
    QPushButton* coinHG = new QPushButton(ui->AfficherEmplacementsJ1);
    coinHG->resize(CORNER_SIZE, CORNER_SIZE);
    coinHG->move(x, y);
    coinHG->show();

    QPushButton* coinHD = new QPushButton(ui->AfficherEmplacementsJ1);
    coinHD->resize(CORNER_SIZE, CORNER_SIZE);
    coinHD->move(x + CARD_WIDTH - CORNER_SIZE, y);
    coinHD->show();

    QPushButton* coinBG = new QPushButton(ui->AfficherEmplacementsJ1);
    coinBG->resize(CORNER_SIZE, CORNER_SIZE);
    coinBG->move(x, y + CARD_HEIGHT - CORNER_SIZE);
    coinBG->show();

    QPushButton* coinBD = new QPushButton(ui->AfficherEmplacementsJ1);
    coinBD->resize(CORNER_SIZE, CORNER_SIZE);
    coinBD->move(x + CARD_WIDTH - CORNER_SIZE, y + CARD_HEIGHT - CORNER_SIZE);
    coinBD->show();


}


void MainWindow::placerSurPlateau(int numJoueur, QString chemin, double x, double y) {


    QPushButton* newCardFixe = new QPushButton(plateauxFixes.at(numJoueur));
    newCardFixe->resize(CARD_WIDTH, CARD_HEIGHT);
    newCardFixe->move(x, y);
    copierImageBouton(newCardFixe, chemin);
    newCardFixe->show();


    QPushButton* newCardInteractive = new QPushButton(plateauxDynamiques.at(numJoueur));
    newCardInteractive->resize(CARD_WIDTH, CARD_HEIGHT);
    newCardInteractive->move(x, y);
    copierImageBouton(newCardInteractive, chemin);
    newCardInteractive->show();

    // Generation des 4 boutons des coins
    QPushButton* coinHG = new QPushButton(ui->AfficherEmplacementsJ1);
    coinHG->resize(CORNER_SIZE, CORNER_SIZE);
    coinHG->move(x, y);
    coinHG->setEnabled(true);
    coinHG->setVisible(false);
    //coinHG->show();

    QPushButton* coinHD = new QPushButton(ui->AfficherEmplacementsJ1);
    coinHD->resize(CORNER_SIZE, CORNER_SIZE);
    coinHD->move(x + CARD_WIDTH - CORNER_SIZE, y);
    coinHD->setEnabled(true);
    coinHD->setVisible(false);
    //coinHD->show();

    QPushButton* coinBG = new QPushButton(ui->AfficherEmplacementsJ1);
    coinBG->resize(CORNER_SIZE, CORNER_SIZE);
    coinBG->move(x, y + CARD_HEIGHT - CORNER_SIZE);
    coinBG->setEnabled(true);
    coinBG->setVisible(false);
    //coinBG->show();

    QPushButton* coinBD = new QPushButton(ui->AfficherEmplacementsJ1);
    coinBD->resize(CORNER_SIZE, CORNER_SIZE);
    coinBD->move(x + CARD_WIDTH - CORNER_SIZE, y + CARD_HEIGHT - CORNER_SIZE);
    coinBD->setEnabled(true);
    coinBD->setVisible(false);
    //coinBD->show();


}

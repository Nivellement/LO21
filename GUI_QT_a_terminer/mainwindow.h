#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ui_mainwindow.h"
#include <vector>
#include <string>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    void switchEcran(int indice_ecran);
    void switchEcranAfterTimer(int indice_ecran, int timerDuration);
    template<class F> void runAfterTimer(int timerDuration, F traitement);
    void retourAccueil();
    void setButtonTransition(QPushButton* bouton, int indice_ecran);
    void setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, int ecran_final);
    template<class F> void setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, int ecran_final, F traitement_intermediaire);
    template<class F> void setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, int ecran_intermediaire, F traitement_final);
    template<class F, class G> void setTimerTransitionOnButton(QPushButton* bouton, int timerDuration, F traitement_intermediaire, G traitement_final);
    template<class F> void setDoubleTimerTransitionOnButton(QPushButton* bouton, int timer1Duration, int timer2Duration, int ecran_intermediaire, int ecran_pre_timer, int ecran_post_timer, F traitement_intermediaire);
    void addNomFromInput(QLineEdit* entree_source);
    void updateListeNoms();
    void updateCardWidget(QPushButton* carte, QString nom_fichier_img);
    //void updatePioche();
    //void updateMain();
    //template<class F> void nextPlayerOnce(F traitement_final);
    void updateCartesDepart();
    void updateCartesObjectif();
    void nextPlayerLoop();
    void fetchNbPlayers();
    void updateScores();
    void resetScores();
    void resetJeu();
    void resetCartesDepart();
    void resetEcranMulti();
    void resetCentre();
    void resetMain();
    void resetMainJoueur(int numJoueur);
    void resetPioches();
    void resetPlateaux();
    void resetMenuNavigation();
    void setMenuNavigation();
    void activerBouton(QPushButton* btn);
    void desactiverBouton(QPushButton* btn);
    void resetObjectifs();
    void reveleObjectifs();
    void lancerBouclePartie();
    void copierImageBouton(QPushButton* btn_dest, QPushButton* btn_src);
    void copierImageBouton(QPushButton* btn_dest, QString chemin);
    void actionChoixCarteDepart(QString img_carte_selectionnee);
    void actionChoixCarteObjectif(QString img_carte_selectionnee);
    void placerSurPlateau(int numJoueur, QPushButton* carte, double x, double y);
    void placerSurPlateau(int numJoueur, QString chemin, double x, double y);
    void jouerTour();



private:
    Ui::MainWindow *ui;
    QStringList joueurs;
    QStringList cartesDepart;
    QStringList cartesObjectif;
    QVector<int> scoreJoueurs;
    QVector<QLabel*> etiquettesScore;
    QVector<int> mainJoueurs;
    QVector<QPushButton*> cartesMainGauche;
    QVector<QPushButton*> cartesMainCentre;
    QVector<QPushButton*> cartesMainDroite;
    QVector<QPushButton*> cartesDepartSelectionnees;
    QVector<QWidget*> plateauxFixes;
    QVector<QWidget*> plateauxDynamiques;
    QVector<QPushButton*> cartesObjectifSelectionnees;
    QVector<QString> piocheRessource;
    QVector<QString> piocheDorure;
    QVector<QString> piocheCarteDepart;
    QVector<QString> piocheCarteObjectif;

    int currentPlayer;
    int nbPlayers;

};
#endif // MAINWINDOW_H

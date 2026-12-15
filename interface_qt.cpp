#include "interface_qt.h"
#include "ui_interface_qt.h"

interface_qt::interface_qt(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::interface_qt)
{
    ui->setupUi(this);
}

interface_qt::~interface_qt()
{
    delete ui;
    delete fenetreAcceuilSolo;
    delete fenetreAccueilMulti;
}

void interface_qt::on_btn_PartieSolo_clicked() {
 /* Lancement de la fenetre PartieSolo */
    fenetreAcceuilSolo = new FenetreAcceuilSolo(this);
    fenetreAcceuilSolo->setGeometry(geometry()); //Permet de garder les memes dimensons que la fenetre princiaple
    fenetreAcceuilSolo->show();
    close(); //On ferme l'ancienne fenetre

}
void interface_qt::on_btn_PartieMulti_clicked() {
    /* Lancement de la fenetre PartieMulti */
    fenetreAccueilMulti = new FenetreAcceuilMulti(this);
    fenetreAccueilMulti->setGeometry(geometry()); //Permet de garder les memes dimensons que la fenetre princiaple
    fenetreAccueilMulti->show();
    close(); //On ferme l'ancienne fenetre

}
void interface_qt::on_btn_Saves_clicked() {

}
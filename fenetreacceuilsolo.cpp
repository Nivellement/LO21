#include "fenetreacceuilsolo.h"
#include "ui_fenetreacceuilsolo.h"
#include "manager.h"

FenetreAcceuilSolo::FenetreAcceuilSolo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FenetreAcceuilSolo)
{
    ui->setupUi(this);
    ui->buttonGroupDifficulte->setId(ui->rBtn_nivFac, 1);
    ui->buttonGroupDifficulte->setId(ui->rBtn_nivMoy, 2);
    ui->buttonGroupDifficulte->setId(ui->rBtn_nivDiff, 3);
    ui->rBtn_nivFac->setChecked(true); //Le niveau facile sera selectionne par defaut

    ui->lineE_nomJoueur->setPlaceholderText("Entre ton nom");
}

void FenetreAcceuilSolo::on_btn_DemarrerPartie_clicked() {
    const int& niveau = ui->buttonGroupDifficulte->checkedId();   // 0, 1 ou 2
    // creer la partie avec ce niveau :
    QString q = ui->lineE_nomJoueur->text();

    std::string s = q.toStdString();                 // Conversion QString -> std::string
    Codex::ManagerSolo* partieSolo = new Codex::ManagerSolo(s);
}

void FenetreAcceuilSolo::on_btn_acceulPrincipal_clicked() {
    parentWidget()->show(); //Pour que cela marche il faut qu'il soit appele par la fenetre Acceuil && cree avec parent = fenetre acceuil
    close(); //On ferme l'ancienne fenetre
}

FenetreAcceuilSolo::~FenetreAcceuilSolo()
{
    delete ui;
}

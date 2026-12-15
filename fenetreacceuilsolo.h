#ifndef FENETREACCEUILSOLO_H
#define FENETREACCEUILSOLO_H

#include <QDialog>

namespace Ui {
class FenetreAcceuilSolo;
}

class FenetreAcceuilSolo : public QDialog
{
    Q_OBJECT

public:
    explicit FenetreAcceuilSolo(QWidget *parent = nullptr);
    ~FenetreAcceuilSolo();

    void on_btn_DemarrerPartie_clicked();
    void on_btn_acceulPrincipal_clicked();

private:
    //Ajouter un attribut sur fenetrePartieSolo (on lui enverra l'info sur la difficulte de Tybor)
    Ui::FenetreAcceuilSolo *ui;
};

#endif // FENETREACCEUILSOLO_H

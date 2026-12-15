#include "fenetreacceuilmulti.h"
#include "ui_fenetreacceuilmulti.h"

FenetreAcceuilMulti::FenetreAcceuilMulti(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FenetreAcceuilMulti)
{
    ui->setupUi(this);
}

FenetreAcceuilMulti::~FenetreAcceuilMulti()
{
    delete ui;
}

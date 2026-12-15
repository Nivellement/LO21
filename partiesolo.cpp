#include "partiesolo.h"
#include "ui_partiesolo.h"

PartieSolo::PartieSolo(QWidget *parent, ManagerSolo& m)
    : QDialog(parent)
    , ui(new Ui::PartieSolo)
    , manager(&m)
{
    ui->setupUi(this);
}

PartieSolo::~PartieSolo()
{
    delete ui;
}

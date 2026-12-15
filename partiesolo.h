#ifndef PARTIESOLO_H
#define PARTIESOLO_H

#include <QDialog>
#include <manager.h>
namespace Ui {
class PartieSolo;
}

class PartieSolo : public QDialog
{
    Q_OBJECT

public:
    explicit PartieSolo(QWidget *parent = nullptr, ManagerSolo* m = nullptr); //Pas tout a fait d'accord avec le nullptr mais le compilateur le veux absolument (en pratique il sera toujour renseigne sinon ca peut pas marcher)
    ~PartieSolo();

private:
    Ui::PartieSolo *ui;
    ManagerSolo* manager;

};

#endif // PARTIESOLO_H

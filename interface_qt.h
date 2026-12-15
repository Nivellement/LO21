#ifndef INTERFACE_QT_H
#define INTERFACE_QT_H

#include "manager.h"
#include "fenetreacceuilsolo.h"
#include "fenetreacceuilmulti.h"
#include <QMainWindow>

namespace Ui {
class interface_qt;
}

class interface_qt : public QMainWindow
{
    Q_OBJECT

public:
    explicit interface_qt(QWidget *parent = nullptr);
    ~interface_qt();

private:
    FenetreAcceuilSolo* fenetreAcceuilSolo = nullptr;
    FenetreAcceuilMulti* fenetreAccueilMulti = nullptr;
    Ui::interface_qt *ui;

private slots :
    void on_btn_PartieSolo_clicked();
    void on_btn_PartieMulti_clicked();
    void on_btn_Saves_clicked();
};

#endif // INTERFACE_QT_H

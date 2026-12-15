#ifndef FENETREACCEUILMULTI_H
#define FENETREACCEUILMULTI_H

#include <QDialog>

namespace Ui {
class FenetreAcceuilMulti;
}

class FenetreAcceuilMulti : public QDialog
{
    Q_OBJECT

public:
    explicit FenetreAcceuilMulti(QWidget *parent = nullptr);
    ~FenetreAcceuilMulti();

private:
    Ui::FenetreAcceuilMulti *ui;
};

#endif // FENETREACCEUILMULTI_H

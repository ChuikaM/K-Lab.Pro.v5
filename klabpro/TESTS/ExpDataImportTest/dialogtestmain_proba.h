#ifndef DIALOGTESTMAIN_PROBA_H
#define DIALOGTESTMAIN_PROBA_H

#include <QDialog>

namespace Ui {
class DialogTestMain_Proba;
}

class DialogTestMain_Proba : public QDialog
{
    Q_OBJECT

public:
    explicit DialogTestMain_Proba(QWidget *parent = 0);
    ~DialogTestMain_Proba();

private:
    Ui::DialogTestMain_Proba *ui;
};

#endif // DIALOGTESTMAIN_PROBA_H

#ifndef MK_DLGGOODLINESETTING_H
#define MK_DLGGOODLINESETTING_H

#include <QDialog>

namespace Ui {
class Mk_DlgGoodLineSetting;
}

class Mk_DlgGoodLineSetting : public QDialog
{
    Q_OBJECT

public:
    explicit Mk_DlgGoodLineSetting(QWidget *parent = nullptr);
    ~Mk_DlgGoodLineSetting();

private:
    Ui::Mk_DlgGoodLineSetting *ui;
};

#endif // MK_DLGGOODLINESETTING_H

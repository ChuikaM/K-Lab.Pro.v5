#ifndef MKDLGGOODLINESETTING1_H
#define MKDLGGOODLINESETTING1_H

#include <QDialog>

namespace Ui {
class MKDlgGoodLineSetting1;
}

class MKDlgGoodLineSetting1 : public QDialog
{
    Q_OBJECT

public:
    explicit MKDlgGoodLineSetting1(QWidget *parent = nullptr);
    ~MKDlgGoodLineSetting1();

private:
    Ui::MKDlgGoodLineSetting1 *ui;
};

#endif // MKDLGGOODLINESETTING1_H

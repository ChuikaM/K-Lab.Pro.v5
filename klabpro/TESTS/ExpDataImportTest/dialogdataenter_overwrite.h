#ifndef DIALOGDATAENTER_OVERWRITE_H
#define DIALOGDATAENTER_OVERWRITE_H

#include <QDialog>

namespace Ui {
class DialogDataEnter_Overwrite;
}

class DialogDataEnter_Overwrite : public QDialog
{
    Q_OBJECT

public:
    explicit DialogDataEnter_Overwrite(QWidget *parent = 0);
    ~DialogDataEnter_Overwrite();

private:
    Ui::DialogDataEnter_Overwrite *ui;
};

#endif // DIALOGDATAENTER_OVERWRITE_H

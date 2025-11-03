#ifndef DIALOGDATAENTER_ABORT_H
#define DIALOGDATAENTER_ABORT_H

#include <QDialog>

namespace Ui {
class DialogDataEnter_Abort;
}

class DialogDataEnter_Abort : public QDialog
{
    Q_OBJECT

public:
    explicit DialogDataEnter_Abort(QWidget *parent = 0);
    ~DialogDataEnter_Abort();

private:
    Ui::DialogDataEnter_Abort *ui;
};

#endif // DIALOGDATAENTER_ABORT_H

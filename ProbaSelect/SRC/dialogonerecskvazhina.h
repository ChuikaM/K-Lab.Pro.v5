#ifndef DBONERECDIALOGSKVAZHINI_H
#define DBONERECDIALOGSKVAZHINI_H

#include <QDialog>

#include "probaselect_interface.h"

namespace Ui {
class DBOneRecDialogSkvazhini;
}

class DBOneRecDialogSkvazhini : public QDialog
{
    Q_OBJECT

public:
    explicit DBOneRecDialogSkvazhini(QWidget *parent = 0);
    ~DBOneRecDialogSkvazhini();

    void SetMainTitle (QString s);
    void SetData      (TDBTableRecordSkvazhina *pRec);
    void GetData      (TDBTableRecordSkvazhina *pRec);
    void SetViewMode  ();

private:
    Ui::DBOneRecDialogSkvazhini *ui;
};

#endif // DBONERECDIALOGSKVAZHINI_H

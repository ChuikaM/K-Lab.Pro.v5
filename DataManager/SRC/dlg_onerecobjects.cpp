#include "dlg_onerecobjects.h"
//#include "ui_dialogonerecobjects.h"
#include "ui_dlg_onerecobjects.h"

DBOneRecDialogObjects::DBOneRecDialogObjects(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DBOneRecDialogObjects)
{
    ui->setupUi(this);

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

DBOneRecDialogObjects::~DBOneRecDialogObjects()
{
    delete ui;
}
void DBOneRecDialogObjects :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

void DBOneRecDialogObjects :: SetData (TDBTableRecordObject &Rec)
{
    QString id_string = QString::number (Rec.ID);
    ui->lblID         ->setText (QString::number (Rec.ID));
    ui->edtName       ->setText (Rec.NAME       );
    ui->edtDescription->setText (Rec.DESCRIPTION);
}
void DBOneRecDialogObjects :: GetData (TDBTableRecordObject &Rec)
{
    int id = ui->lblID->text().toInt ();
    Rec.ID          = id;
    Rec.NAME        = ui->edtName       ->text ();
    Rec.DESCRIPTION = ui->edtDescription->text ();
}

void DBOneRecDialogObjects :: SetViewMode ()
{
    ui->edtName       ->setDisabled (true);
    ui->edtDescription->setDisabled (true);
}


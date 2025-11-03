#ifndef DBDIALOGOBJECTS_H
#define DBDIALOGOBJECTS_H

#include <QDialog>
#include "datamanager_interface.h"

namespace Ui {
class DBDialogObjects;
}

class DBDialogObjects : public QDialog
{
    Q_OBJECT

public:
    explicit DBDialogObjects(QWidget *parent = 0);
    ~DBDialogObjects();
    void RefreshData ();
    void SetPlugin (DataManagerPluginInterface *pPlugin) {pProbaSelectPlugin = pPlugin;}

//  TDBTableRecordObject GetSelectedObject () {return LastSelectedObject;}

private slots:
    void SlotClickedButtonView ();
    void SlotClickedButtonEdit ();
    void SlotClickedButtonAdd  ();
    void SlotClickedButtonDel  ();

    void on_btnObjectView_clicked();

private:
    Ui::DBDialogObjects *ui;
    void TableWidgetFill ();

    DataManagerPluginInterface * pProbaSelectPlugin; ///< переменная для доступа к Plugin ProbaSelect
    bool SelectSlotBlocked;

//  TDBTableRecordObject LastSelectedObject;
};

#endif // DBDIALOGOBJECTS_H

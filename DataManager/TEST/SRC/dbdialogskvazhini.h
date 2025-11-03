#ifndef DBDIALOGSKVAZHINI_H
#define DBDIALOGSKVAZHINI_H

#include <QDialog>

#include "datamanager_interface.h"

namespace Ui {
class DBDialogSkvazhini;
}

class DBDialogSkvazhini : public QDialog
{
    Q_OBJECT

public:
    explicit DBDialogSkvazhini(QWidget *parent = 0);
    ~DBDialogSkvazhini();
    void RefreshData ();
    void SetPlugin (DataManagerPluginInterface *pPlugin) {pProbaSelectPlugin = pPlugin;}
    void SetParent (QModelIndex *argpParent) {pParent = argpParent;}

    void SlotClickedButtonView ();
    void SlotClickedButtonEdit ();
    void SlotClickedButtonAdd  ();
    void SlotClickedButtonDel  ();

private:
    Ui::DBDialogSkvazhini *ui;
    void TableWidgetFill ();

    DataManagerPluginInterface * pProbaSelectPlugin; ///< переменная для доступа к Plugin ProbaSelect
    bool SelectSlotBlocked;

    QModelIndex *pParent;
};

#endif // DBDIALOGSKVAZHINI_H

#ifndef DLGSETTINGS_H
#define DLGSETTINGS_H

#include <QDialog>
#include "datamanager_interface.h"
#include <QAbstractButton>


namespace Ui {
class DlgSettings;
}

class DlgSettings : public QDialog
{
    Q_OBJECT

public:
    explicit DlgSettings(QWidget *parent = 0);
    ~DlgSettings();
    void SetDataManager (DataManagerPluginInterface *pDataManager);

private slots:
    void on_btnDBPathToFileArchieve_clicked();
    void SlotOkCancelPressed (QAbstractButton*);
    void on_btnDBPathToReports_clicked();

    void on_chkShowButtons_clicked();

private:
    Ui::DlgSettings *ui;
    DataManagerPluginInterface *pDM;
    void SaveData ();
};

#endif // DLGSETTINGS_H

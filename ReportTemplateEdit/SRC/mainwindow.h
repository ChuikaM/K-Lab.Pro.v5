#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "experiment_data.h"

#include <QAxObject>
#include <QTableWidget>
#include "reportparams.h"

/*------------------------------------------------------------------*/
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow (QWidget *parent = 0);
    ~MainWindow ();

    void SetTemplateFileName (QString FileName);
    void SetFileSelectingEnabled  ();
    void SetFileSelectingDisabled ();
    bool OpenTemplateFile ();

    typedef enum
    {
        formatMSWord  = 1,
        formatMSExcel = 2,

        formatStub = 0
    }
    TFormatType;

    void        SetFormatType (TFormatType argFormatType) {FormatType = argFormatType;}
    TFormatType GetFormatType ()                          {return FormatType;}

private slots:

    void on_actExit_triggered ();
    void on_actOpen_triggered ();
    void on_actSave_triggered ();

    void SlotListTagsClicked             (QModelIndex Index);
    void SlotListTagsClicked_Common      (QModelIndex Index);
    void SlotListTagsClicked_Prs3        (QModelIndex Index);
    void SlotListTagsClicked_Cmprs       (QModelIndex Index);
    void SlotListTagsClicked_Shear       (QModelIndex Index);
    void SlotListTagsClicked_FrozenCmprs (QModelIndex Index);
    void SlotListTagsClicked_Graph       (QModelIndex Index);

    void SlotOnException ();
    void SlotOnException (int,QString,QString,QString);

    void SlotOnTableClicked             (int row, int column);
    void SlotOnTableClicked_Common      (int row, int column);
    void SlotOnTableClicked_Prs3        (int row, int column);
    void SlotOnTableClicked_Cmprs       (int row, int column);
    void SlotOnTableClicked_Shear       (int row, int column);
    void SlotOnTableClicked_FrozenCmprs (int row, int column);
    void SlotOnTableClicked_Graph       (int row, int column);

    void on_chkShowTags_clicked();

private:
    Ui::MainWindow *ui;

    QString TemplateFileName;

    TFormatType FormatType;
    bool IsFileSelectingEnabled;

    QAxObject *pExcel;
    QAxObject *pWorkBooks;
    QAxObject *pBook;
    QVector <TReportTemplateFileTag> ReportTemplateFileTags;

    QAxObject *pWord;
    QAxObject *pDoc ;

    QAxObject *pWindow;
    QAxObject *pApp;

    bool OpenTemplateFile_MSWord  ();
    bool OpenTemplateFile_MSExcel ();

    void CloseCurrentTemplate ();

    bool WasException;

    void TagsClicked (QString TagText);

    void FillTableWidget (QTableWidget *a_pTable, QVector <TReportTemplateFileTag> a_ReportTemplateFileTags);
    void OnTableClicked  (QTableWidget *a_pTable, int row, int column);
    void ShowTagsInTab   (QTableWidget *a_pTable, bool a_ShowFlag);

};
/*------------------------------------------------------------------*/

#endif // MAINWINDOW_H

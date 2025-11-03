#ifndef DLG_REPORTPARAMSFILEFORMAT_H
#define DLG_REPORTPARAMSFILEFORMAT_H

#include <QDialog>
#include <QAxObject>

namespace Ui {
class TDialog_ReportParamsFileFormat;
}

class TDialog_ReportParamsFileFormat : public QDialog
{
    Q_OBJECT

public:
    explicit TDialog_ReportParamsFileFormat(QWidget *parent = 0);
    ~TDialog_ReportParamsFileFormat();

    void SetSelectedFormat      (QString Format  );
    void SetMSWordTemplateFile  (QString FileName);
    void SetMSExcelTemplateFile (QString FileName);

    QString GetSelectedFormat      ();
    QString GetMSWordTemplateFile  ();
    QString GetMSExcelTemplateFile ();

    QString GetExtensionFromFileFormat ();

private:
    Ui::TDialog_ReportParamsFileFormat *ui;

    QAxObject *pWord;
    QAxObject *pDoc ;

    QString GetPathToTemplateEditProgramm (                   ); // нхождение пути по которому расположена программа редактирования шаблона
    QString GetPathToTemplateEditProgramm (QString argFileName); // нхождение пути по которому расположена программа редактирования шаблона
    bool SearchDirectoryPath (QString DirName, QString &Path);
    bool SearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch);

private slots:
    void SlotRepaint ();
    void on_btnMSWord_clicked();
    void on_btnMSWord_EditTags_clicked();
    void on_btnMSExcel_clicked();
    void on_btnMSExcel_EditTags_clicked();
    void on_buttonBox_accepted();
};

#endif // DLG_REPORTPARAMSFILEFORMAT_H

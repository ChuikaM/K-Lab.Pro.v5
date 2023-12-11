#include "dlg_reportparamsfileformat.h"
#include "ui_dlg_reportparamsfileformat.h"
#include <QFileDialog>
#include <QSettings>
#include <QMessageBox>
#include "dlg_report_template_edit_msword.h"
#include <QDirIterator>
#include <QFileInfo>

TDialog_ReportParamsFileFormat::TDialog_ReportParamsFileFormat(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TDialog_ReportParamsFileFormat)
{
    ui->setupUi(this);

    setWindowTitle ("Формат файла отчёта");

    SetSelectedFormat (QString ("Pdf"));

    QObject :: connect (ui->rbtPdf    , SIGNAL(clicked()), this, SLOT(SlotRepaint ()));
    QObject :: connect (ui->rbtMSWord , SIGNAL(clicked()), this, SLOT(SlotRepaint ()));
    QObject :: connect (ui->rbtMSExcel, SIGNAL(clicked()), this, SLOT(SlotRepaint ()));
}

TDialog_ReportParamsFileFormat::~TDialog_ReportParamsFileFormat()
{
    delete ui;
}

void TDialog_ReportParamsFileFormat :: SetSelectedFormat     (QString Format  )
{
    ui->rbtPdf    ->setChecked (false);
    ui->rbtMSWord ->setChecked (false);
    ui->rbtMSExcel->setChecked (false);

    if (0);
    else if (Format == QString("Pdf")) ui->rbtPdf->setChecked (true );
    else if (Format == QString("pdf")) ui->rbtPdf->setChecked (true );
    else if (Format == QString("PDF")) ui->rbtPdf->setChecked (true );

    else if (Format == QString("MSWord" )) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("msword" )) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("MSWORD" )) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("MS Word")) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("ms word")) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("MS WORD")) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("word"   )) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("Word"   )) ui->rbtMSWord->setChecked (true );
    else if (Format == QString("WORD"   )) ui->rbtMSWord->setChecked (true );

    else if (Format == QString("MSExcel" )) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("msexcel" )) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("MSEXCEL" )) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("MS Excel")) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("ms excel")) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("MS EXCEL")) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("excel"   )) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("Excel"   )) ui->rbtMSExcel->setChecked (true );
    else if (Format == QString("EXCEL"   )) ui->rbtMSExcel->setChecked (true );

    SlotRepaint ();
}
void TDialog_ReportParamsFileFormat :: SetMSWordTemplateFile (QString FileName)
{
    ui->edtMSWord->setText (FileName);
}

void TDialog_ReportParamsFileFormat :: SetMSExcelTemplateFile (QString FileName)
{
    ui->edtMSExcel->setText (FileName);
}

QString TDialog_ReportParamsFileFormat :: GetSelectedFormat     ()
{
    QString result = "Pdf";
    if (0);
    else if (ui->rbtPdf    ->isChecked()) result = "Pdf"    ;
    else if (ui->rbtMSWord ->isChecked()) result = "MSWord" ;
    else if (ui->rbtMSExcel->isChecked()) result = "MSExcel";
    return result;
}
QString TDialog_ReportParamsFileFormat :: GetMSWordTemplateFile ()
{
    return ui->edtMSWord->text ();
}
QString TDialog_ReportParamsFileFormat :: GetMSExcelTemplateFile ()
{
    return ui->edtMSExcel->text ();
}

void TDialog_ReportParamsFileFormat :: SlotRepaint ()
{
    if (ui->rbtMSWord->isChecked())
    {
        ui->grpMSWord->setEnabled (true );
    }
    else
    {
        ui->grpMSWord->setEnabled (false);
    }

    if (ui->rbtMSExcel->isChecked())
    {
        ui->grpMSExcel->setEnabled (true );
    }
    else
    {
        ui->grpMSExcel->setEnabled (false);
    }
}

void TDialog_ReportParamsFileFormat::on_btnMSWord_clicked()
{
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("MSWordTemplateFilePath"))
    {
        default_path_to_find_file = settings.value("MSWordTemplateFilePath").toString();
    }

    QString fileName = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл с шаблоном документа MS Word"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "MS Word (*.docx *.dotx *.doc *.dot);;All files (*.*)"
                       );
    ui->edtMSWord->setText (fileName);

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!fileName.isEmpty ())
    {
        QFileInfo file_info (fileName);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("MSWordTemplateFilePath", default_path_to_find_file);
    }
}

void TDialog_ReportParamsFileFormat::on_btnMSExcel_clicked()
{
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("MSExcelTemplateFilePath"))
    {
        default_path_to_find_file = settings.value("MSExcelTemplateFilePath").toString();
    }

    QString fileName = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл с шаблоном документа MS Excel"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "MS Excel (*.xlsx *.xltx *.xls *.xlt);;All files (*.*)"
                       );
    ui->edtMSExcel->setText (fileName);

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!fileName.isEmpty ())
    {
        QFileInfo file_info (fileName);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("MSExcelTemplateFilePath", default_path_to_find_file);
    }
}

/*------------------------------------------------------------------*/
#include <QtCore>
#include <QProcess>
#include <QFileInfo>
#include <QDir>

#ifdef __DELETED_FRAGMENT__
#ifdef IS_DEBUG
/*
  #define TEMPLATE_MSWORD_EDIT_PROGRAMM_NAME  "/DataManager/BIN/DEBUG/TemplateEdit_Prs3_MSWord.exe"
  #define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME "/DataManager/BIN/DEBUG/TemplateEdit_Prs3_MSExcel.exe"
*/
  #define TEMPLATE_MSWORD_EDIT_PROGRAMM_NAME   "/DataManager/BIN/DEBUG/ReportTemplateEdit.exe --noopen --msword "
  #define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME  "/DataManager/BIN/DEBUG/ReportTemplateEdit.exe --noopen --msexcel"

#elif IS_RELEASE
/*
  #define TEMPLATE_MSWORD_EDIT_PROGRAMM_NAME "/DataManager/BIN/RELEASE/TemplateEdit_Prs3_MSWord.exe"
  #define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME "/DataManager/BIN/RELEASE/TemplateEdit_Prs3_MSExcel.exe"
*/
  #define TEMPLATE_MSWORD_EDIT_PROGRAMM_NAME  "/DataManager/BIN/RELEASE/ReportTemplateEdit.exe --noopen --msword "
  #define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME "/DataManager/BIN/RELEASE/ReportTemplateEdit.exe --noopen --msexcel"

#endif /*IS_DEBUG*/
#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
#define TEMPLATE_MSWORD_EDIT_PROGRAMM_NAME   "/ReportTemplateEdit.exe --noopen --msword "
#endif /*__DELETED_FRAGMENT__*/
#define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME  "/ReportTemplateEdit.exe --noopen --msexcel"

#define TEMPLATE_EDIT_PROGRAMM_NAME            "ReportTemplateEdit.exe"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON  "--noopen"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD  "--msword"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL "--msexcel"

/*------------------------------------------------------------------*/
void TDialog_ReportParamsFileFormat :: on_btnMSWord_EditTags_clicked ()
{
    //
    QString filename = ui->edtMSWord->text ();

    if ((filename == "") || (filename == 0) || (filename == QString()))
    {
        QMessageBox :: warning     (this,
                                    QString::fromUtf8("Предупреждение")  ,
                                    QString::fromUtf8("Не выбран файл шаблона!")  );
        return;
    }

    // запуск программы редактирования шаблона

    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = GetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;

    programm_full_name = QDir::cleanPath (programm_full_name);
    programm_full_name = QString ("\"") + QDir::toNativeSeparators (programm_full_name) + QString ("\"");
    QStringList arguments;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD;

    filename = QDir::cleanPath (filename);
    //filename.replace (" ", "%20");
    filename = QString ("\"") + QDir::toNativeSeparators (filename) + QString ("\"");
    arguments << filename;

    QProcess template_edit_process;
    bool template_editor_start_result;

    template_editor_start_result = template_edit_process.startDetached (programm_full_name, arguments);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования шаблона отчёта") +
//                                         QString ("\n") + filename +
                                           QString ("\n") + programm_full_name +
                                           QString ("\n") + template_edit_process.errorString ();
//                                         QString ("\n") + template_edit_process.errorString () +
//                                         QString ("\n") + command_line;

        QMessageBox :: critical (0, title, text);
    }

#ifdef __DELETED_FRAGMENT__
    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = GetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;
    QString programm_options = QString (TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON) + QString (" ") + QString (TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD );

    QProcess template_edit_process;
    QString  command_line = programm_full_name + QString (" ") + programm_options + QString (" ") + filename;
//  qDebug() << "Starting process:";
//  qDebug() << "    Command line is " << command_line;;
    bool template_editor_start_result;
    template_editor_start_result = template_edit_process.startDetached (command_line);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования "
                                           "шаблона отчёта\n") + filename + QString ("\n") +
                                           template_edit_process.errorString ();

        QMessageBox :: critical (0, title, text);
    }
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
void TDialog_ReportParamsFileFormat :: on_btnMSExcel_EditTags_clicked ()
{
    QString filename = ui->edtMSExcel->text ();

    if ((filename == "") || (filename == 0) || (filename == QString()))
    {
        QMessageBox :: warning     (this,
                                    QString::fromUtf8("Предупреждение")  ,
                                    QString::fromUtf8("Не выбран файл шаблона!")  );
        return;
    }

    // запуск программы редактирования шаблона

    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = GetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;

    programm_full_name = QDir::cleanPath (programm_full_name);
    programm_full_name = QString ("\"") + QDir::toNativeSeparators (programm_full_name) + QString ("\"");
    QStringList arguments;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL;

    filename = QDir::cleanPath (filename);
    //filename.replace (" ", "%20");
    filename = QString ("\"") + QDir::toNativeSeparators (filename) + QString ("\"");
    arguments << filename;

    QProcess template_edit_process;
    bool template_editor_start_result;

    template_editor_start_result = template_edit_process.startDetached (programm_full_name, arguments);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования шаблона отчёта") +
//                                         QString ("\n") + filename +
                                           QString ("\n") + programm_full_name +
                                           QString ("\n") + template_edit_process.errorString ();
//                                         QString ("\n") + template_edit_process.errorString () +
//                                         QString ("\n") + command_line;

        QMessageBox :: critical (0, title, text);
    }

#ifdef __DELETED_FRAGMENT__
    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = GetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;
    QString programm_options = QString (TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON) + QString (" ") + QString (TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL);

    QProcess template_edit_process;
    QString  command_line = programm_full_name + QString (" ") + programm_options + QString (" ") + filename;
//  qDebug() << "Starting process:";
//  qDebug() << "    Command line is " << command_line;;
    bool template_editor_start_result;
    template_editor_start_result = template_edit_process.startDetached (command_line);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования "
                                           "шаблона отчёта\n") + filename + QString ("\n") +
                                           template_edit_process.errorString ();

        QMessageBox :: critical (0, title, text);
    }
#endif /*__DELETED_FRAGMENT__*/

}
/*------------------------------------------------------------------*/
/*
 * нхождение пути по которому расположена программа редактирования шаблона
 */
QString TDialog_ReportParamsFileFormat :: GetPathToTemplateEditProgramm ()
{
/*
    bool    find_result = false;
    QString dir_path    = ""   ;
    find_result = SearchDirectoryPath ("PLUGINS", dir_path);
    if (find_result)
    {
        return dir_path;
    }
    else
    {
        return QString (".");
    }
*/
    return GetPathToTemplateEditProgramm (QString ("PLUGINS"));
}
QString TDialog_ReportParamsFileFormat :: GetPathToTemplateEditProgramm (QString argFileName)
{
    bool    find_result = false;
    QString dir_path    = ""   ;
//  find_result = SearchDirectoryPath (argFileName, dir_path);
    QDir cur_dir;
    dir_path = cur_dir.absolutePath ();
    find_result = SearchFilePath (dir_path, argFileName, dir_path, true);
    if (find_result)
    {
        return dir_path;
    }
    else
    {
        return QString (".");
    }
}
/*------------------------------------------------------------------*/
bool TDialog_ReportParamsFileFormat :: SearchDirectoryPath (QString DirName, QString &Path)
{
    bool result = false;

    QDir dir;

    while (1)
    {
        // смотрим, есть ли в текущей директории
        // подкаталог с искомым именем
        QFileInfoList list = dir.entryInfoList ();
        for (int i=0; i<list.count(); i++)
        {
            QFileInfo fileinfo = list[i];
//          qDebug () << "File find: " << fileinfo.fileName();
            if (!fileinfo.isDir()) continue;
            if (fileinfo.fileName() == DirName)
            {
                // если искомый подкаталог есть, то
                // переходим возвращаем его полный
                // путь и результат поиска true
                dir.cd (DirName);
                Path = dir.absolutePath ();
                return true;
            }
        }
        // если в текущей директории нужный
        // подкаталог не найден, то делаем
        // переход на один уровень вверх
        // (если это невозможно - дошли до
        // корневого каталога, то результат
        // поиска "false")
        if (!dir.cdUp()) {Path = ""; return false;}
    }

    return result;
}

bool TDialog_ReportParamsFileFormat :: SearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch)
{
#ifdef __DELETED_FRAGMENT__
    bool result = false;

    QDir dir (StartDirAbsolutePath);

    while (1)
    {
        // смотрим, есть ли в текущей директории
        // подкаталог с искомым именем
        QFileInfoList list = dir.entryInfoList ();
        for (int i=0; i<list.count(); i++)
        {
            QFileInfo fileinfo = list[i];
//          qDebug () << "File find: " << fileinfo.fileName();
            if (!fileinfo.isDir())
            {
                if (fileinfo.fileName() == FileNameToFind)
                {
                    // если искомый подкаталог есть, то
                    // переходим возвращаем его полный
                    // путь и результат поиска true
//                  dir.cd (FileNameToFind);
                    Path = dir.absolutePath ();
                    return true;
                }
            }
            else if (fileinfo.fileName() == "." ) ;
            else if (fileinfo.fileName() == "..") ;
            else
            {
                bool result_in_subdir;
                result_in_subdir = SearchFilePath (fileinfo.absoluteFilePath(), fileinfo.fileName(), Path, false);
                if (result_in_subdir) return true;
            }
        }

        // если это был проход по вложенной папке (подкаталогу,
        // поддиректории), то на этом завершаем поиск
        if (!IsStartSearch) return false;

        // если в текущей директории нужный
        // подкаталог не найден, то делаем
        // переход на один уровень вверх
        // (если это невозможно - дошли до
        // корневого каталога, то результат
        // поиска "false")
        if (!dir.cdUp()) {Path = ""; return false;}
    }

    return result;
#endif /*__DELETED_FRAGMENT__*/

    Q_UNUSED (IsStartSearch);

    QDir dir (StartDirAbsolutePath);

    QDirIterator it (StartDirAbsolutePath, QStringList() << FileNameToFind, QDir::NoFilter, QDirIterator::Subdirectories);
    while (it.hasNext())
    {
        QFile f (it.next());
        QFileInfo file_info (f.fileName());
        Path = file_info.absolutePath ();
//      qDebug() << "File find: " << f.fileName () << ", Path = " << Path;
        return true;
    }

    {
        if (!dir.cdUp()) {Path = ""; return false;}
        bool result_in_subdir = SearchFilePath (dir.absolutePath(), FileNameToFind, Path, false);
        if (result_in_subdir) return true ;
        else                  return false;
    }
}

#ifdef __DELETED_FRAGMENT__
// Сама рекурсивная функция для поиска файлов и папок
bool FindFileAndDir (QString szDir)
{
    int qnFileCount = 0;
    QDir dir (szDir);
    foreach (QFileInfo fi, dir.entryInfoList())
    {
        QString szFileName = fi.absoluteFilePath ();
        if (fi.isDir ())
        {
            if ((fi.fileName () == ".") || (fi.fileName ()==".."))
                continue;

            FindFileAndDir (szFileName);
        }

        if (fi.isFile())
        {
            qnFileCount++;
        }
    }
//  qDebug ("Dir: %s, File count: %d", qPrintable (szDir), qnFileCount);

    return true;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
QString TDialog_ReportParamsFileFormat :: GetExtensionFromFileFormat ()
{
    QString extension = "";

    QString format_name = GetSelectedFormat ();
    QString template_filename = "";

    // расширение файла в зависимости от выбранного формата
    if (0);
    else if (format_name == QString ("Pdf"   )) extension = "pdf";
    else if (format_name == QString ("MSWord"))
    {
        template_filename = GetMSWordTemplateFile  ();
        QFileInfo fi (template_filename);
        QString ext = fi.suffix ();
        if (0);
        else if ((ext == QString("doc" )) || (ext == QString("dot" )))
            extension = "doc" ;
        else if ((ext == QString("docx")) || (ext == QString("dotx")))
            extension = "docx";
    }
    else if (format_name == QString ("MSExcel"))
    {
        template_filename = GetMSExcelTemplateFile  ();
        QFileInfo fi (template_filename);
        QString ext = fi.suffix ();
        if (0);
        else if ((ext == QString("xls" )) || (ext == QString("xlt" )))
            extension = "xls" ;
        else if ((ext == QString("xlsx")) || (ext == QString("xltx")))
            extension = "xlsx";
    }
    else extension = "pdf";

    return extension;
}
/*------------------------------------------------------------------*/

void TDialog_ReportParamsFileFormat::on_buttonBox_accepted()
{

}

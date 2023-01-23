#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtCore>
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>

#include <QStringList>
#include <QListWidgetItem>
#include <QClipboard>
#include "datamanager.h"

#define LOCAL_DEBUG_FLAG 0

#define TAB_COLUMNS_COUNT 2
#define TAB_COLUMN_TAG    1
#define TAB_COLUMN_NAME   0


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
MainWindow :: MainWindow (QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    this->setWindowTitle ("Разметка шаблонов отчётов");

    WasException = false;

    // Заполнение списка доступных тегов

    // Общий список
    ReportTemplateFileTags_Fill (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags, ReportTemplateFileTags);

    // Список тэгов общих параметров
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_Common (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_Common->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_Common, ReportTemplateFileTags);

    // Список тэгов трёхосного сжатия
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_Prs3 (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_Prs3->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_Prs3, ReportTemplateFileTags);

    // Список тэгов компрессионное сжатия
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_Cmprs (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_Cmprs->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_Cmprs, ReportTemplateFileTags);

    // Список тэгов одноплоскостного среза
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_Shear (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_Shear->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_Shear, ReportTemplateFileTags);

    // Список тэгов компр. сжатия мерзлых грунтов
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_FrozenCmprs (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_FrozenCmprs->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_FrozenCmprs, ReportTemplateFileTags);

    // Список тэгов графиков
    ReportTemplateFileTags_Clear (ReportTemplateFileTags);
    ReportTemplateFileTags_Add_Graphs (ReportTemplateFileTags);
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        QListWidgetItem* listItem1 = new QListWidgetItem (ReportTemplateFileTags[i].Description);

        listItem1->setData (Qt::UserRole, QVariant(ReportTemplateFileTags[i].Code));

        ui->lstTags_Graph->addItem (listItem1);
    }
    FillTableWidget (ui->tabTags_Graph, ReportTemplateFileTags);

    // Привязка: вставка тэга в шаблон по событию выбора тэга
    QObject :: connect (ui->lstTags            , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked            (QModelIndex)));
    QObject :: connect (ui->lstTags_Common     , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_Common     (QModelIndex)));
    QObject :: connect (ui->lstTags_Prs3       , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_Prs3       (QModelIndex)));
    QObject :: connect (ui->lstTags_Cmprs      , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_Cmprs      (QModelIndex)));
    QObject :: connect (ui->lstTags_Shear      , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_Shear      (QModelIndex)));
    QObject :: connect (ui->lstTags_FrozenCmprs, SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_FrozenCmprs(QModelIndex)));
    QObject :: connect (ui->lstTags_Graph      , SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked_Graph      (QModelIndex)));

    QObject :: connect (ui->tabTags            , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked             (int, int)));
    QObject :: connect (ui->tabTags_Common     , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_Common      (int, int)));
    QObject :: connect (ui->tabTags_Prs3       , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_Prs3        (int, int)));
    QObject :: connect (ui->tabTags_Cmprs      , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_Cmprs       (int, int)));
    QObject :: connect (ui->tabTags_Shear      , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_Shear       (int, int)));
    QObject :: connect (ui->tabTags_FrozenCmprs, SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_FrozenCmprs (int, int)));
    QObject :: connect (ui->tabTags_Graph      , SIGNAL (cellClicked(int /*row*/, int /*column**/)), this, SLOT (SlotOnTableClicked_Graph       (int, int)));

    // инициализация внутренних переменных
    pWindow = 0;
    pApp    = 0;

    pExcel = 0;
    pWorkBooks = 0;
    pBook = 0;

    pWord = 0;
    pDoc  = 0;

    TemplateFileName = "";

    SetFormatType (MainWindow::formatMSWord);
    SetFileSelectingEnabled  ();

    // установка окна приложения поверх всех
    this->setWindowFlags (Qt::WindowStaysOnTopHint);

    // По умолчанию устанавливаем просмотр в виде таблицы (показ тегов)
    ui->chkShowTags->setChecked (true);

    // По умолчанию устанавливаем автоматическую вставку выбираемых тегов в шаблон документа
    ui->chkAutoInsertTag->setChecked (true);

    // Скрываем старые, более неиспользуемые элементы интерфейса
    ui->lstTags            ->setVisible (false);
    ui->lstTags_Common     ->setVisible (false);
    ui->lstTags_Prs3       ->setVisible (false);
    ui->lstTags_Cmprs      ->setVisible (false);
    ui->lstTags_Shear      ->setVisible (false);
    ui->lstTags_FrozenCmprs->setVisible (false);
    ui->lstTags_Graph      ->setVisible (false);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
MainWindow :: ~MainWindow ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: SetFileSelectingEnabled  () {ui->actOpen->setEnabled (true );}
void MainWindow :: SetFileSelectingDisabled () {ui->actOpen->setEnabled (false);}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actExit_triggered ()
{
    exit (0);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actOpen_triggered ()
{
    // Выбор файла, содержащего данные эксперимента

    /* Пример работы с QFileDialog, позволяющий отслеживать выбранный тип, взят из                                   */
    /* https://coredump.su/questions/3175128/how-do-i-find-out-which-suffix-user-has-chosen-when-using-a-qfiledialog */

    #define TXT_FILES    "Text files (*.txt)"
    #define WORD_FILES   "Word files (*.docx *.doc)"
    #define EXCEL_FILES  "Excel files (*.xlsx *.xls)"

    #define ANY_FILES    "Any files (*)"

    QString selected_filter;

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath ();
    QSettings settings (QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ReportTemplateFilePath"))
    {
        default_path_to_find_file = settings.value ("ReportTemplateFilePath").toString ();
    }

    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл шаблона отчёта"),
                           default_path_to_find_file,
                           EXCEL_FILES  ";;"
                           WORD_FILES   ";;"
                           TXT_FILES    ";;"
                           ANY_FILES       ,
                           &selected_filter
                       );

    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("ReportTemplateFilePath", default_path_to_find_file);

        CloseCurrentTemplate ();
        SetFormatType (formatStub);
    }
    else return;

filename = QDir::cleanPath (filename);
filename = QString ("\"") + QDir::toNativeSeparators (filename) + QString ("\"");

    if (0);
    else if (selected_filter == EXCEL_FILES)
    {
/*
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(EXCEL_FILES));
*/
        SetTemplateFileName (filename);
        SetFormatType (formatMSExcel);
        OpenTemplateFile ();
    }
    else if (selected_filter == WORD_FILES)
    {
/*
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(WORD_FILES));
*/
        SetTemplateFileName (filename);
        SetFormatType (formatMSWord );
        OpenTemplateFile ();
    }
    else if (selected_filter == TXT_FILES)
    {
/*
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(TXT_FILES));
*/
    }
    else
    {
/*
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(ANY_FILES));
*/
        return;
    }

    return;
}


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actSave_triggered ()
{
/**********************************************************************/
/*                                                                    */
/* !!!ATT!!! Функция не доработана!                                   */
/*           Нет универсальности по форматам (MSWord, MSExcel и т.д.) */
/*                                                                    */
/**********************************************************************/

    QString default_path_to_save_file;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentResultFilePath"))
    {
        default_path_to_save_file = settings.value("ExperimentResultFilePath").toString();
    }

    QString qfilename = QFileDialog :: getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл #1 для сохранения отладочных данных"),
//                         QDir::currentPath (),
                           default_path_to_save_file,
                           "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                       );
    if ((qfilename == "") || (qfilename == 0) || (qfilename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!qfilename.isEmpty ())
    {
        QFileInfo file_info (qfilename);
        default_path_to_save_file = file_info.absolutePath ();
        settings.setValue ("ExperimentResultFilePath", default_path_to_save_file);
    }
    else return;

    char filename [1024];
    FILE *fp;

    strcpy (filename, qfilename.toLocal8Bit().constData());

    fp = fopen (filename, "wt");
    if (fp != NULL)
    {
        fclose (fp);
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);

#ifdef __DELETED_FRAGMENT__
    QListWidgetItem *p_sel_item = ui->lstTags->item (Index.row());

    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    tag_text = QString (" ") + tag_text + QString (" ");

    if (0);
    else if (FormatType == formatMSExcel)
    {
        if (pExcel)
        {
            QClipboard *clip = QApplication :: clipboard ();

            // считывание текущего значения выбранной ячейки
            QAxObject *p_active_cell = pExcel->querySubObject ("ActiveCell");

            QString full_text; // The initial string.
            full_text = p_active_cell->property ("Value").toString ();

            // анализ, пуста ли текущая ячейка и, в зависимости от этого
            // формирование нового значения ячейки
            QString text_for_check; // The initial string.
            text_for_check = full_text;
            text_for_check.remove (" ");                      // удаление пробелов
            text_for_check.remove ("\t");                     // удаление табуляций
            text_for_check.remove ("\r");                     // удаление символов перевода строки и т.п.
            text_for_check.remove ("\n");                     // удаление символов перевода строки и т.п.
            if (text_for_check == "") full_text = tag_text;
            else                      full_text = full_text + QString (" ") + tag_text;

            // вставка нового значения в ячейку
            clip->setText (full_text);
            QAxObject *pactivesheet = pExcel->querySubObject ("ActiveSheet");
            pactivesheet->dynamicCall ("Paste()");
        }
    }
    else if (FormatType == formatMSWord)
    {
        if (pWord)
        {
            QAxObject *pwordselection = pWord->querySubObject ("Selection");
            QAxObject *pfind          = pwordselection->querySubObject ("Find");

            QClipboard *clip = QApplication :: clipboard ();
            clip->setText (tag_text);
            pwordselection->dynamicCall ("Paste()");

            if (!pfind) return;
        }
    }
    else
    {
        return;
    }

    return;
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_Common (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_Common->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_Prs3 (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_Prs3->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_Cmprs (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_Cmprs->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_Shear (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_Shear->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_FrozenCmprs (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_FrozenCmprs->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked_Graph (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags_Graph->item (Index.row());
    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
    return TagsClicked (tag_text);
}
/*------------------------------------------------------------------*/
void MainWindow :: TagsClicked (QString TagText)
{
    QString tag_text = TagText;
    tag_text = QString (" ") + tag_text + QString (" ");

    if (0);
    else if (FormatType == formatMSExcel)
    {
        if (pExcel)
        {
            QClipboard *clip = QApplication :: clipboard ();

            // считывание текущего значения выбранной ячейки
            QAxObject *p_active_cell = pExcel->querySubObject ("ActiveCell");

            QString full_text; // The initial string.
            full_text = p_active_cell->property ("Value").toString ();

            // анализ, пуста ли текущая ячейка и, в зависимости от этого
            // формирование нового значения ячейки
            QString text_for_check; // The initial string.
            text_for_check = full_text;
            text_for_check.remove (" ");                      // удаление пробелов
            text_for_check.remove ("\t");                     // удаление табуляций
            text_for_check.remove ("\r");                     // удаление символов перевода строки и т.п.
            text_for_check.remove ("\n");                     // удаление символов перевода строки и т.п.
            if (text_for_check == "") full_text = tag_text;
            else                      full_text = full_text + QString (" ") + tag_text;

            // вставка нового значения в ячейку
            clip->setText (full_text);
            QAxObject *pactivesheet = pExcel->querySubObject ("ActiveSheet");
            pactivesheet->dynamicCall ("Paste()");
        }
    }
    else if (FormatType == formatMSWord)
    {
        if (pWord)
        {
            QAxObject *pwordselection = pWord->querySubObject ("Selection");
            QAxObject *pfind          = pwordselection->querySubObject ("Find");

            QClipboard *clip = QApplication :: clipboard ();
            clip->setText (tag_text);
            pwordselection->dynamicCall ("Paste()");

            if (!pfind) return;
        }
    }
    else
    {
        return;
    }

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: SetTemplateFileName (QString FileName)
{
    qDebug () << FileName;

    TemplateFileName = FileName;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool MainWindow :: OpenTemplateFile ()
{
    bool open_result = false;

    if (0);
    else if (FormatType == formatMSExcel) open_result = OpenTemplateFile_MSExcel ();
    else if (FormatType == formatMSWord ) open_result = OpenTemplateFile_MSWord  ();

    if (!open_result) return false;

    return true;
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnException ()
{
    WasException = true ;
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnException (int code, QString src, QString desc, QString help)
{
    Q_UNUSED (code);

    WasException = true ;

    {
        QString title = QString::fromUtf8 ("Ошибка");
        QString text  = src + "\n" + desc + "\n" + help;
        QMessageBox :: information (0, title, text);
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool MainWindow :: OpenTemplateFile_MSExcel ()
{
    if (TemplateFileName.at(0) == '\"') TemplateFileName.remove (0, 1);
    int n = TemplateFileName.size () - 1;
    if (TemplateFileName.at(n) == '\"') TemplateFileName.chop (1);

    pExcel = new QAxObject ("Excel.Application");
    if (!pExcel) return false;
    QObject :: connect (pExcel, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (LOCAL_DEBUG_FLAG)
    {
        QString title = QString::fromUtf8 ("OpenTemplateFile_MSExcel");
        QString text  = TemplateFileName;
        QMessageBox :: information (0, title, text);
    }
    pExcel->setProperty("Visible", true); //  Отображаем на экране
    if (WasException) return false;

    pWorkBooks = pExcel->querySubObject ("Workbooks");
    if (!pWorkBooks) return false;
    QObject :: connect (pWorkBooks, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (WasException) return false;

    pBook = pWorkBooks->querySubObject ("Open(const QString&)", TemplateFileName);
    if (!pBook) return false;
    QObject :: connect (pBook, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    // попытка сделать окно активным и развёрнутым на весь экран
//  pExcel->dynamicCall ("Activate()");
    pBook ->dynamicCall ("Activate()");
    if (WasException) return false;

    pWindow = pExcel->querySubObject ("Windows(const QVariant)", QVariant(1));
    if (!pWindow) return false;
    QObject :: connect (pWindow, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (WasException) return false;

    pApp    = pWindow->querySubObject ("Application");
    if (!pApp) return false;
    QObject :: connect (pApp, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (WasException) return false;

    pApp->setProperty ("WindowState", QVariant(1) /*wdWindowStateMaximize*/);
    pApp->setProperty ("WindowState", QVariant(2) /*wdWindowStateMaximize*/);
    pApp->setProperty ("WindowState", QVariant(1) /*wdWindowStateMaximize*/);
    if (WasException) return false;

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool MainWindow :: OpenTemplateFile_MSWord ()
{
    pWord = new QAxObject ("Word.Application");
    if (!pWord) return false;
    QObject :: connect (pWord, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (LOCAL_DEBUG_FLAG)
    {
        QString title = QString::fromUtf8 ("OpenTemplateFile_MSWord");
        QString text  = TemplateFileName;
        QMessageBox :: information (0, title, text);
    }
    if (WasException) return false;
    pWord->setProperty("Visible", true); //  Отображаем на экране

    pDoc  = pWord->querySubObject ("Documents");
    if (!pDoc        ) return false;
    QObject :: connect (pDoc, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    pDoc->dynamicCall ("Open(QVariant)", TemplateFileName);

    if (WasException) return false;

    // попытка сделать окно активным и развёрнутым на весь экран
    pWord->dynamicCall ("Activate()");
//  pDoc ->dynamicCall ("Activate()");
    if (WasException) return false;

    pWindow = pWord->querySubObject ("Windows(const QVariant)", QVariant(1));
    if (!pWindow) return false;
    QObject :: connect (pWindow, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (WasException) return false;
    pApp    = pWindow->querySubObject ("Application");
    if (!pApp) return false;
    QObject :: connect (pApp, SIGNAL(exception(int,QString,QString,QString)), this, SLOT (SlotOnException (int,QString,QString,QString)));
    if (WasException) return false;
    pApp->setProperty ("WindowState", QVariant(1) /*wdWindowStateMaximize*/);
    pApp->setProperty ("WindowState", QVariant(2) /*wdWindowStateMaximize*/);
    pApp->setProperty ("WindowState", QVariant(1) /*wdWindowStateMaximize*/);
    if (WasException) return false;

    return true;
}
/*------------------------------------------------------------------*/
void MainWindow :: CloseCurrentTemplate ()
{
    if (0);
    else if (FormatType == formatMSExcel)
    {
        // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
        //           чтобы не уничтожить корневые элементы раньше зависимых от них
        //           и, тем самым, не вызвать ошибку при удалении зависимых
        if (pApp      ) {delete pApp      ; pApp       = 0;}
        if (pWindow   ) {delete pWindow   ; pWindow    = 0;}
        if (pBook     ) {delete pBook     ; pBook      = 0;}
//      if (pWorkBooks) {delete pWorkBooks; pWorkBooks = 0;}
        if (pWorkBooks)
        {
            pWorkBooks->dynamicCall ("Quit()");
            delete pWorkBooks;
            pWorkBooks = 0;
        }
        if (pExcel)
        {
//          pExcel->querySubObject ("ActiveDocument")->dynamicCall("Close()");
            pExcel->dynamicCall ("Quit()");
            delete pExcel;
            pExcel = 0;
        }
    }
    else if (FormatType == formatMSWord )
    {
        // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
        //           чтобы не уничтожить корневые элементы раньше зависимых от них
        //           и, тем самым, не вызвать ошибку при удалении зависимых
        if (pApp      ) {delete pApp      ; pApp       = 0;}
        if (pWindow   ) {delete pWindow   ; pWindow    = 0;}
        if (pDoc      ) {delete pDoc      ; pDoc       = 0;}
        if (pWord)
        {
            pWord->querySubObject ("ActiveDocument")->dynamicCall("Close()");
            pWord->dynamicCall ("Quit()");
            delete pWord;
            pWord = 0;
        }
    }

    return;
}
/*------------------------------------------------------------------*/
void MainWindow :: FillTableWidget (QTableWidget *a_pTable, QVector <TReportTemplateFileTag> a_ReportTemplateFileTags)
{
    QTableWidget *p_table = a_pTable;
    int col_idx = -1;
    const int col_count = TAB_COLUMNS_COUNT;

    {
        /* -- формирование заголовков таблицы -- */
        p_table->setColumnCount (col_count);
        QString val;
        QTableWidgetItem *p_items [col_count];
/*
        // заполнение столбца "Номер строки"
        col_idx = 0;
        p_items[col_idx] = new QTableWidgetItem (QString("№"));
        p_table->setHorizontalHeaderItem (col_idx, p_items[col_idx]); */

        // заполнение столбца "Тег параметра"
        col_idx = TAB_COLUMN_TAG;
        p_items[col_idx] = new QTableWidgetItem (QString("Тег параметра"));
        p_table->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение столбца "Параметр"
        col_idx = TAB_COLUMN_NAME;
        p_items[col_idx] = new QTableWidgetItem (QString("Параметр"));
        p_table->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }
    for (int i=0; i<ReportTemplateFileTags.count(); i++)
    {
        /* -- заполнение tableWidget-а подготовленными данными -- */
        QString val;
        QTableWidgetItem *p_items [col_count];

        // добавляем строчку
        p_table->insertRow (i);
/*
        // заполнение столбца "Номер строки"
        val = QString::number (i+1);
        col_idx = 0;
        p_items[col_idx] = new QTableWidgetItem (val);
        p_table->setItem (i, col_idx, p_items[col_idx]); */

        // заполнение столбца "Тег параметра"
        val = a_ReportTemplateFileTags[i].Code;
        col_idx = TAB_COLUMN_TAG;
        p_items[col_idx] = new QTableWidgetItem (val);
        p_table->setItem (i, col_idx, p_items[col_idx]);

        // заполнение столбца "Параметр"
        val = a_ReportTemplateFileTags[i].Description;
        col_idx = TAB_COLUMN_NAME;
        p_items[col_idx] = new QTableWidgetItem (val);
        p_table->setItem (i, col_idx, p_items[col_idx]);

        // закрашивание строк-разделителей (они отличаются отсутствием тега)
        if (a_ReportTemplateFileTags[i].Code == "")
        {
            p_table->item(i, 0)->setBackgroundColor (Qt::green);
            p_table->item(i, 1)->setBackgroundColor (Qt::green);
        }
    }

    p_table->resizeColumnsToContents ();
    p_table->horizontalHeader()->setStretchLastSection (true);
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnTableClicked (int row, int column)
{
    OnTableClicked (ui->tabTags, row, column);
}
void MainWindow :: SlotOnTableClicked_Common (int row, int column)
{
    OnTableClicked (ui->tabTags_Common, row, column);
}
void MainWindow :: SlotOnTableClicked_Prs3 (int row, int column)
{
    OnTableClicked (ui->tabTags_Prs3, row, column);
}
void MainWindow :: SlotOnTableClicked_Cmprs (int row, int column)
{
    OnTableClicked (ui->tabTags_Cmprs, row, column);
}
void MainWindow :: SlotOnTableClicked_Shear (int row, int column)
{
    OnTableClicked (ui->tabTags_Shear, row, column);
}
void MainWindow :: SlotOnTableClicked_FrozenCmprs (int row, int column)
{
    OnTableClicked (ui->tabTags_FrozenCmprs, row, column);
}
void MainWindow :: SlotOnTableClicked_Graph (int row, int column)
{
    OnTableClicked (ui->tabTags_Graph, row, column);
}
/*------------------------------------------------------------------*/
void MainWindow :: OnTableClicked  (QTableWidget *a_pTable, int row, int column)
{
    QTableWidget *p_table = a_pTable;

    if (row    <  0) return;
    if (column <  0) return;
    if (row    >= p_table->rowCount   ()) return;
    if (column >= p_table->columnCount()) return;

    if (ui->chkAutoInsertTag->isChecked ())
    {
        QString tag_text = "";
        tag_text = p_table->item(row, TAB_COLUMN_TAG)->data (Qt::DisplayRole).toString ();
        return TagsClicked (tag_text);
    }
}
/*------------------------------------------------------------------*/
void MainWindow :: ShowTagsInTab   (QTableWidget *a_pTable, bool a_ShowFlag)
{
    QTableWidget *p_table = a_pTable;
    if (TAB_COLUMN_TAG >= p_table->columnCount()) return;
    if (!a_ShowFlag) p_table->hideColumn (TAB_COLUMN_TAG);
    else             p_table->showColumn (TAB_COLUMN_TAG);
}
/*------------------------------------------------------------------*/
void MainWindow :: on_chkShowTags_clicked ()
{
    ShowTagsInTab (ui->tabTags            , ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_Common     , ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_Prs3       , ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_Cmprs      , ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_Shear      , ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_FrozenCmprs, ui->chkShowTags->isChecked());
    ShowTagsInTab (ui->tabTags_Graph      , ui->chkShowTags->isChecked());
}
/*------------------------------------------------------------------*/

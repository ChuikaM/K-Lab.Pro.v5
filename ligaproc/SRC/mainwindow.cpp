#include <QtWidgets>
#include <QDialog>
#include <QMessageBox>
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "dbdialogobjects.h"
#include "dlgsettings.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

/*------------------------------------------------------------------*/
/*                           constructor                            */
/*------------------------------------------------------------------*/
MainWindow :: MainWindow (QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // сокрытие отладочных элементов
    ui->lblTest1->setVisible (false);
//  qDebug() << QSqlDatabase::drivers();

    this->setWindowTitle (tr("Лабораторное определение характеристик прочности и деформируемости"));

//  ui->lblTest->setText ("QCoreApp appDir = " + QCoreApplication::applicationDirPath() + "\n" + "QDir currPath = " + QDir::currentPath());

    // первоначально сбрасываем переменную для доступа к Plugin ProbaSelect
    pProbaSelectPlugin = 0;
    // первоначально сбрасываем run-time загрузчик Plugin
    pPluginLoader      = 0;

    pMainTreeView = 0;
    pMainTwoPanels = 0;

    // отображение сообщения в статусной строке
    pStatusLabel = new QLabel (this);
    this->statusBar ()->addPermanentWidget (pStatusLabel);

    // попытка подключения Plugin
    bool    plugin_find_result = false;
    QString plugin_file_name   = ""   ;



//    plugin_find_result = SearchDirectoryPath ("PLUGINS", plugin_file_name);   // !SOURCE
    plugin_find_result = SearchDirectoryPath (".", plugin_file_name);          // !EDIT
//    QFileInfo fileinfo = list[i];

//    if (!fileinfo.isDir()) continue;
//    if (fileinfo.fileName() == DirName)
//    {
//        // если искомый подкаталог есть, то
//        // переходим возвращаем его полный
//        // путь и результат поиска true
//        dir.cd (DirName);
//        Path = dir.absolutePath ();
//        return true;
//    }


    if (plugin_find_result)
    {
        plugin_file_name = QDir(plugin_file_name).filePath(DEFAULT_DATAMANAGER_PLUGIN_NAME);
//        plugin_file_name = plugin_file_name + DEFAULT_DATAMANAGER_PLUGIN_NAME;
//      QMessageBox::information (this, "Found plugin file:", plugin_file_name);
        plugin_find_result = PluginLoadByFileName (plugin_file_name);
    }
    if (!plugin_find_result)
    {
        QMessageBox msg_box;
        msg_box.setIcon (QMessageBox::Warning);
        msg_box.setText (QString("Не удалось найти/загрузить библиотеку") + plugin_file_name);
        msg_box.setInformativeText ("Желаете ли найти её самостоятельно?");
        msg_box.setStandardButtons (QMessageBox::Open | QMessageBox::Cancel);
        msg_box.setDefaultButton   (QMessageBox::Open);
        int ret = msg_box.exec ();
        if (ret == QMessageBox::Open)
        {
            QFileInfo fileInfo(plugin_file_name);
            on_actionConnect_triggered (fileInfo.fileName());
        }
    }

    // попытка открытия базы данных
    if (plugin_find_result)
    {
    bool    database_find_result = false;
    QString database_file_name   = ""   ;
    database_find_result = SearchDirectoryPath ("DATABASE", database_file_name);
    if (database_find_result)
    {
        database_file_name = database_file_name + DEFAULT_DATABASE_NAME;
//      QMessageBox::information (this, "Found plugin file:", plugin_file_name);
        // открытие файла с БД
        pProbaSelectPlugin->SetDBFileName (database_file_name);
        plugin_find_result = pProbaSelectPlugin->ConnectDB ();

    }
    // путь к файловому архиву устанавливаем таким же, как и путь к файлу базы данных
//  pProbaSelectPlugin->SetFileArchieveDirPath (pProbaSelectPlugin->GetDBDirPath ());

    if (!database_find_result)
    {
        QMessageBox msg_box;
        msg_box.setIcon (QMessageBox::Warning);
        msg_box.setText ("Не удалось найти/открыть базу данных " + database_file_name);
        msg_box.setInformativeText ("Желаете ли найти её самостоятельно?");
        msg_box.setStandardButtons (QMessageBox::Open | QMessageBox::Cancel);
        msg_box.setDefaultButton   (QMessageBox::Open);
        int ret = msg_box.exec ();
        if (ret == QMessageBox::Open)
        {
            on_actionDB_Open_triggered ();
        }
    }
    } // end if plugin loaded

    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();

    ShowStatus ();
/*
    // добавлению логотипа в QToolBar
    pToolBarWidget = new ToolBarWidget (this);
    pToolBarWidget->setSizePolicy (QSizePolicy::Expanding, QSizePolicy::Preferred);
    ui->mainToolBar->addWidget (pToolBarWidget);

    QObject :: connect (pToolBarWidget, SIGNAL(SignalLogoButtonPressed ()), this, SLOT(SlotOpenAuthorSite ()));
*/
}
/*------------------------------------------------------------------*/
/*                            destructor                            */
/*------------------------------------------------------------------*/
MainWindow::~MainWindow()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*                      Подключение к Plugin                        */
/*------------------------------------------------------------------*/
void MainWindow :: on_actionConnect_triggered(QString fileName)
{
    // проверяем, не был ли уже загружен Plugin
    if (pPluginLoader != 0) pPluginLoader->unload ();
    pPluginLoader = 0;

    QString msg = "Выберите файл: " + fileName;
    // Выбор файла plugin-библиотеки
    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           msg,
                           QDir::currentPath (),
                           "DLL (*.dll);;All files (*.*)"
                       );

    PluginLoadByFileName (filename);
    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();
}
/*------------------------------------------------------------------*/
/*                подключение Plugin по имени файла                 */
/*------------------------------------------------------------------*/
bool MainWindow :: PluginLoadByFileName (QString FileName)
{
    if ((FileName == "") || (FileName == 0) || (FileName == QString())) return false;

    // run-time загрузка Plugin
    pPluginLoader = new QPluginLoader (FileName);

    // проверка загрузки Plugin
    QObject *plugin = pPluginLoader->instance();
    if (plugin)
    {
        pProbaSelectPlugin = qobject_cast <DataManagerPluginInterface *> (plugin);

        // подключение обработчика событий, связанных с базою данных
//      TDBSignals *p_object = pProbaSelectPlugin->GetDBSignals ();
        TBaseSignals *p_object = pProbaSelectPlugin->GetBaseSignals ();

        QObject :: connect (p_object, SIGNAL (SignalDataOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
        QObject :: connect (p_object, SIGNAL (SignalDataClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
/*
        QWidget *p_widget_filter = pProbaSelectPlugin->MakeWidgetTreeFilter (this);
        ui->verticalLayout->addWidget (p_widget_filter);
        QWidget *p_widget_tree_view = pProbaSelectPlugin->MakeWidgetTreeView (this);
        ui->verticalLayout->addWidget (p_widget_tree_view);
*/
/*
        QWidget *p_widget_tree_buttons = pProbaSelectPlugin->MakeWidgetTreeButtons (this, p_widget_tree_view);
        ui->verticalLayout->addWidget (p_widget_tree_buttons);
        pProbaSelectPlugin->WidgetTreeButtonsSetHorizontal (p_widget_tree_buttons);
        pProbaSelectPlugin->WidgetTreeButtonsSetType01     (p_widget_tree_buttons);
*/
/*
        pMainTreeView = p_widget_tree_view;
        pProbaSelectPlugin->SetCommonParentWidget (this);
*/
        QWidget *p_widget_two_panels = pProbaSelectPlugin->MakeWidgetTwoPanels (this);
        ui->verticalLayout->addWidget (p_widget_two_panels);

//      QObject :: connect (p_object, SIGNAL (SignalItemSelected()) , this, SLOT (SlotOnMainTreeSelectChanged ()));
//      QObject :: connect (p_object, SIGNAL (SignalItemSelectedObrazec     (const TDBTableRecordObrazec  &)) , this, SLOT (SlotOnObrazecSelected (const TDBTableRecordObrazec   &)));
//      QObject :: connect (p_object, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec  &)) , this, SLOT (SlotOnObrazecSelected (const TDBTableRecordObrazec   &)));
        QObject :: connect (p_object, SIGNAL (SignalObrazecSelectedByButton (const TBaseRecordObrazec     &)) , this, SLOT (SlotOnObrazecSelected (const TBaseRecordObrazec      &)));

        // разрешение обработки данных эксперимента
        pProbaSelectPlugin->SetProcessingEnabled (true );
//      pProbaSelectPlugin->SetProcessingEnabled (false);
//      pProbaSelectPlugin->SetInstallParams (ProgrammActivationParams);
        pProbaSelectPlugin->ObrazecSelectButton_SetVisible (p_widget_two_panels, false);
//      pProbaSelectPlugin->ObrazecSelectButton_SetVisible (p_widget_two_panels, true );


        // установка пути к директории с документацией на Plugin
        QFileInfo plugin_info (FileName);
        QString doc_path = plugin_info.absolutePath ();
        if      (doc_path.endsWith ("/" )) doc_path = doc_path + "DOC";
        else if (doc_path.endsWith ("\\")) doc_path = doc_path + "DOC";
        else                               doc_path = doc_path + "/DOC";
        QDir plugin_doc_dir = QDir (doc_path);
        pProbaSelectPlugin->SetPluginDocDirectory (plugin_doc_dir);

        return true;
    }
    else
    {
        return false;
    }
}
/*------------------------------------------------------------------*/
/*                        Отключение Plugin                         */
/*------------------------------------------------------------------*/
void MainWindow :: on_actionDisconnect_triggered()
{
    // проверяем, был ли уже загружен Plugin
    if (pPluginLoader != 0)
    {
        // отключение от базы данных (закрытие БД)
        on_actionDB_Close_triggered ();

        // отключение обработчика событий, связанных с базою данных
//      TDBSignals *p_object = pProbaSelectPlugin->GetDBSignals ();
        TBaseSignals *p_object = pProbaSelectPlugin->GetBaseSignals ();
        QObject :: disconnect (p_object, SIGNAL (SignalDataOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
        QObject :: disconnect (p_object, SIGNAL (SignalDataClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));

        pPluginLoader->unload ();
    }
    pPluginLoader = 0;

    pProbaSelectPlugin = 0;

    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();

    return;
}
/*------------------------------------------------------------------*/
/*                   вызов метода About из Plugin                   */
/*------------------------------------------------------------------*/
void MainWindow::on_actionAbout_triggered()
{
    // проверка, что Plugin загружен
    if (!pProbaSelectPlugin) return;

    QString text_about;

    // использование Plugin
    text_about = pProbaSelectPlugin->About ();

    // выдача сообщения пользователю
    QMessageBox msgBox;
    msgBox.setText (text_about);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Information);
    msgBox.setDefaultButton   (QMessageBox::Close);
    msgBox.exec(); // собственно выдача сообщения пользователю
}
/*------------------------------------------------------------------*/
/* отслеживание доступности пунктов меню в зависимости от того,     */
/* включен ли Plugin                                                */
/*------------------------------------------------------------------*/
void MainWindow :: CheckMenuItemsEnable ()
{
    ui->actionExit->setEnabled  (true);

    // если Plugin включен (загружен), то пункты меню, использующие
    // Plugin - доступны. Также доступен пункт "Отключить Plugin"
    // Пункт меню "Подключить Plugin" - недоступен
    if (pProbaSelectPlugin != 0)
    {
        ui->actionConnect   ->setDisabled (true);
        ui->actionDisconnect->setEnabled  (true);

        ui->actionAbout     ->setEnabled  (true);

        ui->actionDB_Open_Dialog->setEnabled  (true);
        ui->actionDB_Open       ->setEnabled  (true);

        // включение/отключение доступности пунктов меню
        // зависящих от того, открыта ли база данных
        if (pProbaSelectPlugin->IsConnectedDB ())
        {
            ui->actionDB_Open_Dialog->setEnabled  (true );
            ui->actionDB_Open       ->setEnabled  (true );
            ui->actionDB_Close      ->setEnabled  (true );
            ui->actionDB_Create     ->setEnabled  (false);
            ui->actionSettings      ->setEnabled  (true );

            ui->actionDBStructureUpdate  ->setEnabled  (true );
            ui->actionDBBackupMake       ->setEnabled  (true );
            ui->actionDBCompareWithOther ->setEnabled  (true );
            ui->actionDBRestoreFromBackup->setEnabled  (true );
        }
        else
        {
            ui->actionDB_Open_Dialog->setEnabled  (true );
            ui->actionDB_Open       ->setEnabled  (true );
            ui->actionDB_Close      ->setEnabled  (false);
            ui->actionDB_Create     ->setEnabled  (true );
            ui->actionSettings      ->setEnabled  (false);

            ui->actionDBStructureUpdate  ->setEnabled  (false);
            ui->actionDBBackupMake       ->setEnabled  (false);
            ui->actionDBCompareWithOther ->setEnabled  (false);
            ui->actionDBRestoreFromBackup->setEnabled  (false);
        }
    }
    // если же Plugin не загружен, то наоборот - пункт загрузки
    // доступен, а остальные - нет
    else
    {
        ui->actionConnect   ->setEnabled  (true);
        ui->actionDisconnect->setDisabled (true);

        ui->actionAbout     ->setDisabled (true);

        ui->actionDB_Open_Dialog->setEnabled  (false);
        ui->actionDB_Open       ->setEnabled  (false);
        ui->actionDB_Close      ->setEnabled  (false);
        ui->actionDB_Create     ->setEnabled  (false);
        ui->actionSettings      ->setEnabled  (false);

        ui->actionDBStructureUpdate  ->setEnabled  (false);
        ui->actionDBBackupMake       ->setEnabled  (false);
        ui->actionDBCompareWithOther ->setEnabled  (false);
        ui->actionDBRestoreFromBackup->setEnabled  (false);
    }
}
/*------------------------------------------------------------------*/
/* Открытие базы данных                                             */
/*------------------------------------------------------------------*/
void MainWindow :: on_actionDB_Open_triggered()
{   /*
VAR: */
    int res;
    QString filename;
BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    // проверяем, если соединение с БД уже установлено, то сообщение об
    // этом и запрос пользователю, нужно ли закрыть текущую базу данных
    // и открыть новую, либо же оставить всё как есть
    if (pProbaSelectPlugin->IsConnectedDB ())
    {
        /* запрос пользователю: закрыть текущую БД и продолжить открытие новой или оставить всё как есть */
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nСейчас открыта БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - Закрыть её и открыть другую БД\nCancel - оставить открытой текущую БД");
        msgBox.setInformativeText ("Закрыть её и открыть другую БД?");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Ok);
        res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) goto END;
        pProbaSelectPlugin->DisconnectDB ();
    }

    /* выбор файла открываемой базы данных */
    {
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("DataBaseFilePath"))
    {
        default_path_to_find_file = settings.value("DataBaseFilePath").toString();
    }

    filename = QFileDialog :: getOpenFileName (this, tr("Open Database File"),
//                                             QDir::currentPath(),
                                               default_path_to_find_file,
                                               tr("sqlite Files (*.sqlite2 *.sqlite3)"));
    if (filename.isEmpty()) goto END;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    QFileInfo file_info (filename);
    default_path_to_find_file = file_info.absolutePath ();
    settings.setValue ("DataBaseFilePath", default_path_to_find_file);
    } /* конец блока выбора файла */

    /* открытие файла с БД */
    pProbaSelectPlugin->SetDBFileName (filename);
    res = pProbaSelectPlugin->ConnectDB ();
    if (!res)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Ошибка!\nНе удалось открыть файл БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        msgBox.setText (wrn);
        msgBox.exec ();
        goto END;
    }

    /* путь к файловому архиву устанавливаем таким же, как и путь к файлу базы данных */
    pProbaSelectPlugin->SetFileArchieveDirPath (pProbaSelectPlugin->GetDBDirPath ());


END:
    CheckMenuItemsEnable ();
    ShowStatus ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionDB_Close_triggered()
{
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    // отключение от базы данных
    pProbaSelectPlugin->DisconnectDB ();

END:
    CheckMenuItemsEnable ();
    ShowStatus ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: ShowStatus ()
{
    QString status_text = "База данных не открыта";

    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    // проверяем, открыта ли база данных
    if (pProbaSelectPlugin->IsConnectedDB ())
    {
        status_text = "Открыта база данных: ";
        status_text = status_text + pProbaSelectPlugin->GetDBFileName ();
    }

END:
    pStatusLabel->setText (status_text);
}
/*------------------------------------------------------------------*/
/* Действия при открытии/закрытии базы данных                       */
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnDataBaseStatusChanged ()
{
    // проверяем, был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) return;

    ShowStatus ();
    CheckMenuItemsEnable ();

    QAbstractItemModel *p_main_model;

    if (pProbaSelectPlugin->IsConnectedDB())
    {
        //
    }
    else
    {
        //
    }
    Q_UNUSED (p_main_model)
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionDB_Open_Dialog_triggered ()
{   /*
VAR: */
    int res;
BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    res = pProbaSelectPlugin->ConnectDBWithDialog ();
    if (!res)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Ошибка!\nНе удалось открыть файл БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        msgBox.setText (wrn);
        msgBox.exec ();
        goto END;
    }
END:
    ShowStatus ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionExit_triggered ()
{
    // проверяем, был ли уже загружен Plugin
//  if (pProbaSelectPlugin == 0) return;

    on_actionDB_Close_triggered ();
//  on_actionDisconnect_triggered ();
    close ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionDB_Dialog_Objects_triggered ()
{
#ifdef __DELETED_FRAGMENT__
    DBDialogObjects *pDlg = new DBDialogObjects (this);
    pDlg->SetPlugin (pProbaSelectPlugin);
    pDlg->RefreshData ();
    pDlg->exec ();
    delete pDlg;
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void MainWindow :: ShowMsg (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Information);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}
void MainWindow :: ShowWrn (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
//  msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setStandardButtons (QMessageBox::Close);
//  msgBox.setIcon            (QMessageBox::Question);
    msgBox.setIcon            (QMessageBox::Warning);
//  msgBox.setDefaultButton   (QMessageBox::Cancel);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}
void MainWindow :: ShowErr (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Critical);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}
*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionImport_triggered ()
{
    if (!pProbaSelectPlugin) return;

#ifdef __DELETED_FRAGMENT__
    QModelIndex selected_element_idx = QModelIndex ();
    if (pMainTreeView)
    {
        selected_element_idx = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    }

    QDialog *p_dlg = (QDialog *) pProbaSelectPlugin->MakeWidgetDataEnter (this, selected_element_idx);
    p_dlg->exec ();
#endif /*__DELETED_FRAGMENT__*/
}
/*------------------------------------------------------------------*/
bool MainWindow :: SearchDirectoryPath (QString DirName, QString &Path)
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
/*------------------------------------------------------------------*/
/*
void MainWindow :: SlotOnMainTreeSelectChanged ()
{
}
*/
/*------------------------------------------------------------------*/
/*
void MainWindow :: SlotObjectAdd  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->AddWithDialogObject (index);
}
void MainWindow :: SlotObjectDel  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->DelWithDialogObject (index);
}
void MainWindow :: SlotObjectEdit ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->EditWithDialogObject (index);
}
void MainWindow :: SlotObjectView ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->ViewWithDialogObject (index);
}

void MainWindow :: SlotSkvazhinaAdd  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex parent_index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    QModelIndex index;
    pProbaSelectPlugin->AddWithDialogSkvazhina (parent_index, index);
}
void MainWindow :: SlotSkvazhinaDel  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->DelWithDialogSkvazhina (index);
}
void MainWindow :: SlotSkvazhinaEdit ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->EditWithDialogSkvazhina (index);
}
void MainWindow :: SlotSkvazhinaView ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->ViewWithDialogSkvazhina (index);
}

void MainWindow :: SlotProbaAdd  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex parent_index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    QModelIndex index;
    pProbaSelectPlugin->AddWithDialogProba (parent_index, index);
}
void MainWindow :: SlotProbaDel  ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->DelWithDialogProba (index);
}
void MainWindow :: SlotProbaEdit ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->EditWithDialogProba (index);
}
void MainWindow :: SlotProbaView ()
{
    if (!pProbaSelectPlugin) return;
    if (!pMainTreeView     ) return;

    QModelIndex index = pProbaSelectPlugin->TreeViewSelectedElementIndex (pMainTreeView);
    pProbaSelectPlugin->ViewWithDialogProba (index);
}
*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
void MainWindow :: SlotOpenAuthorSite ()
{
    QDesktopServices :: openUrl (QUrl(AUTHOR_SITE_URL));
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnObrazecSelected (const TBaseRecordSpecimen &ObrazecData)
{
    Q_UNUSED (ObrazecData)
    ui->lblTest1->setText (ObrazecData.DESCRIPTION + "    Высота=" + QString::number(ObrazecData.BEGIN_SIZE_H) + "    Грунт - " + ObrazecData.PROBA_DATA.GRUNT_NAME);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/



void MainWindow::on_actionAbout_2_triggered()
{
    QString about_string = QString ("");

//  about_string = about_string + QString ("Комплекс Лига\n");
    about_string = about_string + QString ("Версия ") +
                                  QString::number(LIGAPROC_VERSION_NO) +
                                  QString (".") +
                                  QString::number(LIGAPROC_SUBVERSION_NO) +
                                  QString (" Ревизия ") +
                                  QString::number(LIGAPROC_VERSION_BUILD) +
                                  QString ("\n");
    about_string = about_string + QString ("Программа обработки результатов экспериментов\n");
//  about_string = about_string + QString ("(C) ПрогрессГео, 2017-2019\n");
//  about_string = about_string + QString ("www.progressgeo.ru\n");
    about_string = about_string + QString ("\n");

    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin != 0)
    {
        about_string = about_string + QString ("\n");
        about_string = about_string + pProbaSelectPlugin->About ();
    }

    // добавление информации о номере версии структуры БД
    int db_ver_maj = 0;
    int db_ver_min = 0;
    pProbaSelectPlugin->GetDBStructureVersion (db_ver_maj, db_ver_min);
    about_string = about_string +
                   "\n" +
                   "\n" +
                   "Версия структуры базы данных: " +
                   QString::number (db_ver_maj) +
                   "." +
                   QString::number (db_ver_min);

    QMessageBox :: about (0, "О программе", about_string);
}

void MainWindow::on_actionEnable_Processing_triggered()
{
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) return;

    // разрешение обработки данных эксперимента
    pProbaSelectPlugin->SetProcessingEnabled (true );
}

void MainWindow::on_actionDisable_Processing_triggered()
{
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) return;

    // разрешение обработки данных эксперимента
    pProbaSelectPlugin->SetProcessingEnabled (false);
}

void MainWindow :: on_actionDB_Create_triggered ()
{   /*
VAR: */
    int res;
    QString filename;
BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    // проверяем, если соединение с БД уже установлено, то сообщение об
    // этом и запрос пользователю, нужно ли закрыть текущую базу данных
    // и открыть новую, либо же оставить всё как есть
    if (pProbaSelectPlugin->IsConnectedDB ())
    {
        /* запрос пользователю: закрыть текущую БД и продолжить открытие новой или оставить всё как есть */
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nСейчас открыта БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - Закрыть её и открыть другую БД\nCancel - оставить открытой текущую БД");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Ok);
        res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) goto END;
        pProbaSelectPlugin->DisconnectDB ();
    }

    /* выбор файла создаваемой базы данных */
    filename = QFileDialog :: getSaveFileName (this, tr("Select Name for New Database File"),
                                               QDir::currentPath(),
                                               tr("sqlite Files (*.sqlite3)"));
    if (filename.isEmpty()) goto END;

    /* создание файла с БД */
    pProbaSelectPlugin->SetDBFileName (filename);
//  res = pProbaSelectPlugin->ConnectDB ();
    res = pProbaSelectPlugin->CreateDB ();
    if (!res)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Ошибка!\nНе удалось создать файл БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        wrn = wrn + pProbaSelectPlugin->DBGetLastErrText ();
        msgBox.setText (wrn);
        msgBox.exec ();
        goto END;
    }

END:
    ShowStatus ();
}

void MainWindow :: on_actionSettings_triggered ()
{
    DlgSettings *p_dlg = new DlgSettings (this);
    p_dlg->SetDataManager (pProbaSelectPlugin);
    p_dlg->exec ();
}

void MainWindow :: on_actionDBStructureUpdate_triggered ()
{   /*
VAR: */
    int res;
    QString filename;
BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;
/*
    // проверяем, если соединение с БД уже установлено, то сообщение об
    // этом и запрос пользователю, нужно ли закрыть текущую базу данных
    // и открыть новую, либо же оставить всё как есть
    if (pProbaSelectPlugin->IsConnectedDB ())
    {
        // запрос пользователю: закрыть текущую БД и продолжить открытие новой или оставить всё как есть
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nСейчас открыта БД";
        wrn = wrn + "\n\"" + pProbaSelectPlugin->GetDBFileName () + "\"";
        msgBox.setText (wrn);
//      msgBox.setInformativeText ("Ок - Закрыть её и открыть другую БД\nCancel - оставить открытой текущую БД");
        msgBox.setInformativeText ("Закрыть её и открыть другую БД?");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Ok);
        res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) goto END;
        pProbaSelectPlugin->DisconnectDB ();
    }
*/
    if (!pProbaSelectPlugin->IsConnectedDB ()) return;

    /* выбор файла открываемой базы данных */
/*
    {
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("DataBaseFilePath"))
    {
        default_path_to_find_file = settings.value("DataBaseFilePath").toString();
    }
*/
/*  filename = QFileDialog :: getOpenFileName (this, tr("Open Update-File for Database's Structure"),
                                               QDir::currentPath(),
//                                             default_path_to_find_file,
                                               tr("sql-files (*.sql *.txt)"));
    if (filename.isEmpty()) goto END;*/
/*
    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    QFileInfo file_info (filename);
    default_path_to_find_file = file_info.absolutePath ();
    settings.setValue ("DataBaseFilePath", default_path_to_find_file);
    } // конец блока выбора файла
*/
    {
        QMessageBox msgBox;
        QString     msgtxt;

        /* исполнение файла с командами обновления структуры БД */
        res = pProbaSelectPlugin->DBStructureUpdate (filename, msgtxt);
        if (!res)
        {
//          msgtxt = pProbaSelectPlugin->DBGetLastErrText ();
            msgtxt = QString ("Структура базы данных НЕ обновлена!\n") + msgtxt;
            msgBox.setText (msgtxt);
            msgBox.exec ();
        }
        else
        {
            msgtxt = QString ("Структура базы данных успешно обновлена");
            msgBox.setText (msgtxt);
            msgBox.exec ();
        }

        goto END;
    }
END:
    ShowStatus ();
}

void MainWindow::on_actionDBBackupMake_triggered()
{   /*
VAR: */

    int res;
    QString filename;
    QMessageBox msgBox;
    QString     msgtxt;

BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    if (!pProbaSelectPlugin->IsConnectedDB ()) goto END;

    /* создание резервной копии текущей открытой базы данных (файла БД). */
    res = pProbaSelectPlugin->DBMakeBackup (filename, msgtxt);
    if (!res)
    {
//      msgtxt = pProbaSelectPlugin->DBGetLastErrText ();
        msgtxt = QString ("Резервная копия базы данных НЕ создана!\n") + msgtxt;
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }
    else
    {
        msgtxt = QString ("Резервная копия базы данных успешно создана\n") +
                 QString ("Имя резервной копии: ") + filename;
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }

END:
    ShowStatus ();
}

void MainWindow::on_actionDBCompareWithOther_triggered()
{   /*
VAR: */

    int res;
    QString filename = "";
    int data_compare_result = 0;
    int vers_compare_result = 0;
    QString compare_result_text = "";
    QMessageBox msgBox;
    QString     msgtxt;

BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    if (!pProbaSelectPlugin->IsConnectedDB ()) goto END;

    /* создание резервной копии текущей открытой базы данных (файла БД). */
    res = pProbaSelectPlugin->DBCompare (filename, vers_compare_result, data_compare_result, compare_result_text);
    if (!res)
    {
//      msgtxt = pProbaSelectPlugin->DBGetLastErrText ();
        msgtxt = QString ("Провести сравнение НЕ удалось!\n") + compare_result_text;
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }
    else
    {
        msgtxt = QString ("Сравнение проведено\n");
        if ((vers_compare_result == 0) && (data_compare_result == 0))
        {
            msgtxt = msgtxt + "Данные в обеих базах идентичные";
        }
        else
        {
            if      (vers_compare_result ==  1) msgtxt = msgtxt + "Текущая база данных имеет более новую версию структуры\n";
            else if (vers_compare_result == -1) msgtxt = msgtxt + "Текущая база данных имеет более старую версию структуры\n";

            if      (data_compare_result ==  1) msgtxt = msgtxt + "Текущая база имеет данные, отсутствующие во второй базе\n";
            else if (data_compare_result == -1) msgtxt = msgtxt + "В текущей базе отсутствуют данные, имеющиеся во второй базе\n";
            else if (data_compare_result ==  2) msgtxt = msgtxt + "Данные в базах не совпадают\n";

            msgtxt = msgtxt + compare_result_text;
        }
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }

END:
    ShowStatus ();
}

void MainWindow::on_actionDBRestoreFromBackup_triggered()
{   /*
VAR: */

    int res;
    QString filename;
    QMessageBox msgBox;
    QString     msgtxt;

BEGIN:
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    if (!pProbaSelectPlugin->IsConnectedDB ()) goto END;

    /* восстановление из резервной копии текущей открытой базы данных (файла БД). */
    res = pProbaSelectPlugin->DBRestoreFromBackup (filename, msgtxt);
    if (!res)
    {
//      msgtxt = pProbaSelectPlugin->DBGetLastErrText ();
        msgtxt = QString ("База данных НЕ восстановлена из резервной копии!\n") + msgtxt;
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }
    else
    {
        msgtxt = QString ("База данных успешно восстановлена из резервной копии\n") +
                 QString ("Имя резервной копии: ") + filename;
        msgBox.setText (msgtxt);
        msgBox.exec ();
    }

END:
    ShowStatus ();
}

void MainWindow :: on_actionReportTemplateEdit_triggered ()
{
    pProbaSelectPlugin->ReportTemplateFileSelectAndEdit ();
}

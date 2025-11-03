#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include "datamanager_interface.h"
#include <QStandardItemModel>
//#include "qgebcomplextableview.h"
#include <QToolButton>
#include "toolbarwidget.h"

#define AUTHOR_SITE_URL "http://Kamenika-lab.ru"

#define TABLE_HEADER_SETTINGS_OBRAZCY    "TableViewSettingsObrazcy.xml"
#define TABLE_HEADER_SETTINGS_PROBA      "TableViewSettingsProba.xml"
#define TABLE_HEADER_SETTINGS_PROBA_DATA "TableViewSettingsProbaData.xml"





        //  !EDIT   SOURCE CODE
////efine DEFAULT_DATABASE_NAME           "/db_vystavka.sqlite3"
//#define DEFAULT_DATABASE_NAME           "/db_liga.sqlite3"
////#define DEFAULT_DATAMANAGER_PLUGIN_NAME "/DataManager/BIN/DataManager.dll"
//#ifdef IS_DEBUG
//  #define DEFAULT_DATAMANAGER_PLUGIN_NAME "/DataManager/BIN/DEBUG/DataManager.dll"
//#elif IS_RELEASE
//  #define DEFAULT_DATAMANAGER_PLUGIN_NAME "/DataManager/BIN/RELEASE/DataManager.dll"
//#endif /*IS_DEBUG*/

        // !EDIT    EDIT CODE
//efine DEFAULT_DATABASE_NAME           "/db_vystavka.sqlite3"
#define DEFAULT_DATABASE_NAME           "/db_liga.sqlite3"
//#define DEFAULT_DATAMANAGER_PLUGIN_NAME "/DataManager/DataManager.dll"

#ifdef IS_DEBUG
#define DEFAULT_DATAMANAGER_PLUGIN_NAME "./DataManager.dll"
#elif IS_RELEASE
#define DEFAULT_DATAMANAGER_PLUGIN_NAME "./DataManager.dll"
#endif /*IS_DEBUG*/





namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    void SetProgrammActivationParams (QString Params)
    {
        ProgrammActivationParams = Params;
        if (pProbaSelectPlugin) pProbaSelectPlugin->SetInstallParams (ProgrammActivationParams);
    }

private slots:
    void on_actionConnect_triggered(QString fileName);
    void on_actionDisconnect_triggered();
    void on_actionAbout_triggered();
    void on_actionDB_Open_triggered();
    void on_actionDB_Close_triggered();
    void on_actionDB_Open_Dialog_triggered();
    void on_actionExit_triggered();

    void on_actionDB_Dialog_Objects_triggered();
    void on_actionImport_triggered();

    void SlotOnDataBaseStatusChanged ();
//  void SlotOnMainTreeSelectChanged ();
/*
    void SlotObjectAdd  ();
    void SlotObjectDel  ();
    void SlotObjectEdit ();
    void SlotObjectView ();

    void SlotSkvazhinaAdd  ();
    void SlotSkvazhinaDel  ();
    void SlotSkvazhinaEdit ();
    void SlotSkvazhinaView ();

    void SlotProbaAdd  ();
    void SlotProbaDel  ();
    void SlotProbaEdit ();
    void SlotProbaView ();
*/
    /* слот для открытия сайта компании */
    void SlotOpenAuthorSite ();

//  void SlotOnObrazecSelected (const TDBTableRecordObrazec   &);
    void SlotOnObrazecSelected (const TBaseRecordSpecimen &);
    void on_actionAbout_2_triggered();
    void on_actionEnable_Processing_triggered();
    void on_actionDisable_Processing_triggered();
    void on_actionDB_Create_triggered();

    void on_actionSettings_triggered();

    void on_actionDBStructureUpdate_triggered();

    void on_actionDBBackupMake_triggered();

    void on_actionDBCompareWithOther_triggered();

    void on_actionDBRestoreFromBackup_triggered();

    void on_actionReportTemplateEdit_triggered();

private:
    Ui::MainWindow *ui;

    DataManagerPluginInterface * pProbaSelectPlugin; ///< переменная для доступа к Plugin ProbaSelect
    QPluginLoader              * pPluginLoader     ; ///< run-time загрузчик Plugin


    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    void CheckMenuItemsEnable ();

    // отображение статусной строки
    QLabel * pStatusLabel;
    void ShowStatus ();
/*
    void ShowMsg (QString txt);
    void ShowWrn (QString txt);
    void ShowErr (QString txt);
*/
    bool SearchDirectoryPath (QString DirName, QString &Path);
    bool PluginLoadByFileName (QString FileName);

    QWidget *pMainTreeView;
    QWidget *pMainTwoPanels;

    // элементы для добавлению логотипа в QToolBar
//  QToolButton *pToolButtonLogo;
//  QWidget *pLogoWidget;
    ToolBarWidget *pToolBarWidget;

    QString ProgrammActivationParams;
};

#endif // MAINWINDOW_H

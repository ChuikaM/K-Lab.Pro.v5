#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QFileDialog>
#include <dialogimport0.h>
#include <dialogdataenter.h>
#include <QClipboard>

/*------------------------------------------------------------------*/
/*                           constructor                            */
/*------------------------------------------------------------------*/
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // первоначально сбрасываем переменную для доступа к Plugin ProbaSelect
    pProbaSelectPlugin = 0;
    // первоначально сбрасываем run-time загрузчик Plugin
    pPluginLoader      = 0;
    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();

    // отображение сообщения в статусной строке
    pStatusLabel = new QLabel (this);
    this->statusBar ()->addPermanentWidget (pStatusLabel);
    ShowStatus ();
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
void MainWindow::on_actionConnect_triggered()
{
    // проверяем, не был ли уже загружен Plugin
    if (pPluginLoader != 0) pPluginLoader->unload ();
    pPluginLoader = 0;

    // Выбор файла plugin-библиотеки
    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл с Plugin-библиотекою ProbaSelect"),
                           QDir::currentPath (),
                           "DLL (*.dll);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // run-time загрузка Plugin
    pPluginLoader = new QPluginLoader (filename);

    // проверка загрузки Plugin
    QObject *plugin = pPluginLoader->instance();
    if (plugin)
    {
        pProbaSelectPlugin = qobject_cast <ProbaSelectPluginInterface *> (plugin);

        // подключение обработчика событий, связанных с базою данных
        TDBSignals *p_object = pProbaSelectPlugin->GetDBSignals ();
/*
        QObject :: connect (p_object, SIGNAL (SignalDBOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
        QObject :: connect (p_object, SIGNAL (SignalDBClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
*/
        QObject :: connect (p_object, SIGNAL (SignalDataOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
        QObject :: connect (p_object, SIGNAL (SignalDataClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
/*
        QWidget *p_widget_filter = pProbaSelectPlugin->MakeWidgetTreeFilter (this);
        ui->verticalLayout->addWidget (p_widget_filter);
        QWidget *p_widget_tree_view = pProbaSelectPlugin->MakeWidgetTreeView (this);
        ui->verticalLayout->addWidget (p_widget_tree_view);
        QWidget *p_widget_tree_buttons = pProbaSelectPlugin->MakeWidgetTreeButtons (this, p_widget_tree_view);
        ui->verticalLayout->addWidget (p_widget_tree_buttons);
        pProbaSelectPlugin->WidgetTreeButtonsSetHorizontal (p_widget_tree_buttons);
        pProbaSelectPlugin->WidgetTreeButtonsSetType02     (p_widget_tree_buttons);
*/
    }

    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();
}

/*------------------------------------------------------------------*/
/*                        Отключение Plugin                         */
/*------------------------------------------------------------------*/
void MainWindow::on_actionDisconnect_triggered()
{
    // проверяем, был ли уже загружен Plugin
    if (pPluginLoader != 0)
    {
        // отключение от базы данных (закрытие БД)
        on_actionDB_Close_triggered ();

        // отключение обработчика событий, связанных с базою данных
        TDBSignals *p_object = pProbaSelectPlugin->GetDBSignals ();
        QObject :: disconnect (p_object, SIGNAL (SignalDataOpened()) , this, SLOT (SlotOnDataBaseStatusChanged ()));
        QObject :: disconnect (p_object, SIGNAL (SignalDataClosed()) , this, SLOT (SlotOnDataBaseStatusChanged ()));

        pPluginLoader->unload ();
    }
    pPluginLoader = 0;

    pProbaSelectPlugin = 0;

    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    CheckMenuItemsEnable ();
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
    // если Plugin включен (загружен), то пункты меню, использующие
    // Plugin - доступны. Также доступен пункт "Отключить Plugin"
    // Пункт меню "Подключить Plugin" - недоступен
    if (pProbaSelectPlugin != 0)
    {
        ui->actionConnect   ->setDisabled (true);
        ui->actionDisconnect->setEnabled  (true);

        ui->actionAbout     ->setEnabled  (true);

        ui->actionDB_Open       ->setEnabled  (true);
        // если база данных не открыта, то её закрытие недоступно
        // иначе - доступно
        ui->actionDB_Close      ->setEnabled  (pProbaSelectPlugin->IsConnectedDB());
    }
    // если же Plugin не загружен, то наоборот - пункт загрузки
    // доступен, а остальные - нет
    else
    {
        ui->actionConnect   ->setEnabled  (true);
        ui->actionDisconnect->setDisabled (true);

        ui->actionAbout     ->setDisabled (true);

        ui->actionDB_Open       ->setDisabled (true);
        ui->actionDB_Close      ->setDisabled (true);
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow::on_actionDB_Open_triggered()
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
void MainWindow :: on_actionDB_Close_triggered()
{
    // проверяем, не был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) goto END;

    // отключение от базы данных
    pProbaSelectPlugin->DisconnectDB ();

END:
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
/*------------------------------------------------------------------*/
void MainWindow :: SlotOnDataBaseStatusChanged ()
{
    // проверяем, был ли уже загружен Plugin
    if (pProbaSelectPlugin == 0) return;

    ShowStatus ();
    CheckMenuItemsEnable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: ShowMsg (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Information);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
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
}
/*------------------------------------------------------------------*/

void MainWindow::on_actionImport_triggered()
{
    ImportDataManager DM (this);
    DialogImport0 *p_dlg = new DialogImport0 (this);
    int dlg_result;
    p_dlg->SetImportDataManager (&DM);
    // вызов диалога выбора типа эксперимента и типа источника данных
    dlg_result = p_dlg->exec ();
    // если пользователь отменил выбор, то просто завершаем процедуру
    if (dlg_result != QDialog::Accepted) return;
    ShowMsg (QString("Ok")
             + QString("\nExperiment type idx = ") + QString::number(DM.GetSelectedExperimentType())
             + QString("\nExperiment type idx = ") + QString::number(DM.GetSelectedDataSourceType())
             );
    DM.ImportRun ();
}

void MainWindow :: on_pushButton_clicked ()
{
    ui->tableWidget->setRowCount    (32);
    ui->tableWidget->setColumnCount (4 );

    // Хотим нечто вставить из буфера обмена
    QStringList rows = QApplication::clipboard()->text().split('\n');
//  QTableWidget *table = this->findChild< QTableWidget * >("table");

    // Получили информацию из буфера.
    // Вставим в первую ячейку первого столбца

    for( int i = 0; i < rows.size(); i++ )
    {
        QStringList cols = rows.at(i).split('\t');
        for( int j = 0; j < (cols.size() > 2 ? 2 : cols.size()); j++ )
        {
            QTableWidgetItem *item = new QTableWidgetItem(cols.at(j));
            item->setTextAlignment(Qt::AlignCenter);
            ui->tableWidget->setItem (i, j + 1, item);
        }
    }
}
/*------------------------------------------------------------------*/

void MainWindow::on_actionImport_2_triggered()
{
    ImportDataManager DM (this);
    DialogDataEnter *p_dlg = new DialogDataEnter (this);
    int dlg_result;
    p_dlg->SetImportDataManager (&DM);
    // вызов диалога выбора типа эксперимента и типа источника данных
    dlg_result = p_dlg->exec ();
    // если пользователь отменил выбор, то просто завершаем процедуру
    if (dlg_result != QDialog::Accepted) return;
    ShowMsg (QString("Ok")
             + QString("\nExperiment type idx = ") + QString::number(DM.GetSelectedExperimentType())
             + QString("\nExperiment type idx = ") + QString::number(DM.GetSelectedDataSourceType())
             );
    DM.ImportRun ();
}
/*------------------------------------------------------------------*/

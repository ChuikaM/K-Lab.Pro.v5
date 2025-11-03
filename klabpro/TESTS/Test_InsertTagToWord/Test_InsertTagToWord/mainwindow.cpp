#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtCore>
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>

#include <QStringList>
#include <QListWidgetItem>
#include <QClipboard>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Заполнение списка доступных тегов
    QListWidgetItem* listItem1 = new QListWidgetItem ("плотность");
    QListWidgetItem* listItem2 = new QListWidgetItem ("длина"    );
    QListWidgetItem* listItem3 = new QListWidgetItem ("масса"    );

    listItem1->setData (Qt::UserRole, QVariant("#RHO"));
    listItem2->setData (Qt::UserRole, QVariant("#L"  ));
    listItem3->setData (Qt::UserRole, QVariant("#M"  ));

    ui->lstTags->addItem (listItem1);
    ui->lstTags->addItem (listItem2);
    ui->lstTags->addItem (listItem3);

    QObject :: connect (ui->lstTags, SIGNAL(clicked(QModelIndex)), this, SLOT(SlotListTagsClicked(QModelIndex)));

    pWord = 0;
    pDoc  = 0;

    this->setWindowFlags (Qt::WindowStaysOnTopHint);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actExit_triggered()
{
    exit (0);
}

void MainWindow::on_actOpen_triggered()
{
    // Выбор файла, содержащего данные эксперимента

    /* Пример работы с QFileDialog, позволяющий отслеживать выбранный тип, взят из                                   */
    /* https://coredump.su/questions/3175128/how-do-i-find-out-which-suffix-user-has-chosen-when-using-a-qfiledialog */

    #define GEOTEK_FILES "GeoTek files (*.csv *.log)"
    #define LIGA_FILES   "Liga (*.csv)"
    #define CSV_FILES    "CSV (*.csv)"
    #define TXT_FILES    "Text files (*.txt)"
    #define WORD_FILES   "Word files (*.docx *.doc)"

    #define ANY_FILES    "Any files (*)"

    QString selectedFilter;

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentDataFilePath"))
    {
        default_path_to_find_file = settings.value("ExperimentDataFilePath").toString();
    }

    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл, содержащий данные эксперимента"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           WORD_FILES   ";;"
                           TXT_FILES    ";;"
                           ANY_FILES       ,
                           &selectedFilter
                       );

    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("ExperimentDataFilePath", default_path_to_find_file);
    }
    else return;


    TExperimentData_Prs3 experiment_prs3_data;
    experiment_prs3_data.ClearData ();

    if (0);
    else if (selectedFilter == WORD_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(WORD_FILES));

        QString new_file_name = QString ("E:/aaa.docx");
        if (QFile::exists (new_file_name)) QFile::remove (new_file_name);
        QFile::copy(filename, new_file_name);

        pWord = new QAxObject ("Word.Application");
        pWord->setProperty("Visible", true);//  Отображаем на экране
        pDoc  = pWord->querySubObject ("Documents");
        pDoc->dynamicCall ("Open(QVariant)", new_file_name);
        if (!pDoc) return;

/*
qDebug () << "Debug Label #001";
        if (pword)
        {
qDebug () << "Debug Label #001-01";
            pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
qDebug () << "Debug Label #001-02";
            pword->dynamicCall ("Quit()");
qDebug () << "Debug Label #001-03";
        }
qDebug () << "Debug Label #002";
//      if (pword) delete pword;
        pword = 0;
qDebug () << "Debug Label #003";
*/
    }
    else if (selectedFilter == TXT_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(TXT_FILES));
    }
    else
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(ANY_FILES));
        return;
    }

    return;
}


/*------------------------------------------------------------------*/

void MainWindow :: on_actSave_triggered ()
{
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
/*
        for (int i=0; i<WorkData.DataPoints.count(); i++)
        {
            fprintf (fp, "%d\t"
                         "%f\t"
                         "%f\t"
                         "%f\n",
                         i+1,
                         WorkData.DataPoints.at(i).X,
                         WorkData.DataPoints.at(i).Y,
                         WorkData.BigApprox_DataPoints[i].Y
                    );
        }
*/
        fclose (fp);
    }
}
/*------------------------------------------------------------------*/
void MainWindow :: SlotListTagsClicked (QModelIndex Index)
{
    QListWidgetItem *p_sel_item = ui->lstTags->item (Index.row());

    QString tag_text = p_sel_item->data (Qt::UserRole).toString ();
/*
    QMessageBox :: information (this,
                                QString::fromUtf8("Сообщение"),
                                QString::fromUtf8(tag_text.toLocal8Bit().data()));
*/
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
/*------------------------------------------------------------------*/

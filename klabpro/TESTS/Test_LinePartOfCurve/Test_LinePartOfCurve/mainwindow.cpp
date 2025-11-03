#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QtCore>
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>
#include "math_methods.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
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
                           GEOTEK_FILES ";;"
                           LIGA_FILES   ";;"
                           CSV_FILES    ";;"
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
    else if (selectedFilter == GEOTEK_FILES)
    {
/*
        QMessageBox::StandardButton reply;
        reply = QMessageBox::information(this,
                               QString::fromUtf8("Сообщение"),
                               QString::fromUtf8("Информативное сообщение"));
        ui->listWidget->clear();
        if (reply == QMessageBox::Ok)
            ui->listWidget->addItem("Ok");
        else
            ui->listWidget->addItem("Escape");
*/
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(GEOTEK_FILES));

//      OpenSourceFile_GeoTek (filename);

        // Перед началом считывания данных из файла необходимо убедиться, что
        // у нас будут данные по геометрии образца (высоте и диаметру)
        // Эти данные могут содержаться внутри файла ГеоТек, но могут и
        // отсутствовать там.
        // Поэтому сначала проверяем, есть ли данные о размерах образца
        // в файле.
        // Если данных файле нет, то смотрим, заданы ли эти значения
        // в структуре данных образца
        // Если есть, то испольуем их, если нет - выводим ошибку.
        if (!experiment_prs3_data.GeoTekFile_HasHeightAndDiameter (filename))
        {
            experiment_prs3_data.SetSampleHeight_mm   (75.0);
            experiment_prs3_data.SetSampleDiameter_mm (38.0);
        }

        // при выборе нового файла с данными эксперимента,
        // производится попытка считывания этих данных.
        experiment_prs3_data.ReadFromExtFile_GeoTek (filename);
        if (experiment_prs3_data.IsError())
        {
            QMessageBox :: warning (this, "Ошибка!", experiment_prs3_data.GetErrorString());
            return;
        }

        FillWorkDataFromExperimentPrs3 (experiment_prs3_data.GetData ());
    }
    else if (selectedFilter == LIGA_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(LIGA_FILES));
        // перед выборкой из файла Liga сначала задаются
        // высота и диаметр образца, так как в самом
        // файле эти данные не содержатся, а для расчёта
        // удельных деформаций они требуются
        experiment_prs3_data.SetSampleHeight_mm   (76.0);
        experiment_prs3_data.SetSampleDiameter_mm (38.0);
        // при выборе нового файла с данными эксперимента,
        // производится попытка считывания этих данных.
        experiment_prs3_data.ReadFromExtFile_Liga (filename);
        if (experiment_prs3_data.IsError())
        {
            QMessageBox :: warning (this, "Ошибка!", experiment_prs3_data.GetErrorString());
            return;
        }

        FillWorkDataFromExperimentPrs3 (experiment_prs3_data.GetData ());
    }
    else if (selectedFilter == CSV_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(CSV_FILES));
        return;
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
/*
    { // fragment for debug
    int n = WorkData.DataPoints.count ();
    for (int i=0; i<n; i++)
    {
        qDebug () << "DataPoints[" << i << "] " << WorkData.DataPoints.at(i).X << " : " << WorkData.DataPoints.at(i).Y;
    }
    }
*/
    WorkData.CalcKaKb ();
/*
    { // fragment for debug
    int n = WorkData.DataPoints.count ();
    for (int i=0; i<n; i++)
    {
        qDebug () << "DataPoints[" << i << "] " << WorkData.DataPoints.at(i).X << " : " << WorkData.DataPoints.at(i).Y;
    }
    }
*/
    return;
}


/*------------------------------------------------------------------*/
void MainWindow :: FillWorkDataFromExperimentPrs3 (QVector <DataPoint_TriaxialCompression> *pData)
{
    int i_max = pData->count() - 1;

    // Заполнение массивов исходных данных для эксперимента трёхосного сжатия

    WorkData.Clear ();

    for (int i=0; i<=i_max; i++)
    {
        TWorkData::TDataPoint point;
        point.X = pData->at(i).Epsylon1    ;
        point.Y = pData->at(i).Deviator_kPa;
        WorkData.DataPoints.append (point);
    }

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
                           QString::fromUtf8 ("Выберите файл для сохранения отладочных данных"),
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
        for (int i=0; i<WorkData.DataPoints.count(); i++)
        {
            fprintf (fp, "%d\t"
                         "%f\t"
                         "%f\t"
                         "%f\n",
                         i+1,
                         WorkData.DataPoints.at(i).X,
                         WorkData.DataPoints.at(i).Y,
                         WorkData.DataPoints.at(i).X * WorkData.Ka + WorkData.Kb
                    );
        }
        fclose (fp);
    }
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
bool TWorkData :: CalcKaKb ()
{
    int result = 0;
    TMathMethods math_methods;

    int n = DataPoints.count ();
    double array_x [n];
    double array_y [n];

    // обычный вариант - мспользуются все считанные данные
/*
    for (int i=0; i<n; i++)
    {
        array_x [i] = DataPoints.at(i).X;
        array_y [i] = DataPoints.at(i).Y;
    }
*/
    // вариант, когда поиск проводится не по всем данным, а по части
    double x_min =  1.e+10;
    double x_max = -1.e+10;
    double y_min =  1.e+10;
    double y_max = -1.e+10;

    double x_size, y_size;

    for (int i=0; i<n; i++)
    {
        double x = DataPoints.at(i).X;
        if (x > x_max) x_max = x;
        if (x < x_min) x_min = x;

        double y = DataPoints.at(i).Y;
        if (y > y_max) y_max = y;
        if (y < y_min) y_min = y;
    }

    x_size = x_max - x_min;
    y_size = y_max - y_min;

    double x_break = x_min + x_size * 0.5;

    int k = 0;
    for (int i=0; i<n; i++)
    {
        double x = DataPoints.at(i).X;
        double y = DataPoints.at(i).Y;

//      if (y < y_size * 0.1 ) continue;
        if (y > y_size * 0.75) break;
        if (x > x_break) break;

        array_x [k] = x;
        array_y [k] = y;
        k ++ ;
    }
    n = k;
    // конец варианта с ограничением рассматриваемых данных


    math_methods.SetDataPointArray (array_x, array_y, n);
    result = math_methods.LongestLinePartOfDataPointArray (&Ka, &Kb);

    return (result != 0);
}
/*------------------------------------------------------------------*/

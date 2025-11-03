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
//  WorkData.CalcKaKb ();
//  WorkData.BigApprox_FillRefPoints ();
    WorkData.BigApprox_Calc ();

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
/*
            fprintf (fp, "%d\t"
                         "%f\t"
                         "%f\t"
                         "%f\n",
                         i+1,
                         WorkData.DataPoints.at(i).X,
                         WorkData.DataPoints.at(i).Y,
                         WorkData.DataPoints.at(i).X * WorkData.Ka + WorkData.Kb
*/
                    );
        }
        fclose (fp);
    }


    {
    QString default_path_to_save_file2;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentResultFile2Path"))
    {
        default_path_to_save_file2 = settings.value("ExperimentResultFile2Path").toString();
    }

    QString qfilename = QFileDialog :: getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл #2 для сохранения отладочных данных"),
//                         QDir::currentPath (),
                           default_path_to_save_file2,
                           "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                       );
    if ((qfilename == "") || (qfilename == 0) || (qfilename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!qfilename.isEmpty ())
    {
        QFileInfo file_info (qfilename);
        default_path_to_save_file2 = file_info.absolutePath ();
        settings.setValue ("ExperimentResultFile2Path", default_path_to_save_file2);
    }
    else return;

    char filename [1024];
    FILE *fp;

    strcpy (filename, qfilename.toLocal8Bit().constData());

    fp = fopen (filename, "wt");
    if (fp != NULL)
    {
        for (int i=0; i<WorkData.BigApprox_RefPoints.count(); i++)
        {
            fprintf (fp, "%d\t"
                         "%f\t"
                         "%f\n",
                         i+1,
//                       WorkData.BigApprox_RefPoints.at(i).X,
//                       WorkData.BigApprox_RefPoints.at(i).Y
                         WorkData.DataPoints [WorkData.BigApprox_RefPoints.at(i)].X,
                         WorkData.DataPoints [WorkData.BigApprox_RefPoints.at(i)].Y
                    );
        }
        fclose (fp);
    }

    }
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
void TWorkData :: BigApprox_Calc ()
{
    // предварительный сброс массива данных глобальной аппроксимации
    BigApprox_DataPoints.clear ();

    // нахождение реперных точек для глобальной аппроксимации
//  BigApprox_IntervalsCount = 10;
//  if (BigApprox_IntervalsCount == 97) BigApprox_IntervalsCount = 117;
//  else                                BigApprox_IntervalsCount =  97;
    if (Step == 1) Step = 2;
    else           Step = 1;
    BigApprox_IntervalsCount = 97;
    BigApprox_FillRefPoints ();

//  if (BigApprox_IntervalsCount == 97) BigApprox_RefPoints.append (DataPoints.count()-1);

    // аппроксимация полиномом по реперным точкам

    TMathMethods math_methods;
    int ref_points_count = BigApprox_RefPoints.count ();
    // чтобы можно было проводить аппрокимацию по значениям точек
    // интервала, записываем все эти значения в рабочий массив
    double x_approx [ref_points_count];
    double y_approx [ref_points_count];
    for (int i=0; i<ref_points_count; i++)
    {
        x_approx [i] = DataPoints[BigApprox_RefPoints.at(i)].X;
        y_approx [i] = DataPoints[BigApprox_RefPoints.at(i)].Y;
    }
    // собственно аппроксимация
    math_methods.PolynomApproximation (ref_points_count, (double *)x_approx, (double *)y_approx, BIG_APPROX_POLYNOM_POWER, (double *)BigApprox_CoeffArray);

    // заполнение точек графика аппроксимированных значений
    // высчитывание общих данных - число точек, min, max, size_x, size_y

    int n = DataPoints.count ();
    for (int i=0; i<n; i++)
    {
        double x = DataPoints[i].X;
        double y = Polynom (x, BIG_APPROX_POLYNOM_POWER, (double*)BigApprox_CoeffArray);
        TDataPoint curr_point;
        curr_point.X = x;
        curr_point.Y = y;
        BigApprox_DataPoints.append (curr_point);
    }
qDebug () << "DataPoints.count () = " << DataPoints.count () << "BigApprox_DataPoints.count () = " << BigApprox_DataPoints.count ();
}
/*------------------------------------------------------------------*/
void TWorkData :: BigApprox_FillRefPoints ()
{
    int result = 0;

    // предварительный сброс массива реперных точек для глобальной аппроксимации
    BigApprox_RefPoints .clear ();

    // высчитывание общих данных - число точек, min, max, size_x, size_y
    int n = DataPoints.count ();
    double array_x [n];
    double array_y [n];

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

    // защита от отсутствующих или несущественных исходных данных
    const int    N_MIN      = 50;
    const double X_SIZE_MIN = 1.0e-3;
    const double Y_SIZE_MIN = 1.0e+2;

    if (n      < N_MIN     ) return;
    if (x_size < X_SIZE_MIN) return;
    if (y_size < Y_SIZE_MIN) return;

    // k - число отрезков для глобальной аппроксимации
    int k = BigApprox_IntervalsCount;
    if (k < 4  ) k = 4  ;
    if (k > n/2) k = n/2;

    // заполнение реперных точек для глобальной аппроксимации
    double d_x = x_size / k;

//  BigApprox_RefPoints.append (DataPoints[0]);
//  BigApprox_RefPoints.append (0);

    for (int i=1; i<k; i++)
    {
        // "идеальное (теоретическое)" значение x опорной точки
        double x = x_min + d_x * i;
        // ищем x наиболее близкий к теоретическому
        int ref_idx = 0;
        for (int j=1; j<n; j++)
        {
            if (DataPoints[j].X == x)
            {
                ref_idx = j;
                break;
            }
            else if ((x > DataPoints[j-1].X) && (x < DataPoints[j].X))
            {
                if ((x - DataPoints[j-1].X) > (DataPoints[j].X - x))
                {
                    ref_idx = j;
                    x = DataPoints[j].X;
                    break;
                }
                else
                {
                    ref_idx = j - 1;
                    x = DataPoints[j-1].X;
                    break;
                }
            }
        }
        // поиск значения y реперной точки
        double y = DataPoints[ref_idx].Y;

        // добавление точки в список реперных точек глобальной аппроксимации
        TDataPoint curr_point;
        curr_point.X = x;
        curr_point.Y = y;
//      BigApprox_RefPoints.append (curr_point);
//      BigApprox_RefPoints.append (ref_idx);
        if (Step == 2)
        {
            if ((double)i < 0.9*k) BigApprox_RefPoints.append (ref_idx);
        }
        else
        {
            BigApprox_RefPoints.append (ref_idx);
        }
    }

//  BigApprox_RefPoints.append (DataPoints[n-1]);
//  BigApprox_RefPoints.append (n-1);
}

/*------------------------------------------------------------------*/
/* Поиск интервалов (при текущем разбиении), на которых             */
/* отклонения аппроксимированных значений от исходных слишком       */
/* значительны. Это такие интервалы, где максимальное откло-        */
/* нение более чем в K1 раз (например, в 1.2 раза) больше чем       */
/* у K2 (например, у 80%) других интервалов, имеющих меньшие        */
/* отклонения.                                                      */
bool TWorkData :: MarkIntervalsWithBigDeviation ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = 0.0;
BEGIN:
//  intervals_count = BigApprox_IntervalsCount - 1;
    intervals_count = BigApprox_IntervalsCount;
//  last_idx        = PrepXYDataArray.count() - 1;
    last_idx        = DataPoints.count() - 1;
/*
    {
        // последовательность работы на этом шаге:
        // - отсортировываем интервалы по возрастанию максимального отклонения
        // - отбираем первые K2 интервалов (например, 80%) - они считаются
        //   нормальными
        // - Находим максимальное отклонение у отобранных нормальных интервалов.
        //   Так как интервалы отсортированы, то это будет отклонение у
        //   последнего из уже отобранных нормальных интервалов.
        // - Умножаем данное максимальное отклонение на K! (например, 1.2).
        //   Это будет граница. Те из оставшихся интервалов, у которых
        //   отклонение меньше границы - тоже будут нормальными, а те, у кого
        //   больше - дефектными. Но это - для отсортированного списка интервалов,
        //   а мы дальше будем работать с исходным, поэтому просто запоминаем
        //   границу.
        // - Проходим по всему исходному списку иньервалов и там где отклонение
        //   ниже границы ставим - "нормальный", где выше - "дефектный"

//      const double k1_limit  = PREP_COMBO_INTERVAL_TUNE_K1_LIMIT;
//      const double k2_quant  = PREP_COMBO_INTERVAL_TUNE_K2_QUANT;
//      const double k1_limit  = ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K1_Limit ();
//      const double k2_quant  = ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K2_Quant ();
        const double k1_limit  = 1.5;
        const double k2_quant  = 0.8;

        // - отсортировываем интервалы по возрастанию максимального отклонения
    // ----- типы, данные и методы для различных алгоритмов -----
    // ----- подготовки данных эксперимента                 -----
#define PREP_COMMON_POLYNOM_POWER_MAX 4
    class one_interval_data
    {
      public:

        int begin;
        int end  ;
        double max_dev;
        double mid_dev;

        bool wybros;

        bool deleted;
        double polynom_coef [PREP_COMMON_POLYNOM_POWER_MAX+1];

        one_interval_data ()
        {
            begin = -1;
            end   = -1;
            max_dev = 0.0;
            mid_dev = 0.0;

            wybros = false;

            deleted = false;
            for (int i=0; i<=PREP_COMMON_POLYNOM_POWER_MAX; i++) polynom_coef [i] = 0.0;
        }
    };

        one_interval_data intervals_sorted_by_dev [intervals_count];
        for (int i=0; i<intervals_count; i++)
        {
//          intervals_sorted_by_dev [i] = ApproxIntervals[i];
            intervals_sorted_by_dev [i].begin = BigApprox_RefPoints[i].X;
        }
        qsort (intervals_sorted_by_dev, intervals_count, sizeof(one_interval_data), cmp_interval_dev);

        // - отбираем первые K2 интервалов (например, 80%) - они считаются
        //   нормальными
        int i_n1 = intervals_count * k2_quant - 1;

        // - Находим максимальное отклонение у отобранных нормальных интервалов.
        //   Так как интервалы отсортированы, то это будет отклонение у
        //   последнего из уже отобранных нормальных интервалов.
        //   quant - квантиль доли n1_quant, она же максимальное отклонение у отобранных интервалов
        double quant = (intervals_sorted_by_dev[i_n1].max_dev + intervals_sorted_by_dev[i_n1+1].max_dev) / 2.0;

        // - Умножаем данное максимальное отклонение на K! (например, 1.2).
        //   Это будет граница.
        //   dev_limit - граница нормальности отклонения
//      double dev_limit = quant * k1_limit;
        dev_limit = quant * k1_limit;
        DeviationLimit = dev_limit;

        // - Проходим по всему исходному списку иньервалов и там где отклонение
        //   ниже границы ставим - "нормальный", где выше - "дефектный"
        for (int i=0; i<intervals_count; i++)
        {
            if (ApproxIntervals[i].max_dev > dev_limit) ApproxIntervals[i].wybros = true ;
            else                                        ApproxIntervals[i].wybros = false;
        }

    } // конец шага 3 - определения интервалов, имеющих дефекты

*/
END:
    return result;
}
/*------------------------------------------------------------------*/
double TWorkData :: Polynom (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int j=0; j<=m; j++)
    {
        a     = CoeffArray [j];
        y     = y + a * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/*------------------------------------------------------------------*/

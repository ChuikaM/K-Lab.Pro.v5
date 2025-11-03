#include "experiment_data.h"
#include <QMessageBox>
#include <QProgressDialog>
#include <QFileDialog>
#include <QSettings>

#include "zip.h"
#include "unzip.h"
#include "DATAFILE.H"
#include "datatablestruct.h"
#include "math_methods.h"

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

#define TMP_DIR_PREFIX "TMP_"

//static TExperimentDataPrepareConfig ExperimentDataPrepareConfig;
         TExperimentDataPrepareConfig ExperimentDataPrepareConfig;

void TExperimentDataPrepareConfig :: GetDefaultValues ()
{
        Common_PolynomPower                       = PREP_COMMON_POLYNOM_POWER                  ; // 3
        Common_PolynomPowerMax                    = PREP_COMMON_POLYNOM_POWER_MAX              ; // 7

        Common_MinimalPointsForPrepare            = PREP_COMBO_MINIMAL_POINTS_COUNT            ; // 100
        Common_MinimalPointsForLocalApproximation = PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX ; //  50

        Smooth_PointsAsBase                       = PREP_SMOOTH_POINTS_AS_BASE                 ; //  20

        Prs3Combo_FirstIntervalsCount             = PREP_COMBO_FIRST_INTERVALS_COUNT           ; //  50
        Prs3Combo_MinimalIntervalsCount           = PREP_COMBO_MINIMAL_INTERVALS_COUNT         ; //  (PREP_COMBO_MINIMAL_POINTS_COUNT / PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)
        Prs3Combo_IntervalTune_K1_Limit           = PREP_COMBO_INTERVAL_TUNE_K1_LIMIT          ; //  1.2
        Prs3Combo_IntervalTune_K2_Quant           = PREP_COMBO_INTERVAL_TUNE_K2_QUANT          ; //  0.85
        Prs3Combo_IntervalTune_MinPoints          = PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE        ; //  20
        Prs3Combo_SignedInterval_DiapazonRatio    = PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF; //  0.02

        ShearCombo_ArgPolynomPower                = PREP_COMBO2_ARG_POLYNOM_POWER                  ;
        ShearCombo_ArgMinimalPointsForLocalApprox = PREP_COMBO2_ARG_MINIMAL_POINTS_FOR_LOCAL_APPROX;
        ShearCombo_ArgDeviationDetectCoef         = PREP_COMBO2_ARG_DEVIATION_DETECT_COEF          ;
        ShearCombo_ArgMaxWrongPointsCount         = PREP_COMBO2_ARG_MAX_WRONG_POINTS_COUNT         ;

        ShearCombo_ValPolynomPower                = PREP_COMBO2_VAL_POLYNOM_POWER                  ;
        ShearCombo_ValMinimalPointsForLocalApprox = PREP_COMBO2_VAL_MINIMAL_POINTS_FOR_LOCAL_APPROX;
        ShearCombo_ValDeviationDetectCoef         = PREP_COMBO2_VAL_DEVIATION_DETECT_COEF          ;
        ShearCombo_ValMaxWrongPointsCount         = PREP_COMBO2_VAL_MAX_WRONG_POINTS_COUNT         ;
}

void TExperimentDataPrepareConfig :: ReadValuesFromAppSettings ()
{
    // считывание настроек алгоритмов подготовки данных эксперимента
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));

    QString keyname = "";

    keyname = "Common_PolynomPower";
    if (settings.contains (keyname)) {SetCommon_PolynomPower (settings.value(keyname).toInt());}
//  keyname = "Common_PolynomPowerMax";
//  if (settings.contains (keyname)) {SetCommon_PolynomPowerMax (settings.value(keyname).toInt());}

    keyname = "Common_MinimalPointsForPrepare";
    if (settings.contains (keyname)) {SetCommon_MinimalPointsForPrepare (settings.value(keyname).toInt());}
    keyname = "Common_MinimalPointsForLocalApproximation";
    if (settings.contains (keyname)) {SetCommon_MinimalPointsForLocalApproximation (settings.value(keyname).toInt());}

    keyname = "Smooth_PointsAsBase";
    if (settings.contains (keyname)) {SetSmooth_PointsAsBase (settings.value(keyname).toInt());}

    keyname = "Prs3Combo_FirstIntervalsCount";
    if (settings.contains (keyname)) {SetPrs3Combo_FirstIntervalsCount (settings.value(keyname).toInt());}
    keyname = "Prs3Combo_MinimalIntervalsCount";
    if (settings.contains (keyname)) {SetPrs3Combo_MinimalIntervalsCount (settings.value(keyname).toInt());}
    keyname = "Prs3Combo_IntervalTune_K1_Limit";
    if (settings.contains (keyname)) {SetPrs3Combo_IntervalTune_K1_Limit (settings.value(keyname).toDouble());}
    keyname = "Prs3Combo_IntervalTune_K2_Quant";
    if (settings.contains (keyname)) {SetPrs3Combo_IntervalTune_K2_Quant (settings.value(keyname).toDouble());}
    keyname = "Prs3Combo_IntervalTune_MinPoints";
    if (settings.contains (keyname)) {SetPrs3Combo_IntervalTune_MinPoints (settings.value(keyname).toInt());}
    keyname = "Prs3Combo_SignedInterval_DiapazonRatio";
    if (settings.contains (keyname)) {SetPrs3Combo_SignedInterval_DiapazonRatio (settings.value(keyname).toDouble());}

    keyname = "ShearCombo_ArgPolynomPower";
    if (settings.contains (keyname)) {SetShearCombo_ArgPolynomPower (settings.value(keyname).toInt());}
    keyname = "ShearCombo_ArgMinimalPointsForLocalApprox";
    if (settings.contains (keyname)) {SetShearCombo_ArgMinimalPointsForLocalApprox (settings.value(keyname).toInt());}
    keyname = "ShearCombo_ArgDeviationDetectCoef";
    if (settings.contains (keyname)) {SetShearCombo_ArgDeviationDetectCoef (settings.value(keyname).toDouble());}
    keyname = "ShearCombo_ArgMaxWrongPointsCount";
    if (settings.contains (keyname)) {SetShearCombo_ArgMaxWrongPointsCount (settings.value(keyname).toInt());}

    keyname = "ShearCombo_ValPolynomPower";
    if (settings.contains (keyname)) {SetShearCombo_ValPolynomPower (settings.value(keyname).toInt());}
    keyname = "ShearCombo_ValMinimalPointsForLocalApprox";
    if (settings.contains (keyname)) {SetShearCombo_ValMinimalPointsForLocalApprox (settings.value(keyname).toInt());}
    keyname = "ShearCombo_ValDeviationDetectCoef";
    if (settings.contains (keyname)) {SetShearCombo_ValDeviationDetectCoef (settings.value(keyname).toDouble());}
    keyname = "ShearCombo_ValMaxWrongPointsCount";
    if (settings.contains (keyname)) {SetShearCombo_ValMaxWrongPointsCount (settings.value(keyname).toInt());}
}

void TExperimentDataPrepareConfig :: StoreValuesToAppSettings ()
{
    // запись настроек алгоритмов подготовки данных эксперимента
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));

    QString keyname = "";

    keyname = "Common_PolynomPower";
    settings.setValue (keyname, QString::number (GetCommon_PolynomPower()));
//  keyname = "Common_PolynomPowerMax";
//  settings.setValue (keyname, QString::number (GetCommon_PolynomPowerMax()));

    keyname = "Common_MinimalPointsForPrepare";
    settings.setValue (keyname, QString::number (GetCommon_MinimalPointsForPrepare()));
    keyname = "Common_MinimalPointsForLocalApproximation";
    settings.setValue (keyname, QString::number (GetCommon_MinimalPointsForLocalApproximation()));

    keyname = "Smooth_PointsAsBase";
    settings.setValue (keyname, QString::number (GetSmooth_PointsAsBase()));

    keyname = "Prs3Combo_FirstIntervalsCount";
    settings.setValue (keyname, QString::number (GetPrs3Combo_FirstIntervalsCount()));
    keyname = "Prs3Combo_MinimalIntervalsCount";
    settings.setValue (keyname, QString::number (GetPrs3Combo_MinimalIntervalsCount()));
    keyname = "Prs3Combo_IntervalTune_K1_Limit";
    settings.setValue (keyname, QString::number (GetPrs3Combo_IntervalTune_K1_Limit()));
    keyname = "Prs3Combo_IntervalTune_K2_Quant";
    settings.setValue (keyname, QString::number (GetPrs3Combo_IntervalTune_K2_Quant()));
    keyname = "Prs3Combo_IntervalTune_MinPoints";
    settings.setValue (keyname, QString::number (GetPrs3Combo_IntervalTune_MinPoints()));
    keyname = "Prs3Combo_SignedInterval_DiapazonRatio";
    settings.setValue (keyname, QString::number (GetPrs3Combo_SignedInterval_DiapazonRatio()));

    keyname = "ShearCombo_ArgPolynomPower";
    settings.setValue (keyname, QString::number (GetShearCombo_ArgPolynomPower()));
    keyname = "ShearCombo_ArgMinimalPointsForLocalApprox";
    settings.setValue (keyname, QString::number (GetShearCombo_ArgMinimalPointsForLocalApprox()));
    keyname = "ShearCombo_ArgDeviationDetectCoef";
    settings.setValue (keyname, QString::number (GetShearCombo_ArgDeviationDetectCoef()));
    keyname = "ShearCombo_ArgMaxWrongPointsCount";
    settings.setValue (keyname, QString::number (GetShearCombo_ArgMaxWrongPointsCount()));

    keyname = "ShearCombo_ValPolynomPower";
    settings.setValue (keyname, QString::number (GetShearCombo_ValPolynomPower()));
    keyname = "ShearCombo_ValMinimalPointsForLocalApprox";
    settings.setValue (keyname, QString::number (GetShearCombo_ValMinimalPointsForLocalApprox()));
    keyname = "ShearCombo_ValDeviationDetectCoef";
    settings.setValue (keyname, QString::number (GetShearCombo_ValDeviationDetectCoef()));
    keyname = "ShearCombo_ValMaxWrongPointsCount";
    settings.setValue (keyname, QString::number (GetShearCombo_ValMaxWrongPointsCount()));
}


/*==================================================================*/
/*==================================================================*/
/*                  базовый класс TExperimentData                   */
/*==================================================================*/
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TExperimentData :: TExperimentData (QObject *pParent) : QObject (pParent)
{
//  ClearData ();

    TmpUnpackDirName       = "";
    TmpFileNameFull        = "";
    TmpFileNameWithoutPath = "";
    TmpDirCheckString      = "";
/*
    pMainObject   = 0;
    pParentWidget = 0;
    if (argpMainObject)
    {
        pMainObject = argpMainObject;
        pParentWidget = pMainObject->GetpCommonParentWidget ();
    }
*/
    DBDirName   = "";
    ClearError ();

    CommonSampleHeight_mm   = -1.0;
    CommonSampleDiameter_mm = -1.0;
    CommonFiltrationType    =  0  ;

    PrepXYDataArray.clear ();

    pParentWidget = 0;
    DebugFlag = false;
}
/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TExperimentData :: ~TExperimentData ()
{
}
/*------------------------------------------------------------------*/
/* формирование имени для нового архивного файла                    */
/* на основании имени исходного внешнего источника                  */
/* данных (внешнего файла)                                          */
/*------------------------------------------------------------------*/
QString TExperimentData :: MakeNewArchiveFileName (QString ExtSourceName)
{
    ClearError ();

    QFileInfo src_file_info (ExtSourceName);

    // нахождение имени, под которым будет сохранён файл
    // имена файлов имеют вид YYYYMMDDNNNN.xxx.zip, где
    // YYYY - текущий год
    // MM   - текущий месяц
    // DD   - текущий день
    // NNNN - порядковый номер файла среди файлов, добавленных в текущем дне
    // xxx  - расширение исходного файла (например, csv)
    // zip  - расширение архива zip
    // Соответственно, для формирования имени нужно установить текущую дату,
    // после чего получить список всех файлов, в названии которых указана
    // текущая дата и найти максимальный порядковый номер. Номер нового файла
    // будет на 1 больше.
    QString dest_file;
    QString yyyy, mm, dd;
    int number;
    QString number_str;
    yyyy = QString :: number (QDateTime::currentDateTime().date().year ());
    mm   = QString :: number (QDateTime::currentDateTime().date().month()); if (mm.size() < 2) mm = QString("0") + mm;
    dd   = QString :: number (QDateTime::currentDateTime().date().day  ()); if (dd.size() < 2) dd = QString("0") + dd;
//  QString db_dir = pMainObject->GetDBDirPath ();
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1800:0001");
        return QString ();
    }
    QString db_dir = DBDirName;

    // первоначально порядковый номер устанавливаем в 1
    number = 1;
    // получаем текущий путь и "открываем" папку
    QDir        dir (db_dir); // передаём в конструктор строку
    QStringList file_filter ; // имя фильтра
    file_filter << (yyyy + mm + dd + QString("*.*")); // фильтруем файлы, добавленные только за текущий день
    QFileInfoList list = dir.entryInfoList (file_filter, QDir::Files); // указываем что нас интересуют только файлы
    for (int i=0; i<list.count(); i++)
    {
        QFileInfo fileinfo; // сюда будем считывать элементы
        fileinfo = list [i];
        QString curr_base_name = fileinfo.baseName ();
        QString curr_num_str = "";
        // проходим по всем символам имени файла, которые идут после даты,
        // до тех пор, пока эти символы - цифры. Копируем эти символы в
        // строку для дальнейшего получения из неё порядкового номера
        // текущего файла
        for (int j=8; j<curr_base_name.size(); j++)
        {
            QChar c = curr_base_name.at(j);
            if (c.isDigit()) curr_num_str = curr_num_str + QString(c);
            else             break; // если символ не цифра, то завершается выбор порядкового номера из имени текущего файла
        }
        // если какой-то порядковый номер удалось выявить, то
        if (curr_num_str.size() > 0)
        {
            // переводим строку с порядковым номером в число
            bool convert_result;
            int curr_num = curr_num_str.toInt (&convert_result, 10);
            // если число больше того порядкового номера, который сейчас считается максимальным, меняем максимальный
            if (convert_result)
            {
                if (curr_num >= number) number = curr_num + 1;
            }
        }
    }
    // переводим найденный порядковый номер в строку
    number_str = QString :: number (number);
    if (number_str.size() < 2) number_str = QString("0") + number_str;
    if (number_str.size() < 3) number_str = QString("0") + number_str;
    if (number_str.size() < 4) number_str = QString("0") + number_str;

    // окончательно формируем имя нового файла в хранилище данных (включая полный путь и расширение zip)
    dest_file = yyyy + mm + dd + number_str;
    dest_file = dest_file + "." + src_file_info.completeSuffix ();
/* !!!ATT!!! вариант хранения абсолютных путей в БД
    if (db_dir.right(1) == "/") dest_file = db_dir       + dest_file;
    else                        dest_file = db_dir + "/" + dest_file;
*/
    dest_file = dest_file + ".zip";

    return dest_file;
}



/*------------------------------------------------------------------*/
/* распаковка архивного файла с данными эксперимента во врем. файл  */
/*------------------------------------------------------------------*/
bool TExperimentData :: UnpackDataFile (QString ArchiveFileName)
{
    ClearError ();

    // ----- создаётся временный каталог, куда распаковывается файл с данными эксперимента -----

    // выбирается имя для временной директории, куда будет разархивироваться файл
    TmpUnpackDirName = "";
    int i = 0;

    if (DBDirName.isEmpty())
    {
        SetError ("Не получить данные эксперимента\nКод ошибки: 2100:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (ArchiveFileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    while (true)
    {
        // выбираем подкаталог для временного файла на основе имени архивного файла
//      QFileInfo file_info (ArchiveFileName);
//      TmpUnpackDirName = file_info.absoluteDir().absolutePath() + "/" +
        TmpUnpackDirName = db_dir + "/" +
                           TMP_DIR_PREFIX +
                           file_info.fileName() +
                           ".DIR" +
                           QString::number (i);
//      TmpDirCheckString = file_info.absoluteDir().absolutePath() + "/" +
        TmpDirCheckString = db_dir + "/" +
                           TMP_DIR_PREFIX;
        // перед созданием временного подкаталога для разархивированного файла,
        // проверяем, нет ли уже подкаталога с таким же именем
        QFileInfo temp_unzipdirinfo (TmpUnpackDirName);
        if (!temp_unzipdirinfo.exists()) break;
        // если оказалось, что такой подкаталог уже есть, то корректируем
        // имя временного подкаталога и пробуем снова (максимум 20 раз)
        i++;
        if (i > 20)
        {
//          QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0014");
//          ErrorString = "Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0014";
            SetError ("Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0014");

            return false;
        }
    }

    // открываем архивный файл
    UnZip::ErrorCode ec;
    UnZip            uz;
//  ec = uz.openArchive (ArchiveFileName);
    ec = uz.openArchive (arc_file_fullname);
    if (ec != UnZip::Ok)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось считать данные эксперимента из архива\nКод ошибки: 1600:0011");
//      ErrorString = "Не удалось считать данные эксперимента из архива\nКод ошибки: 1600:0011";
        SetError ("Не удалось считать данные эксперимента из архива\nКод ошибки: 1600:0011");
        return false;
    }

    // узнаём имя файла, содержащегося внутри архива
    TmpFileNameFull        = "";
    TmpFileNameWithoutPath = "";
    QList <UnZip::ZipEntry> zip_list = uz.entryList ();
    if (zip_list.count() <= 0)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0015");
//      ErrorString = "Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0015";
        SetError ("Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0015");
        return false;
    }
    TmpFileNameWithoutPath = zip_list.at(0).filename; // если почему-то в архиве оказалось несколько файлов, используется 1-ый из них
    TmpFileNameFull        = TmpUnpackDirName + "/" + TmpFileNameWithoutPath;

    // разархивируем данные эксперимента
    ec = uz.extractAll (TmpUnpackDirName);
    if (ec != UnZip::Ok)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0012");
//      ErrorString = "Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0012";
        SetError ("Не удалось считать данные эксперимента из архива\nКод ошибки: 1500:0012");
        return false;
    }

    return true ;
}


/*------------------------------------------------------------------*/
/* удаление временного файла/каталога после распаковки и считывания */
/* данных                                                           */
/*------------------------------------------------------------------*/
bool TExperimentData :: RemoveTmp ()
{
    ClearError ();

    // проверяем, что имя временного каталога допустимо
    // чтобы не удалить чего нибудь лишнего
    int prefix_size = QString (TMP_DIR_PREFIX).size();
    int dirchk_size = TmpDirCheckString.size ();
    if (dirchk_size <= prefix_size)             return false;
    if (TmpUnpackDirName.size() <= prefix_size) return false;
    if (TmpUnpackDirName.size() <= dirchk_size) return false;
    QString real_prefix = TmpUnpackDirName.left (dirchk_size).right (prefix_size);
    if (real_prefix != QString(TMP_DIR_PREFIX)) return false;

    // удаляем временный разархивированный файл
    QDir temp_unzipdir (TmpUnpackDirName);
    temp_unzipdir.removeRecursively();

    return true ;
}

/*------------------------------------------------------------------*/
/* считывание данных из архивных файлов программы                   */
/*------------------------------------------------------------------*/
bool TExperimentData :: ReadFromArchiveFile (QString ArchiveFileName)
{
    // ----- Предварительная очистка данных -----
    ClearData ();

    // ----- распаковка архивного файла во временный каталог -----
    if (!UnpackDataFile (ArchiveFileName)) return false;

    // ----- считывание распакованного файла с данными -----
    if (!ReadDataFormFileWithInternalFormat (TmpFileNameFull)) return false;

    // ----- удаление временного распакованного файла -----
    if (!RemoveTmp()) return false;

    return true;
}
/*------------------------------------------------------------------*/
/* запись данных в архивные файлы программы                         */
/*------------------------------------------------------------------*/
bool TExperimentData :: WriteToArchiveFile  (QString ArchiveFileName)
{
    ClearError ();

    // ----- Создание временного файла, куда будут записаны данные эксперимента в незапакованном виде -----

    // выбирается имя для временной директории, куда будет разархивироваться файл
    TmpUnpackDirName = "";
    int i = 0;

    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (ArchiveFileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    while (true)
    {
        // выбираем подкаталог для временного файла на основе имени архивного файла
//      QFileInfo file_info (arc_file_fullname);
//      TmpUnpackDirName = file_info.absoluteDir().absolutePath() + "/" +
        TmpUnpackDirName = db_dir + "/" +
                           TMP_DIR_PREFIX +
                           file_info.fileName() +
                           ".DIR" +
                           QString::number (i);
//      TmpDirCheckString = file_info.absoluteDir().absolutePath() + "/" +
        TmpDirCheckString = db_dir + "/" +
                           TMP_DIR_PREFIX;
        // перед созданием временного подкаталога для разархивированного файла,
        // проверяем, нет ли уже подкаталога с таким же именем
        QFileInfo temp_unzipdirinfo (TmpUnpackDirName);
        if (!temp_unzipdirinfo.exists()) break;
        // если оказалось, что такой подкаталог уже есть, то корректируем
        // имя временного подкаталога и пробуем снова (максимум 20 раз)
        i++;
        if (i > 20)
        {
//          QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось сохранить данные в базе\nКод ошибки: 1500:0015");
            SetError ("Не удалось сохранить данные в базе\nКод ошибки: 1500:0015");
            return false;
        }
    }

    QDir tmp_dir;
    tmp_dir.mkpath (TmpUnpackDirName);
    TmpFileNameWithoutPath = "tmp.txt";
    QString tmp_filename = TmpUnpackDirName + "/" + TmpFileNameWithoutPath;

    // ----- Запись данных во временный файл                               -----

    bool write_result = WriteDataToFileWithInternalFormat  (tmp_filename);
    if (!write_result) return false;

    // ----- сжатие временного файла zip-архиватором с сохранением сжатого файла в архиве -----

    Zip::ErrorCode ec;
    Zip uz;

    // создаётся пустой файл архива
    ec = uz.createArchive (arc_file_fullname);
    if (ec != Zip::Ok)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0011");
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0011");
        return false;
    }
    // задаётся пароль (сейчас пока не работает)
//  uz.setPassword (QString ("LIGA"));
    // скопированный добавляется в созданный файл архива
    ec = uz.addFile (tmp_filename);
    if (ec != Zip::Ok)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0012");
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0012");
        return false;
    }
    // комментарий архива (на всякий случай)
    uz.setArchiveComment ("This archive has been created using OSDaB Zip (http://osdab.42cows.org/).");
    // закрывается файл архива
    if (uz.closeArchive() != Zip::Ok)
    {
//      QMessageBox :: warning (pParentWidget, "Ошибка!","Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0013");
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1700:0013");
        return false;
    }

    // ----- Удаление временного каталога и файла -----
    if (!RemoveTmp()) return false;

    return true ;
}


/*------------------------------------------------------------------*/
/* поиск максимальных/минимальных значений данных                   */
/*------------------------------------------------------------------*/
bool TExperimentData :: GetParamMaxValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_max; PointIdx = i_max;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
bool TExperimentData :: GetParamMinValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_min; PointIdx = i_min;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}

/*==================================================================*/
/*==================================================================*/
/*                   класс TExperimentData_Prs3                     */
/*==================================================================*/
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TExperimentData_Prs3 :: TExperimentData_Prs3 (QObject *pParent) : TExperimentData (pParent)
{
    ClearData ();
    StoreGeoTekExportFields_Test    ();
    StoreGeoTekExportFields_General ();
}
/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TExperimentData_Prs3 :: ~TExperimentData_Prs3 ()
{
}

bool TExperimentData_Prs3 :: ReadDataFormFileWithInternalFormat (QString FileName)
{
    // ----- считывание распакованного файла с данными -----
    // !!!ATT!!! в настоящее время используется тот же формат, что и в выгрузках ГеоТек
    if (!ReadFromExtFile_GeoTek (FileName)) return false;
    return true ;
}
bool TExperimentData_Prs3 :: WriteDataToFileWithInternalFormat  (QString FileName)
{
    // ----- Запись данных во временный файл        -----
    // ----- !!!ATT!!! временно используется формат -----
    // -----           хранения файлов, основанный  -----
    // -----           на формате ГеоТек            -----

    QFile tmp_file (FileName);

    // Открытие временного файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в базе\nКод ошибки: 1700:0014");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    one_line = one_line + QString("Time"                  ) + QString("\t");   // 1
    one_line = one_line + QString("Action"                ) + QString("\t");   // 2
    one_line = one_line + QString("Action_Changed"        ) + QString("\t");   // 3
    one_line = one_line + QString("SampleHeight_mm"       ) + QString("\t");   // 4
    one_line = one_line + QString("SampleDiameter_mm"     ) + QString("\t");   // 5
    one_line = one_line + QString("Deviator_kPa"          ) + QString("\t");   // 6
    one_line = one_line + QString("VerticalDeformation_mm") + QString("\t");   // 7
    one_line = one_line + QString("CellPress_kPa"         ) + QString("\t");   // 8
    one_line = one_line + QString("CellVolume_mm3"        ) + QString("\t");   // 9
    one_line = one_line + QString("PorePress_kPa"         ) + QString("\t");   // 10
    one_line = one_line + QString("PoreVolume_mm3"        ) + QString("\t");   // 11
    one_line = one_line + QString("VerticalPress_kPa"     ) + QString("\t");   // 12
    one_line = one_line + QString("Trajectory"            ) + QString("\t");   // 13
//  one_line = one_line + QString("Epsilon1"              ) + QString("\n");   // 14
    one_line = one_line + QString("Epsilon1"              ) + QString("\t");   // 14
    one_line = one_line + QString("EpsilonV"              ) + QString("\n");   // 14
//  one_line = one_line + QString("EpsilonV"              ) + QString("\t");   // 14
//  one_line = one_line + QString("Epsilon3"              ) + QString("\n");   // 14
//  one_line = one_line + QString("ShearDeform_mm"        ) + QString("\t");   // 15
//  one_line = one_line + QString("ShearPressure_kPa"     ) + QString("\n");   // 16

    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        one_line = one_line + QString::number(Data.at(i).TimeSec               ) + QString("\t");   // 1  "Time"
        one_line = one_line + Data.at(i).ActionString ()                         + QString("\t");   // 2  "Action"
        one_line = one_line + Data.at(i).Action_ChangedString ()                 + QString("\t");   // 3  "Action_Changed"
        one_line = one_line + QString::number(Data.at(i).SampleHeight_mm       ) + QString("\t");   // 4  "SampleHeight_mm"
        one_line = one_line + QString::number(Data.at(i).SampleDiameter_mm     ) + QString("\t");   // 5  "SampleDiameter_mm"
        one_line = one_line + QString::number(Data.at(i).Deviator_kPa          ) + QString("\t");   // 6  "Deviator_kPa"
        one_line = one_line + QString::number(Data.at(i).VerticalDeformation_mm) + QString("\t");   // 7  "VerticalDeformation_mm"
        one_line = one_line + QString::number(Data.at(i).CellPress_kPa         ) + QString("\t");   // 8  "CellPress_kPa"
        one_line = one_line + QString::number(Data.at(i).CellVolume_mm3        ) + QString("\t");   // 9  "CellVolume_mm3"
        one_line = one_line + QString::number(Data.at(i).PorePress_kPa         ) + QString("\t");   // 10 "PorePress_kPa"
        one_line = one_line + QString::number(Data.at(i).PoreVolume_mm3        ) + QString("\t");   // 11 "PoreVolume_mm3"
        one_line = one_line + QString::number(Data.at(i).VerticalPress_kPa     ) + QString("\t");   // 12 "VerticalPress_kPa"
        one_line = one_line + Data.at(i).TrajectoryString ()                     + QString("\t");   // 13 "Trajectory"
        one_line = one_line + QString::number(Data.at(i).Epsylon1              ) + QString("\t");   // 14 "epsilon1"
//      one_line = one_line + QString::number(Data.at(i).EpsylonV              ) + QString("\t");   // 14 "epsilonV"
//      one_line = one_line + QString::number(Data.at(i).Epsylon3              ) + QString("\n");   // 14 "epsilon3"
        one_line = one_line + QString::number(Data.at(i).EpsylonV              ) + QString("\n");   // 14 "epsilonV"
//      one_line = one_line + QString::number(Data.at(i).Epsylon1              ) + QString("\t");   // 14 "epsilon1"
//      one_line = one_line + QString::number(Data.at(i).ShearDeform_mm        ) + QString("\t");   // 15 "ShearDeform_mm"
//      one_line = one_line + QString::number(Data.at(i).ShearPressure_kPa     ) + QString("\n");   // 16 "ShearPressure_kPa"

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

bool TExperimentData_Prs3 :: WriteDataToFileWithFormatGeoTekXML (QString XMLFileName)
{
    // # Создание поддиректорий Execute, General, Test в той директории, где находится XML-файл

    // ## Находим полный путь к XML-файлу без имени самого файла
    QString xml_dir_path = QFileInfo(XMLFileName).path ();

    // ## создаём требуемые поддиректории
    QString dir_path_execute = xml_dir_path + "/" + "Execute";
    QString dir_path_general = xml_dir_path + "/" + "General";
    QString dir_path_test    = xml_dir_path + "/" + "Test"   ;
    QDir dir;
    if (!dir.mkpath (dir_path_execute)) return false;
    if (!dir.mkpath (dir_path_general)) return false;
    if (!dir.mkpath (dir_path_test   )) return false;
    if (!dir.exists (dir_path_execute)) return false;
    if (!dir.exists (dir_path_general)) return false;
    if (!dir.exists (dir_path_test   )) return false;

    // # Создание и запись основного CSV-файла выгрузки

    QString test_file_name = dir_path_test + "/" + "Test.1.log";
    if (!WriteDataToFileWithFormatGeoTekCSV_Test (test_file_name)) return false;

    // # Создание и запись вспомогательного CSV-файла General

    QString general_file_name = dir_path_general + "/" + "General.1.log";
    if (!WriteDataToFileWithFormatGeoTekCSV_General (general_file_name)) return false;

    // # Создание файла XML

    // Открываем файл для Записи с помощью пути, указанного в filename
    QFile file (XMLFileName);
    file.open (QIODevice::WriteOnly);

    // Создаем объект, с помощью которого осуществляется запись в файл XML
    QXmlStreamWriter xmlWriter   (&file);
    xmlWriter.setAutoFormatting  (true);  // Устанавливается автоформатирование текста
    xmlWriter.writeStartDocument ();      // Запускается запись в документ
    xmlWriter.writeStartElement  ("LogProject");   // Записывается первый элемент с его именем
    xmlWriter.writeAttribute     ("createSubfolder", QString("false"  ));
    xmlWriter.writeAttribute     ("version"        , QString("1.0.0.0"));
    xmlWriter.writeAttribute     ("schema"         , QString(""       ));

    // создаётся раздел общих свойств - тэг Properties
    xmlWriter.writeStartElement  ("Properties");
    {
        // свойство LoadSchema
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("LoadSchema"));
        xmlWriter.writeAttribute     ("value",  QString("&lt;?xml version=&quot;"
                                                        "1.0&quot; encoding=&quot;"
                                                        "utf-16&quot;?&gt;&lt;Root&gt;&lt;"
                                                        "e name=&quot;Root&quot; type=&quot;"
                                                        "Geotek.ASIS.Triaxial.Disperse.A.EM.EM_3.BlowerASchema&quot;"
                                                        "&gt;&lt;e name=&quot;BackPressureSaturationSchema&quot;"
                                                        " type=&quot;Geotek.ASIS.Core.LoadSchema.CommonSchemas.BackPressureSaturationSchema&quot;"
                                                        " /&gt;&lt;e name=&quot;CellConsolidationTime&quot; type=&quot;System.TimeSpan&quot;"
                                                        " value=&quot;00:00:01&quot; /&gt;&lt;e name=&quot;"
                                                        "CellMaxPress&quot; type=&quot;System.Single&quot;"
                                                        " value=&quot;450&quot; /&gt;&lt;e name=&quot;CellMaxPressConsolidationTime&quot;"
                                                        " type=&quot;System.TimeSpan&quot; value=&quot;00:00:01&quot;"
                                                        " /&gt;&lt;e name=&quot;CellMaxPressStage&quot; type=&quot;System.Single&quot;"
                                                        " value=&quot;450&quot; /&gt;&lt;e name=&quot;CellPress&quot;"
                                                        " type=&quot;System.Single&quot; value=&quot;1&quot; /&gt;&lt;e name=&quot;"
                                                        "CountOfVerticalUnloadingCycles&quot; type=&quot;System.Int32&quot;"
                                                        " value=&quot;1&quot; /&gt;&lt;e name=&quot;DomesticUnloadPress&quot;"
                                                        " type=&quot;System.Single&quot; value=&quot;1350&quot; /&gt;&lt;"
                                                        "e name=&quot;HasByStageVerticalLoad&quot; type=&quot;System.Boolean&quot;"
                                                        " value=&quot;False&quot; /&gt;&lt;e name=&quot;HasContinuousVerticalLoad&quot;"
                                                        " type=&quot;System.Boolean&quot; value=&quot;True&quot; /&gt;&lt;e name=&quot;"
                                                        "HasRPSEnabled&quot; type=&quot;System.Boolean&quot; value=&quot;False&quot;"
                                                        " /&gt;&lt;e name=&quot;HasRwoDrainEnabled&quot; type=&quot;System.Boolean&quot;"
                                                        " value=&quot;True&quot; /&gt;&lt;e name=&quot;HasVerticalLoadSpeedDefined&quot;"
                                                        " type=&quot;System.Boolean&quot; value=&quot;False&quot; /&gt;&lt;e name=&quot;"
                                                        "HasVerticalUnloading&quot; type=&quot;System.Boolean&quot; value=&quot;True&quot;"
                                                        " /&gt;&lt;e name=&quot;RPSStage&quot; type=&quot;System.Single&quot; value=&quot;"
                                                        "1&quot; /&gt;&lt;e name=&quot;VerticalDeformationLimit&quot; type=&quot;"
                                                        "System.Single&quot; value=&quot;19&quot; /&gt;&lt;e name=&quot;"
                                                        "VerticalDeformationSpeed&quot; type=&quot;System.Single&quot;"
                                                        " value=&quot;0,005&quot; /&gt;&lt;e name=&quot;VerticalPressLimit&quot;"
                                                        " type=&quot;System.Single&quot; value=&quot;3500&quot; /&gt;&lt;e name=&quot;"
                                                        "VerticalPressLimitEnabled&quot; type=&quot;System.Boolean&quot; value=&quot;"
                                                        "False&quot; /&gt;&lt;e name=&quot;VerticalStabilizationSchema&quot;"
                                                        " type=&quot;Geotek.ASIS.Core.LoadSchema.CommonSchemas.StabilizationSchema&quot;"
                                                        "&gt;&lt;e name=&quot;Speed&quot; type=&quot;System.Single&quot;"
                                                        " value=&quot;0,038&quot; /&gt;&lt;e name=&quot;Time&quot; type=&quot;"
                                                        "System.TimeSpan&quot; value=&quot;1.00:00:00&quot; /&gt;&lt;/e&gt;&lt;"
                                                        "e name=&quot;VerticalStage&quot; type=&quot;System.Single&quot; value=&quot;"
                                                        "15&quot; /&gt;&lt;e name=&quot;VolumeStabilizationSchema&quot; type=&quot;"
                                                        "Geotek.ASIS.Core.LoadSchema.CommonSchemas.StabilizationSchema&quot;&gt;&lt;"
                                                        "e name=&quot;Speed&quot; type=&quot;System.Single&quot; value=&quot;0,9&quot;"
                                                        " /&gt;&lt;e name=&quot;Time&quot; type=&quot;System.TimeSpan&quot;"
                                                        " value=&quot;06:00:00&quot; /&gt;&lt;/e&gt;&lt;/e&gt;&lt;/Root&gt;"));
        xmlWriter.writeEndElement ();

        // свойство measurerArticul
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("measurerArticul"));
        xmlWriter.writeAttribute     ("value",  QString("ГТ 2.0.5"));
        xmlWriter.writeEndElement ();

        // свойство measurerText
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("measurerText"));
        xmlWriter.writeAttribute     ("value",  QString("Устройство осевого нагружения ГТ 2.0.5-2Э"));
        xmlWriter.writeEndElement ();

        // свойство startTime
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("startTime"));
        xmlWriter.writeAttribute     ("value",  QString("01.01.1970 00:00:00"));
        xmlWriter.writeEndElement ();

        // свойство testKey
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("testKey"));
        xmlWriter.writeAttribute     ("value",  QString("ГТ 7.3.41-1"));
        xmlWriter.writeEndElement ();

        // свойство testTitle
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("testTitle"));
        xmlWriter.writeAttribute     ("value",  QString("Метод трехосного сжатия КД с камерой т.А определение деформационных характеристик"));
        xmlWriter.writeEndElement ();
    }
    xmlWriter.writeEndElement ();

    // создаётся раздел описателей логфайлов - тэг Logs
    xmlWriter.writeStartElement  ("Logs");
    {
        // описатель файла General
        xmlWriter.writeStartElement  ("Log");
        xmlWriter.writeAttribute     ("createSubfolder", QString("true"   ));
        xmlWriter.writeAttribute     ("maxFileSize"    , QString("8388608"));
        xmlWriter.writeAttribute     ("name"           , QString("General"));
        xmlWriter.writeAttribute     ("ext"            , QString("log"    ));
        xmlWriter.writeAttribute     ("culture"        , QString("ru-RU"  ));

            xmlWriter.writeStartElement  ("Properties");
            xmlWriter.writeEndElement ();

            xmlWriter.writeStartElement  ("Columns");

            for (int i=0; i<GeoTekExportFields_General.count(); i++)
            {
                xmlWriter.writeStartElement  ("LogColumn");
                xmlWriter.writeAttribute     ("name"        , GeoTekExportFields_General.at(i).name        );
                xmlWriter.writeAttribute     ("caption"     , GeoTekExportFields_General.at(i).caption     );
                xmlWriter.writeAttribute     ("csType"      , GeoTekExportFields_General.at(i).csType      );
                xmlWriter.writeAttribute     ("formatString", GeoTekExportFields_General.at(i).formatString);


                    xmlWriter.writeStartElement  ("Properties");
                    xmlWriter.writeEndElement ();    // Properties

                xmlWriter.writeEndElement ();    // LogColumn
            }

            xmlWriter.writeEndElement ();    // Columns

        xmlWriter.writeEndElement (); // Log

        // описатель файла Test
        xmlWriter.writeStartElement  ("Log");
        xmlWriter.writeAttribute     ("createSubfolder", QString("true"   ));
        xmlWriter.writeAttribute     ("maxFileSize"    , QString("8388608"));
        xmlWriter.writeAttribute     ("name"           , QString("Test"   ));
        xmlWriter.writeAttribute     ("ext"            , QString("log"    ));
        xmlWriter.writeAttribute     ("culture"        , QString("ru-RU"  ));

            xmlWriter.writeStartElement  ("Properties");
            xmlWriter.writeEndElement ();

            xmlWriter.writeStartElement  ("Columns");

            for (int i=0; i<GeoTekExportFields_Test.count(); i++)
            {
                xmlWriter.writeStartElement  ("LogColumn");
                xmlWriter.writeAttribute     ("name"        , GeoTekExportFields_Test.at(i).name        );
                xmlWriter.writeAttribute     ("caption"     , GeoTekExportFields_Test.at(i).caption     );
                xmlWriter.writeAttribute     ("csType"      , GeoTekExportFields_Test.at(i).csType      );
                xmlWriter.writeAttribute     ("formatString", GeoTekExportFields_Test.at(i).formatString);


                    xmlWriter.writeStartElement  ("Properties");
                    xmlWriter.writeEndElement ();    // Properties

                xmlWriter.writeEndElement ();    // LogColumn
            }

            xmlWriter.writeEndElement ();    // Columns

        xmlWriter.writeEndElement (); // Log

    }
    xmlWriter.writeEndElement ();    // Logs

    // Закрывается тег первого элемента
    xmlWriter.writeEndElement ();
    // Завершается запись в документ
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл

    return true ;
}

bool TExperimentData_Prs3 :: WriteDataToFileWithFormatGeoTekCSV_Test (QString CSVFileName)
{
    // ----- Запись данных в CSV-файл выгрузки ГеоТек (обычно это Test.1.log) -----

    QFile tmp_file (CSVFileName);

    // Открытие файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в файле выгрузки\nКод ошибки: 1700:0101");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    for (int i = 0; i<GeoTekExportFields_Test.count(); i++)
    {
        one_line = one_line + GeoTekExportFields_Test.at (i).name;
        if (i<(GeoTekExportFields_Test.count()-1)) one_line = one_line + QString("\t");
        else                                       one_line = one_line + QString("\t\r\n");
    }
    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        for (int j = 0; j<GeoTekExportFields_Test.count(); j++)
        {
            QString value;

            // дополнительная обработка поля Action:
            // дело в том, что сейчас при импорте данных из выгрузок Лига, эти поля не заполняются.
            // !!!ATT!!! в будущем следует сделать правильное заполнение этого поля и поля Action_Changed
            //           при импорте данных эксперимента из выгрузки Лига
            QString action_string = Data.at(i).ActionString ();
            if ((action_string.isEmpty()) || (action_string == QString("")) || (action_string == QString()))
            {
                // если поле не заполнено, то
                if (true )
                {
                    // если идёт кинематическое нагружение, то пишем в Action значение "WaitLimit"
                    action_string = QString ("WaitLimit");
                }
            }


            if (0);
            else if (GeoTekExportFields_Test.at (j).name == QString("Time"                  )) value = QString::number(Data.at(i).TimeSec                   ).replace (".", ",");   // 1  "Time"
//          else if (GeoTekExportFields_Test.at (j).name == QString("Action"                )) value = Data.at(i).ActionString ()                                               ;   // 2  "Action"
            else if (GeoTekExportFields_Test.at (j).name == QString("Action"                )) value = action_string                                                            ;   // 2  "Action"
            else if (GeoTekExportFields_Test.at (j).name == QString("Action_Changed"        )) value = Data.at(i).Action_ChangedString ()                                       ;   // 3  "Action_Changed"
            else if (GeoTekExportFields_Test.at (j).name == QString("SampleHeight_mm"       )) value = QString::number(Data.at(i).SampleHeight_mm           ).replace (".", ",");   // 4  "SampleHeight_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("SampleDiameter_mm"     )) value = QString::number(Data.at(i).SampleDiameter_mm         ).replace (".", ",");   // 5  "SampleDiameter_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("Deviator_kPa"          )) value = QString::number(Data.at(i).Deviator_kPa              ).replace (".", ",");   // 6  "Deviator_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalDeformation_mm")) value = QString::number(Data.at(i).VerticalDeformation_mm    ).replace (".", ",");   // 7  "VerticalDeformation_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellPress_kPa"         )) value = QString::number(Data.at(i).CellPress_kPa             ).replace (".", ",");   // 8  "CellPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellVolume_mm3"        )) value = QString::number(Data.at(i).CellVolume_mm3            ).replace (".", ",");   // 9  "CellVolume_mm3"
            else if (GeoTekExportFields_Test.at (j).name == QString("PorePress_kPa"         )) value = QString::number(Data.at(i).PorePress_kPa             ).replace (".", ",");   // 10 "PorePress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("PoreVolume_mm3"        )) value = QString::number(Data.at(i).PoreVolume_mm3            ).replace (".", ",");   // 11 "PoreVolume_mm3"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalPress_kPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa         ).replace (".", ",");   // 12 "VerticalPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("Trajectory"            )) value = Data.at(i).TrajectoryString ()                                           ;   // 13 "Trajectory"
            else if (GeoTekExportFields_Test.at (j).name == QString("Deviator_MPa"          )) value = QString::number(Data.at(i).Deviator_kPa / 1000.0     ).replace (".", ",");   // 14 "Deviator_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalPress_MPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa / 1000.0).replace (".", ",");   // 15 "VerticalPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellPress_MPa"         )) value = QString::number(Data.at(i).CellPress_kPa / 1000.0    ).replace (".", ",");   // 15 "CellPress_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("PorePress_MPa"         )) value = QString::number(Data.at(i).PorePress_kPa / 1000.0    ).replace (".", ",");   // 15 "PorePress_MPa"
            else continue;

            one_line = one_line + value;
            if (j<(GeoTekExportFields_Test.count()-1)) one_line = one_line + QString("\t");
            else                                       one_line = one_line + QString("\t\r\n");
        }

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

bool TExperimentData_Prs3 :: WriteDataToFileWithFormatGeoTekCSV_General (QString CSVFileName)
{
    // ----- Запись данных в вспомогательный General CSV-файл ГеоТек (обычно это General.1.log) -----

    QFile tmp_file (CSVFileName);

    // Открытие файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в вспомогательный General-файл\nКод ошибки: 1700:0102");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    for (int i = 0; i<GeoTekExportFields_General.count(); i++)
    {
        one_line = one_line + GeoTekExportFields_General.at (i).name;
        if (i<(GeoTekExportFields_General.count()-1)) one_line = one_line + QString("\t");
        else                                          one_line = one_line + QString("\t\r\n");
    }
    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    one_line = "";
    for (int j = 0; j<GeoTekExportFields_General.count(); j++)
    {
        QString value;

        if (0);
        else if (GeoTekExportFields_General.at (j).name == QString("SampleHeight_mm"       )) value = QString::number(GetSampleHeight_mm   ()).replace (".", ",");   // 4  "SampleHeight_mm"
        else if (GeoTekExportFields_General.at (j).name == QString("SampleDiameter_mm"     )) value = QString::number(GetSampleDiameter_mm ()).replace (".", ",");   // 5  "SampleDiameter_mm"
        else continue;

        one_line = one_line + value;
        if (j<(GeoTekExportFields_General.count()-1)) one_line = one_line + QString("\t");
        else                                          one_line = one_line + QString("\t\r\n");
    }

    tmp_file.write (one_line.toLocal8Bit ());

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* -----   считывание данных из внешних источников (импорт)   ----- */
/* -----   !!!ATT!!! для поддержки импорта новых типов        ----- */
/* -----             источников данных, добавить сюда         ----- */
/* -----             соответствующие методы                   ----- */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки Лига                         */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: ReadFromExtFile_Liga   (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_liga_file;


    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_mode     = -1;    ///< Описание текущего режима (этапа) испытаний
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_pore_press     = -1;    ///< Поровое давление в кПа
    int col_no_counter_press  = -1;    ///< Противодавление в кПа
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация

    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3
/*
    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
*/
    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_liga_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_liga_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_liga_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_liga_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_liga_file, (char *)" ");
    DataFile_SetComment      (p_liga_file, (char *)"#");
    DataFile_SetDecimalPoint (p_liga_file, ',');
/*
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (FileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    strcpy (filename, arc_file_fullname.toLocal8Bit().constData());
*/
    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_liga_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1901:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";


    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_liga_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_liga_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "Mode"                  ) == 0) col_no_mode     = i;
            else if (strcmp (substr, "Step"                  ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPressure_kPa"  ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "CellPressure_kPa"      ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "PorePressure_kPa"      ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "CounterPressure_kPa"   ) == 0) col_no_counter_press  = i;
            else if (strcmp (substr, "VerticalDeform_mm"     ) == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;
/*
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;
*/    /*
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
*/
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;

            Q_UNUSED (col_no_height  )
            Q_UNUSED (col_no_diameter)
            Q_UNUSED (col_no_epsylon )
            Q_UNUSED (col_no_deviator)
            Q_UNUSED (col_no_action  )
            Q_UNUSED (col_no_action_changed)
            Q_UNUSED (col_no_trajectory    )

            Q_UNUSED (col_no_deviator_mpa)
            Q_UNUSED (col_no_sigma_mpa   )
            Q_UNUSED (col_no_sigma3_mpa  )
            Q_UNUSED (col_no_pore_press_mpa )
            Q_UNUSED (col_no_cell_volume_cm3)
            Q_UNUSED (col_no_pore_volume_cm3)
        }
    }
    while (0);

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_liga_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_TriaxialCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_liga_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.TimeSec = val * 60.0;    /// @warning !!!ATT!!! в файлах формата Liga время даётся в минутах, а не в секундах
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Mode (столбец 2)
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
/*
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjReconsolidationWoDrain;
*/
                    if (0);
                    else if (strcmp (substr, "Saturation"            ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "ConsolidationAlt"      ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;

//                  else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "StaticDeviator"        ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicRockyDeviator") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "LoadingStatic"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "LoadingKinematic"      ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;    // остался от каких-то предыдущих вариантов
                }
            }
            // значение поля Step (столбец 3)
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля VerticalPress_kPa (столбец 4)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
                //             содержит значение девиатора, а не чистого вертикального
                //             напряжения. Поэтому мы заносим значение столбца 4 в поле
                //             Deviator, а поле VerticalPress будет рассчитано ниже
//              if (!err_code) rec.VerticalPress_kPa = val;
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля CellPress_kPa (столбец 5)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля PorePress_kPa (столбец 6)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля CounterPress_kPa (столбец 7)
            col_no = col_no_counter_press;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля VerticalDeformation_mm (столбец 8)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 10)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
#ifdef __DELETED_FRAGMENT__
            // значение поля Epsylon3 (столбец 11)
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.Epsylon3 = val;
            }
#endif /*__DELETED_FRAGMENT__*/
/*
            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearDeform_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val;
            }
*/
            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*          
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/          
            // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
            //             содержит значение девиатора, а не чистого вертикального
            //             напряжения. Поэтому мы заносим значение столбца 4 в поле
            //             Deviator, а поле VerticalPress будет рассчитано ниже
            
            // значение поля Deviator - рассчитывается вручную (в файле такой столбец отсутствует)
/*          
            do
            {
            double deviator = rec.VerticalPress_kPa - rec.CellPress_kPa;
            if (std::isnan (deviator)) break;
            if (std::isinf (deviator)) break;
            if ((deviator < 0.0)     ) break;
            rec.Deviator_kPa = deviator;
            }
            while (0);
*/          
            rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;
            
            // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
            // поэтому берутся единые значения для образца, которые должны быть установлены заранее
            rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
            rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

            // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
            do
            {
            if (rec.SampleHeight_mm < 1.0) break;
            double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
            if (std::isnan (eps1)) break;
            if (std::isinf (eps1)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.Epsylon1 = eps1;
            }
            while (0);

            // значение поля EpsylonV - рассчитывается вручную (в файле такой столбец или отсутствует или заполнен неактуальными данными)
            do
            {
            if (rec.SampleHeight_mm   < 1.0) break;
            if (rec.SampleDiameter_mm < 1.0) break;
            double vol  = 3.14159265354 * rec.SampleDiameter_mm * rec.SampleDiameter_mm / 4.0 * rec.SampleHeight_mm  ;
            double epsv = rec.CellVolume_mm3 / vol;
#ifdef HAVE_C11
            if (std::isnan (epsv)) break;
            if (std::isinf (epsv)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.EpsylonV = epsv;
            }
            while (0);

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);


        } // end if readed no-void line

    }

#ifdef __DELETED_FRAGMENT__
    // Нахождение значений EpsylonV (если этого поля не было в считанном файле)
    if ((col_no_epsylonv < 0))
    {
        // случай, когда в файле нет столбцов EpsilonV и Epsilon3
        // это - нормальный файл (штатный формат ГеоТек)
        // в этом случае поля будут рассчитаны по значениям PoreVolume или CellVolume

        // сначала определяем, по какому из двух полей (PoreVolume или CellVolume) вести расчёт

        bool calc_by_pore_volume = false;
        bool calc_by_cell_volume = false;

        if ((col_no_pore_volume >= 0) || (col_no_pore_volume_cm3 >= 0))
        {
            // случай, когда есть поле PoreVolume
            // проверяется, что значения в поле PoreVolume актуальные (а не, например, все 0)
            bool pore_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_TriaxialCompression::trjCTC) continue;
                double val = (Data.at(i).PoreVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) pore_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (pore_volume_is_actual) calc_by_pore_volume = true ;
        }

        if ((!calc_by_pore_volume) && ((col_no_cell_volume >= 0) || (col_no_cell_volume_cm3 >= 0)))
        {
            // случай, когда есть поле CellVolume
            // проверяется, что значения в поле CellVolume актуальные (а не, например, все 0)
            bool cell_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_TriaxialCompression::trjCTC) continue;
                double val = (Data.at(i).CellVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) cell_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (cell_volume_is_actual) calc_by_cell_volume = true ;
        }

        if      (calc_by_pore_volume) CalcEpsylonVByPoreValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else if (calc_by_cell_volume) CalcEpsylonVByCellValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else
        {
            // Ошибка: невозможно рассчитать значения EpsylonV и Epsylon3
        }
    }
#endif /*__DELETED_FRAGMENT__*/

    DataFile_FileClose (p_liga_file);

    return true;
}

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки ГеоТек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: ReadFromExtFile_GeoTek (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press     = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3

    // !!!ATT!!! - эти поля не встречаются в формате ГеоТек, но используется во внутреннем формате файлового архива
    int col_no_epsylonv = -1;    ///< Относительная объёмная деформация
//  int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация

/*
    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
    int col_no_shear_press_mpa = -1;    ///< Напряжение среза в МПа
*/
    int col_no_stage           = -1;    ///< значение поля Trajectory

    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" \xff");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');
    DataFile_SetWrongCharTolerance (p_geotek_file, 1);
/*
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (FileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    strcpy (filename, arc_file_fullname.toLocal8Bit().constData());
*/
    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PorePress_kPa"         ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;
/*
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "ShearDeformation_mm"   ) == 0) col_no_shear_deform_mm = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_kPa"        ) == 0) col_no_shear_press_kpa = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_MPa"        ) == 0) col_no_shear_press_mpa = i;
*/
            // !!!ATT!!! - эти поля не встречаются в формате ГеоТек, но используется во внутреннем формате файлового архива
            else if (strcmp (substr, "EpsilonV"              ) == 0) col_no_epsylonv = i;    ///< Относительная объёмная деформация
//          else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;    ///< Относительная горизонтальная деформация

            else if (strcmp (substr, "Stage"                 ) == 0) col_no_stage           = i;
        }
    }
    while (0);

    Q_UNUSED (col_no_step)

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_geotek_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_TriaxialCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_geotek_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Action (столбец 2)
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_TriaxialCompression :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_TriaxialCompression :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_TriaxialCompression :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_TriaxialCompression :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_TriaxialCompression :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_TriaxialCompression :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_TriaxialCompression :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_TriaxialCompression :: actUnload         ;
                }
            }
            // значение поля Action_Changed (столбец 3)
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля SampleHeight_mm (столбец 4)
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            else rec.SampleHeight_mm = GetSampleHeight_mm ();

            // значение поля SampleDiameter_mm (столбец 5)
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            else rec.SampleDiameter_mm = GetSampleDiameter_mm ();

            // значение поля Deviator_kPa (столбец 6)
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля Deviator_MPa
//          col_no = col_no_deviator_mpa;
            col_no = (col_no_deviator > 0) ? -1 : col_no_deviator_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val * 1000.0;
            }
            // значение поля VerticalDeformation_mm (столбец 7)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa (столбец 8)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellPress_MPa
//          col_no = col_no_sigma3_mpa;
            col_no = (col_no_sigma3 > 0) ? -1 : col_no_sigma3_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val * 1000.0;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PorePress_kPa (столбец 10)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PorePress_MPa
//          col_no = col_no_pore_press_mpa;
            col_no = (col_no_pore_press > 0) ? -1 : col_no_pore_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 11)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
            // значение поля VerticalPress_kPa (столбец 12)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля VerticalPress_MPa
//          col_no = col_no_sigma_mpa;
            col_no = (col_no_sigma > 0) ? -1 : col_no_sigma_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val * 1000.0;
            }
            // значение поля Trajectory (столбец 13)
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjReconsolidationWoDrain;
                }
            }
            // значение поля Epsylon1
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }


            // значение поля EpsylonV
            col_no = col_no_epsylonv;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.EpsylonV = val;
            }
#ifdef __DELETED_FRAGMENT__
            // значение поля Epsylon3
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon3 = val;
            }
#endif /*__DELETED_FRAGMENT__*/
/*
            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearDeform_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val;
            }

            // значение поля ShearPressure_MPa
            col_no = (col_no_shear_press_kpa > 0) ? -1 : col_no_shear_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val * 1000.0;
            }
*/
            // временная обработка поля Stage для случая одноплоскостного среза
            // в дальнейшем, когда для среза будет выделен отдельный тип
            // TExperimentData_Shear, эту обработку нужно будет убрать
            col_no = col_no_stage;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    QByteArray substr_wincp = substr;
                    QTextCodec *codec = QTextCodec::codecForName ("Windows-1251");
                    QString substr_qt = codec->toUnicode (substr_wincp);
                    if (
//                       (strcmp (substr_qt, "Срез") == 0)
                         (substr_qt == "Срез")
                         &&
                         ( (rec.Action == DataPoint_TriaxialCompression :: actStabilization) ||
                           (rec.Action == DataPoint_TriaxialCompression :: actLoadStage    )  )
                       )
                    {
                        rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC;
                    }
                }
            }


            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
#ifdef __DELETED_FRAGMENT__
            // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
            if (col_no_epsylon < 0)
            {
                do
                {
                if (rec.SampleHeight_mm < 1.0) break;
                double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
                if (std::isnan (eps1)) break;
                if (std::isinf (eps1)) break;
#else
                if (isnan (eps1)) break;
                if (isinf (eps1)) break;
#endif
                rec.Epsylon1 = eps1;
                }
                while (0);
            }
#endif /*__DELETED_FRAGMENT__*/

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);

        } // end if readed no-void line

    }

    // После того, как считаны все строки файла, делается
    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    // После того, как считаны все строки файла, делается нахождение параметров,
    // которые могли отсутствовать в файле, но могут быть рассчитаны. Часть таких
    // параметров могла уже быть рассчитана в процессе считывания строк файла, но
    // часть можно найти только когда все строки считаны

    // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
    if (col_no_epsylon < 0)
    {
#ifdef __DELETED_FRAGMENT__
        do
        {
//      double sample_height = rec.SampleHeight_mm;
        double sample_height = GetSampleHeight_mm ();
        if (sample_height < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / sample_height;
#ifdef HAVE_C11
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
#else
        if (isnan (eps1)) break;
        if (isinf (eps1)) break;
#endif
        rec.Epsylon1 = eps1;
        }
        while (0);
#endif /*__DELETED_FRAGMENT__*/

        CalcEpsylon1ByVerticalDeform_GeoTek ();

    }

    // Нахождение значений EpsylonV (если этого поля не было в считанном файле)
    if ((col_no_epsylonv < 0))
    {
        // случай, когда в файле нет столбцов EpsilonV и Epsilon3
        // это - нормальный файл (штатный формат ГеоТек)
        // в этом случае поля будут рассчитаны по значениям PoreVolume или CellVolume

        // сначала определяем, по какому из двух полей (PoreVolume или CellVolume) вести расчёт

        bool calc_by_pore_volume = false;
        bool calc_by_cell_volume = false;

        if ((col_no_pore_volume >= 0) || (col_no_pore_volume_cm3 >= 0))
        {
            // случай, когда есть поле PoreVolume
            // проверяется, что значения в поле PoreVolume актуальные (а не, например, все 0)
            bool pore_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_TriaxialCompression::trjCTC) continue;
                double val = (Data.at(i).PoreVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) pore_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (pore_volume_is_actual) calc_by_pore_volume = true ;
        }

        if ((!calc_by_pore_volume) && ((col_no_cell_volume >= 0) || (col_no_cell_volume_cm3 >= 0)))
        {
            // случай, когда есть поле CellVolume
            // проверяется, что значения в поле CellVolume актуальные (а не, например, все 0)
            bool cell_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_TriaxialCompression::trjCTC) continue;
                double val = (Data.at(i).CellVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) cell_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (cell_volume_is_actual) calc_by_cell_volume = true ;
        }

        if      (calc_by_pore_volume) CalcEpsylonVByPoreValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else if (calc_by_cell_volume) CalcEpsylonVByCellValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else
        {
            // Ошибка: невозможно рассчитать значения EpsylonV и Epsylon3
        }
    }

    DataFile_FileClose (p_geotek_file);
    DataFile_Destroy (p_geotek_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
//  GetCommonSampleSizesFromReadedDataSource ();

    return true;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по PoreVolume
bool TExperimentData_Prs3 :: CalcEpsylon1ByVerticalDeform_GeoTek ()
{
    if (Data.size () < 1) return false;

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double vertical_deform_ctc = 0.0;
//  double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
//  double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double h_obrazca_ctc = h_0;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значение Epsylon1 не рассчитывается

            Data[i].Epsylon1 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                vertical_deform_ctc = Data.at(i).VerticalDeformation_mm;
                h_obrazca_ctc = (h_0 - vertical_deform_ctc);

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

            double epsylon1 = 0.0;
            if (h_obrazca_ctc > 1.0) epsylon1 = (Data.at(i).VerticalDeformation_mm - vertical_deform_ctc) / h_obrazca_ctc;
            Data[i].Epsylon1 = epsylon1;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по PoreVolume
bool TExperimentData_Prs3 :: CalcEpsylonVByPoreValue_GeoTek ()
{
    if (Data.size () < 1) return false;

    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double pore_volume_0   = 0.0;
    double pore_volume_ctc = 0.0;
    double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
    double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double v_obrazca_ctc = v_obrazca_0;

    pore_volume_0 = Data.at(0).PoreVolume_mm3;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значения EpsylonV и Epsylon3 не рассчитываются

            Data[i].EpsylonV = 0.0;
//          Data[i].Epsylon3 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                pore_volume_ctc = Data.at(i).PoreVolume_mm3;
                v_obrazca_ctc = (v_obrazca_0 /*+ pore_volume_ctc - pore_volume_0*/);

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

//          double v_obrazca_ctc = (v_obrazca_0 /*+ pore_volume_ctc - pore_volume_0*/);

//          double epsylonv = (Data.at(i).PoreVolume_mm3 - pore_volume_ctc) / ;
//          double epsylon3 = (epsylonv + Data.at(i).Epsylon) / 2.0;

//          Data[i].EpsylonV = epsylonv;
//          Data[i].Epsylon3 = epsylon3;

            double epsylonv = 0.0;
            if (v_obrazca_ctc > 1.0e-4) epsylonv = (Data.at(i).PoreVolume_mm3 - pore_volume_ctc) / v_obrazca_ctc;
            Data[i].EpsylonV = epsylonv;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по CellVolume
bool TExperimentData_Prs3 :: CalcEpsylonVByCellValue_GeoTek ()
{
    if (Data.size () < 1) return false;

    // Расчёт значений EpsylonV и Epsylon3 по CellVolume

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double cell_volume_0   = 0.0;
    double cell_volume_ctc = 0.0;
    double vert_deform_ctc = 0.0;
    double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
    double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double v_obrazca_ctc = v_obrazca_0;
    double d_rod = GetRodDiameter_mm  ();
    double s_rod         = 3.14159265354 * d_rod * d_rod / 4.0;

    cell_volume_0 = Data.at(0).CellVolume_mm3;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значения EpsylonV и Epsylon3 не рассчитываются

            Data[i].EpsylonV = 0.0;
//          Data[i].Epsylon3 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_TriaxialCompression::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                cell_volume_ctc = Data.at(i).CellVolume_mm3;
                vert_deform_ctc = Data.at(i).VerticalDeformation_mm;
                v_obrazca_ctc = (v_obrazca_0 /* + cell_volume_0 - cell_volume_ctc - s_rod * (vert_deform_ctc - vert_deform_0) */ );

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

            double epsylonv = 0.0;
            double d_v_rod  = s_rod * (Data.at(i).VerticalDeformation_mm - vert_deform_ctc);
            if (v_obrazca_ctc > 1.0e-4) epsylonv = (cell_volume_ctc - Data.at(i).CellVolume_mm3 - d_v_rod) / v_obrazca_ctc;
            Data[i].EpsylonV = epsylonv;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из готового набора точек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: ReadFromPointsList (QVector <DataPoint_TriaxialCompression> &PointsList)
{
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // цикл считывания данных из списка точек
    for (int i=0; i<PointsList.count(); i++)
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_TriaxialCompression rec;

        // считывание следующей точки из списка
        rec = PointsList.at (i);
/*
        rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;

        // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
        // поэтому берутся единые значения для образца, которые должны быть установлены заранее
        rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
        rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

        // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
        do
        {
        if (rec.SampleHeight_mm < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
        rec.Epsylon1 = eps1;
        }
        while (0);

//      rec.USE_IN_PROCESSING = true;
*/
        Data.append (rec);
    }

    return true;
}

/*------------------------------------------------------------------*/
// определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
bool TExperimentData_Prs3 :: GeoTekFile_HasHeightAndDiameter (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int err_code = 0;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм

BEGIN:

    ClearError ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" ");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0007");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах находятся данные по высоте и диаметру образца
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
        }

        DataFile_FileClose (p_geotek_file);
        DataFile_Destroy (p_geotek_file);
    }
    while (0);

    if ((col_no_height >= 0) && (col_no_diameter >= 0)) return true ;

    return false;
}
/*------------------------------------------------------------------*/
// !!!ATT!!! временно

//QList <TExperimentDataPart> UnloadParts;
// Нахождение всех участков разгрузки в данных эксперимента трёхосного сжатия
void TExperimentData_Prs3 :: FillUnloadParts ()
{
    // первоначальная очистка списка участков разгружения
    UnloadParts.clear ();

    // проверки на то, что данные эксперимента не пустые
    const int minimal_data_points_count = 10;
    if (Data.count () < minimal_data_points_count) return;

    // поиск точки максимального и минимального значений sigma1,
    // а также диапазона разброса их значений
    double val_max = -1.0e18, val_min = 1.0e18;
    double d_val = 0.0;
    for (int i=0; i<Data.count(); i++)
    {
        double val = Data[i].VerticalPress_kPa;
        if (val > val_max) val_max = val;
        if (val < val_min) val_min = val;
    }
    d_val = val_max - val_min;

    // установка значений верхней и нижней границ, по которым определяются
    // участки разгрузки/повторного нагружения
/*  const double hi_border_ratio = 0.75;
    const double lo_border_ratio = 0.25;
*/  const double hi_border_ratio = CFG_FillUnloadParts_HiRatio;
    const double lo_border_ratio = CFG_FillUnloadParts_LoRatio;
    double val_hi , val_lo ;
    val_hi = val_min + d_val * hi_border_ratio;
    val_lo = val_min + d_val * lo_border_ratio;

    // цикл определения участков разгрузки и занесения их в список
    // первоначально точкой начала поиска делаем 1-ую точку данных
    // первоначально состоянием алгоритма делаем "поиск точки
    // достаточно большого нагружения (верхней границы)"

    enum find_state_tag
    {
        fsBASE_POINT   = 0,
        fsUNLOAD_BEGIN = 1,
        fsUNLOAD_END   = 2,
        fsStub = -1
    }
    find_state = fsBASE_POINT;

    int    curr_unload_begin_idx = -1;
    int    curr_unload_end_idx   = -1;
    double curr_unload_begin     = -1.0e18;
    double curr_unload_end       =  1.0e18;

    for (int i=0; i<Data.count(); i++)
    {

        double val = Data[i].VerticalPress_kPa;

        if (0);

        // если сейчас идёт поиск точки достаточно большого нагружения,
        // то идём от текущей точки начала поиска вперёд пока не
        // встретим точку, достигающую верхней границы.
        // Если такая точка достигнута, то запоминаем её как временную
        // точку начала текущего участка разгрузки.
        // Переходим к состоянию поиска начала разгрузки
        else if (find_state == fsBASE_POINT)
        {
            if (val >= val_hi)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                find_state = fsUNLOAD_BEGIN;
            }
        }

        // если сейчас идёт поиск начала разгрузки, то ищем
        // точку, которая достигает нижней границы (достаточно малое
        // нагружение). При этом всё время запоминаем максимальную
        // встретившуюся точку. Если точка, достигающая нижней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это, возможнон, этап разгрузки, а встреченная по пути максимальная
        // точка будет точкой начала разгрузки. Запоминаем её и
        // переходим к этапу поиска завершения разгрузки
        else if (find_state == fsUNLOAD_BEGIN)
        {
            if (val <= val_lo)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
                find_state = fsUNLOAD_END;
            }

            if (val > curr_unload_begin)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
            }
        }

        // если сейчас идёт поиск завершения разгрузки, то ищем
        // точку, которая достигает верхней границы (достаточно большое
        // нагружение). При этом всё время запоминаем минимальную
        // встретившуюся точку. Если точка, достигающая верхней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это этап разгрузки, а встреченная по пути минимальная
        // точка будет точкой завершения разгрузки и начала повторного
        // нагружения. Запоминаем её, записываем пару точек начала/
        // завершения разгрузки в список участков разгрузки.
        // После этого переходим к этапу поиска следующего участка
        // разгрузки (если участков разгрузки может быть несколько
        // в одном эксперименте). Поиск будет продолжен с текущей
        // точки, то есть, с точки верхней границы.
        else if (find_state == fsUNLOAD_END)
        {
            if (val < curr_unload_end)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
            }

            if (val >= val_hi)
            {
                TExperimentDataPart unload_part;
                unload_part.BeginPoint = curr_unload_begin_idx;
                unload_part.EndPoint   = curr_unload_end_idx  ;
                UnloadParts.append (unload_part);

                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                curr_unload_end_idx = -1;
                curr_unload_end     = val;

                find_state = fsUNLOAD_BEGIN;
            }
        }
    }
}
/*------------------------------------------------------------------*/
















#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/**
 * @brief ReadExperimentDataFromExtFile_GeoTekPrs3 - считывание
 *        данных эксперимента трёхосного сжатия из внешнего файла
 *        выгрузки прибора ГеоТек
 * @param FileName - имя внешнего файла
 * @param pData - набор точек с данными эксперимента
 * @return true если считывание прошло успешно, false - в про-
 *        тивном случае
 */
bool ReadExperimentDataFromExtFile_GeoTekPrs3 (QString FileName, QVector <DataPoint_TriaxialCompression> *pData)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
    int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_geotek_file;

BEGIN:

    // предварительная очистка набора данных
    pData->clear ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" ");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";
/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 2    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_geotek_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_TriaxialCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_geotek_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            {
                k = 1;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Action (столбец 2)
            {
                k = 2;
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, k, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_TriaxialCompression :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_TriaxialCompression :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_TriaxialCompression :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_TriaxialCompression :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_TriaxialCompression :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_TriaxialCompression :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_TriaxialCompression :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_TriaxialCompression :: actUnload         ;
                }
            }
            // значение поля Action_Changed (столбец 3)
            {
                k = 3;
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, k, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля SampleHeight_mm (столбец 4)
            {
                k = 4;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            // значение поля SampleDiameter_mm (столбец 5)
            {
                k = 5;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            // значение поля Deviator_kPa (столбец 6)
            {
                k = 6;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля VerticalDeformation_mm (столбец 7)
            {
                k = 7;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa (столбец 8)
            {
                k = 8;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            {
                k = 9;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля PorePress_kPa (столбец 10)
            {
                k = 10;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PoreVolume_mm3 (столбец 11)
            {
                k = 11;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля VerticalPress_kPa (столбец 12)
            {
                k = 12;
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, k, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля Trajectory (столбец 13)
            {
                k = 13;
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, k, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjReconsolidationWoDrain;
                }
            }

        }

        rec.USE_IN_PROCESSING = true;
        pData->append (rec);
    }

    DataFile_FileClose (p_geotek_file);

    return true;
}
#endif /*__DELETED_FRAGMENT__*/


// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
// значению sigma3 и значению девиатора
void   TExperimentData_Prs3 :: SetCTCSigma3AndRecalcSigma1 (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_TriaxialCompression :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].VerticalPress_kPa = Data[i].Deviator_kPa + Data[i].CellPress_kPa;
        }
    }
}
// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения девиатора по введённому
// значению sigma3 и значению вертикальной деформации sigma1
void   TExperimentData_Prs3 :: SetCTCSigma3AndRecalcDeviator (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_TriaxialCompression :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].Deviator_kPa  = Data[i].VerticalPress_kPa - Data[i].CellPress_kPa;
        }
    }
}
// проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
// sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
double TExperimentData_Prs3 :: GetCTCSigma3_kPa ()
{
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    int count = Data.count();
    double sigma3;
    double sigma3_sum = 0.0;
    int    sigma3_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_TriaxialCompression data_point = Data [i];
        sigma3 = data_point.CellPress_kPa;
        if ((data_point.Trajectory == DataPoint_TriaxialCompression::trjCTC) &&             // берутся значения sigma3 только на этапе собственно эксперимента
            (sigma3 > 0.1                                                  )  )             // берутся только ненулевые значения sigma3
        {
            sigma3_sum = sigma3_sum + sigma3;
            sigma3_cnt ++ ;
        }
    }
    if (sigma3_cnt > 0)
    {
        sigma3 = sigma3_sum / sigma3_cnt;
        sigma3 = floor (sigma3 + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
    else
    {
        TVoidValueWork :: SetNoValue (sigma3);
    }
    return sigma3;
}

#ifdef __DELETED_FRAGMENT__
// проверяет все записи, относящиеся к этапу среза (CTC) и находит значение
// sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
// проверяет все записи, относящиеся к этапу среза (SHEAR) и находит значение
// sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям SHEAR)
double TExperimentData_Prs3 :: GetShearSigmaVertical_kPa ()
{
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    int count = Data.count();
    double sigma_vert;
    double sigma_vert_sum = 0.0;
    int    sigma_vert_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_TriaxialCompression data_point = Data [i];
        sigma_vert = data_point.VerticalPress_kPa;
        if ((data_point.Trajectory == DataPoint_TriaxialCompression::trjCTC) &&             // берутся значения sigma_vert только на этапе собственно эксперимента
            (sigma_vert > 0.1                                              )  )             // берутся только ненулевые значения sigma_vert
        {
            sigma_vert_sum = sigma_vert_sum + sigma_vert;
            sigma_vert_cnt ++ ;
        }
    }
    if (sigma_vert_cnt > 0)
    {
        sigma_vert = sigma_vert_sum / sigma_vert_cnt;
        sigma_vert = floor (sigma_vert + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
    else
    {
        TVoidValueWork :: SetNoValue (sigma_vert);
    }
    return sigma_vert;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* Нахождение размеров образца по считанным данным эксперимента     */
/* Использование имеет смысл при считывании данных из источников,   */
/* в которых внутри записаны размеры образца (например, файлы       */
/* выгрузки ГеоТек)                                                 */
/* Найденные значения будут записаны в CommonSampleHeight_mm и      */
/* CommonSampleDiameter_mm. Если до этого там находились какие-то   */
/* другие значения, например, заданные извне, они будут перетёрты.  */
/*------------------------------------------------------------------*/

// проверяет записи начиная с первой и пока не встретит такую,
// где содержатся ненулевые значения высоты и диаметра
// Найденные значения округляются и записываются в
// CommonSampleHeight_mm и CommonSampleDiameter_mm
bool TExperimentData_Prs3 :: GetCommonSampleSizesFromReadedDataSource ()
{
    int count = Data.count();
    double height  ;
    double diameter;

    for (int i=0; i<count; i++)
    {
        DataPoint_TriaxialCompression data_point = Data [i];
        height   = data_point.SampleHeight_mm  ;
        diameter = data_point.SampleDiameter_mm;

        // округление
        height   = floor (height   + 0.5);
        diameter = floor (diameter + 0.5);

        if ((height > 1.0) && (diameter > 1.0)) // берутся только ненулевые значения размеров образца
        {
            SetSampleHeight_mm   (height  );
            SetSampleDiameter_mm (diameter);
            return true ;
        }
    }

    return false;
}
/*------------------------------------------------------------------*/



/*==================================================================*/
/*==================================================================*/
/*                      TExperimentData_Cmprs                       */
/*==================================================================*/
/*==================================================================*/



/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TExperimentData_Cmprs :: TExperimentData_Cmprs (QObject *pParent) : TExperimentData (pParent)
{
    ClearData ();
}
/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TExperimentData_Cmprs :: ~TExperimentData_Cmprs ()
{
}

/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: ReadDataFormFileWithInternalFormat (QString FileName)
#ifdef __DELETED_FRAGMENT__
{
    // ----- считывание распакованного файла с данными -----
    // !!!ATT!!! в настоящее время используется тот же формат, что и в выгрузках ГеоТек
    if (!ReadFromExtFile_GeoTek (FileName)) return false;
    return true ;
}
#endif /*__DELETED_FRAGMENT__*/
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

//  TLineSelector line_selector;
//  TDataFile *p_geotek_file;
    TDataFile *p_data_file  ;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press     = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no = -1;
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    ClearData ();

    // открытие файла с данными
    p_data_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_data_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_data_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_data_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_data_file, (char *)" ");
    DataFile_SetComment      (p_data_file, (char *)"#");
    DataFile_SetDecimalPoint (p_data_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_data_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_data_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_data_file);
            if (DataFile_LastErrCode (p_data_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_data_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_data_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;
        }
    }
    while (0);

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_data_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_OedometricCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_data_file);
        if (s != NULL)
        {
            // разбор считанной строки
            DataFile_ParceReadedLine (p_data_file);
            if (DataFile_LastErrCode (p_data_file)) {continue;}
            line_no ++ ;

            // считывание значений записи

            // значение времени
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение номера ступени (шага)
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.StepNo = (int) val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }

            // значение поля Action
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_data_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_OedometricCompression :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_OedometricCompression :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_OedometricCompression :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_OedometricCompression :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_OedometricCompression :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_OedometricCompression :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_OedometricCompression :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_OedometricCompression :: actUnload         ;
                }
            }
            // значение поля Action_Changed
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_data_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля SampleHeight_mm
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            // значение поля SampleDiameter_mm
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            // значение поля Deviator_kPa
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля VerticalDeformation_mm
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellVolume_mm3
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля PorePress_kPa
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PoreVolume_mm3
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля VerticalPress_kPa
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля Trajectory
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_data_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjReconsolidationWoDrain;
                }
            }

            // значение поля Epsilon1
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_data_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }


            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*          
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/          
/*          
            // значение поля Epsylon1 (столбец 14) - рассчитывается вручную (в файле такой столбец отсутствует)
            do
            {
            if (rec.SampleHeight_mm < 1.0) break;
            double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
            if (std::isnan (eps1)) break;
            if (std::isinf (eps1)) break;
            rec.Epsylon1 = eps1;
            }
            while (0);
*/          
//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);
            
        } // end if readed no-void line

    }

    DataFile_FileClose (p_data_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    return true;
}
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: WriteDataToFileWithInternalFormat  (QString FileName)
{
    // ----- Запись данных во временный файл                               -----
    // ----- !!!ATT!!! временно используется формат хранения файлов ГеоТек -----

    QFile tmp_file (FileName);

    // Открытие временного файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в базе\nКод ошибки: 1700:0014");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    one_line = one_line + QString("Time"                  ) + QString("\t");
    one_line = one_line + QString("StepNo"                ) + QString("\t");
    one_line = one_line + QString("VerticalPress_kPa"     ) + QString("\t");
    one_line = one_line + QString("Epsilon1"              ) + QString("\t");
    one_line = one_line + QString("VerticalDeformation_mm") + QString("\t");
    one_line = one_line + QString("SampleHeight_mm"       ) + QString("\t");
    one_line = one_line + QString("SampleDiameter_mm"     ) + QString("\t");
    one_line = one_line + QString("CellPress_kPa"         ) + QString("\t");
    one_line = one_line + QString("Deviator_kPa"          ) + QString("\n"); // конец строки заголовка
//  one_line = one_line + QString("Action"                ) + QString("\t");
//  one_line = one_line + QString("Action_Changed"        ) + QString("\t");
//  one_line = one_line + QString("CellVolume_mm3"        ) + QString("\t");
//  one_line = one_line + QString("PorePress_kPa"         ) + QString("\t");
//  one_line = one_line + QString("PoreVolume_mm3"        ) + QString("\t");
//  one_line = one_line + QString("Trajectory"            ) + QString("\t");

    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        one_line = one_line + QString::number(Data.at(i).TimeSec               ) + QString("\t");   // 1  "Time"
        one_line = one_line + QString::number(Data.at(i).StepNo                ) + QString("\t");   // 4  "StepNo"
        one_line = one_line + QString::number(Data.at(i).VerticalPress_kPa     ) + QString("\t");   // 12 "VerticalPress_kPa"
        one_line = one_line + QString::number(Data.at(i).Epsylon1              ) + QString("\t");   // 14 "epsilon1"
        one_line = one_line + QString::number(Data.at(i).VerticalDeformation_mm) + QString("\t");   // 7  "VerticalDeformation_mm"
        one_line = one_line + QString::number(Data.at(i).SampleHeight_mm       ) + QString("\t");   // 4  "SampleHeight_mm"
        one_line = one_line + QString::number(Data.at(i).SampleDiameter_mm     ) + QString("\t");   // 5  "SampleDiameter_mm"
        one_line = one_line + QString::number(Data.at(i).CellPress_kPa         ) + QString("\t");   // 8  "CellPress_kPa"
        one_line = one_line + QString::number(Data.at(i).Deviator_kPa          ) + QString("\n");   // 6  "Deviator_kPa"    // конец строки данных
//      one_line = one_line + Data.at(i).ActionString ()                         + QString("\t");   // 2  "Action"
//      one_line = one_line + Data.at(i).Action_ChangedString ()                 + QString("\t");   // 3  "Action_Changed"
//      one_line = one_line + Data.at(i).TrajectoryString ()                     + QString("\t");   // 13 "Trajectory"
//      one_line = one_line + QString::number(Data.at(i).CellVolume_mm3        ) + QString("\t");   // 9  "CellVolume_mm3"
//      one_line = one_line + QString::number(Data.at(i).PorePress_kPa         ) + QString("\t");   // 10 "PorePress_kPa"
//      one_line = one_line + QString::number(Data.at(i).PoreVolume_mm3        ) + QString("\t");   // 11 "PoreVolume_mm3"

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* -----   считывание данных из внешних источников (импорт)   ----- */
/* -----   !!!ATT!!! для поддержки импорта новых типов        ----- */
/* -----             источников данных, добавить сюда         ----- */
/* -----             соответствующие методы                   ----- */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки Лига                         */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: ReadFromExtFile_Liga   (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_liga_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    // обязательная программа
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    // произвольная программа
    int col_no_mode     = -1;    ///< Описание текущего режима (этапа) испытаний
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_pore_press     = -1;    ///< Поровое давление в кПа
    int col_no_counter_press  = -1;    ///< Противодавление в кПа
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация
    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа

    int col_no = -1;
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    ClearData ();

    // открытие файла с данными
    p_liga_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_liga_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_liga_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_liga_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_liga_file, (char *)" ");
    DataFile_SetComment      (p_liga_file, (char *)"#");
    DataFile_SetDecimalPoint (p_liga_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_liga_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1901:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            line_no ++ ;

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_liga_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_liga_file, i, substr);
            if (err_code) continue;

            if (0);
            // обязательная программа
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "Step"                  ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPressure_kPa"  ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "VerticalDeform_mm"     ) == 0) col_no_delta_h  = i;
            // произвольная программа
            else if (strcmp (substr, "Mode"                  ) == 0) col_no_mode     = i;
            else if (strcmp (substr, "CellPressure_kPa"      ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "PorePressure_kPa"      ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "CounterPressure_kPa"   ) == 0) col_no_counter_press  = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;

        }
    }
    while (0);

    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_liga_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_OedometricCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_liga_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // обязательная программа

            // значение времени
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
//              if (!err_code) rec.TimeSec = val;
                if (!err_code) rec.TimeSec = val * 60.0;    /// @warning !!!ATT!!! в файлах формата Liga время даётся в минутах, а не в секундах
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Step
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code)
                {
                    rec.StepNo = (int) val;
                }
            }
            // значение поля VerticalPress_kPa
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля VerticalDeformation_mm
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }

            // произвольная программа

            // значение поля Mode (столбец 2)
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    if (0);
                    else if (strcmp (substr, "Saturation"            ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjMoisturingBackPressure;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "ConsolidationAlt"      ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjConsolidation         ;

                    else if (strcmp (substr, "StaticCompression"     ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "FrozenCompression"     ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // Чтобы можно было обработать как обычную компрессию
                    else if (strcmp (substr, "ThawedCompression"     ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // Чтобы можно было обработать как обычную компрессию
                    else if (strcmp (substr, "RelaxedCompression"    ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // Чтобы можно было обработать как обычную компрессию
                    else if (strcmp (substr, "SoakedCompression"     ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // Чтобы можно было обработать как обычную компрессию
                    else if (strcmp (substr, "LoadingStatic"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "LoadingKinematic"      ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;    // остался от каких-то предыдущих вариантов
                }
            }
            // значение поля CellPress_kPa (столбец 5)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля PorePress_kPa (столбец 6)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля CounterPress_kPa (столбец 7)
            col_no = col_no_counter_press;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля PoreVolume_mm3 (столбец 10)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля Epsylon3 (столбец 11)
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
//              if (!err_code) rec.Epsylon3 = val;
            }

            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
//              if (!err_code) rec.ShearDeform_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
//              if (!err_code) rec.ShearPressure_kPa = val;
            }

#ifdef __DELETED_FRAGMENT__

!!!ATT!!! Обработка этого поля уже есть выше. Откуда она здесь взялась непонятно.
          Если всё будет хорошо работать, то этот фрагмент можно будет удалить
          03.02.2022 г.

            // значение поля Mode (столбец 2)
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
/*
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjReconsolidationWoDrain;
*/
                    if (0);
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "LoadingStatic"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "LoadingKinematic"      ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                }
            }
#endif /*__DELETED_FRAGMENT__*/

            // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
            // поэтому берутся единые значения для образца, которые должны быть установлены заранее
            rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
            rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;
            
            // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
            do
            {
            if (rec.SampleHeight_mm < 1.0) break;
            double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
            if (std::isnan (eps1)) break;
            if (std::isinf (eps1)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.Epsylon1 = eps1;
            }
            while (0);
            
//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);
            
        } // end if readed no-void line
    }

    DataFile_FileClose (p_liga_file);

    return true;
}

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки ГеоТек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: ReadFromExtFile_GeoTek (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
    int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press     = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3
/*
    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
    int col_no_shear_press_mpa = -1;    ///< Напряжение среза в МПа
*/
    int col_no_stage           = -1;    ///< значение поля Trajectory

    int col_no = -1;

    int load_step_no = -1;

BEGIN:

    Q_UNUSED (k);

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" \xff");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');
    DataFile_SetWrongCharTolerance (p_geotek_file, 1);

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PorePress_kPa"         ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;
/*
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "ShearDeformation_mm"   ) == 0) col_no_shear_deform_mm = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_kPa"        ) == 0) col_no_shear_press_kpa = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_MPa"        ) == 0) col_no_shear_press_mpa = i;
*/
            else if (strcmp (substr, "Stage"                 ) == 0) col_no_stage           = i;
        }
    }
    while (0);

    Q_UNUSED (col_no_step );
    Q_UNUSED (col_no_stage);

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_geotek_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_OedometricCompression rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_geotek_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Action (столбец 2)
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_OedometricCompression :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_OedometricCompression :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_OedometricCompression :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_OedometricCompression :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_OedometricCompression :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_OedometricCompression :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_OedometricCompression :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_OedometricCompression :: actUnload         ;
                }
            }
            // значение поля Action_Changed (столбец 3)
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
/*
            // значение поля Step
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code)
                {
                    rec.StepNo = (int) val;
                }
            }
*/
            // значение поля SampleHeight_mm (столбец 4)
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            else rec.SampleHeight_mm = GetSampleHeight_mm ();

            // значение поля SampleDiameter_mm (столбец 5)
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            else rec.SampleDiameter_mm = GetSampleDiameter_mm ();

            // значение поля Deviator_kPa (столбец 6)
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля Deviator_MPa
//          col_no = col_no_deviator_mpa;
            col_no = (col_no_deviator > 0) ? -1 : col_no_deviator_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val * 1000.0;
            }
            // значение поля VerticalDeformation_mm (столбец 7)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa (столбец 8)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellPress_MPa
//          col_no = col_no_sigma3_mpa;
            col_no = (col_no_sigma3 > 0) ? -1 : col_no_sigma3_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val * 1000.0;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PorePress_kPa (столбец 10)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PorePress_MPa
//          col_no = col_no_pore_press_mpa;
            col_no = (col_no_pore_press > 0) ? -1 : col_no_pore_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 11)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
            // значение поля VerticalPress_kPa (столбец 12)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля VerticalPress_MPa
//          col_no = col_no_sigma_mpa;
            col_no = (col_no_sigma > 0) ? -1 : col_no_sigma_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val * 1000.0;
            }
            // значение поля Trajectory (столбец 13)
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_OedometricCompression :: trjReconsolidationWoDrain;
                }
            }
            // значение поля Epsylon1
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }

            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
            // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
            if (col_no_epsylon < 0)
            {
                do
                {
                if (rec.SampleHeight_mm < 1.0) break;
                double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
                if (std::isnan (eps1)) break;
                if (std::isinf (eps1)) break;
#else
                if (isnan (eps1)) break;
                if (isinf (eps1)) break;
#endif
                rec.Epsylon1 = eps1;
                }
                while (0);
            }

            // определение номера шага (ступени нагружения)
            // Если на предыдущей записи Action_Changed было true,
            // а на текущей записи Action равно actLoadStage, то
            // началась новая ступень
            if (rec.Action == DataPoint_OedometricCompression::actLoadStage)
            {
                bool prev_act_changed = false;
                int  last_data_index = Data.count() - 1;
                if (last_data_index < 0) prev_act_changed = true;
                else                     prev_act_changed = Data.at(last_data_index).Action_Changed;

                if (prev_act_changed) load_step_no ++ ;
            }
            rec.StepNo = load_step_no;


//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);

        } // end if readed no-void line

    }

    DataFile_FileClose (p_geotek_file);
    DataFile_Destroy (p_geotek_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    return true;
}
/*------------------------------------------------------------------*/
/* считывание данных из готового набора точек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: ReadFromPointsList (QVector <DataPoint_OedometricCompression> &PointsList)
{
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // цикл считывания данных из списка точек
    for (int i=0; i<PointsList.count(); i++)
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_OedometricCompression rec;

        // считывание следующей точки из списка
        rec = PointsList.at (i);
/*
        rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;

        // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
        // поэтому берутся единые значения для образца, которые должны быть установлены заранее
        rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
        rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

        // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
        do
        {
        if (rec.SampleHeight_mm < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
        rec.Epsylon1 = eps1;
        }
        while (0);

//      rec.USE_IN_PROCESSING = true;
*/
        Data.append (rec);
    }

    return true;
}
/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* Нахождение размеров образца по считанным данным эксперимента     */
/* Использование имеет смысл при считывании данных из источников,   */
/* в которых внутри записаны размеры образца (например, файлы       */
/* выгрузки ГеоТек)                                                 */
/* Найденные значения будут записаны в CommonSampleHeight_mm и      */
/* CommonSampleDiameter_mm. Если до этого там находились какие-то   */
/* другие значения, например, заданные извне, они будут перетёрты.  */
/*------------------------------------------------------------------*/

// проверяет записи начиная с первой и пока не встретит такую,
// где содержатся ненулевые значения высоты и диаметра
// Найденные значения округляются и записываются в
// CommonSampleHeight_mm и CommonSampleDiameter_mm
bool TExperimentData_Cmprs :: GetCommonSampleSizesFromReadedDataSource ()
{
    int count = Data.count();
    double height  ;
    double diameter;

    for (int i=0; i<count; i++)
    {
        DataPoint_OedometricCompression data_point = Data [i];
        height   = data_point.SampleHeight_mm  ;
        diameter = data_point.SampleDiameter_mm;

        // округление
        height   = floor (height   + 0.5);
        diameter = floor (diameter + 0.5);

        if ((height > 1.0) && (diameter > 1.0)) // берутся только ненулевые значения размеров образца
        {
            SetSampleHeight_mm   (height  );
            SetSampleDiameter_mm (diameter);
            return true ;
        }
    }

    return false;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


/*==================================================================*/
/*==================================================================*/
/*                   класс TExperimentData_Shear                    */
/*==================================================================*/
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TExperimentData_Shear :: TExperimentData_Shear (QObject *pParent) : TExperimentData (pParent)
{
    ClearData ();
}
/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TExperimentData_Shear :: ~TExperimentData_Shear ()
{
}

bool TExperimentData_Shear :: ReadDataFormFileWithInternalFormat (QString FileName)
{
    // ----- считывание распакованного файла с данными -----
    // !!!ATT!!! в настоящее время используется тот же формат, что и в выгрузках ГеоТек
    if (!ReadFromExtFile_GeoTek (FileName)) return false;
    return true ;
}
bool TExperimentData_Shear :: WriteDataToFileWithInternalFormat  (QString FileName)
{
    // ----- Запись данных во временный файл                               -----
    // ----- !!!ATT!!! временно используется формат хранения файлов ГеоТек -----

    QFile tmp_file (FileName);

    // Открытие временного файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в базе\nКод ошибки: 1700:0014");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    one_line = one_line + QString("Time"                  ) + QString("\t");   // 1
    one_line = one_line + QString("Action"                ) + QString("\t");   // 2
    one_line = one_line + QString("Action_Changed"        ) + QString("\t");   // 3
    one_line = one_line + QString("SampleHeight_mm"       ) + QString("\t");   // 4
    one_line = one_line + QString("SampleDiameter_mm"     ) + QString("\t");   // 5
    one_line = one_line + QString("Deviator_kPa"          ) + QString("\t");   // 6
    one_line = one_line + QString("VerticalDeformation_mm") + QString("\t");   // 7
    one_line = one_line + QString("CellPress_kPa"         ) + QString("\t");   // 8
    one_line = one_line + QString("CellVolume_mm3"        ) + QString("\t");   // 9
    one_line = one_line + QString("PorePress_kPa"         ) + QString("\t");   // 10
    one_line = one_line + QString("PoreVolume_mm3"        ) + QString("\t");   // 11
    one_line = one_line + QString("VerticalPress_kPa"     ) + QString("\t");   // 12
    one_line = one_line + QString("Trajectory"            ) + QString("\t");   // 13
//  one_line = one_line + QString("Epsilon1"              ) + QString("\n");   // 14
    one_line = one_line + QString("Epsilon1"              ) + QString("\t");   // 14
    one_line = one_line + QString("ShearDeform_mm"        ) + QString("\t");   // 15
    one_line = one_line + QString("ShearPressure_kPa"     ) + QString("\n");   // 16

    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        one_line = one_line + QString::number(Data.at(i).TimeSec               ) + QString("\t");   // 1  "Time"
        one_line = one_line + Data.at(i).ActionString ()                         + QString("\t");   // 2  "Action"
        one_line = one_line + Data.at(i).Action_ChangedString ()                 + QString("\t");   // 3  "Action_Changed"
        one_line = one_line + QString::number(Data.at(i).SampleHeight_mm       ) + QString("\t");   // 4  "SampleHeight_mm"
        one_line = one_line + QString::number(Data.at(i).SampleDiameter_mm     ) + QString("\t");   // 5  "SampleDiameter_mm"
        one_line = one_line + QString::number(Data.at(i).Deviator_kPa          ) + QString("\t");   // 6  "Deviator_kPa"
        one_line = one_line + QString::number(Data.at(i).VerticalDeformation_mm) + QString("\t");   // 7  "VerticalDeformation_mm"
        one_line = one_line + QString::number(Data.at(i).CellPress_kPa         ) + QString("\t");   // 8  "CellPress_kPa"
        one_line = one_line + QString::number(Data.at(i).CellVolume_mm3        ) + QString("\t");   // 9  "CellVolume_mm3"
        one_line = one_line + QString::number(Data.at(i).PorePress_kPa         ) + QString("\t");   // 10 "PorePress_kPa"
        one_line = one_line + QString::number(Data.at(i).PoreVolume_mm3        ) + QString("\t");   // 11 "PoreVolume_mm3"
        one_line = one_line + QString::number(Data.at(i).VerticalPress_kPa     ) + QString("\t");   // 12 "VerticalPress_kPa"
        one_line = one_line + Data.at(i).TrajectoryString ()                     + QString("\t");   // 13 "Trajectory"
//      one_line = one_line + QString::number(Data.at(i).Epsylon1              ) + QString("\n");   // 14 "epsilon1"
        one_line = one_line + QString::number(Data.at(i).Epsylon1              ) + QString("\t");   // 14 "epsilon1"
        one_line = one_line + QString::number(Data.at(i).ShearDeform_mm        ) + QString("\t");   // 15 "ShearDeform_mm"
        one_line = one_line + QString::number(Data.at(i).ShearPressure_kPa     ) + QString("\n");   // 16 "ShearPressure_kPa"

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* -----   считывание данных из внешних источников (импорт)   ----- */
/* -----   !!!ATT!!! для поддержки импорта новых типов        ----- */
/* -----             источников данных, добавить сюда         ----- */
/* -----             соответствующие методы                   ----- */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки Лига                         */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: ReadFromExtFile_Liga   (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_liga_file;


    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_mode     = -1;    ///< Описание текущего режима (этапа) испытаний
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_pore_press     = -1;    ///< Поровое давление в кПа
    int col_no_counter_press  = -1;    ///< Противодавление в кПа
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация

    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3

    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа

    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_liga_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_liga_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_liga_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_liga_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_liga_file, (char *)" ");
    DataFile_SetComment      (p_liga_file, (char *)"#");
    DataFile_SetDecimalPoint (p_liga_file, ',');
/*
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (FileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    strcpy (filename, arc_file_fullname.toLocal8Bit().constData());
*/
    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_liga_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1901:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";


    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_liga_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_liga_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "Mode"                  ) == 0) col_no_mode     = i;
            else if (strcmp (substr, "Step"                  ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPressure_kPa"  ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "CellPressure_kPa"      ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "PorePressure_kPa"      ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "CounterPressure_kPa"   ) == 0) col_no_counter_press  = i;
            else if (strcmp (substr, "VerticalDeform_mm"     ) == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;
/*
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;
*/
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;

            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;

            Q_UNUSED (col_no_height  )
            Q_UNUSED (col_no_diameter)
            Q_UNUSED (col_no_epsylon )
            Q_UNUSED (col_no_deviator)
            Q_UNUSED (col_no_action  )
            Q_UNUSED (col_no_action_changed)
            Q_UNUSED (col_no_trajectory    )

            Q_UNUSED (col_no_deviator_mpa)
            Q_UNUSED (col_no_sigma_mpa   )
            Q_UNUSED (col_no_sigma3_mpa  )
            Q_UNUSED (col_no_pore_press_mpa )
            Q_UNUSED (col_no_cell_volume_cm3)
            Q_UNUSED (col_no_pore_volume_cm3)
        }
    }
    while (0);

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_liga_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_DirectShear rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_liga_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.TimeSec = val * 60.0;    /// @warning !!!ATT!!! в файлах формата Liga время даётся в минутах, а не в секундах
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Mode (столбец 2)
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
#ifdef __DELETED_FRAGMENT__
/*
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_TriaxialCompression :: trjReconsolidationWoDrain;
*/
                    if (0);
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjConsolidation         ;
                    else if (strcmp (substr, "LoadingStatic"         ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "LoadingKinematic"      ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
#endif /*__DELETED_FRAGMENT__*/
                    if (0);
                    else if (strcmp (substr, "Saturation"            ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjMoisturingBackPressure;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjConsolidation         ;
                    else if (strcmp (substr, "ConsolidationAlt"      ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjConsolidation         ;

                    else if (strcmp (substr, "KinematicShear"        ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "StaticShear"           ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;    // Чтобы можно было обработать трёхосную как срез
                    else if (strcmp (substr, "StaticDeviator"        ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;    // Чтобы можно было обработать трёхосную как срез
                    else if (strcmp (substr, "LoadingStatic"         ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;    // остался от каких-то предыдущих вариантов
                    else if (strcmp (substr, "LoadingKinematic"      ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;    // остался от каких-то предыдущих вариантов

                }
            }
            // значение поля Step (столбец 3)
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля VerticalPress_kPa (столбец 4)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
                //             содержит значение девиатора, а не чистого вертикального
                //             напряжения. Поэтому мы заносим значение столбца 4 в поле
                //             Deviator, а поле VerticalPress будет рассчитано ниже
//              if (!err_code) rec.VerticalPress_kPa = val;
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля CellPress_kPa (столбец 5)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля PorePress_kPa (столбец 6)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля CounterPress_kPa (столбец 7)
            col_no = col_no_counter_press;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля VerticalDeformation_mm (столбец 8)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 10)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
            // значение поля Epsylon3 (столбец 11)
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
//              if (!err_code) rec.Epsylon3 = val;
            }

            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearDeform_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val;
            }

            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
            // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
            //             содержит значение девиатора, а не чистого вертикального
            //             напряжения. Поэтому мы заносим значение столбца 4 в поле
            //             Deviator, а поле VerticalPress будет рассчитано ниже

            // значение поля Deviator - рассчитывается вручную (в файле такой столбец отсутствует)
/*
            do
            {
            double deviator = rec.VerticalPress_kPa - rec.CellPress_kPa;
            if (std::isnan (deviator)) break;
            if (std::isinf (deviator)) break;
            if ((deviator < 0.0)     ) break;
            rec.Deviator_kPa = deviator;
            }
            while (0);
*/
            rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;

            // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
            // поэтому берутся единые значения для образца, которые должны быть установлены заранее
            rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
            rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

            // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
            do
            {
            if (rec.SampleHeight_mm < 1.0) break;
            double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
            if (std::isnan (eps1)) break;
            if (std::isinf (eps1)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.Epsylon1 = eps1;
            }
            while (0);

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);


        } // end if readed no-void line

    }

    DataFile_FileClose (p_liga_file);

    return true;
}

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки ГеоТек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: ReadFromExtFile_GeoTek (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press     = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3

    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
    int col_no_shear_press_mpa = -1;    ///< Напряжение среза в МПа
    int col_no_stage           = -1;    ///< значение поля Trajectory

    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" \xff");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');
    DataFile_SetWrongCharTolerance (p_geotek_file, 1);
/*
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (FileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    strcpy (filename, arc_file_fullname.toLocal8Bit().constData());
*/
    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PorePress_kPa"         ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;

            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "ShearDeformation_mm"   ) == 0) col_no_shear_deform_mm = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_kPa"        ) == 0) col_no_shear_press_kpa = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_MPa"        ) == 0) col_no_shear_press_mpa = i;
            else if (strcmp (substr, "Stage"                 ) == 0) col_no_stage           = i;
        }
    }
    while (0);

    Q_UNUSED (col_no_step)

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_geotek_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_DirectShear rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_geotek_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Action (столбец 2)
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_DirectShear :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_DirectShear :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_DirectShear :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_DirectShear :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_DirectShear :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_DirectShear :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_DirectShear :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_DirectShear :: actUnload         ;
                }
            }
            // значение поля Action_Changed (столбец 3)
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля SampleHeight_mm (столбец 4)
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            else rec.SampleHeight_mm = GetSampleHeight_mm ();

            // значение поля SampleDiameter_mm (столбец 5)
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            else rec.SampleDiameter_mm = GetSampleDiameter_mm ();

            // значение поля Deviator_kPa (столбец 6)
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля Deviator_MPa
//          col_no = col_no_deviator_mpa;
            col_no = (col_no_deviator > 0) ? -1 : col_no_deviator_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val * 1000.0;
            }
            // значение поля VerticalDeformation_mm (столбец 7)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa (столбец 8)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellPress_MPa
//          col_no = col_no_sigma3_mpa;
            col_no = (col_no_sigma3 > 0) ? -1 : col_no_sigma3_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val * 1000.0;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PorePress_kPa (столбец 10)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PorePress_MPa
//          col_no = col_no_pore_press_mpa;
            col_no = (col_no_pore_press > 0) ? -1 : col_no_pore_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 11)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
            // значение поля VerticalPress_kPa (столбец 12)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля VerticalPress_MPa
//          col_no = col_no_sigma_mpa;
            col_no = (col_no_sigma > 0) ? -1 : col_no_sigma_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val * 1000.0;
            }
            // значение поля Trajectory (столбец 13)
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_DirectShear :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_DirectShear :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_DirectShear :: trjReconsolidationWoDrain;
                }
            }
            // значение поля Epsylon1
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }

            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearDeform_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val;
            }

            // значение поля ShearPressure_MPa
            col_no = (col_no_shear_press_kpa > 0) ? -1 : col_no_shear_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPressure_kPa = val * 1000.0;
            }

            // временная обработка поля Stage для случая одноплоскостного среза
            // в дальнейшем, когда для среза будет выделен отдельный тип
            // TExperimentData_Shear, эту обработку нужно будет убрать
            col_no = col_no_stage;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    QByteArray substr_wincp = substr;
                    QTextCodec *codec = QTextCodec::codecForName ("Windows-1251");
                    QString substr_qt = codec->toUnicode (substr_wincp);
                    if (
//                       (strcmp (substr_qt, "Срез") == 0)
                         (substr_qt == "Срез")
                         &&
                         ( (rec.Action == DataPoint_DirectShear :: actStabilization) ||
                           (rec.Action == DataPoint_DirectShear :: actLoadStage    )  )
                       )
                    {
                        rec.Trajectory = DataPoint_DirectShear :: trjCTC;
                    }
                }
            }


            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
            // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
            if (col_no_epsylon < 0)
            {
                do
                {
                if (rec.SampleHeight_mm < 1.0) break;
                double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
                if (std::isnan (eps1)) break;
                if (std::isinf (eps1)) break;
#else
                if (isnan (eps1)) break;
                if (isinf (eps1)) break;
#endif
                rec.Epsylon1 = eps1;
                }
                while (0);
            }

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);

        } // end if readed no-void line

    }

    DataFile_FileClose (p_geotek_file);
    DataFile_Destroy (p_geotek_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    return true;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из готового набора точек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: ReadFromPointsList (QVector <DataPoint_DirectShear> &PointsList)
{
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // цикл считывания данных из списка точек
    for (int i=0; i<PointsList.count(); i++)
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_DirectShear rec;

        // считывание следующей точки из списка
        rec = PointsList.at (i);
/*
        rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;

        // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
        // поэтому берутся единые значения для образца, которые должны быть установлены заранее
        rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
        rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

        // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
        do
        {
        if (rec.SampleHeight_mm < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
        rec.Epsylon1 = eps1;
        }
        while (0);

//      rec.USE_IN_PROCESSING = true;
*/
        Data.append (rec);
    }

    return true;
}

/*------------------------------------------------------------------*/
// определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
bool TExperimentData_Shear :: GeoTekFile_HasHeightAndDiameter (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int err_code = 0;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм

BEGIN:

    ClearError ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" ");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0007");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах находятся данные по высоте и диаметру образца
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
        }

        DataFile_FileClose (p_geotek_file);
        DataFile_Destroy (p_geotek_file);
    }
    while (0);

    if ((col_no_height >= 0) && (col_no_diameter >= 0)) return true ;

    return false;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
// значению sigma3 и значению девиатора
void   TExperimentData_Shear :: SetCTCSigma3AndRecalcSigma1 (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_TriaxialCompression :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].VerticalPress_kPa = Data[i].Deviator_kPa + Data[i].CellPress_kPa;
        }
    }
}
// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения девиатора по введённому
// значению sigma3 и значению вертикальной деформации sigma1
void   TExperimentData_Shear :: SetCTCSigma3AndRecalcDeviator (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_TriaxialCompression :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].Deviator_kPa  = Data[i].VerticalPress_kPa - Data[i].CellPress_kPa;
        }
    }
}
// проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
// sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
double TExperimentData_Shear :: GetCTCSigma3_kPa ()
{
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    int count = Data.count();
    double sigma3;
    double sigma3_sum = 0.0;
    int    sigma3_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_TriaxialCompression data_point = Data [i];
        sigma3 = data_point.CellPress_kPa;
        if ((data_point.Trajectory == DataPoint_TriaxialCompression::trjCTC) &&             // берутся значения sigma3 только на этапе собственно эксперимента
            (sigma3 > 0.1                                                  )  )             // берутся только ненулевые значения sigma3
        {
            sigma3_sum = sigma3_sum + sigma3;
            sigma3_cnt ++ ;
        }
    }
    if (sigma3_cnt > 0)
    {
        sigma3 = sigma3_sum / sigma3_cnt;
        sigma3 = floor (sigma3 + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
    else
    {
        TVoidValueWork :: SetNoValue (sigma3);
    }
    return sigma3;
}

// проверяет все записи, относящиеся к этапу среза (CTC) и находит значение
// sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
#endif /*__DELETED_FRAGMENT__*/

// проверяет все записи, относящиеся к этапу среза (SHEAR) и находит значение
// sigma_vertical, действовавшее на этом этапе (как среднее округлённое значение по всем записям SHEAR)
double TExperimentData_Shear :: GetShearSigmaVertical_kPa ()
{
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    int count = Data.count();
    double sigma_vert;
    double sigma_vert_sum = 0.0;
    int    sigma_vert_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_DirectShear data_point = Data [i];
        sigma_vert = data_point.VerticalPress_kPa;
        if ((data_point.Trajectory == DataPoint_DirectShear::trjCTC        ) &&             // берутся значения sigma_vert только на этапе собственно эксперимента
            (sigma_vert > 0.1                                              )  )             // берутся только ненулевые значения sigma_vert
        {
            sigma_vert_sum = sigma_vert_sum + sigma_vert;
            sigma_vert_cnt ++ ;
        }
    }
    if (sigma_vert_cnt > 0)
    {
        sigma_vert = sigma_vert_sum / sigma_vert_cnt;
        sigma_vert = floor (sigma_vert + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
    else
    {
        TVoidValueWork :: SetNoValue (sigma_vert);
    }
    return sigma_vert;
}

/*------------------------------------------------------------------*/
/* Нахождение размеров образца по считанным данным эксперимента     */
/* Использование имеет смысл при считывании данных из источников,   */
/* в которых внутри записаны размеры образца (например, файлы       */
/* выгрузки ГеоТек)                                                 */
/* Найденные значения будут записаны в CommonSampleHeight_mm и      */
/* CommonSampleDiameter_mm. Если до этого там находились какие-то   */
/* другие значения, например, заданные извне, они будут перетёрты.  */
/*------------------------------------------------------------------*/

// проверяет записи начиная с первой и пока не встретит такую,
// где содержатся ненулевые значения высоты и диаметра
// Найденные значения округляются и записываются в
// CommonSampleHeight_mm и CommonSampleDiameter_mm
bool TExperimentData_Shear :: GetCommonSampleSizesFromReadedDataSource ()
{
    int count = Data.count();
    double height  ;
    double diameter;

    for (int i=0; i<count; i++)
    {
        DataPoint_DirectShear data_point = Data [i];
        height   = data_point.SampleHeight_mm  ;
        diameter = data_point.SampleDiameter_mm;

        // округление
        height   = floor (height   + 0.5);
        diameter = floor (diameter + 0.5);

        if ((height > 1.0) && (diameter > 1.0)) // берутся только ненулевые значения размеров образца
        {
            SetSampleHeight_mm   (height  );
            SetSampleDiameter_mm (diameter);
            return true ;
        }
    }

    return false;
}
/*------------------------------------------------------------------*/







/*==================================================================*/
/*==================================================================*/
/*                 класс TExperimentData_Universal                  */
/*==================================================================*/
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TExperimentData_Universal :: TExperimentData_Universal (QObject *pParent) : TExperimentData (pParent)
{
    ClearData ();
    StoreGeoTekExportFields_Test    ();
    StoreGeoTekExportFields_General ();
    StoreInternalFormatFileFields   ();
}
/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TExperimentData_Universal :: ~TExperimentData_Universal ()
{
}

/*------------------------------------------------------------------*/
/* ReadDataFormFileWithInternalFormat                               */
/* считывание распакованного файла с данными во внутреннем формате  */
/* используется (возможно, временно) формат хранения файлов,        */
/* основанный на формате ГеоТек                                     */
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Universal :: ReadDataFormFileWithInternalFormat (QString FileName)
{
    // ----- считывание распакованного файла с данными -----
    // !!!ATT!!! в настоящее время используется тот же формат, что и в выгрузках ГеоТек
    if (!ReadFromExtFile_GeoTek (FileName)) return false;
    return true ;
}
#endif /*__DELETED_FRAGMENT__*/
bool TExperimentData_Universal :: ReadDataFormFileWithInternalFormat (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time            = -1;    ///< Время измерения в секундах
    int col_no_mode            = -1;    ///< Описание текущего режима (этапа) испытаний
    int col_no_step            = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_action          = -1;    ///< значение поля Action
    int col_no_action_changed  = -1;    ///< значение поля Action_Changed
    int col_no_trajectory      = -1;    ///< значение поля Trajectory
    int col_no_height          = -1;    ///< Высота образца в мм
    int col_no_diameter        = -1;    ///< Диаметр образца в мм
    int col_no_delta_h         = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon         = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma           = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3          = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator        = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_cell_volume     = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press      = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume     = -1;    ///< значение поля PoreVolume_mm3
    int col_no_counter_press   = -1;    ///< Противодавление в кПа

    int col_no_deviator_mpa    = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa       = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa      = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa  = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3 = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3 = -1;    ///< значение поля PoreVolume_cm3

    int col_no_epsylonv        = -1;    ///< Относительная объёмная деформация
    int col_no_epsylon3        = -1;    ///< Относительная горизонтальная деформация

    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
    int col_no_shear_press_mpa = -1;    ///< Напряжение среза в МПа

    int col_no_stage           = -1;    ///< значение поля Stage

    int col_no = -1; // рабочая переменная

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_file, (char *)" \xff");
    DataFile_SetComment      (p_file, (char *)"#");
    DataFile_SetDecimalPoint (p_file, ',');
    DataFile_SetWrongCharTolerance (p_file, 1);

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1905:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_file);
            if (DataFile_LastErrCode (p_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "Mode"                  ) == 0) col_no_mode     = i;
            else if (strcmp (substr, "Step"                  ) == 0) col_no_step     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;    // годятся и Step и StepNo
            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "Epsylon1"              ) == 0) col_no_epsylon  = i;    // годятся и Epsilon1 и Epsylon1
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PorePress_kPa"         ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "CounterPressure_kPa"   ) == 0) col_no_counter_press  = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;

            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "ShearDeformation_mm"   ) == 0) col_no_shear_deform_mm = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_kPa"        ) == 0) col_no_shear_press_kpa = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_MPa"        ) == 0) col_no_shear_press_mpa = i;

            // !!!ATT!!! - эти поля не встречаются в формате ГеоТек, но используется во внутреннем формате файлового архива
            else if (strcmp (substr, "EpsilonV"              ) == 0) col_no_epsylonv = i;    ///< Относительная объёмная деформация
            else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;    ///< Относительная горизонтальная деформация
            else if (strcmp (substr, "EpsylonV"              ) == 0) col_no_epsylonv = i;    // годятся и EpsilonV и EpsylonV
            else if (strcmp (substr, "Epsylon3"              ) == 0) col_no_epsylon3 = i;    // годятся и Epsilon3 и Epsylon3

            else if (strcmp (substr, "Stage"                 ) == 0) col_no_stage           = i;
        }
    }
    while (0);

    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_Universal rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_file);
            if (DataFile_LastErrCode (p_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // ----- считывание значений записи -----

            // значение времени ("Time", это обычно 1-ый столбец)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;           /// @warning !!!ATT!!! в файлах формата ГеоТек и внутреннего формата время даётся в секундах
//              if (!err_code) rec.TimeSec = val * 60.0;    /// @warning !!!ATT!!! в файлах формата Liga время даётся в минутах, а не в секундах
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля "Mode"
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
/*
                    if (0);
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_Universal :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_Universal :: trjConsolidation         ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticDeviator"        ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticCompression"     ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicShear"        ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticShear"           ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
*/
                    if (0);
                    else if (strcmp (substr, "KinematicDeviator"   ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator   ;
                    else if (strcmp (substr, "Saturation"          ) == 0) rec.Mode = DataPoint_Universal :: modeSaturation          ;
                    else if (strcmp (substr, "ConsolidationAlt"    ) == 0) rec.Mode = DataPoint_Universal :: modeConsolidationAlt    ;
                    else if (strcmp (substr, "Consolidation"       ) == 0) rec.Mode = DataPoint_Universal :: modeConsolidation       ;
                    else if (strcmp (substr, "KinematicCompression") == 0) rec.Mode = DataPoint_Universal :: modeKinematicCompression;
                    else if (strcmp (substr, "KinematicDeviator"   ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator   ;
                    else if (strcmp (substr, "KinematicRockyDeviator") == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator ;
                    else if (strcmp (substr, "KinematicShear"      ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicShear      ;
                    else if (strcmp (substr, "StaticCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeStaticCompression   ;
                    else if (strcmp (substr, "StaticDeviator"      ) == 0) rec.Mode = DataPoint_Universal :: modeStaticDeviator      ;
                    else if (strcmp (substr, "StaticShear"         ) == 0) rec.Mode = DataPoint_Universal :: modeStaticShear         ;
                    else if (strcmp (substr, "FrozenCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeFrozenCompression   ;
                    else if (strcmp (substr, "ThawedCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeThawedCompression   ;
                    else if (strcmp (substr, "RelaxedCompression"  ) == 0) rec.Mode = DataPoint_Universal :: modeRelaxedCompression  ;
                    else if (strcmp (substr, "SoakedCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeSoakedCompression   ;

                    if (0);
                    else if (strcmp (substr, "KinematicCompression") == 0) rec.Stage = DataPoint_Universal :: stageCompression;
                    else if (strcmp (substr, "KinematicShear"      ) == 0) rec.Stage = DataPoint_Universal :: stageShear      ;
                    else if (strcmp (substr, "StaticCompression"   ) == 0) rec.Stage = DataPoint_Universal :: stageCompression;
                    else if (strcmp (substr, "StaticShear"         ) == 0) rec.Stage = DataPoint_Universal :: stageShear      ;
                }
            }
            // значение поля "StepNo"
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code)
                {
                    rec.StepNo = (int) val;
                }
            }
            // значение поля "Action"
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_Universal :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_Universal :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_Universal :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_Universal :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_Universal :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_Universal :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_Universal :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_Universal :: actUnload         ;
                }
            }
            // значение поля "Action_Changed"
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля "Trajectory"
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_Universal :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_Universal :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_Universal :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_Universal :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_Universal :: trjReconsolidationWoDrain;
                }
            }

            // значение поля "SampleHeight_mm"
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            else rec.SampleHeight_mm = GetSampleHeight_mm ();

            // значение поля "SampleDiameter_mm"
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            else rec.SampleDiameter_mm = GetSampleDiameter_mm ();


            // значение поля "VerticalDeformation_mm"
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }

            // значение поля "Epsilon1"
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }

            // значение поля "VerticalPress_kPa"
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля "VerticalPress_MPa"
            col_no = (col_no_sigma > 0) ? -1 : col_no_sigma_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val * 1000.0;
            }

            // значение поля "CellPress_kPa"
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля "CellPress_MPa"
            col_no = (col_no_sigma3 > 0) ? -1 : col_no_sigma3_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val * 1000.0;
            }

            // значение поля "Deviator_kPa"
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля "Deviator_MPa"
            col_no = (col_no_deviator > 0) ? -1 : col_no_deviator_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val * 1000.0;
            }

            // значение поля "CellVolume_mm3"
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля "CellVolume_cm3"
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }

            // значение поля "PorePress_kPa"
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля "PorePress_MPa"
            col_no = (col_no_pore_press > 0) ? -1 : col_no_pore_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val * 1000.0;
            }

            // значение поля "PoreVolume_mm3"
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля "PoreVolume_cm3"
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }

            // значение поля "CounterPressure_kPa"
            col_no = col_no_counter_press;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }

            // значение поля "ShearDeform_mm", оно же "ShearDeformation_mm"
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.ShearDeformation_mm = val;
            }

            // значение поля "ShearPressure_kPa", оно же "ShearPress_kPa"
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.ShearPress_kPa = val;
            }
            // значение поля "ShearPress_MPa"
            col_no = (col_no_shear_press_kpa > 0) ? -1 : col_no_shear_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.ShearPress_kPa = val * 1000.0;
            }

            // значение поля "EpsilonV"
            col_no = col_no_epsylonv;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.EpsylonV = val;
            }


#ifdef __DELETED_FRAGMENT__
            // значение поля "Epsilon3"
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_file, col_no, &val);
                if (!err_code) rec.Epsylon3 = val;
            }

#endif /*__DELETED_FRAGMENT__*/

            // временная обработка поля Stage для случая одноплоскостного среза
            // в дальнейшем, когда для среза будет выделен отдельный тип
            // TExperimentData_Shear, эту обработку нужно будет убрать
            col_no = col_no_stage;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_file, col_no, substr);
                if (!err_code)
                {
                    QByteArray substr_wincp = substr;
                    QTextCodec *codec = QTextCodec::codecForName ("Windows-1251");
                    QString substr_qt = codec->toUnicode (substr_wincp);
                    if (
//                       (strcmp (substr_qt, "Срез") == 0)
                         (substr_qt == "Срез")
                         &&
                         ( (rec.Action == DataPoint_Universal :: actStabilization) ||
                           (rec.Action == DataPoint_Universal :: actLoadStage    )  )
                       )
                    {
                        rec.Trajectory = DataPoint_Universal :: trjCTC;
                    }
                }
            }


            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
            // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
            if (col_no_epsylon < 0)
            {
                do
                {
                if (rec.SampleHeight_mm < 1.0) break;
                double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
                if (std::isnan (eps1)) break;
                if (std::isinf (eps1)) break;
#else
                if (isnan (eps1)) break;
                if (isinf (eps1)) break;
#endif
                rec.Epsylon1 = eps1;
                }
                while (0);
            }

            Data.append (rec);

        } // end if readed no-void line

    }

    // После того, как считаны все строки файла, делается
    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    // После того, как считаны все строки файла, делается нахождение параметров,
    // которые могли отсутствовать в файле, но могут быть рассчитаны. Часть таких
    // параметров могла уже быть рассчитана в процессе считывания строк файла, но
    // часть можно найти только когда все строки считаны

    // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
    if (col_no_epsylon < 0)
    {
#ifdef __DELETED_FRAGMENT__
        do
        {
//      double sample_height = rec.SampleHeight_mm;
        double sample_height = GetSampleHeight_mm ();
        if (sample_height < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / sample_height;
#ifdef HAVE_C11
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
#else
        if (isnan (eps1)) break;
        if (isinf (eps1)) break;
#endif
        rec.Epsylon1 = eps1;
        }
        while (0);
#endif /*__DELETED_FRAGMENT__*/

        CalcEpsylon1ByVerticalDeform_GeoTek ();

    }

    // Нахождение значений EpsylonV (если этого поля не было в считанном файле)
    if ((col_no_epsylonv < 0))
    {
        // случай, когда в файле нет столбцов EpsilonV и Epsilon3
        // это - нормальный файл (штатный формат ГеоТек)
        // в этом случае поля будут рассчитаны по значениям PoreVolume или CellVolume

        // сначала определяем, по какому из двух полей (PoreVolume или CellVolume) вести расчёт

        bool calc_by_pore_volume = false;
        bool calc_by_cell_volume = false;

        if ((col_no_pore_volume >= 0) || (col_no_pore_volume_cm3 >= 0))
        {
            // случай, когда есть поле PoreVolume
            // проверяется, что значения в поле PoreVolume актуальные (а не, например, все 0)
            bool pore_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_Universal::trjCTC) continue;
                double val = (Data.at(i).PoreVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) pore_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (pore_volume_is_actual) calc_by_pore_volume = true ;
        }

        if ((!calc_by_pore_volume) && ((col_no_cell_volume >= 0) || (col_no_cell_volume_cm3 >= 0)))
        {
            // случай, когда есть поле CellVolume
            // проверяется, что значения в поле CellVolume актуальные (а не, например, все 0)
            bool cell_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_Universal::trjCTC) continue;
                double val = (Data.at(i).CellVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) cell_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (cell_volume_is_actual) calc_by_cell_volume = true ;
        }

        if      (calc_by_pore_volume) CalcEpsylonVByPoreValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else if (calc_by_cell_volume) CalcEpsylonVByCellValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else
        {
            // Ошибка: невозможно рассчитать значения EpsylonV и Epsylon3
        }
    }

    DataFile_FileClose (p_file);
    DataFile_Destroy (p_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
//  GetCommonSampleSizesFromReadedDataSource ();

    return true;
}

bool TExperimentData_Universal :: WriteDataToFileWithInternalFormat  (QString FileName)
{
    // ----- Запись данных во временный файл        -----
    // ----- !!!ATT!!! временно используется формат -----
    // -----           хранения файлов, основанный  -----
    // -----           на формате ГеоТек            -----

    QFile tmp_file (FileName);

    // Открытие временного файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в базе\nКод ошибки: 1700:0014");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    for (int i = 0; i<InternalFormatFileFields.count(); i++)
    {
        one_line = one_line + InternalFormatFileFields.at (i).name;
        if (i<(InternalFormatFileFields.count()-1)) one_line = one_line + QString("\t");
        else                                        one_line = one_line + QString("\t\r\n");
    }
    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        for (int j = 0; j<InternalFormatFileFields.count(); j++)
        {
            QString value;

            if (0);
            else if (InternalFormatFileFields.at (j).name == QString("Time"                  )) value = QString::number(Data.at(i).TimeSec                   ).replace (".", ",");   // "Time"

            else if (InternalFormatFileFields.at (j).name == QString("Mode"                  )) value = Data.at(i).ModeString ()                                                 ;   // "Action"
            else if (InternalFormatFileFields.at (j).name == QString("Step"                  )) value = QString::number(Data.at(i).StepNo                    ).replace (".", ",");   // "Step"

            else if (InternalFormatFileFields.at (j).name == QString("Action"                )) value = Data.at(i).ActionString ()                                               ;   // "Action"
            else if (InternalFormatFileFields.at (j).name == QString("Action_Changed"        )) value = Data.at(i).Action_ChangedString ()                                       ;   // "Action_Changed"
            else if (InternalFormatFileFields.at (j).name == QString("SampleHeight_mm"       )) value = QString::number(Data.at(i).SampleHeight_mm           ).replace (".", ",");   // "SampleHeight_mm"
            else if (InternalFormatFileFields.at (j).name == QString("SampleDiameter_mm"     )) value = QString::number(Data.at(i).SampleDiameter_mm         ).replace (".", ",");   // "SampleDiameter_mm"
            else if (InternalFormatFileFields.at (j).name == QString("Deviator_kPa"          )) value = QString::number(Data.at(i).Deviator_kPa              ).replace (".", ",");   // "Deviator_kPa"
            else if (InternalFormatFileFields.at (j).name == QString("VerticalDeformation_mm")) value = QString::number(Data.at(i).VerticalDeformation_mm    ).replace (".", ",");   // "VerticalDeformation_mm"
            else if (InternalFormatFileFields.at (j).name == QString("CellPress_kPa"         )) value = QString::number(Data.at(i).CellPress_kPa             ).replace (".", ",");   // "CellPress_kPa"
            else if (InternalFormatFileFields.at (j).name == QString("CellVolume_mm3"        )) value = QString::number(Data.at(i).CellVolume_mm3            ).replace (".", ",");   // "CellVolume_mm3"
            else if (InternalFormatFileFields.at (j).name == QString("PorePress_kPa"         )) value = QString::number(Data.at(i).PorePress_kPa             ).replace (".", ",");   // "PorePress_kPa"
            else if (InternalFormatFileFields.at (j).name == QString("PoreVolume_mm3"        )) value = QString::number(Data.at(i).PoreVolume_mm3            ).replace (".", ",");   // "PoreVolume_mm3"
            else if (InternalFormatFileFields.at (j).name == QString("VerticalPress_kPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa         ).replace (".", ",");   // "VerticalPress_kPa"
            else if (InternalFormatFileFields.at (j).name == QString("Trajectory"            )) value = Data.at(i).TrajectoryString ()                                           ;   // "Trajectory"
            else if (InternalFormatFileFields.at (j).name == QString("Deviator_MPa"          )) value = QString::number(Data.at(i).Deviator_kPa / 1000.0     ).replace (".", ",");   // "Deviator_MPa"
            else if (InternalFormatFileFields.at (j).name == QString("VerticalPress_MPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa / 1000.0).replace (".", ",");   // "VerticalPress_kPa"
            else if (InternalFormatFileFields.at (j).name == QString("CellPress_MPa"         )) value = QString::number(Data.at(i).CellPress_kPa / 1000.0    ).replace (".", ",");   // "CellPress_MPa"
            else if (InternalFormatFileFields.at (j).name == QString("PorePress_MPa"         )) value = QString::number(Data.at(i).PorePress_kPa / 1000.0    ).replace (".", ",");   // "PorePress_MPa"
            else if (InternalFormatFileFields.at (j).name == QString("TarDeformation_mm"     )) value = QString::number(Data.at(i).TarDeformation_mm         ).replace (".", ",");   // "TarDeformation_mm"
            else if (InternalFormatFileFields.at (j).name == QString("Stage"                 )) value = Data.at(i).StageString ()                                                ;   // "Stage"
            else if (InternalFormatFileFields.at (j).name == QString("FiltrationType"        )) value = QString::number(Data.at(i).FiltrationType            ).replace (".", ",");   // "FiltrationType"
            else if (InternalFormatFileFields.at (j).name == QString("VolumeDeformation_cm3" )) value = QString::number(Data.at(i).CellVolume_mm3 / -1000.0  ).replace (".", ",");   // "VolumeDeformation_cm3"

            else if (InternalFormatFileFields.at (j).name == QString("ShearDeformation_mm"   )) value = QString::number(Data.at(i).ShearDeformation_mm       ).replace (".", ",");   // "ShearDeformation_mm"
            else if (InternalFormatFileFields.at (j).name == QString("ShearPress_kPa"        )) value = QString::number(Data.at(i).ShearPress_kPa            ).replace (".", ",");   // "ShearPress_kPa"

            else if (InternalFormatFileFields.at (j).name == QString("Epsilon1"              )) value = QString::number(Data.at(i).Epsylon1                  ).replace (".", ",");   // "Epsylon1"
            else if (InternalFormatFileFields.at (j).name == QString("EpsilonV"              )) value = QString::number(Data.at(i).EpsylonV                  ).replace (".", ",");   // "EpsylonV"
//          else continue;
            else                                                                               value = QString ("");

            one_line = one_line + value;
            if (j<(InternalFormatFileFields.count()-1)) one_line = one_line + QString("\t");
            else                                        one_line = one_line + QString("\t\r\n");
        }

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

bool TExperimentData_Universal :: WriteDataToFileWithFormatGeoTekXML (QString XMLFileName)
{
    // # Создание поддиректорий Execute, General, Test в той директории, где находится XML-файл

    // ## Находим полный путь к XML-файлу без имени самого файла
    QString xml_dir_path = QFileInfo(XMLFileName).path ();

    // ## создаём требуемые поддиректории
    QString dir_path_execute = xml_dir_path + "/" + "Execute";
    QString dir_path_general = xml_dir_path + "/" + "General";
    QString dir_path_test    = xml_dir_path + "/" + "Test"   ;
    QDir dir;
    if (!dir.mkpath (dir_path_execute)) return false;
    if (!dir.mkpath (dir_path_general)) return false;
    if (!dir.mkpath (dir_path_test   )) return false;
    if (!dir.exists (dir_path_execute)) return false;
    if (!dir.exists (dir_path_general)) return false;
    if (!dir.exists (dir_path_test   )) return false;

    // # Создание и запись основного CSV-файла выгрузки

    QString test_file_name = dir_path_test + "/" + "Test.1.log";
    if (!WriteDataToFileWithFormatGeoTekCSV_Test (test_file_name)) return false;

    // # Создание и запись вспомогательного CSV-файла General

    QString general_file_name = dir_path_general + "/" + "General.1.log";
    if (!WriteDataToFileWithFormatGeoTekCSV_General (general_file_name)) return false;

    // # Создание файла XML

    // Открываем файл для Записи с помощью пути, указанного в filename
    QFile file (XMLFileName);
    file.open (QIODevice::WriteOnly);

    // Создаем объект, с помощью которого осуществляется запись в файл XML
    QXmlStreamWriter xmlWriter   (&file);
    xmlWriter.setAutoFormatting  (true);  // Устанавливается автоформатирование текста
    xmlWriter.writeStartDocument ();      // Запускается запись в документ
    xmlWriter.writeStartElement  ("LogProject");   // Записывается первый элемент с его именем
    xmlWriter.writeAttribute     ("createSubfolder", QString("false"  ));
    xmlWriter.writeAttribute     ("version"        , QString("1.0.0.0"));
    xmlWriter.writeAttribute     ("schema"         , QString(""       ));

    // создаётся раздел общих свойств - тэг Properties
    xmlWriter.writeStartElement  ("Properties");
    {
        // свойство LoadSchema
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("LoadSchema"));
        xmlWriter.writeAttribute     ("value",  QString("&lt;?xml version=&quot;1.0&quot; encoding=&quot;utf-16&quot;?&gt;&lt;Root&gt;"
                                                        "&lt;e name=&quot;Root&quot; type=&quot;Geotek.ASIS.Triaxial.Disperse.A.EM.EM_3.BlowerASchema&quot;"
                                                        "&gt;&lt;e name=&quot;BackPressureSaturationSchema&quot; type=&quot;"
                                                        "Geotek.ASIS.Core.LoadSchema.CommonSchemas.BackPressureSaturationSchema&quot;"
                                                        " /&gt;&lt;e name=&quot;CellConsolidationTime&quot; type=&quot;System.TimeSpan&quot;"
                                                        " value=&quot;00:00:01&quot; /&gt;&lt;e name=&quot;CellMaxPress&quot; type=&quot;"
                                                        "System.Single&quot; value=&quot;450&quot; /&gt;&lt;e name=&quot;CellMaxPressConsolidationTime&quot;"
                                                        " type=&quot;System.TimeSpan&quot; value=&quot;00:00:01&quot; /&gt;&lt;e name=&quot;"
                                                        "CellMaxPressStage&quot; type=&quot;System.Single&quot; value=&quot;450&quot; /&gt;&lt;e name=&quot;"
                                                        "CellPress&quot; type=&quot;System.Single&quot; value=&quot;1&quot; /&gt;&lt;"
                                                        "e name=&quot;CountOfVerticalUnloadingCycles&quot; type=&quot;System.Int32&quot; value=&quot;1&quot;"
                                                        " /&gt;&lt;e name=&quot;DomesticUnloadPress&quot; type=&quot;System.Single&quot; value=&quot;1350&quot;"
                                                        " /&gt;&lt;e name=&quot;HasByStageVerticalLoad&quot; type=&quot;System.Boolean&quot;"
                                                        " value=&quot;False&quot; /&gt;&lt;e name=&quot;HasContinuousVerticalLoad&quot; type=&quot;"
                                                        "System.Boolean&quot; value=&quot;True&quot; /&gt;&lt;e name=&quot;HasRPSEnabled&quot; type=&quot;"
                                                        "System.Boolean&quot; value=&quot;False&quot; /&gt;&lt;e name=&quot;HasRwoDrainEnabled&quot;"
                                                        " type=&quot;System.Boolean&quot; value=&quot;True&quot; /&gt;&lt;e name=&quot;"
                                                        "HasVerticalLoadSpeedDefined&quot; type=&quot;System.Boolean&quot; value=&quot;False&quot;"
                                                        " /&gt;&lt;e name=&quot;HasVerticalUnloading&quot; type=&quot;System.Boolean&quot;"
                                                        " value=&quot;True&quot; /&gt;&lt;e name=&quot;RPSStage&quot; type=&quot;System.Single&quot;"
                                                        " value=&quot;1&quot; /&gt;&lt;e name=&quot;VerticalDeformationLimit&quot; type=&quot;"
                                                        "System.Single&quot; value=&quot;19&quot; /&gt;&lt;e name=&quot;VerticalDeformationSpeed&quot;"
                                                        " type=&quot;System.Single&quot; value=&quot;0,005&quot; /&gt;&lt;e name=&quot;VerticalPressLimit&quot;"
                                                        " type=&quot;System.Single&quot; value=&quot;3500&quot; /&gt;&lt;e name=&quot;VerticalPressLimitEnabled&quot;"
                                                        " type=&quot;System.Boolean&quot; value=&quot;False&quot; /&gt;&lt;e name=&quot;VerticalStabilizationSchema&quot;"
                                                        " type=&quot;Geotek.ASIS.Core.LoadSchema.CommonSchemas.StabilizationSchema&quot;&gt;&lt;"
                                                        "e name=&quot;Speed&quot; type=&quot;System.Single&quot; value=&quot;0,038&quot; /&gt;&lt;"
                                                        "e name=&quot;Time&quot; type=&quot;System.TimeSpan&quot; value=&quot;1.00:00:00&quot; /&gt;"
                                                        "&lt;/e&gt;&lt;e name=&quot;VerticalStage&quot; type=&quot;System.Single&quot; value=&quot;15&quot;"
                                                        " /&gt;&lt;e name=&quot;VolumeStabilizationSchema&quot; type=&quot;"
                                                        "Geotek.ASIS.Core.LoadSchema.CommonSchemas.StabilizationSchema&quot;&gt;&lt;e name=&quot;"
                                                        "Speed&quot; type=&quot;System.Single&quot; value=&quot;0,9&quot; /&gt;&lt;e name=&quot;Time&quot;"
                                                        " type=&quot;System.TimeSpan&quot; value=&quot;06:00:00&quot; /&gt;&lt;/e&gt;&lt;/e&gt;&lt;/Root&gt;"));
        xmlWriter.writeEndElement ();

        // свойство measurerArticul
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("measurerArticul"));
        xmlWriter.writeAttribute     ("value",  QString("ГТ 2.0.5"));
        xmlWriter.writeEndElement ();

        // свойство measurerText
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("measurerText"));
        xmlWriter.writeAttribute     ("value",  QString("Устройство осевого нагружения ГТ 2.0.5-2Э"));
        xmlWriter.writeEndElement ();

        // свойство startTime
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("startTime"));
        xmlWriter.writeAttribute     ("value",  QString("01.01.1970 00:00:00"));
        xmlWriter.writeEndElement ();

        // свойство testKey
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("testKey"));
        xmlWriter.writeAttribute     ("value",  QString("ГТ 7.3.41-1"));
        xmlWriter.writeEndElement ();

        // свойство testTitle
        xmlWriter.writeStartElement  ("Property");
        xmlWriter.writeAttribute     ("name", QString("testTitle"));
        xmlWriter.writeAttribute     ("value",  QString("Метод трехосного сжатия КД с камерой т.А определение деформационных характеристик"));
        xmlWriter.writeEndElement ();
    }
    xmlWriter.writeEndElement ();

    // создаётся раздел описателей логфайлов - тэг Logs
    xmlWriter.writeStartElement  ("Logs");
    {
        // описатель файла General
        xmlWriter.writeStartElement  ("Log");
        xmlWriter.writeAttribute     ("createSubfolder", QString("true"   ));
        xmlWriter.writeAttribute     ("maxFileSize"    , QString("8388608"));
        xmlWriter.writeAttribute     ("name"           , QString("General"));
        xmlWriter.writeAttribute     ("ext"            , QString("log"    ));
        xmlWriter.writeAttribute     ("culture"        , QString("ru-RU"  ));

            xmlWriter.writeStartElement  ("Properties");
            xmlWriter.writeEndElement ();

            xmlWriter.writeStartElement  ("Columns");

            for (int i=0; i<GeoTekExportFields_General.count(); i++)
            {
                xmlWriter.writeStartElement  ("LogColumn");
                xmlWriter.writeAttribute     ("name"        , GeoTekExportFields_General.at(i).name        );
                xmlWriter.writeAttribute     ("caption"     , GeoTekExportFields_General.at(i).caption     );
                xmlWriter.writeAttribute     ("csType"      , GeoTekExportFields_General.at(i).csType      );
                xmlWriter.writeAttribute     ("formatString", GeoTekExportFields_General.at(i).formatString);


                    xmlWriter.writeStartElement  ("Properties");
                    xmlWriter.writeEndElement ();    // Properties

                xmlWriter.writeEndElement ();    // LogColumn
            }

            xmlWriter.writeEndElement ();    // Columns

        xmlWriter.writeEndElement (); // Log

        // описатель файла Test
        xmlWriter.writeStartElement  ("Log");
        xmlWriter.writeAttribute     ("createSubfolder", QString("true"   ));
        xmlWriter.writeAttribute     ("maxFileSize"    , QString("8388608"));
        xmlWriter.writeAttribute     ("name"           , QString("Test"   ));
        xmlWriter.writeAttribute     ("ext"            , QString("log"    ));
        xmlWriter.writeAttribute     ("culture"        , QString("ru-RU"  ));

            xmlWriter.writeStartElement  ("Properties");
            xmlWriter.writeEndElement ();

            xmlWriter.writeStartElement  ("Columns");

            for (int i=0; i<GeoTekExportFields_Test.count(); i++)
            {
                xmlWriter.writeStartElement  ("LogColumn");
                xmlWriter.writeAttribute     ("name"        , GeoTekExportFields_Test.at(i).name        );
                xmlWriter.writeAttribute     ("caption"     , GeoTekExportFields_Test.at(i).caption     );
                xmlWriter.writeAttribute     ("csType"      , GeoTekExportFields_Test.at(i).csType      );
                xmlWriter.writeAttribute     ("formatString", GeoTekExportFields_Test.at(i).formatString);


                    xmlWriter.writeStartElement  ("Properties");
                    xmlWriter.writeEndElement ();    // Properties

                xmlWriter.writeEndElement ();    // LogColumn
            }

            xmlWriter.writeEndElement ();    // Columns

        xmlWriter.writeEndElement (); // Log

    }
    xmlWriter.writeEndElement ();    // Logs

    // Закрывается тег первого элемента
    xmlWriter.writeEndElement ();
    // Завершается запись в документ
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл

    return true ;
}

bool TExperimentData_Universal :: WriteDataToFileWithFormatGeoTekCSV_Test (QString CSVFileName)
{
    // ----- Запись данных в CSV-файл выгрузки ГеоТек (обычно это Test.1.log) -----

    QFile tmp_file (CSVFileName);

    // Открытие файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в файле выгрузки\nКод ошибки: 1700:0101");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    for (int i = 0; i<GeoTekExportFields_Test.count(); i++)
    {
        one_line = one_line + GeoTekExportFields_Test.at (i).name;
        if (i<(GeoTekExportFields_Test.count()-1)) one_line = one_line + QString("\t");
        else                                       one_line = one_line + QString("\t\r\n");
    }
    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    for (int i=0; i<Data.size(); i++)
    {
        one_line = "";
        for (int j = 0; j<GeoTekExportFields_Test.count(); j++)
        {
            QString value;

            if (0);
            else if (GeoTekExportFields_Test.at (j).name == QString("Time"                  )) value = QString::number(Data.at(i).TimeSec                   ).replace (".", ",");   // 1  "Time"
            else if (GeoTekExportFields_Test.at (j).name == QString("Action"                )) value = Data.at(i).ActionString ()                                               ;   // 2  "Action"
//          else if (GeoTekExportFields_Test.at (j).name == QString("Action"                )) value = action_string                                                            ;   // 2  "Action"
            else if (GeoTekExportFields_Test.at (j).name == QString("Action_Changed"        )) value = Data.at(i).Action_ChangedString ()                                       ;   // 3  "Action_Changed"
            else if (GeoTekExportFields_Test.at (j).name == QString("SampleHeight_mm"       )) value = QString::number(Data.at(i).SampleHeight_mm           ).replace (".", ",");   // 4  "SampleHeight_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("SampleDiameter_mm"     )) value = QString::number(Data.at(i).SampleDiameter_mm         ).replace (".", ",");   // 5  "SampleDiameter_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("Deviator_kPa"          )) value = QString::number(Data.at(i).Deviator_kPa              ).replace (".", ",");   // 6  "Deviator_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalDeformation_mm")) value = QString::number(Data.at(i).VerticalDeformation_mm    ).replace (".", ",");   // 7  "VerticalDeformation_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellPress_kPa"         )) value = QString::number(Data.at(i).CellPress_kPa             ).replace (".", ",");   // 8  "CellPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellVolume_mm3"        )) value = QString::number(Data.at(i).CellVolume_mm3            ).replace (".", ",");   // 9  "CellVolume_mm3"
            else if (GeoTekExportFields_Test.at (j).name == QString("PorePress_kPa"         )) value = QString::number(Data.at(i).PorePress_kPa             ).replace (".", ",");   // 10 "PorePress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("PoreVolume_mm3"        )) value = QString::number(Data.at(i).PoreVolume_mm3            ).replace (".", ",");   // 11 "PoreVolume_mm3"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalPress_kPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa         ).replace (".", ",");   // 12 "VerticalPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("Trajectory"            )) value = Data.at(i).TrajectoryString ()                                           ;   // 13 "Trajectory"
            else if (GeoTekExportFields_Test.at (j).name == QString("Deviator_MPa"          )) value = QString::number(Data.at(i).Deviator_kPa / 1000.0     ).replace (".", ",");   // 14 "Deviator_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("VerticalPress_MPa"     )) value = QString::number(Data.at(i).VerticalPress_kPa / 1000.0).replace (".", ",");   // 15 "VerticalPress_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("CellPress_MPa"         )) value = QString::number(Data.at(i).CellPress_kPa / 1000.0    ).replace (".", ",");   // 15 "CellPress_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("PorePress_MPa"         )) value = QString::number(Data.at(i).PorePress_kPa / 1000.0    ).replace (".", ",");   // 15 "PorePress_MPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("TarDeformation_mm"     )) value = QString::number(Data.at(i).TarDeformation_mm         ).replace (".", ",");   // 15 "TarDeformation_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("Stage"                 )) value = Data.at(i).StageString ()                                                ;   // 13 "Stage"
            else if (GeoTekExportFields_Test.at (j).name == QString("FiltrationType"        )) value = QString::number(Data.at(i).FiltrationType            ).replace (".", ",");   // 15 "FiltrationType"
            else if (GeoTekExportFields_Test.at (j).name == QString("VolumeDeformation_cm3" )) value = QString::number(Data.at(i).CellVolume_mm3 / -1000.0  ).replace (".", ",");   // 7  "VolumeDeformation_cm3"
            else if (GeoTekExportFields_Test.at (j).name == QString("ShearDeformation_mm"   )) value = QString::number(Data.at(i).ShearDeformation_mm       ).replace (".", ",");   //    "ShearDeformation_mm"
            else if (GeoTekExportFields_Test.at (j).name == QString("ShearPress_kPa"        )) value = QString::number(Data.at(i).ShearPress_kPa            ).replace (".", ",");   //    "ShearPress_kPa"
            else if (GeoTekExportFields_Test.at (j).name == QString("ShearPress_MPa"        )) value = QString::number(Data.at(i).ShearPress_kPa / 1000.0   ).replace (".", ",");   // 15 "ShearPress_MPa"
//          else continue;
            else                                                                               value = QString ("");

            one_line = one_line + value;
            if (j<(GeoTekExportFields_Test.count()-1)) one_line = one_line + QString("\t");
            else                                       one_line = one_line + QString("\t\r\n");
        }

        tmp_file.write (one_line.toLocal8Bit ());
    }

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

bool TExperimentData_Universal :: WriteDataToFileWithFormatGeoTekCSV_General (QString CSVFileName)
{
    // ----- Запись данных в вспомогательный General CSV-файл ГеоТек (обычно это General.1.log) -----

    QFile tmp_file (CSVFileName);

    // Открытие файла
    if (!tmp_file.open(QIODevice::WriteOnly))
    {
        SetError ("Не удалось сохранить данные в вспомогательный General-файл\nКод ошибки: 1700:0102");
        return false;
    }
    QString one_line;

    // Запись строки - заголовка
    one_line = "";
    for (int i = 0; i<GeoTekExportFields_General.count(); i++)
    {
        one_line = one_line + GeoTekExportFields_General.at (i).name;
        if (i<(GeoTekExportFields_General.count()-1)) one_line = one_line + QString("\t");
        else                                          one_line = one_line + QString("\t\r\n");
    }
    tmp_file.write (one_line.toLocal8Bit ());

    // Запись строк с данными
    one_line = "";
    for (int j = 0; j<GeoTekExportFields_General.count(); j++)
    {
        QString value;

        if (0);
        else if (GeoTekExportFields_General.at (j).name == QString("SampleHeight_mm"       )) value = QString::number(GetSampleHeight_mm   ()).replace (".", ",");   // 4  "SampleHeight_mm"
        else if (GeoTekExportFields_General.at (j).name == QString("SampleDiameter_mm"     )) value = QString::number(GetSampleDiameter_mm ()).replace (".", ",");   // 5  "SampleDiameter_mm"
        else if (GeoTekExportFields_General.at (j).name == QString("FiltrationType"        )) value = QString::number(GetFiltrationType    ()).replace (".", ",");   // 5  "FiltrationType"
//      else continue;
        else                                                                                  value = QString ("");

        one_line = one_line + value;
        if (j<(GeoTekExportFields_General.count()-1)) one_line = one_line + QString("\t");
        else                                          one_line = one_line + QString("\t\r\n");
    }

    tmp_file.write (one_line.toLocal8Bit ());

    // ----- Закрытие временного файла -----
    tmp_file.close ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* -----   считывание данных из внешних источников (импорт)   ----- */
/* -----   !!!ATT!!! для поддержки импорта новых типов        ----- */
/* -----             источников данных, добавить сюда         ----- */
/* -----             соответствующие методы                   ----- */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки Лига                         */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: ReadFromExtFile_Liga   (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_liga_file;


    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_mode     = -1;    ///< Описание текущего режима (этапа) испытаний
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_pore_press     = -1;    ///< Поровое давление в кПа
    int col_no_counter_press  = -1;    ///< Противодавление в кПа
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация
/*
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
*/
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3

    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа

    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_liga_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_liga_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_liga_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_liga_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_liga_file, (char *)" ");
    DataFile_SetComment      (p_liga_file, (char *)"#");
    DataFile_SetDecimalPoint (p_liga_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_liga_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1901:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";


    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_liga_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_liga_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "Mode"                  ) == 0) col_no_mode     = i;
            else if (strcmp (substr, "Step"                  ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPressure_kPa"  ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "CellPressure_kPa"      ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "PorePressure_kPa"      ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "CounterPressure_kPa"   ) == 0) col_no_counter_press  = i;
            else if (strcmp (substr, "VerticalDeform_mm"     ) == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;
            else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
            else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;
        }
    }
    while (0);

    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_liga_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_Universal rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_liga_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_liga_file);
            if (DataFile_LastErrCode (p_liga_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_liga_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.TimeSec = val * 60.0;    /// @warning !!!ATT!!! в файлах формата Liga время даётся в минутах, а не в секундах
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Mode (столбец 2)
            col_no = col_no_mode;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    if (0);
                    else if (strcmp (substr, "PhaseComposition"      ) == 0) rec.Trajectory = DataPoint_Universal :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_Universal :: trjConsolidation         ;
                    else if (strcmp (substr, "KinematicDeviator"     ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticDeviator"        ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicCompression"  ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticCompression"     ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "KinematicShear"        ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "StaticShear"           ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;

                    if (0);
                    else if (strcmp (substr, "KinematicDeviator"   ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator   ;
                    else if (strcmp (substr, "Saturation"          ) == 0) rec.Mode = DataPoint_Universal :: modeSaturation          ;
                    else if (strcmp (substr, "ConsolidationAlt"    ) == 0) rec.Mode = DataPoint_Universal :: modeConsolidationAlt    ;
                    else if (strcmp (substr, "Consolidation"       ) == 0) rec.Mode = DataPoint_Universal :: modeConsolidation       ;
                    else if (strcmp (substr, "KinematicCompression") == 0) rec.Mode = DataPoint_Universal :: modeKinematicCompression;
                    else if (strcmp (substr, "KinematicDeviator"   ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator   ;
                    else if (strcmp (substr, "KinematicRockyDeviator") == 0) rec.Mode = DataPoint_Universal :: modeKinematicDeviator ;
                    else if (strcmp (substr, "KinematicShear"      ) == 0) rec.Mode = DataPoint_Universal :: modeKinematicShear      ;
                    else if (strcmp (substr, "StaticCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeStaticCompression   ;
                    else if (strcmp (substr, "StaticDeviator"      ) == 0) rec.Mode = DataPoint_Universal :: modeStaticDeviator      ;
                    else if (strcmp (substr, "StaticShear"         ) == 0) rec.Mode = DataPoint_Universal :: modeStaticShear         ;
                    else if (strcmp (substr, "FrozenCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeFrozenCompression   ;
                    else if (strcmp (substr, "ThawedCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeThawedCompression   ;
                    else if (strcmp (substr, "RelaxationCompression" ) == 0) rec.Mode = DataPoint_Universal :: modeRelaxedCompression  ;
                    else if (strcmp (substr, "SoakedCompression"   ) == 0) rec.Mode = DataPoint_Universal :: modeSoakedCompression   ;

                    if (0);
                    else if (strcmp (substr, "KinematicCompression") == 0) rec.Stage = DataPoint_Universal :: stageCompression;
                    else if (strcmp (substr, "KinematicShear"      ) == 0) rec.Stage = DataPoint_Universal :: stageShear      ;
                    else if (strcmp (substr, "StaticCompression"   ) == 0) rec.Stage = DataPoint_Universal :: stageCompression;
                    else if (strcmp (substr, "StaticShear"         ) == 0) rec.Stage = DataPoint_Universal :: stageShear      ;
                }
            }
            // значение поля Step (столбец 3)
            col_no = col_no_step;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code)
                {
                    rec.StepNo = (int) val;
                }
            }
            // значение поля VerticalPress_kPa (столбец 4)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
                //             содержит значение девиатора, а не чистого вертикального
                //             напряжения. Поэтому мы заносим значение столбца 4 в поле
                //             Deviator, а поле VerticalPress будет рассчитано ниже
//              if (!err_code) rec.VerticalPress_kPa = val;
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля CellPress_kPa (столбец 5)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля PorePress_kPa (столбец 6)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля CounterPress_kPa (столбец 7)
            col_no = col_no_counter_press;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_liga_file, col_no, substr);
                if (!err_code)
                {
                    // !!!ATT!!! в настоящий момент данные не используются
                }
            }
            // значение поля VerticalDeformation_mm (столбец 8)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 10)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
#ifdef __DELETED_FRAGMENT__
            // значение поля Epsylon3 (столбец 11)
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.Epsylon3 = val;
            }
#endif /*__DELETED_FRAGMENT__*/

            // значение поля ShearDeform_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearDeformation_mm = val;
            }

            // значение поля ShearPressure_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_liga_file, col_no, &val);
                if (!err_code) rec.ShearPress_kPa = val;
            }

#ifdef __DELETED_FRAGMENT__
            // !!!ATT!!! - в настоящий момент файл формата Liga в поле VericalPress
            //             содержит значение девиатора, а не чистого вертикального
            //             напряжения. Поэтому мы заносим значение столбца 4 в поле
            //             Deviator, а поле VerticalPress будет рассчитано ниже

            // значение поля Deviator - рассчитывается вручную (в файле такой столбец отсутствует)
/*
            do
            {
            double deviator = rec.VerticalPress_kPa - rec.CellPress_kPa;
            if (std::isnan (deviator)) break;
            if (std::isinf (deviator)) break;
            if ((deviator < 0.0)     ) break;
            rec.Deviator_kPa = deviator;
            }
            while (0);
*/
            rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;
#endif /*__DELETED_FRAGMENT__*/

            // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
            // поэтому берутся единые значения для образца, которые должны быть установлены заранее
            rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
            rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

            rec.FiltrationType = GetFiltrationType ();

            // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
            do
            {
            if (rec.SampleHeight_mm < 1.0) break;
            double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
            if (std::isnan (eps1)) break;
            if (std::isinf (eps1)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.Epsylon1 = eps1;
            }
            while (0);

            // значение поля EpsylonV - рассчитывается вручную (в файле такой столбец или отсутствует или заполнен неактуальными данными)
            do
            {
            if (rec.SampleHeight_mm   < 1.0) break;
            if (rec.SampleDiameter_mm < 1.0) break;
            double vol  = 3.14159265354 * rec.SampleDiameter_mm * rec.SampleDiameter_mm / 4.0 * rec.SampleHeight_mm  ;
            double epsv = rec.CellVolume_mm3 / vol;
#ifdef HAVE_C11
            if (std::isnan (epsv)) break;
            if (std::isinf (epsv)) break;
#else
            if (isnan (eps1)) break;
            if (isinf (eps1)) break;
#endif
            rec.EpsylonV = epsv;
            }
            while (0);

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);


        } // end if readed no-void line

    }


    DataFile_FileClose (p_liga_file);

    // Дополнительная постобработка - заполнение полей VerticalPress_kPa в зависимости от типа испытаний
    // ----------------------------------------------------------------------------------------------------
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_Universal::TMode mode = Data.at(i).Mode;
        if (0);
        else if (mode == DataPoint_Universal::modeStaticDeviator      ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa + Data.at(i).CellPress_kPa;
        else if (mode == DataPoint_Universal::modeKinematicDeviator   ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa + Data.at(i).CellPress_kPa;
        else if (mode == DataPoint_Universal::modeStaticCompression   ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeKinematicCompression) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeStaticShear         ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeKinematicShear      ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeFrozenCompression   ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeThawedCompression   ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeRelaxedCompression  ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
        else if (mode == DataPoint_Universal::modeSoakedCompression   ) Data[i].VerticalPress_kPa = Data.at(i).Deviator_kPa;
    }

    // Дополнительная постобработка - определение принадлежности точек StaticCompression к срезовым испытаниям
    // -------------------------------------------------------------------------------------------------------
    // если в эксперименте нсть точки с Mode == KinematicShear или StaticShear, то это говорит о
    // том, что все в файле данные относятся к эксперименту одноплоскостного среза. В том числе и
    // точки первоначального вертикального нагружения, имеющие Mode == StaticCompression.
    // Соответственно, этим точкам записывается значение поля Stage = "Вертикальное нагружение"
    // вместо первоначально записанного Stage = "Компрессия"
    {
        // определяем, является ли данный эксперимент одноплоскостным срезом
        bool is_a_shear_experiment = false;
        for (int i=0; i<Data.count(); i++)
        {
            if (Data.at(i).Mode == DataPoint_Universal::modeStaticShear   ) is_a_shear_experiment = true ;
            if (Data.at(i).Mode == DataPoint_Universal::modeKinematicShear) is_a_shear_experiment = true ;
        }
        // если это срезовой эксперимент, то заменяем поле Stage для всех точек StaticCompression
        if (is_a_shear_experiment)
        {
            for (int i=0; i<Data.count(); i++)
            {
                if (Data.at(i).Mode == DataPoint_Universal::modeStaticCompression) Data[i].Stage = DataPoint_Universal::stageVerticalLoading;
            }
        }
    }

    // Дополнительная постобработка - заполнение полей Action и ActionChanged для различных участков данных
    // ----------------------------------------------------------------------------------------------------

    int part_idx_0 = 0;                   // индекс начала участка
    int part_idx_k = Data.count() - 1;    // индекс завершения участка

    int    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    double prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    DataPoint_Universal::TAction prvstep_action = DataPoint_Universal::actStub; // действие на предыдущем шаге (предыдущее действие)

    // ## Расстановка признаков смены действия Action_Changed везде, где меняется
    //    значение поля StepNo. Признаки устанавливаются в точки предшествующие
    //    новому значению StepNo.
    //    Внимание! Точки смены номера шага StepNo - не единственные, где могут
    //    быть установленsы признаки Action_Changed. Установка значений в других
    //    точках производится ниже, уже при разборе для конкретного типа эксперимента
    int prvstep_no = 0;
    for (int i=part_idx_0; i<=part_idx_k; i++)
    {
        if (Data.at(i).StepNo != prvstep_no)
        {
            if ((i-1) > 0) Data[i-1].Action_Changed = true ;
            prvstep_no = Data.at(i).StepNo;
        }
    }

    // ## Заполнение полей для записей, относящихся к кинематическому девиаторному нагружению

    bool is_kinematic_dev = false;

    // ### Находим точки начала и завершения участке девиаторного нагружения (считаем, что он лишь один)

    part_idx_0 = -1;    // индекс начала участка
    part_idx_k = -1;    // индекс завершения участка
    for (int i=0; i<Data.count(); i++)
    {
        // начало участка
        if ((part_idx_0 < 0) && (Data.at(i).Mode == DataPoint_Universal::modeKinematicDeviator))
        {
            part_idx_0 = i;
            part_idx_k = i;
        }

        // завершения участка
        if ((part_idx_0 >= 0) && (Data.at(i).Mode == DataPoint_Universal::modeKinematicDeviator))
        {
            part_idx_k = i;
        }
    }

    if ((part_idx_0 >= 0) && (part_idx_k > part_idx_0)) is_kinematic_dev = true ;

    // ### Установка начальных значений

    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    prvstep_action = DataPoint_Universal::actWaitLimit;    // действие на предыдущем шаге (предыдущее действие)

    // ### Цикл по всем точкам участка в поисках точек смены номера шага.
    //     При появлении нового номера шага, заполняются значения всем точкам,
    //     относящимся к предыдущему шагу. После этого начальными значениями
    //     становятся уже последние значения предыдущего шага.
    for (int i=part_idx_0; is_kinematic_dev && (i<=part_idx_k); i++)
    {
        bool is_end_of_curr_step = false;
        if      (i >= part_idx_k                         ) is_end_of_curr_step = true ;
        else if (Data.at(i).StepNo != Data.at(i+1).StepNo) is_end_of_curr_step = true ;

        // когда достигнуто завершение текущего шага
        if (is_end_of_curr_step)
        {
            // Определение завершения шага разгрузки внутри участка кинематического девиаторного нагружения
            if (
                 (
                   (prvstep_action == DataPoint_Universal::actWaitLimit    ) ||
                   (prvstep_action == DataPoint_Universal::actCyclicLoading) ||
                   (prvstep_action == DataPoint_Universal::actLoadStage    )    // это условие проверяется на всякий случай
                 ) &&
                 (Data.at(i).VerticalPress_kPa < prvstep_sigma1)
               )
            {
                // точкам пройденного шага устанавливается признак действия Разгрузка
                for (int j=prvstep_idx+1; j<=i; j++) Data[j].Action = DataPoint_Universal::actCyclicUnloading;
            }

            // Определение завершения шага повторной нагрузки внутри участка кинематического девиаторного нагружения
            else if (
                      (prvstep_action == DataPoint_Universal::actCyclicUnloading) &&
                      (Data.at(i).VerticalPress_kPa > prvstep_sigma1)
               )
            {
                // точкам пройденного шага устанавливается признак действия Повторная нагрузка
                // до того ммомента, пока не выйдем на напряжение, с которого началась разгрузка.
                // После этого будет уже участок WaitLimit
                DataPoint_Universal::TAction curr_act = DataPoint_Universal::actCyclicLoading;
                for (int j=prvstep_idx+1; j<=i; j++)
                {
                    if ((curr_act == DataPoint_Universal::actCyclicLoading) && (Data.at(j).VerticalPress_kPa >= prvstep_sigma1))
                    {
                        // при достижении доразгрузочного напряжения меняем действие
                        curr_act = DataPoint_Universal::actWaitLimit;
                        // а точке перед этим устанавливаем признак смены действия
                        if ((j-1) > 0) Data[j-1].Action_Changed = true ;
                    }
                    Data[j].Action = curr_act;
                }
            }

            // В остальных случаях при смене номера шага кинематического девиаторного нагружения
            // мы не меняем тип действия
            else
            {
                // точкам пройденного шага устанавливается признак действия Повторная нагрузка
                for (int j=prvstep_idx+1; j<=i; j++) Data[j].Action = prvstep_action;
            }

            // новыми начальными значениями (для шага, который теперь начинается) будут
            // значения, при которых заверширлся только что пройденный шаг
            prvstep_idx    = i;
            prvstep_sigma1 = Data.at(i).VerticalPress_kPa;
            prvstep_action = Data.at(i).Action;
        }
    }


    // ## Заполнение полей для записей, относящихся к ступенчатому девиаторному нагружению

    bool is_static_dev = false;

    // ### Находим точки начала и завершения участке ступенчатого нагружения (считаем, что он лишь один)

    part_idx_0 = -1;    // индекс начала участка
    part_idx_k = -1;    // индекс завершения участка
    for (int i=0; i<Data.count(); i++)
    {
        // начало участка
        if ((part_idx_0 < 0) && (Data.at(i).Mode == DataPoint_Universal::modeStaticDeviator))
        {
            part_idx_0 = i;
            part_idx_k = i;
        }

        // завершения участка
        if ((part_idx_0 >= 0) && (Data.at(i).Mode == DataPoint_Universal::modeStaticDeviator))
        {
            part_idx_k = i;
        }
    }

    if ((part_idx_0 >= 0) && (part_idx_k > part_idx_0)) is_static_dev = true ;

    // ### Установка начальных значений

    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    prvstep_action = DataPoint_Universal::actLoadStage;    // действие на предыдущем шаге (предыдущее действие)

    // ### Цикл по всем точкам участка в поисках точек смены номера шага.
    //     При появлении нового номера шага, заполняются значения всем точкам,
    //     относящимся к предыдущему шагу. После этого начальными значениями
    //     становятся уже последние значения предыдущего шага.
    for (int i=part_idx_0; is_static_dev && (i<=part_idx_k); i++)
    {
        bool is_end_of_curr_step = false;
        if      (i >= part_idx_k                         ) is_end_of_curr_step = true ;
        else if (Data.at(i).StepNo != Data.at(i+1).StepNo) is_end_of_curr_step = true ;

        // когда достигнуто завершение текущего шага
        if (is_end_of_curr_step)
        {
            // Предварительно прописываем в первую точку шага действие LoadStage и признак Action_Changed,
            // а в остальные - действие Stabilization
            Data[prvstep_idx+1].Action = DataPoint_Universal::actLoadStage;
            if ((prvstep_idx+1) > 0) Data[prvstep_idx+1].Action_Changed = true ;
            for (int j=prvstep_idx+2; j<=i; j++) Data[j].Action = DataPoint_Universal::actStabilization;

            // Определение завершения шага разгрузки внутри участка кинематического девиаторного нагружения
            if (
                 (
                   (prvstep_action == DataPoint_Universal::actWaitLimit    ) ||    // это условие проверяется на всякий случай
                   (prvstep_action == DataPoint_Universal::actCyclicLoading) ||    // это условие проверяется на всякий случай
                   (prvstep_action == DataPoint_Universal::actLoadStage    ) ||
                   (prvstep_action == DataPoint_Universal::actStabilization)
                 ) &&
                 (Data.at(i).VerticalPress_kPa < prvstep_sigma1)
               )
            {
                // точкам пройденного шага устанавливается признак действия Разгрузка
                for (int j=prvstep_idx+1; j<=i; j++) Data[j].Action = DataPoint_Universal::actCyclicUnloading;
            }

            // Определение завершения шага повторной нагрузки внутри участка кинематического девиаторного нагружения
            else if (
                      (prvstep_action == DataPoint_Universal::actCyclicUnloading) &&
                      (Data.at(i).VerticalPress_kPa > prvstep_sigma1)
               )
            {
                // точкам пройденного шага устанавливается признак действия Повторная нагрузка
                // до того ммомента, пока не выйдем на напряжение, с которого началась разгрузка.
                // После этого будет уже участок WaitLimit
                DataPoint_Universal::TAction curr_act = DataPoint_Universal::actCyclicLoading;
                for (int j=prvstep_idx+1; j<=i; j++)
                {
                    if ((curr_act == DataPoint_Universal::actCyclicLoading) && (Data.at(j).VerticalPress_kPa >= prvstep_sigma1))
                    {
                        // при достижении доразгрузочного напряжения меняем действие
                        curr_act = DataPoint_Universal::actWaitLimit;
                        // а точке перед этим устанавливаем признак смены действия
                        if (j > 0) Data[j-1].Action_Changed = true ;
                    }
                    Data[j].Action = curr_act;
                }
            }

            // новыми начальными значениями (для шага, который теперь начинается) будут
            // значения, при которых заверширлся только что пройденный шаг
            prvstep_idx    = i;
            prvstep_sigma1 = Data.at(i).VerticalPress_kPa;
            prvstep_action = Data.at(i).Action;
        }
    }


    // ## Заполнение полей для записей, относящихся к ступенчатому компрессионному нагружению

    bool is_static_compr = false;

    // ### Находим точки начала и завершения участке ступенчатого нагружения (считаем, что он лишь один)

    part_idx_0 = -1;    // индекс начала участка
    part_idx_k = -1;    // индекс завершения участка
    for (int i=0; i<Data.count(); i++)
    {
        // начало участка
        if ((part_idx_0 < 0) && (Data.at(i).Mode == DataPoint_Universal::modeStaticCompression))
        {
            part_idx_0 = i;
            part_idx_k = i;
        }

        // завершения участка
        if ((part_idx_0 >= 0) && (Data.at(i).Mode == DataPoint_Universal::modeStaticCompression))
        {
            part_idx_k = i;
        }
    }

    if ((part_idx_0 >= 0) && (part_idx_k > part_idx_0)) is_static_compr = true ;

    // ### Установка начальных значений

    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    prvstep_action = DataPoint_Universal::actLoadStage;    // действие на предыдущем шаге (предыдущее действие)

    // ### Цикл по всем точкам участка в поисках точек смены номера шага.
    //     При появлении нового номера шага, заполняются значения всем точкам,
    //     относящимся к предыдущему шагу. После этого начальными значениями
    //     становятся уже последние значения предыдущего шага.
    for (int i=part_idx_0; is_static_compr && (i<=part_idx_k); i++)
    {
        bool is_end_of_curr_step = false;
        if      (i >= part_idx_k                         ) is_end_of_curr_step = true ;
        else if (Data.at(i).StepNo != Data.at(i+1).StepNo) is_end_of_curr_step = true ;

        // когда достигнуто завершение текущего шага
        if (is_end_of_curr_step)
        {
            // Предварительно прописываем в первую точку шага действие LoadStage и признак Action_Changed,
            // а в остальные - действие Stabilization
            Data[prvstep_idx+1].Action = DataPoint_Universal::actLoadStage;
            if ((prvstep_idx+1) > 0) Data[prvstep_idx+1].Action_Changed = true ;
            for (int j=prvstep_idx+2; j<=i; j++)
            {
                if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) Data[j].Action = DataPoint_Universal::actStabilization;
                else                                                               Data[j].Action = DataPoint_Universal::actWait         ;
            }

            // новыми начальными значениями (для шага, который теперь начинается) будут
            // значения, при которых заверширлся только что пройденный шаг
            prvstep_idx    = i;
            prvstep_sigma1 = Data.at(i).VerticalPress_kPa;
            prvstep_action = Data.at(i).Action;
        }
    }

    // ## Заполнение полей для записей, относящихся к нагружению методом релаксации

    bool is_relaxation_compr = false;

    // ### Находим точки начала и завершения участке ступенчатого нагружения (считаем, что он лишь один)

    part_idx_0 = -1;    // индекс начала участка
    part_idx_k = -1;    // индекс завершения участка
    for (int i=0; i<Data.count(); i++)
    {
        // начало участка
        if ((part_idx_0 < 0) && (Data.at(i).Mode == DataPoint_Universal::modeRelaxedCompression))
        {
            part_idx_0 = i;
            part_idx_k = i;
        }

        // завершения участка
        if ((part_idx_0 >= 0) && (Data.at(i).Mode == DataPoint_Universal::modeRelaxedCompression))
        {
            part_idx_k = i;
        }
    }

    if ((part_idx_0 >= 0) && (part_idx_k > part_idx_0)) is_relaxation_compr = true ;

    // ### Установка начальных значений

    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    prvstep_action = DataPoint_Universal::actCIDLoadStage;    // действие на предыдущем шаге (предыдущее действие)

    // ### Цикл по всем точкам участка в поисках точек смены номера шага.
    //     При появлении нового номера шага, заполняются значения всем точкам,
    //     относящимся к предыдущему шагу. После этого начальными значениями
    //     становятся уже последние значения предыдущего шага.
    for (int i=part_idx_0; is_relaxation_compr && (i<=part_idx_k); i++)
    {
        bool is_end_of_curr_step = false;
        if      (i >= part_idx_k                         ) is_end_of_curr_step = true ;
        else if (Data.at(i).StepNo != Data.at(i+1).StepNo) is_end_of_curr_step = true ;

        // когда достигнуто завершение текущего шага
        if (is_end_of_curr_step)
        {
            // Предварительно прописываем в первую точку шага действие CIDLoadStage и признак Action_Changed,
            // а в остальные - действие Stabilization
            Data[prvstep_idx+1].Action = DataPoint_Universal::actCIDLoadStage;
            if ((prvstep_idx+1) > 0) Data[prvstep_idx+1].Action_Changed = true ;
//          if (1) Data[prvstep_idx+1].Action_Changed = true ;
            for (int j=prvstep_idx+2; j<=i; j++)
            {
                if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) Data[j].Action = DataPoint_Universal::actStabilization;
//              if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) Data[j].Action = DataPoint_Universal::actLoadStage;
                else                                                               Data[j].Action = DataPoint_Universal::actWait         ;
            }

            // новыми начальными значениями (для шага, который теперь начинается) будут
            // значения, при которых заверширлся только что пройденный шаг
            prvstep_idx    = i;
            prvstep_sigma1 = Data.at(i).VerticalPress_kPa;
            prvstep_action = Data.at(i).Action;
        }
    }




    // ## Заполнение полей для записей, относящихся к кинематическому одноплоскостному срезу

    bool is_kinematic_shear = false;

    // ### Находим точки начала и завершения участке ступенчатого нагружения (считаем, что он лишь один)

    part_idx_0 = -1;    // индекс начала участка
    part_idx_k = -1;    // индекс завершения участка
    for (int i=0; i<Data.count(); i++)
    {
        // начало участка
        if ((part_idx_0 < 0) && (Data.at(i).Mode == DataPoint_Universal::modeKinematicShear))
        {
            part_idx_0 = i;
            part_idx_k = i;
        }

        // завершения участка
        if ((part_idx_0 >= 0) && (Data.at(i).Mode == DataPoint_Universal::modeKinematicShear))
        {
            part_idx_k = i;
        }
    }

    if ((part_idx_0 >= 0) && (part_idx_k > part_idx_0)) is_kinematic_shear = true ;

    // ### Установка начальных значений

    prvstep_idx    =  -1;    // индекс последней точки предыдущего шага (действия)
    prvstep_sigma1 = 0.0;    // значение sigma1 в последней точке предыдущего шага (действия)
    prvstep_action = DataPoint_Universal::actLoadStage;    // действие на предыдущем шаге (предыдущее действие)

    // ### Цикл по всем точкам участка в поисках точек смены номера шага.
    //     При появлении нового номера шага, заполняются значения всем точкам,
    //     относящимся к предыдущему шагу. После этого начальными значениями
    //     становятся уже последние значения предыдущего шага.
    for (int i=part_idx_0; is_kinematic_shear && (i<=part_idx_k); i++)
    {
        bool is_end_of_curr_step = false;
        if      (i >= part_idx_k                         ) is_end_of_curr_step = true ;
        else if (Data.at(i).StepNo != Data.at(i+1).StepNo) is_end_of_curr_step = true ;

        // когда достигнуто завершение текущего шага
        if (is_end_of_curr_step)
        {
            // Предварительно прописываем в первую точку шага действие LoadStage и признак Action_Changed,
            // а в остальные - действие Stabilization
            Data[prvstep_idx+1].Action = DataPoint_Universal::actLoadStage;
            if ((prvstep_idx+1) > 0) Data[prvstep_idx+1].Action_Changed = true ;
            for (int j=prvstep_idx+2; j<=i; j++)
            {
//              if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) Data[j].Action = DataPoint_Universal::actStabilization;
//              if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) {Data[j].Action = DataPoint_Universal::actLoadStage; Data[j].Action_Changed = true ;}
                if (Data.at(j).Stage != DataPoint_Universal::stageVerticalLoading) {Data[j].Action = DataPoint_Universal::actWaitLimit;}
                else                                                               Data[j].Action = DataPoint_Universal::actWait         ;
            }

            // новыми начальными значениями (для шага, который теперь начинается) будут
            // значения, при которых заверширлся только что пройденный шаг
            prvstep_idx    = i;
            prvstep_sigma1 = Data.at(i).VerticalPress_kPa;
            prvstep_action = Data.at(i).Action;
        }
    }

    //  Определение того, являются ли считанные данные экспериментом
    //  компрессионного сжатия мерзлого грунта и, если да, то нахождение
    //  признака проведения оттаивания
    GetFrozenCmprsIsThawingFromReadedDataSource ();


    return true;
}

/*------------------------------------------------------------------*/
/* считывание данных из файла выгрузки ГеоТек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: ReadFromExtFile_GeoTek (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int line_no = 0;

//  int res = 0;
    int err_code = 0;
//  int k;
//  char  subs [100];
    float val;

    bool start_line_use ;
    int  start_line_no  ;

    bool finish_line_use;
    int  finish_line_no ;

    bool    val_filtr_use    = false;
    int     val_filtr_col_no = 0;
    QString val_filtr_string = "";

//  TLineSelector line_selector;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_time     = -1;    ///< Время измерения в секундах
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм
    int col_no_step     = -1;    ///< Номер шага нагружения, начиная с 1
    int col_no_delta_h  = -1;    ///< Вертикальная деформация в мм
    int col_no_epsylon  = -1;    ///< Относительная вертикальная деформация
    int col_no_sigma    = -1;    ///< Вертикальное напряжение в кПа
    int col_no_sigma3   = -1;    ///< Боковое напряжение в кПа
    int col_no_deviator = -1;    ///< Разница вертикального и бокового напряжений в кПа
    int col_no_action         = -1;    ///< значение поля Action
    int col_no_action_changed = -1;    ///< значение поля Action_Changed
    int col_no_cell_volume    = -1;    ///< значение поля CellVolume_mm3
    int col_no_pore_press     = -1;    ///< значение поля PorePress_kPa
    int col_no_pore_volume    = -1;    ///< значение поля PoreVolume_mm3
    int col_no_trajectory     = -1;    ///< значение поля Trajectory

    int col_no_deviator_mpa = -1;    ///< Разница вертикального и бокового напряжений в МПа
    int col_no_sigma_mpa    = -1;    ///< Вертикальное напряжение в МПа
    int col_no_sigma3_mpa   = -1;    ///< Боковое напряжение в МПа
    int col_no_pore_press_mpa     = -1;    ///< значение поля PorePress_MPa
    int col_no_cell_volume_cm3    = -1;    ///< значение поля CellVolume_cm3
    int col_no_pore_volume_cm3    = -1;    ///< значение поля PoreVolume_cm3

    // !!!ATT!!! - эти поля не встречаются в формате ГеоТек, но используется во внутреннем формате файлового архива
    int col_no_epsylonv = -1;    ///< Относительная объёмная деформация
//  int col_no_epsylon3 = -1;    ///< Относительная горизонтальная деформация

    int col_no_shear_deform_mm = -1;    ///< Абсолютная деформация среза в мм
    int col_no_shear_press_kpa = -1;    ///< Напряжение среза в кПа
    int col_no_shear_press_mpa = -1;    ///< Напряжение среза в МПа

    int col_no_stage           = -1;    ///< значение поля Trajectory

    int col_no = -1;

BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" \xff");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');
    DataFile_SetWrongCharTolerance (p_geotek_file, 1);
/*
    if (DBDirName.isEmpty())
    {
        SetError ("Не удалось считать данные эксперимента в программу\nКод ошибки: 1800:0001");
        return false;
    }
    QString db_dir = DBDirName;
    if      (db_dir.right(1) == "/" ) db_dir = db_dir.left(db_dir.size()-1);
    else if (db_dir.right(1) == "\\") db_dir = db_dir.left(db_dir.size()-1);

    QFileInfo file_info (FileName);
    QString arc_file_name     = file_info.fileName();
    QString arc_file_fullname = db_dir + "/" + arc_file_name;

    strcpy (filename, arc_file_fullname.toLocal8Bit().constData());
*/
    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0001");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах какие данные находятся,
    // запоминание номеров столбцов, из которых нужно переписывать данные в
    // соответствующие поля
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            line_no ++ ; // одну строку считали

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "Time"                  ) == 0) col_no_time     = i;
            else if (strcmp (substr, "StepNo"                ) == 0) col_no_step     = i;
            else if (strcmp (substr, "VerticalPress_kPa"     ) == 0) col_no_sigma    = i;
            else if (strcmp (substr, "Epsilon1"              ) == 0) col_no_epsylon  = i;
            else if (strcmp (substr, "VerticalDeformation_mm") == 0) col_no_delta_h  = i;
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
            else if (strcmp (substr, "CellPress_kPa"         ) == 0) col_no_sigma3   = i;
            else if (strcmp (substr, "Deviator_kPa"          ) == 0) col_no_deviator = i;

            else if (strcmp (substr, "Action"                ) == 0) col_no_action         = i;
            else if (strcmp (substr, "Action_Changed"        ) == 0) col_no_action_changed = i;
            else if (strcmp (substr, "CellVolume_mm3"        ) == 0) col_no_cell_volume    = i;
            else if (strcmp (substr, "PorePress_kPa"         ) == 0) col_no_pore_press     = i;
            else if (strcmp (substr, "PoreVolume_mm3"        ) == 0) col_no_pore_volume    = i;
            else if (strcmp (substr, "Trajectory"            ) == 0) col_no_trajectory     = i;

            else if (strcmp (substr, "Deviator_MPa"          ) == 0) col_no_deviator_mpa    = i;
            else if (strcmp (substr, "VerticalPress_MPa"     ) == 0) col_no_sigma_mpa       = i;
            else if (strcmp (substr, "CellPress_MPa"         ) == 0) col_no_sigma3_mpa      = i;
            else if (strcmp (substr, "PorePress_MPa"         ) == 0) col_no_pore_press_mpa  = i;
            else if (strcmp (substr, "CellVolume_cm3"        ) == 0) col_no_cell_volume_cm3 = i;
            else if (strcmp (substr, "PoreVolume_cm3"        ) == 0) col_no_pore_volume_cm3 = i;

//          else if (strcmp (substr, "ShearDeform_mm"        ) == 0) col_no_shear_deform_mm = i;
//          else if (strcmp (substr, "ShearPressure_kPa"     ) == 0) col_no_shear_press_kpa = i;
            else if (strcmp (substr, "ShearDeformation_mm"   ) == 0) col_no_shear_deform_mm = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_kPa"        ) == 0) col_no_shear_press_kpa = i; // то же самое, только с именованием, принятым в ГеоТек
            else if (strcmp (substr, "ShearPress_MPa"        ) == 0) col_no_shear_press_mpa = i;

            // !!!ATT!!! - эти поля не встречаются в формате ГеоТек, но используется во внутреннем формате файлового архива
            else if (strcmp (substr, "EpsilonV"              ) == 0) col_no_epsylonv = i;    ///< Относительная объёмная деформация
//          else if (strcmp (substr, "Epsilon3"              ) == 0) col_no_epsylon3 = i;    ///< Относительная горизонтальная деформация

            else if (strcmp (substr, "Stage"                 ) == 0) col_no_stage           = i;
        }
    }
    while (0);

    Q_UNUSED (col_no_step)

/*
    // считывание параметров фильтра
    line_selector.GetStartParam  (&start_line_use , &start_line_no );
    line_selector.GetFinishParam (&finish_line_use, &finish_line_no);
    line_selector.GetFilterParam (&val_filtr_use, &val_filtr_string, &val_filtr_col_no);
*/
    // установка параметрв фильтра
    start_line_use  = true ;
    start_line_no   = 1    ;
    finish_line_use = false;
    finish_line_no  = 0    ;

    // цикл считывания данных из файла
    while (!DataFile_IsEOF (p_geotek_file))
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_Universal rec;

        // считывание следующей строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            /* учёт фильтра строк по номеру */
            if (start_line_use)
            {
                if (line_no < start_line_no) {line_no++; continue;}
            }
            if (finish_line_use)
            {
                if (line_no > finish_line_no) break;
            }

            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) {continue;}
            line_no ++ ;

            // учёт фильтра строк по значению
            if (val_filtr_use)
            {
                /* считывание значения из столбца, по которому проходит фильтрация */
                char    substr [100];
                QString qsubstr     ;
                DataFile_GetToken (p_geotek_file, val_filtr_col_no, substr);
                qsubstr = substr;
                // сравнение значений с фильтром
                if (qsubstr != val_filtr_string) continue;
            }

            // считывание значений записи

            // значение времени (столбец 1)
            col_no = col_no_time;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.TimeSec = val;
                else           continue;  // если значение в 1-ом столбце строки не
                                          // соответствующее, то всю строку пропускаем
                                          // (так как, например, это могла оказаться
                                          // строка заголовка)
            }
            // значение поля Action (столбец 2)
            col_no = col_no_action;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "Start"          ) == 0) rec.Action = DataPoint_Universal :: actStart          ;
                    else if (strcmp (substr, "LoadStage"      ) == 0) rec.Action = DataPoint_Universal :: actLoadStage      ;
                    else if (strcmp (substr, "Wait"           ) == 0) rec.Action = DataPoint_Universal :: actWait           ;
                    else if (strcmp (substr, "Stabilization"  ) == 0) rec.Action = DataPoint_Universal :: actStabilization  ;
                    else if (strcmp (substr, "WaitLimit"      ) == 0) rec.Action = DataPoint_Universal :: actWaitLimit      ;
                    else if (strcmp (substr, "CyclicUnloading") == 0) rec.Action = DataPoint_Universal :: actCyclicUnloading;
                    else if (strcmp (substr, "CyclicLoading"  ) == 0) rec.Action = DataPoint_Universal :: actCyclicLoading  ;
                    else if (strcmp (substr, "Unload"         ) == 0) rec.Action = DataPoint_Universal :: actUnload         ;
                }
            }
            // значение поля Action_Changed (столбец 3)
            col_no = col_no_action_changed;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if (strcmp (substr, "True") == 0) rec.Action_Changed = true;
                }
            }
            // значение поля SampleHeight_mm (столбец 4)
            col_no = col_no_height;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleHeight_mm = val;
            }
            else rec.SampleHeight_mm = GetSampleHeight_mm ();

            // значение поля SampleDiameter_mm (столбец 5)
            col_no = col_no_diameter;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.SampleDiameter_mm = val;
            }
            else rec.SampleDiameter_mm = GetSampleDiameter_mm ();

            // значение поля Deviator_kPa (столбец 6)
            col_no = col_no_deviator;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val;
            }
            // значение поля Deviator_MPa
//          col_no = col_no_deviator_mpa;
            col_no = (col_no_deviator > 0) ? -1 : col_no_deviator_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Deviator_kPa = val * 1000.0;
            }
            // значение поля VerticalDeformation_mm (столбец 7)
            col_no = col_no_delta_h;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalDeformation_mm = val;
            }
            // значение поля CellPress_kPa (столбец 8)
            col_no = col_no_sigma3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val;
            }
            // значение поля CellPress_MPa
//          col_no = col_no_sigma3_mpa;
            col_no = (col_no_sigma3 > 0) ? -1 : col_no_sigma3_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellPress_kPa = val * 1000.0;
            }
            // значение поля CellVolume_mm3 (столбец 9)
            col_no = col_no_cell_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val;
            }
            // значение поля CellVolume_cm3
//          col_no = col_no_cell_volume_cm3;
            col_no = (col_no_cell_volume > 0) ? -1 : col_no_cell_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.CellVolume_mm3 = val * 1000.0;
            }
            // значение поля PorePress_kPa (столбец 10)
            col_no = col_no_pore_press;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val;
            }
            // значение поля PorePress_MPa
//          col_no = col_no_pore_press_mpa;
            col_no = (col_no_pore_press > 0) ? -1 : col_no_pore_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PorePress_kPa = val * 1000.0;
            }
            // значение поля PoreVolume_mm3 (столбец 11)
            col_no = col_no_pore_volume;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val;
            }
            // значение поля PoreVolume_cm3
//          col_no = col_no_pore_volume_cm3;
            col_no = (col_no_pore_volume > 0) ? -1 : col_no_pore_volume_cm3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.PoreVolume_mm3 = val * 1000.0;
            }
            // значение поля VerticalPress_kPa (столбец 12)
            col_no = col_no_sigma;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val;
            }
            // значение поля VerticalPress_MPa
//          col_no = col_no_sigma_mpa;
            col_no = (col_no_sigma > 0) ? -1 : col_no_sigma_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.VerticalPress_kPa = val * 1000.0;
            }
            // значение поля Trajectory (столбец 13)
            col_no = col_no_trajectory;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    if      (strcmp (substr, "RPSReconsolidation"    ) == 0) rec.Trajectory = DataPoint_Universal :: trjRPSReconsolidation    ;
                    else if (strcmp (substr, "MoisturingBackPressure") == 0) rec.Trajectory = DataPoint_Universal :: trjMoisturingBackPressure;
                    else if (strcmp (substr, "Consolidation"         ) == 0) rec.Trajectory = DataPoint_Universal :: trjConsolidation         ;
                    else if (strcmp (substr, "CTC"                   ) == 0) rec.Trajectory = DataPoint_Universal :: trjCTC                   ;
                    else if (strcmp (substr, "HC"                    ) == 0) rec.Trajectory = DataPoint_Universal :: trjHC                    ;
                    else if (strcmp (substr, "ReconsolidationWoDrain") == 0) rec.Trajectory = DataPoint_Universal :: trjReconsolidationWoDrain;
                }
            }
            // значение поля Epsylon1
            col_no = col_no_epsylon;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon1 = val;
            }


            // значение поля EpsylonV
            col_no = col_no_epsylonv;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.EpsylonV = val;
            }
#ifdef __DELETED_FRAGMENT__
            // значение поля Epsylon3
            col_no = col_no_epsylon3;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.Epsylon3 = val;
            }
#endif /*__DELETED_FRAGMENT__*/

            // значение поля ShearDeformation_mm
            col_no = col_no_shear_deform_mm;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearDeformation_mm = val;
            }

            // значение поля ShearPress_kPa
            col_no = col_no_shear_press_kpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPress_kPa = val;
            }

            // значение поля ShearPress_MPa
            col_no = (col_no_shear_press_kpa > 0) ? -1 : col_no_shear_press_mpa;
            if (col_no > 0)
            {
                val = 0.0;
                err_code = DataFile_GetNumberValue (p_geotek_file, col_no, &val);
                if (!err_code) rec.ShearPress_kPa = val * 1000.0;
            }

            // временная обработка поля Stage для случая одноплоскостного среза
            // в дальнейшем, когда для среза будет выделен отдельный тип
            // TExperimentData_Shear, эту обработку нужно будет убрать
            col_no = col_no_stage;
            if (col_no > 0)
            {
                val = 0.0;
                char substr [100];
                err_code = DataFile_GetToken (p_geotek_file, col_no, substr);
                if (!err_code)
                {
                    QByteArray substr_wincp = substr;
                    QTextCodec *codec = QTextCodec::codecForName ("Windows-1251");
                    QString substr_qt = codec->toUnicode (substr_wincp);
                    if (
//                       (strcmp (substr_qt, "Срез") == 0)
                         (substr_qt == "Срез")
                         &&
                         ( (rec.Action == DataPoint_Universal :: actStabilization) ||
                           (rec.Action == DataPoint_Universal :: actLoadStage    )  )
                       )
                    {
                        rec.Trajectory = DataPoint_Universal :: trjCTC;
                    }
                }
            }


            // значение поля CellPress (sigma3, всестороннее давление). Если оно задано
            // снаружи (Commonsigma3_kPa > 0), то во всех записях, относящихся к нагружению,
            // вместо значения из файла берётся заданное
/*
            if (CommonSigma3_kPa > 0.0)
            {
                if (rec.Trajectory == DataPoint_TriaxialCompression :: trjCTC) rec.CellPress_kPa = CommonSigma3_kPa;
            }
*/
#ifdef __DELETED_FRAGMENT__
            // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
            if (col_no_epsylon < 0)
            {
                do
                {
                if (rec.SampleHeight_mm < 1.0) break;
                double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
#ifdef HAVE_C11
                if (std::isnan (eps1)) break;
                if (std::isinf (eps1)) break;
#else
                if (isnan (eps1)) break;
                if (isinf (eps1)) break;
#endif
                rec.Epsylon1 = eps1;
                }
                while (0);
            }
#endif /*__DELETED_FRAGMENT__*/

//          rec.USE_IN_PROCESSING = true;
            Data.append (rec);

        } // end if readed no-void line

    }

    // После того, как считаны все строки файла, делается
    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
    GetCommonSampleSizesFromReadedDataSource ();

    // После того, как считаны все строки файла, делается нахождение параметров,
    // которые могли отсутствовать в файле, но могут быть рассчитаны. Часть таких
    // параметров могла уже быть рассчитана в процессе считывания строк файла, но
    // часть можно найти только когда все строки считаны

    // если в файле отсутствует столбец поля Epsylon1, то соответствующее значение рассчитывается вручную
    if (col_no_epsylon < 0)
    {
#ifdef __DELETED_FRAGMENT__
        do
        {
//      double sample_height = rec.SampleHeight_mm;
        double sample_height = GetSampleHeight_mm ();
        if (sample_height < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / sample_height;
#ifdef HAVE_C11
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
#else
        if (isnan (eps1)) break;
        if (isinf (eps1)) break;
#endif
        rec.Epsylon1 = eps1;
        }
        while (0);
#endif /*__DELETED_FRAGMENT__*/

        CalcEpsylon1ByVerticalDeform_GeoTek ();

    }

    // Нахождение значений EpsylonV (если этого поля не было в считанном файле)
    if ((col_no_epsylonv < 0))
    {
        // случай, когда в файле нет столбцов EpsilonV и Epsilon3
        // это - нормальный файл (штатный формат ГеоТек)
        // в этом случае поля будут рассчитаны по значениям PoreVolume или CellVolume

        // сначала определяем, по какому из двух полей (PoreVolume или CellVolume) вести расчёт

        bool calc_by_pore_volume = false;
        bool calc_by_cell_volume = false;

        if ((col_no_pore_volume >= 0) || (col_no_pore_volume_cm3 >= 0))
        {
            // случай, когда есть поле PoreVolume
            // проверяется, что значения в поле PoreVolume актуальные (а не, например, все 0)
            bool pore_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_Universal::trjCTC) continue;
                double val = (Data.at(i).PoreVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) pore_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (pore_volume_is_actual) calc_by_pore_volume = true ;
        }

        if ((!calc_by_pore_volume) && ((col_no_cell_volume >= 0) || (col_no_cell_volume_cm3 >= 0)))
        {
            // случай, когда есть поле CellVolume
            // проверяется, что значения в поле CellVolume актуальные (а не, например, все 0)
            bool cell_volume_is_actual = false;

            // !!!ATT!!! собственно проверка
            int non_void_val_count = 0;
            for (int i=0; i<Data.size(); i++)
            {
                if (Data.at(i).Trajectory != DataPoint_Universal::trjCTC) continue;
                double val = (Data.at(i).CellVolume_mm3);
                if (!TVoidValueWork::HasValue (val)  ) continue;
                if ((val > -1.0e-7) && (val < 1.0e-7)) continue;
                non_void_val_count ++ ;
            }
            if (non_void_val_count > 20) cell_volume_is_actual = true ;    // считаем, что значения актуальны если на участке нагружения (СТС) есть более 20 непустых значений

            if (cell_volume_is_actual) calc_by_cell_volume = true ;
        }

        if      (calc_by_pore_volume) CalcEpsylonVByPoreValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else if (calc_by_cell_volume) CalcEpsylonVByCellValue_GeoTek ();    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume
        else
        {
            // Ошибка: невозможно рассчитать значения EpsylonV и Epsylon3
        }
    }

    DataFile_FileClose (p_geotek_file);
    DataFile_Destroy (p_geotek_file);

    // запись считанных размеров образца в значения
    // CommonSampleHeight_mm и CommonSampleDiameter_mm
    // чтобы можно было использовать их при необходимости
    // (в первую очередь - чтобы автоматически установить
    // правильные размеры в структуре данных образца)
//  GetCommonSampleSizesFromReadedDataSource ();

    return true;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по PoreVolume
bool TExperimentData_Universal :: CalcEpsylon1ByVerticalDeform_GeoTek ()
{
    if (Data.size () < 1) return false;

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double vertical_deform_ctc = 0.0;
//  double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
//  double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double h_obrazca_ctc = h_0;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значение Epsylon1 не рассчитывается

            Data[i].Epsylon1 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_Universal::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                vertical_deform_ctc = Data.at(i).VerticalDeformation_mm;
                h_obrazca_ctc = (h_0 - vertical_deform_ctc);

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

            double epsylon1 = 0.0;
            if (h_obrazca_ctc > 1.0) epsylon1 = (Data.at(i).VerticalDeformation_mm - vertical_deform_ctc) / h_obrazca_ctc;
            Data[i].Epsylon1 = epsylon1;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по PoreVolume
bool TExperimentData_Universal :: CalcEpsylonVByPoreValue_GeoTek ()
{
    if (Data.size () < 1) return false;

    // Расчёт значений EpsylonV и Epsylon3 по PoreVolume

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double pore_volume_0   = 0.0;
    double pore_volume_ctc = 0.0;
    double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
    double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double v_obrazca_ctc = v_obrazca_0;

    pore_volume_0 = Data.at(0).PoreVolume_mm3;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значения EpsylonV и Epsylon3 не рассчитываются

            Data[i].EpsylonV = 0.0;
//          Data[i].Epsylon3 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_Universal::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                pore_volume_ctc = Data.at(i).PoreVolume_mm3;
                v_obrazca_ctc = (v_obrazca_0 /*+ pore_volume_ctc - pore_volume_0*/);

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

//          double v_obrazca_ctc = (v_obrazca_0 /*+ pore_volume_ctc - pore_volume_0*/);

//          double epsylonv = (Data.at(i).PoreVolume_mm3 - pore_volume_ctc) / ;
//          double epsylon3 = (epsylonv + Data.at(i).Epsylon) / 2.0;

//          Data[i].EpsylonV = epsylonv;
//          Data[i].Epsylon3 = epsylon3;

            double epsylonv = 0.0;
            if (v_obrazca_ctc > 1.0e-4) epsylonv = (Data.at(i).PoreVolume_mm3 - pore_volume_ctc) / v_obrazca_ctc;
            Data[i].EpsylonV = epsylonv;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/
// Расчёт значений EpsylonV по CellVolume
bool TExperimentData_Universal :: CalcEpsylonVByCellValue_GeoTek ()
{
    if (Data.size () < 1) return false;

    // Расчёт значений EpsylonV и Epsylon3 по CellVolume

    bool   ctc_was_started = false;
    int    first_ctc_idx   = -1;
    double cell_volume_0   = 0.0;
    double cell_volume_ctc = 0.0;
    double vert_deform_ctc = 0.0;
    double d_0 = GetSampleDiameter_mm ();
    double h_0 = GetSampleHeight_mm   ();
    double v_obrazca_0   = 3.14159265354 * d_0 * d_0 / 4.0 * h_0;
    double v_obrazca_ctc = v_obrazca_0;
    double d_rod = GetRodDiameter_mm  ();
    double s_rod         = 3.14159265354 * d_rod * d_rod / 4.0;

    cell_volume_0 = Data.at(0).CellVolume_mm3;

    for (int i=0; i<Data.size (); i++)
    {
        // проход по всем точкам данных эксперимента

        if (!ctc_was_started)
        {
            // если девиаторное нагружение (CTC) ещё не начиналось, то значения EpsylonV и Epsylon3 не рассчитываются

            Data[i].EpsylonV = 0.0;
//          Data[i].Epsylon3 = 0.0;

            if (Data.at(i).Trajectory == DataPoint_Universal::trjCTC)
            {
                ctc_was_started = true ;
                first_ctc_idx = i;
                cell_volume_ctc = Data.at(i).CellVolume_mm3;
                vert_deform_ctc = Data.at(i).VerticalDeformation_mm;
                v_obrazca_ctc = (v_obrazca_0 /* + cell_volume_0 - cell_volume_ctc - s_rod * (vert_deform_ctc - vert_deform_0) */ );

                continue;
            }
        }
        else
        {
            // с момента начала девиаторного нагружения (CTC) значения EpsylonV и Epsylon3 рассчитываются

            double epsylonv = 0.0;
            double d_v_rod  = s_rod * (Data.at(i).VerticalDeformation_mm - vert_deform_ctc);
            if (v_obrazca_ctc > 1.0e-4) epsylonv = (cell_volume_ctc - Data.at(i).CellVolume_mm3 - d_v_rod) / v_obrazca_ctc;
            Data[i].EpsylonV = epsylonv;

        }
    }

    return true ;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* считывание данных из готового набора точек                       */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: ReadFromPointsList (QVector <DataPoint_Universal> &PointsList)
{
BEGIN:

    ClearError ();

    // предварительная очистка набора данных
    Data.clear ();

    // цикл считывания данных из списка точек
    for (int i=0; i<PointsList.count(); i++)
    {
        // создание (и обнуление) структуры для одной точки данных эксперимента
        DataPoint_Universal rec;

        // считывание следующей точки из списка
        rec = PointsList.at (i);
/*
        rec.VerticalPress_kPa = rec.Deviator_kPa + rec.CellPress_kPa;

        // значения полей SampleHeight_mm и SampleDiameter_mm - в файле такие столбцы отсутствуют,
        // поэтому берутся единые значения для образца, которые должны быть установлены заранее
        rec.SampleHeight_mm   = GetSampleHeight_mm   (); // CommonSampleHeight_mm  ;
        rec.SampleDiameter_mm = GetSampleDiameter_mm (); // CommonSampleDiameter_mm;

        // значение поля Epsylon1 - рассчитывается вручную (в файле такой столбец отсутствует)
        do
        {
        if (rec.SampleHeight_mm < 1.0) break;
        double eps1 = rec.VerticalDeformation_mm / rec.SampleHeight_mm;
        if (std::isnan (eps1)) break;
        if (std::isinf (eps1)) break;
        rec.Epsylon1 = eps1;
        }
        while (0);

//      rec.USE_IN_PROCESSING = true;
*/
        Data.append (rec);
    }

    return true;
}

/*------------------------------------------------------------------*/
// определяет, содержит ли файл GeoTek данные по высоте и диаметру образца
bool TExperimentData_Universal :: GeoTekFile_HasHeightAndDiameter (QString FileName)
{   /*
VAR: */
    char filename [1024];
    char *s;
    QString qs;
    int err_code = 0;
    TDataFile *p_geotek_file;

    // номера столбцов в файле, из которых будет проводиться считывание соответствующих значений
    int col_no_height   = -1;    ///< Высота образца в мм
    int col_no_diameter = -1;    ///< Диаметр образца в мм

BEGIN:

    ClearError ();

    // открытие файла с данными
    p_geotek_file = DataFile_New (1000, 100);

    DataFile_SetCharOfDelim  (p_geotek_file, (char *)";\t");
    DataFile_SetCharOfNumb   (p_geotek_file, (char *)"0123456789.+-Ee");
    DataFile_SetCharOfOther  (p_geotek_file, (char *)"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_/\\%@$!~");
    DataFile_SetCharOfVoid   (p_geotek_file, (char *)" ");
    DataFile_SetComment      (p_geotek_file, (char *)"#");
    DataFile_SetDecimalPoint (p_geotek_file, ',');

    strcpy (filename, FileName.toLocal8Bit().constData());
    err_code = DataFile_FileOpen (p_geotek_file, filename);
    if (err_code)
    {
//      qDebug () << "ERROR: Can't open file " << filename;
        SetError ("Не удалось ввести данные эксперимента в программу\nКод ошибки: 1900:0007");
        return false;
    }
//  qDebug () << "SUCCESS: File " << filename << " is opened";

    // определение в каких столбцах находятся данные по высоте и диаметру образца
    // определяются столбцы по их названиям, которые считываются из 1-ой строки файла
    do
    {
        // считывание первой строки
        s = DataFile_ReadNextNoVoidLine (p_geotek_file);
        if (s != NULL)
        {
            // разбор считанной строки
            DataFile_ParceReadedLine (p_geotek_file);
            if (DataFile_LastErrCode (p_geotek_file)) break;
        }

        for (int i=1; i<=DataFile_ShowMaxValPerLine(p_geotek_file); i++)
        {
            char substr [100];
            err_code = DataFile_GetToken (p_geotek_file, i, substr);
            if (err_code) continue;

            if (0);
            else if (strcmp (substr, "SampleHeight_mm"       ) == 0) col_no_height   = i;
            else if (strcmp (substr, "SampleDiameter_mm"     ) == 0) col_no_diameter = i;
        }

        DataFile_FileClose (p_geotek_file);
        DataFile_Destroy (p_geotek_file);
    }
    while (0);

    if ((col_no_height >= 0) && (col_no_diameter >= 0)) return true ;

    return false;
}
/*------------------------------------------------------------------*/
// !!!ATT!!! временно

//QList <TExperimentDataPart> UnloadParts;
// Нахождение всех участков разгрузки в данных эксперимента трёхосного сжатия
void TExperimentData_Universal :: FillUnloadParts ()
{
    // первоначальная очистка списка участков разгружения
    UnloadParts.clear ();

    // проверки на то, что данные эксперимента не пустые
    const int minimal_data_points_count = 10;
    if (Data.count () < minimal_data_points_count) return;

    // поиск точки максимального и минимального значений sigma1,
    // а также диапазона разброса их значений
    double val_max = -1.0e18, val_min = 1.0e18;
    double d_val = 0.0;
    for (int i=0; i<Data.count(); i++)
    {
        double val = Data[i].VerticalPress_kPa;
        if (val > val_max) val_max = val;
        if (val < val_min) val_min = val;
    }
    d_val = val_max - val_min;

    // установка значений верхней и нижней границ, по которым определяются
    // участки разгрузки/повторного нагружения
/*  const double hi_border_ratio = 0.75;
    const double lo_border_ratio = 0.25;
*/  const double hi_border_ratio = CFG_FillUnloadParts_HiRatio;
    const double lo_border_ratio = CFG_FillUnloadParts_LoRatio;
    double val_hi , val_lo ;
    val_hi = val_min + d_val * hi_border_ratio;
    val_lo = val_min + d_val * lo_border_ratio;

    // цикл определения участков разгрузки и занесения их в список
    // первоначально точкой начала поиска делаем 1-ую точку данных
    // первоначально состоянием алгоритма делаем "поиск точки
    // достаточно большого нагружения (верхней границы)"

    enum find_state_tag
    {
        fsBASE_POINT   = 0,
        fsUNLOAD_BEGIN = 1,
        fsUNLOAD_END   = 2,
        fsStub = -1
    }
    find_state = fsBASE_POINT;

    int    curr_unload_begin_idx = -1;
    int    curr_unload_end_idx   = -1;
    double curr_unload_begin     = -1.0e18;
    double curr_unload_end       =  1.0e18;

    for (int i=0; i<Data.count(); i++)
    {

        double val = Data[i].VerticalPress_kPa;

        if (0);

        // если сейчас идёт поиск точки достаточно большого нагружения,
        // то идём от текущей точки начала поиска вперёд пока не
        // встретим точку, достигающую верхней границы.
        // Если такая точка достигнута, то запоминаем её как временную
        // точку начала текущего участка разгрузки.
        // Переходим к состоянию поиска начала разгрузки
        else if (find_state == fsBASE_POINT)
        {
            if (val >= val_hi)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                find_state = fsUNLOAD_BEGIN;
            }
        }

        // если сейчас идёт поиск начала разгрузки, то ищем
        // точку, которая достигает нижней границы (достаточно малое
        // нагружение). При этом всё время запоминаем максимальную
        // встретившуюся точку. Если точка, достигающая нижней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это, возможнон, этап разгрузки, а встреченная по пути максимальная
        // точка будет точкой начала разгрузки. Запоминаем её и
        // переходим к этапу поиска завершения разгрузки
        else if (find_state == fsUNLOAD_BEGIN)
        {
            if (val <= val_lo)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
                find_state = fsUNLOAD_END;
            }

            if (val > curr_unload_begin)
            {
                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
            }
        }

        // если сейчас идёт поиск завершения разгрузки, то ищем
        // точку, которая достигает верхней границы (достаточно большое
        // нагружение). При этом всё время запоминаем минимальную
        // встретившуюся точку. Если точка, достигающая верхней
        // границы не встретилась, значит эксперимент не содержал
        // этапов разгрузки. Если же такая точка есть, то, значит
        // это этап разгрузки, а встреченная по пути минимальная
        // точка будет точкой завершения разгрузки и начала повторного
        // нагружения. Запоминаем её, записываем пару точек начала/
        // завершения разгрузки в список участков разгрузки.
        // После этого переходим к этапу поиска следующего участка
        // разгрузки (если участков разгрузки может быть несколько
        // в одном эксперименте). Поиск будет продолжен с текущей
        // точки, то есть, с точки верхней границы.
        else if (find_state == fsUNLOAD_END)
        {
            if (val < curr_unload_end)
            {
                curr_unload_end_idx = i;
                curr_unload_end     = val;
            }

            if (val >= val_hi)
            {
                TExperimentDataPart unload_part;
                unload_part.BeginPoint = curr_unload_begin_idx;
                unload_part.EndPoint   = curr_unload_end_idx  ;
                UnloadParts.append (unload_part);

                curr_unload_begin_idx = i;
                curr_unload_begin     = val;
                curr_unload_end_idx = -1;
                curr_unload_end     = val;

                find_state = fsUNLOAD_BEGIN;
            }
        }
    }
}
/*------------------------------------------------------------------*/

// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения вертикальной деформации sigma1 по введённому
// значению sigma3 и значению девиатора
void   TExperimentData_Universal :: SetCTCSigma3AndRecalcSigma1 (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_Universal :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].VerticalPress_kPa = Data[i].Deviator_kPa + Data[i].CellPress_kPa;
        }
    }
}
// устанавливает новое значение sigma3 во все записи, относящиеся к этапу нагружения (CTC)
// и пересчитывает для этих записей значения девиатора по введённому
// значению sigma3 и значению вертикальной деформации sigma1
void   TExperimentData_Universal :: SetCTCSigma3AndRecalcDeviator (double Value_kPa)
{
    if (Value_kPa <= 0.0) return;

    for (int i=0; i<Data.count(); i++)
    {
        if (Data[i].Trajectory == DataPoint_Universal :: trjCTC)
        {
            Data[i].CellPress_kPa = Value_kPa;
            Data[i].Deviator_kPa  = Data[i].VerticalPress_kPa - Data[i].CellPress_kPa;
        }
    }
}
// проверяет все записи, относящиеся к этапу нагружения (CTC) и находит значение
// sigma3, действовавшее на этом этапе (как среднее округлённое значение по всем записям CTC)
double TExperimentData_Universal :: GetCTCSigma3_kPa ()
{
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    int count = Data.count();
    double sigma3;
    double sigma3_sum = 0.0;
    int    sigma3_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_Universal data_point = Data [i];
        sigma3 = data_point.CellPress_kPa;
        if ((data_point.Trajectory == DataPoint_Universal::trjCTC) &&             // берутся значения sigma3 только на этапе собственно эксперимента
            (sigma3 > 0.1                                                  )  )             // берутся только ненулевые значения sigma3
        {
            sigma3_sum = sigma3_sum + sigma3;
            sigma3_cnt ++ ;
        }
    }
    if (sigma3_cnt > 0)
    {
        sigma3 = sigma3_sum / sigma3_cnt;
        sigma3 = floor (sigma3 + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
    else
    {
        TVoidValueWork :: SetNoValue (sigma3);
    }
    return sigma3;
}
/*------------------------------------------------------------------*/
/* Нахождение размеров образца по считанным данным эксперимента     */
/* Использование имеет смысл при считывании данных из источников,   */
/* в которых внутри записаны размеры образца (например, файлы       */
/* выгрузки ГеоТек)                                                 */
/* Найденные значения будут записаны в CommonSampleHeight_mm и      */
/* CommonSampleDiameter_mm. Если до этого там находились какие-то   */
/* другие значения, например, заданные извне, они будут перетёрты.  */
/*------------------------------------------------------------------*/

// проверяет записи начиная с первой и пока не встретит такую,
// где содержатся ненулевые значения высоты и диаметра
// Найденные значения округляются и записываются в
// CommonSampleHeight_mm и CommonSampleDiameter_mm
bool TExperimentData_Universal :: GetCommonSampleSizesFromReadedDataSource ()
{
    int count = Data.count();
    double height  ;
    double diameter;

    for (int i=0; i<count; i++)
    {
        DataPoint_Universal data_point = Data [i];
        height   = data_point.SampleHeight_mm  ;
        diameter = data_point.SampleDiameter_mm;

        // округление
        height   = floor (height   + 0.5);
        diameter = floor (diameter + 0.5);

        if ((height > 1.0) && (diameter > 1.0)) // берутся только ненулевые значения размеров образца
        {
            SetSampleHeight_mm   (height  );
            SetSampleDiameter_mm (diameter);
            return true ;
        }
    }

    return false;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* Определение того, являются ли считанные данные экспериментом     */
/* компрессионного сжатия мерзлого грунта и, если да, то нахождение */
/* признака проведения оттаивания                                   */
/*------------------------------------------------------------------*/

// проверяет записи начиная с первой и анализирует поле Mode
// Первоначально считаем, что эксперимент не является экспериментом
// компрессионного сжатия мерзлого грунта.
// Если встретилось значение поля Mode FrozenCompression, то
// это - эксперимент компрессионного сжатия мерзлого грунта.
// Далее, если встречается запись, где значение поля Mode
// ThawedCompression, а на предыдущей записи - FrozenCompression,
// то устанавливается признак наличия оттаивания. Если такой
// записи не встретилось, а эксперимент является компрессионным
// сжатием мерзлого грунта, то признак оттаивания сбрасывается.
// Если же эксперимент не является компрессионным сжатием
// мерзлого грунта, то признак оттаивания не меняется.
bool TExperimentData_Universal :: GetFrozenCmprsIsThawingFromReadedDataSource ()
{
    int count = Data.count();
    bool is_frozencmprs = false;
    bool is_thawing     = false;

    for (int i=0; i<count; i++)
    {
        DataPoint_Universal data_point = Data [i];

        if (data_point.Mode == DataPoint_Universal::modeFrozenCompression) is_frozencmprs = true ;

        if ((i>0) && (is_frozencmprs))
        {
            if ((Data [i-1].Mode == DataPoint_Universal::modeFrozenCompression) &&
                (data_point.Mode == DataPoint_Universal::modeThawedCompression)  )
            {
                is_thawing = true ;
            }
        }
    }

    if (is_frozencmprs) SetFrozenCmprsIsThawing (is_thawing);

    return true;
}
/*------------------------------------------------------------------*/

/*==================================================================*/
/*          Методы подготовки данных (исправления дефектов)         */
/*==================================================================*/

/*------------------------------------------------------------------*/
bool TExperimentData :: IndexesOfReferencePoints_ForApproximateDataInterval (int DataSize,
                                                                             int IntervalBeginIdx, int IntervalEndIdx,
                                                                             int ApproxBaseSize,
                                                                             int & LeftPartBeginIdx, int & LeftPartEndIdx,
                                                                             int & RightPartBeginIdx, int & RightPartEndIdx)
{
    int sel_row_first = IntervalBeginIdx;
    int sel_row_last  = IntervalEndIdx  ;

    // ----- выбор эталонных участков, находящихся слева и справа от сглаживаемого ----- //

    // выбираем ApproxBaseSize точек исходного массива, находящихся
    // слева от сглаживаемого участка и столько же справа. Если с одной из
    // сторон нужного числа точек нет (граница исходного массива), то
    // недостающее число точек набирается с другой стороны от сглаживаемого
    // участка. Если же с обеих сторон не набирается 2 x ApproxBaseSize
    // точек, то сглаживание не проводится в виду недостаточности исходных
    // данных
    // !!!ATT!!! при подсчётах индексов здесь возможна некоторая неаккуратность
    //           (на один больше/на один меньше). В данном случае это не играет
    //           роли, так как будет проводиться апапроксимация с применением МНК.
    //           Главное, чтобы в эталонные точки не попали данные из участка
    //           с выбросами
    int left_begin, left_end, right_begin, right_end;
    int rest = 0;
    int last_idx = DataSize - 1;

    // сначал левый участок
    if (sel_row_first > (ApproxBaseSize + 1))
    {
        left_begin = sel_row_first - ApproxBaseSize;
        left_end   = sel_row_first - 1;
        rest = 0;
    }
    else if (sel_row_first > 2)
    {
        left_begin = 0;
        left_end   = sel_row_first - 1;
        rest = ApproxBaseSize - (left_end - left_begin);
    }
    else
    {
        left_begin = -1;
        left_end   = -1;
        rest = ApproxBaseSize;
    }
    // потом правый участок
    if (sel_row_last < (last_idx - ApproxBaseSize - rest - 1))
    {
        right_begin = sel_row_last + 1;
        right_end   = sel_row_last + ApproxBaseSize + rest;
        rest = 0;
    }
    // если справа места не хватило, причём слева тоже остался невместившийся
    // кусок (rest > 0), то дальше ловить нечего - выходим
    else if (rest > 0) return false;
    // иначе
    else if (sel_row_last < (last_idx - 2))
    {
        right_begin = sel_row_last + 1;
        right_end   = last_idx;
        rest = ApproxBaseSize - (right_end - right_begin);
    }
    else
    {
        right_begin = -1;
        right_end   = -1;
        rest = ApproxBaseSize;
    }
    // если после правого участка ещё что-то осталось, пробуем, если
    // возможно, добрать их слева. Если невозможно - выход.
    if (rest > 0)
    {
        if (left_begin > (rest + 1)) left_begin = left_begin - rest;
        else                         return false;
    }

    LeftPartBeginIdx  = left_begin ;
    LeftPartEndIdx    = left_end   ;
    RightPartBeginIdx = right_begin;
    RightPartEndIdx   = right_end  ;

    return true ;
}

double TExperimentData :: Polynom (double ArgX, int PolynomPower, double * CoeffArray)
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

/* Функция, вычисляющая производную полинома */
double TExperimentData :: PolynomDeriv (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=1; i<=m; i++)
    {
        a     = CoeffArray [i];
        y     = y + a * i * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/* Функция, вычисляющая вторую производную полинома */
double TExperimentData :: PolynomDerivDeriv (double ArgX, int PolynomPower, double * CoeffArray)
{
    int m = PolynomPower;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=2; i<=m; i++)
    {
        a     = CoeffArray [i];
        y     = y + a * i * (i-1) * x_pow;
        x_pow = x_pow * ArgX;
    }
    return y;
}

/*------------------------------------------------------------------*/
void TExperimentData :: FluctuationRangeAboutPolynom (int Count, double *X, double *Y, int PolynomPower, double * CoeffArray, double &FluctMin, double &FluctMax)
{
    // определение величин случайных отклонений данных
    // на соседних участках и формирование аналогичных
    // отклонений данных заполняющего массива
    FluctMax = 0.0;
    FluctMin = 0.0;
    for (int i=0; i<Count; i++)
    {
        double y     = Polynom (X[i], PolynomPower, CoeffArray);
        double delta = Y[i] - y;
        if (delta < FluctMin) FluctMin = delta;
        if (delta > FluctMax) FluctMax = delta;
    }
}

/*------------------------------------------------------------------*/
bool TExperimentData :: InitialMakeIntervalsOfData (int Count)
{
//  bool result = false;
    bool error_flag = false;

    int intervals_count = 0;
    Q_UNUSED (intervals_count);
/*
    const int MINIMAL_INTERVALS_COUNT         = PREP_COMBO_MINIMAL_INTERVALS_COUNT        ;
    const int MINIMAL_POINTS_FOR_LOCAL_APPROX = PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX;
    const int FIRST_INTERVALS_COUNT           = PREP_COMBO_FIRST_INTERVALS_COUNT          ;
    const int MINIMAL_POINTS_COUNT = MINIMAL_INTERVALS_COUNT *
                                     MINIMAL_POINTS_FOR_LOCAL_APPROX;
*/
    const int MINIMAL_INTERVALS_COUNT         = ExperimentDataPrepareConfig.GetPrs3Combo_MinimalIntervalsCount ();
    const int MINIMAL_POINTS_FOR_LOCAL_APPROX = ExperimentDataPrepareConfig.GetCommon_MinimalPointsForLocalApproximation ();
    const int FIRST_INTERVALS_COUNT           = ExperimentDataPrepareConfig.GetPrs3Combo_FirstIntervalsCount ();
    const int MINIMAL_POINTS_COUNT            = ExperimentDataPrepareConfig.GetCommon_MinimalPointsForPrepare ();

    Q_UNUSED (MINIMAL_INTERVALS_COUNT);

    if (Count < MINIMAL_POINTS_COUNT) {error_flag = true ; goto END;}

    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    {
        ApproxIntervals.clear   ();
        ApproxIntervals.squeeze ();

        int  curr_interval_begin_idx = 0;
        int  curr_interval_end_idx   = 0;
        int  last_idx  = Count - 1;
        bool exit_flag = false;

        while (!exit_flag)
        {
            // конец текущего интервала - это его начало плюс стандартная длина
            curr_interval_end_idx = curr_interval_begin_idx + FIRST_INTERVALS_COUNT;
            // проверяем, не дошли ли мы ещё до конца данных
            if (curr_interval_end_idx >= last_idx)
            {
                // если конец данных достигнут, то
                curr_interval_end_idx = last_idx; // ограничиваем интервал
                exit_flag = true;                 // признак завершения цикла
            }
            else if (curr_interval_end_idx >= (last_idx - MINIMAL_POINTS_FOR_LOCAL_APPROX))
            {
                // если конец данных ещё не достигнут, но мы к нему уже
                // приблизились настолько, что достаточного места для следующего
                // интервала уже не остаётся, то
                curr_interval_end_idx = last_idx; // продляем интервал до конца
                exit_flag = true;                 // признак завершения цикла
            }
            else
            {
                // если до конца данных ещё далеко, то
                // спокойно создаём текущий интервал с имеющимися границами
            }

            // собственно создание интервала
            one_interval_data curr_interval;
            curr_interval.begin = curr_interval_begin_idx;
            curr_interval.end   = curr_interval_end_idx  ;
            ApproxIntervals.append (curr_interval);

            // переход к следующему интервалу
            curr_interval_begin_idx = curr_interval_end_idx + 1;

            // дополнительная защита: если число интервалов уже
            // дошло до число всех точек графика - тут явно что-то не так
            if (ApproxIntervals.count() >= last_idx) {exit_flag = true; error_flag = true;}
        }

// DEBUG PRINT -----------------------------------------------
for (int i=0; i<ApproxIntervals.count(); i++)
{
    if (ApproxIntervals.at(i).deleted) continue;

    int interval_begin_idx = ApproxIntervals[i].begin;
    int interval_end_idx   = ApproxIntervals[i].end  ;

//  qDebug () << "DEBUG PRINT: i=" << i << ", interval indexes: " << interval_begin_idx << "..." << interval_end_idx << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();
} // ---------------------------------------------------------


//      result = true;

    } // конец шага 1 - разбиения исходного графика на интервалы

END:
    return !error_flag;
//  return result;
}

/*------------------------------------------------------------------*/
bool TExperimentData :: ApproximateXYByIntervals ()
{   /*
VAR: */
    bool   result = true ;
    const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];
    int intervals_count = 0;
    int last_idx = 0;
    TMathMethods math_methods;
BEGIN:
    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов)  */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    /*        PrepXYDataArray должен быть подготовлен - в его поля X и Y */
    /*        должны быть записаны значения аппроксимируемых параметров  */
    /*        из данных экспериментов. Размер PrepXYDataArray должен со- */
    /*        ответствовать числу точек в данных эксперимента. Поля      */
    /*        Enabled здесь игнорируются.                                */
    /*        ApproxIntervals тоже должны быть подготовлены - интервалы  */
    /*        должны соответствовать данным эксперимента.                */
    /*        В результате работы в поля Y_approx будут записаны аппрок- */
    /*        симированные значения, а в поля dY_approx и ddY_approx     */
    /*        будут записаны первая и вторая производные соответственно  */

    // цикл по всем интервалам на графике
    intervals_count = ApproxIntervals.count() - 1;
    last_idx        = PrepXYDataArray.count() - 1;

    // предварительное задание значений результирующих полей
    for (int i=0; i<=last_idx; i++)
    {
        PrepXYDataArray[i].Y_approx   = PrepXYDataArray[i].Y;
        PrepXYDataArray[i].dY_approx  = 0.0;
        PrepXYDataArray[i].ddY_approx = 0.0;
        PrepXYDataArray[i].ApproxDev  = 0.0;
    }


    for (int j=0; j<=intervals_count; j++)
    {
        if (ApproxIntervals[j].deleted) continue;

        int i_begin = ApproxIntervals[j].begin;
        int i_end   = ApproxIntervals[j].end  ;

        if ((i_begin < 0) || (i_begin >= last_idx)) continue;
        if ((i_end   < 0) || (i_end   >= last_idx)) continue;
//      if (i_begin > (i_end - PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)) continue;
        if (i_begin > (i_end - ExperimentDataPrepareConfig.GetCommon_MinimalPointsForLocalApproximation ())) continue;

        // чтобы можно было проводить аппрокимацию по значениям точек
        // интервала, записываем все эти значения в рабочий массив

        int n = i_end - i_begin + 1;
        double x_approx [n];
        double y_approx [n];
        int k = 0;

        for (int i=i_begin; i<=i_end; i++)
        {
            if (k< 0) continue;
            if (k>=n) continue;
            x_approx [k] = PrepXYDataArray.at(i).X;
            y_approx [k] = PrepXYDataArray.at(i).Y;
            k++;
        }

        // цикл по всем точкам графика внутри интервала и собственно
        // аппроксимация значений в точках по точкам интервала
        // здесь же вычисляются отклонения аппроксимированных точек
        // от исходных и находится максимальное отклонение на интервале
        double max_dev = 0.0;
        for (int i=i_begin; i<=i_end; i++)
        {
            math_methods.PolynomApproximation (n, (double *)x_approx, (double *)y_approx, POLYNOM_POWER, (double *)polynom_coef);
            // заполняем массив аппроксимированных точек графика и массивы производных
            PrepXYDataArray[i].Y_approx   = Polynom           (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
            PrepXYDataArray[i].dY_approx  = PolynomDeriv      (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
            PrepXYDataArray[i].ddY_approx = PolynomDerivDeriv (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
            // запоминание найденных параметров аппроксимирующего полинома в описателе интервала
            for (int k=0; k<=POLYNOM_POWER; k++) ApproxIntervals[j].polynom_coef [k] = polynom_coef [k];
            // находим текущее отклонение аппроксимированного значения от реального
            double dev = PrepXYDataArray[i].Y_approx - PrepXYDataArray[i].Y;
            // заносим в массив значения отклонений
            PrepXYDataArray[i].ApproxDev = dev;
            // обновление значения максимального отклонения на интервале
            if (dev < 0) dev = -dev;
            if (dev > max_dev) max_dev = dev;
        }
        // запись значения максимального отклонения в структуру данных текущего интервала
        ApproxIntervals[j].max_dev = max_dev;

    } // конец цикла по интервалам

    goto END;

END:
    return result;
}

/*------------------------------------------------------------------*/
/* cmp_interval_XXX - функции сравнения двух интервалов по разным   */
/*                    параметрам. Они используются для сортировки   */
/*                    (упорядочивания) интервалов                   */
/*------------------------------------------------------------------*/
static int cmp_interval_dev (const void * a, const void * b)
{
//  return (*(double*)a - *(double*)b);
    TExperimentData::one_interval_data *p_a = (TExperimentData::one_interval_data *) a;
    TExperimentData::one_interval_data *p_b = (TExperimentData::one_interval_data *) b;

    if (p_a->max_dev <  p_b->max_dev ) return -1;
    if (p_a->max_dev == p_b->max_dev ) return  0;
    if (p_a->max_dev >  p_b->max_dev ) return  1;

    return 0;
}

static int cmp_interval_order (const void * a, const void * b)
{
//  return (*(double*)a - *(double*)b);
    TExperimentData::one_interval_data *p_a = (TExperimentData::one_interval_data *) a;
    TExperimentData::one_interval_data *p_b = (TExperimentData::one_interval_data *) b;

    if (p_a->begin <  p_b->begin ) return -1;
    if (p_a->begin == p_b->begin ) return  0;
    if (p_a->begin >  p_b->begin ) return  1;

    return 0;
}
/*
static int cmp_two_double (const void * a, const void * b)
{
    return (*(double*)a - *(double*)b);

    return 0;
}
*/
/*------------------------------------------------------------------*/
/* Поиск интервалов (при текущем разбиении), на которых             */
/* отклонения аппроксимированных значений от исходных слишком       */
/* значительны. Это такие интервалы, где максимальное откло-        */
/* нение более чем в K1 раз (например, в 1.2 раза) больше чем       */
/* у K2 (например, у 80%) других интервалов, имеющих меньшие        */
/* отклонения.                                                      */
bool TExperimentData :: MarkIntervalsWithBigDeviation ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = 0.0;
BEGIN:
    intervals_count = ApproxIntervals.count() - 1;
    last_idx        = PrepXYDataArray.count() - 1;

    Q_UNUSED (last_idx);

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
        const double k1_limit  = ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K1_Limit ();
        const double k2_quant  = ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_K2_Quant ();

        // - отсортировываем интервалы по возрастанию максимального отклонения
        one_interval_data intervals_sorted_by_dev [intervals_count];
        for (int i=0; i<intervals_count; i++)
        {
            intervals_sorted_by_dev [i] = ApproxIntervals[i];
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

    goto END;
END:
    return result;
}

/*------------------------------------------------------------------*/
/* Разбиение интервалов, имеющих дефекты на более мелкие, что       */
/* даст возможность более точно выявить места нахождения де-        */
/* фектов.                                                          */
bool TExperimentData :: DivideIntervalsWithBigDeviation ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = DeviationLimit;
    const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];
    TMathMethods math_methods;
BEGIN:
    intervals_count = ApproxIntervals.count();
    last_idx        = PrepXYDataArray.count() - 1;
//  qDebug () << "intervals_count p1 = " << intervals_count;
    {
        // проход по всем интервалам, имеющим выбросы и разбиение на более мелкие
        for (int i=0; i<intervals_count; i++)
        {
            if (ApproxIntervals[i].wybros)
            {
//              qDebug () << "has wybros: interval No = " << i;
                ApproxIntervals[i].deleted = true ;

                QVector <one_interval_data> sub_intervals;
                DivideInterval (ApproxIntervals[i].begin, ApproxIntervals[i].end, sub_intervals, dev_limit);
                for (int j=0; j<sub_intervals.count(); j++) ApproxIntervals.append (sub_intervals[j]);
            }
        }
        intervals_count = ApproxIntervals.count();
//      qDebug () << "intervals_count p2 = " << intervals_count;

        // упорядочивание массива интервалов после деления интервалов, имевших выбросы
        one_interval_data intervals_sorted_by_order [intervals_count];
        for (int i=0; i<intervals_count; i++) intervals_sorted_by_order [i] = ApproxIntervals [i];
        qsort (intervals_sorted_by_order, intervals_count, sizeof(one_interval_data), cmp_interval_order);
        ApproxIntervals.clear ();
        ApproxIntervals.squeeze ();
        for (int i=0; i<intervals_count; i++) if (!intervals_sorted_by_order [i].deleted) ApproxIntervals.append (intervals_sorted_by_order [i]);
        intervals_count = ApproxIntervals.count ();


        // повторная аппроксимация графика после нового разбиения по интервалам
        // цикл по всем интервалам на графике
        for (int j=0; j<intervals_count; j++)
        {
//          qDebug () << "повторная аппроксимация графика -- 1 -- j=" << j;
            if (ApproxIntervals[j].deleted) continue;

//          qDebug () << "повторная аппроксимация графика -- 2 -- j=" << j;

            int i_begin = ApproxIntervals[j].begin;
            int i_end   = ApproxIntervals[j].end;
//          qDebug () << "повторная аппроксимация графика -- 3 -- j=" << j;

            if ((i_begin < 0) || (i_begin >= last_idx)) continue;
            if ((i_end   < 0) || (i_end   >= last_idx)) continue;
//          if (i_begin > (i_end - PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)) continue;
            if (i_begin > (i_end - ExperimentDataPrepareConfig.GetCommon_MinimalPointsForLocalApproximation())) continue;
//          qDebug () << "повторная аппроксимация графика -- 4 -- j=" << j;

            // чтобы можно было проводить аппрокимацию по значениям точек
            // интервала, записываем все эти значения в рабочий массив
//          qDebug () << "повторная аппроксимация графика -- 5 -- j=" << j;

            int n = i_end - i_begin + 1;
            double x_approx [n];
            double y_approx [n];
            int k = 0;
//          qDebug () << "повторная аппроксимация графика -- 6 -- j=" << j;

            for (int i=i_begin; i<=i_end; i++)
            {
                if (k< 0) continue;
                if (k>=n) continue;
                x_approx [k] = PrepXYDataArray[i].X;
                y_approx [k] = PrepXYDataArray[i].Y;
                k++;
            }
//          qDebug () << "повторная аппроксимация графика -- 8 -- j=" << j;

            // цикл по всем точкам графика внутри интервала и собственно
            // аппроксимация значений в точках по точкам интервала
            // здесь же вычисляются отклонения аппроксимированных точек
            // от исходных и находится максимальное отклонение на интервале
            double max_dev = 0.0;
            for (int i=i_begin; i<=i_end; i++)
            {
                math_methods.PolynomApproximation (n, (double *)x_approx, (double *)y_approx, POLYNOM_POWER, (double *)polynom_coef);
                // заполняем массив аппроксимированных точек графика и массивы производных
                PrepXYDataArray[i].Y_approx   = Polynom           (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
                PrepXYDataArray[i].dY_approx  = PolynomDeriv      (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
                PrepXYDataArray[i].ddY_approx = PolynomDerivDeriv (PrepXYDataArray[i].X, POLYNOM_POWER, (double *)polynom_coef);
                // запоминание найденных параметров аппроксимирующего полинома в описателе интервала
                for (int k=0; k<=POLYNOM_POWER; k++) ApproxIntervals[j].polynom_coef [k] = polynom_coef [k];
                // находим текущее отклонение аппроксимированного значения от реального
                double dev = PrepXYDataArray[i].Y_approx - PrepXYDataArray[i].Y;
                // заносим в массив значения отклонений
                PrepXYDataArray[i].ApproxDev = dev;
                // обновление значения максимального отклонения на интервале
                if (dev < 0) dev = -dev;
                if (dev > max_dev) max_dev = dev;
            }
            // запись значения максимального отклонения в структуру данных текущего интервала
            ApproxIntervals[j].max_dev = max_dev;

        } // конец цикла по интервалам

//      qDebug () << "SSS -- 1 -- ";

        // отладочный вывод текущих значений в файл
//      if (0) // если нужна отладочная выгрузка, то заменить 0 на 1
//      if (ui->chkDebugDataToFile->isChecked())
        if (GetDebugFlag())
        {
            QString qfilename = QFileDialog :: getSaveFileName
                               (
                                   pParentWidget,
                                   QString::fromUtf8 ("Выберите файл для сохранения отладочных данных (после этапа 2, шага 4)"),
                                   QDir::currentPath (),
                                   "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                               );

            char filename [1024];
            FILE *fp;

            strcpy (filename, qfilename.toLocal8Bit().constData());

            fp = fopen (filename, "wt");
            if (fp != NULL)
            {
                double intervals_label = 0.0; // переменная, просто для того, чтобы отображать на графиках границы интервалов
                double label_value = 0.0;
//              for (int i=0; i<last_idx; i++) if (PreparedData.GetData()->at(i).Deviator_kPa > label_value) label_value = PreparedData.GetData()->at(i).Deviator_kPa;
                for (int i=0; i<last_idx; i++) if (PrepXYDataArray.at(i).Y > label_value) label_value = PrepXYDataArray.at(i).Y;

                // печать 1-ой строки с заголовками столбцов
                fprintf (fp, "%s",
                             "\"No\"\t"        // No
                             "\"X\"\t"         // X
                             "\"Y\"\t"         // Y real
                             "\"Yapprox\"\t"   // Y approximated
                             "\"Intervals\"\t" // Intervals label
                             "\"Stub\"\n"      // just stub
                         );

                // печать строк данных
                for (int i=0; i<PrepXYDataArray.count(); i++)
                {
                    intervals_label = label_value;
                    for (int j=0; j<ApproxIntervals.count(); j++)
                    {
                        if (i == ApproxIntervals.at(j).begin) {intervals_label = 0.0; break;}
                        if (i == ApproxIntervals.at(j).begin) {intervals_label = 0.0; break;}
                    }

                    fprintf (fp, "%d\t"        // No
                                 "%f\t"        // X
                                 "%f\t"        // Y real
                                 "%f\t"        // Y approximated
                                 "%f\t"        // Intervals label
                                 "%f\n"        // just stub
                                 ,
                                 i+1,                                       // No
                                 PrepXYDataArray.at(i).X,                   // X
                                 PrepXYDataArray.at(i).Y,                   // Y real
                                 PrepXYDataArray.at(i).Y_approx,            // Y approximated
                                 intervals_label,                           // Intervals label
                                 777.77                                     // just stub
                             );
                }
                fclose (fp);
            }

        } // окончание отладочного вывода текущих значений
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//      qDebug () << "SSS -- 2 -- ";


    } // конец шага 4 - разбиения дефектных интервалов для локализации дефектов

    goto END;
END:
    return result;
}

void TExperimentData :: DivideInterval (int IntervalBegin, int IntervalEnd, QVector <one_interval_data> &SubIntervals, double BoundaryValue)
{
//  const int MINIMAL_SIZE_OF_SUBINTERVAL = 20;
//  const int MINIMAL_SIZE_OF_SUBINTERVAL = PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE;
    const int MINIMAL_SIZE_OF_SUBINTERVAL = ExperimentDataPrepareConfig.GetPrs3Combo_IntervalTune_MinPoints ();
    const int POLYNOM_POWER               = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];

    if (IntervalBegin <  0                      ) return;
    if (IntervalEnd   <  0                      ) return;
    if (IntervalBegin >= PrepXYDataArray.count()) return;
    if (IntervalEnd   >= PrepXYDataArray.count()) return;

    // ===== деление исходного интервала на 2 подинтервала ===== //

    int n = IntervalEnd - IntervalBegin + 1;
    int begin;
    int end  ;
    one_interval_data si;
    int n2;

    // ----- первая половина интервала ----- //
    begin = IntervalBegin;
    end   = begin + n / 2;

    n2 = end - begin + 1;

    si.begin = begin;
    si.end   = end  ;
    si.wybros = false;

//  if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
    if (false)
    {
//      one_interval_data si;
//      si.begin = begin;
//      si.end   = end  ;
        si.wybros = true;
        SubIntervals.append (si);
    }
    else
    {
        double x_r [n2];
        double y_r [n2];

        // проверка подинтервала на наличие выброса
        // для этого:
        // сначала аппрокимируем интервал полиномом
        for (int j=0; j<n2; j++)
        {
            if ((begin+j) >= PrepXYDataArray.count()) {n2 = j; end = begin+j-1; break;}
            x_r [j] = PrepXYDataArray.at(begin+j).X;
            y_r [j] = PrepXYDataArray.at(begin+j).Y;
        }
        TMathMethods math_methods;
        math_methods.PolynomApproximation (n2, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        for (int k=0; k<=POLYNOM_POWER; k++) si.polynom_coef [k] = polynom_coef [k];
        // далее находим максимальное отклонение от полинома на интервале
        double dev_reference = 0.0;
        for (int j=0; j<n2; j++)
        {
            double dev = Polynom (x_r[j], POLYNOM_POWER, (double *)polynom_coef) - y_r[j];
            if (dev < 0) dev = -dev;
            if (dev > dev_reference) dev_reference = dev;
        }
        // сравниваем значение отклонения с пороговым
        if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
        {
            si.wybros = true;
            SubIntervals.append (si);
        }
        else if (dev_reference > BoundaryValue)
        {
            // если выброс на данном подинтервале есть, то делим и его
            DivideInterval (begin, end, SubIntervals, BoundaryValue);
        }
        else
        {
            // иначе, если на получившемся подинтервале нет, выбросов, то добавляем его к общему списку интервалов
            SubIntervals.append (si);
        }
    }

    // ----- вторая половина интервала ----- //
    begin = end + 1;
    end   = IntervalEnd;

    n2 = end - begin + 1;

    si.begin = begin;
    si.end   = end  ;
    si.wybros = false;

//  if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
    if (false)
    {
//      one_interval_data si;
//      si.begin = begin;
//      si.end   = end  ;
        si.wybros = true;
        SubIntervals.append (si);
    }
    else
    {
        double x_r [n2];
        double y_r [n2];

        // проверка подинтервала на наличие выброса
        // для этого:
        // сначала аппрокимируем интервал полиномом
        for (int j=0; j<n2; j++)
        {
            if ((begin+j) >= PrepXYDataArray.count()) {n2 = j; end = begin+j-1; break;}
            x_r [j] = PrepXYDataArray.at(begin+j).X;
            y_r [j] = PrepXYDataArray.at(begin+j).Y;
        }
        TMathMethods math_methods;
        math_methods.PolynomApproximation (n2, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        for (int k=0; k<=POLYNOM_POWER; k++) si.polynom_coef [k] = polynom_coef [k];
        // далее находим максимальное отклонение от полинома на интервале
        double dev_reference = 0.0;
        for (int j=0; j<n2; j++)
        {
            double dev = Polynom (x_r[j], POLYNOM_POWER, (double *)polynom_coef) - y_r[j];
            if (dev < 0) dev = -dev;
            if (dev > dev_reference) dev_reference = dev;
        }
        // сравниваем значение отклонения с пороговым
        if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
        {
            si.wybros = true;
            SubIntervals.append (si);
        }
        else if (dev_reference > BoundaryValue)
        {
            // если выброс на данном подинтервале есть, то делим и его
            DivideInterval (begin, end, SubIntervals, BoundaryValue);
        }
        else
        {
            // иначе, если на получившемся подинтервале нет, выбросов, то добавляем его к общему списку интервалов
            SubIntervals.append (si);
        }
    }

}



/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и заканчивая */
/* индексом IdxTo включительно                                      */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo)
{
    // удаление записей

    // сначала во временный буфер копируем те данные, которые НЕ удаляются,
    // потом подготовленные данные очищаются и в них переносятся все
    // данные из временного буфера
    QVector <DataPoint_TriaxialCompression> tmp_data;
    tmp_data.clear ();
    int data_count    ;
    int tmp_data_count;

    data_count = Data.count ();

    for (int i=0; (i<IdxFrom) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    for (int i=(IdxTo+1); (i>=0) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    ClearData ();

    tmp_data_count = tmp_data.count ();
    for (int i=0; i<tmp_data_count; i++)
    {
        Data.append (tmp_data[i]);
    }

}
/*------------------------------------------------------------------*/
/* удаление элементов данных от начала данных и заканчивая индексом */
/* IdxTo включительно                                               */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_DeletePointsTo     (             int IdxTo)
{
    Prepare_DeletePointsFromTo (-1, (IdxTo-1));
}
/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и до конца   */
/* данных                                                           */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_DeletePointsFrom   (int IdxFrom           )
{
    Prepare_DeletePointsFromTo ((IdxFrom+1), Data.count());
}
/*------------------------------------------------------------------*/
/* смещение данных так, чтобы первая точка была в начале координат  */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_MoveBeginToZero    (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // находим смещение начальной точки относительно начала координат
    double begin_epsylon1 = Data.at(0).Epsylon1    ;
    double begin_deviator = Data.at(0).Deviator_kPa;
    double begin_vertical = Data.at(0).VerticalDeformation_mm;
    double begin_sigma1   = Data.at(0).VerticalPress_kPa;
    double begin_epsylonv = Data.at(0).EpsylonV    ;
//  double begin_epsylon3 = Data.at(0).Epsylon3    ;
/*
    double begin_shear_deform   = Data.at(0).ShearDeform_mm;
    double begin_shear_pressure = Data.at(0).ShearPressure_kPa;
*/
    // смещаем все точки графика на соответствующую величину
    // также пересчитываем Ϭ1i = Ϭ1i - Ϭ10 и аналогично
    // вертикальную деформацию
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_TriaxialCompression data_point = Data.at(i);

        // при приведении графика девиатор к 0 делается следующее:
        // - девиатор сдвигается так, чтобы в начальной точке его значение стало 0.
        //   То есть, из всех точек девиатора вычитается величина девиатора,
        //   которая была в 0-ой точке до сдвига.
        // - всестороннее давление не меняется
        // - так как всестороннее давление не меняется, а девиатор уменьшается
        //   на свою начальную величину, то вертикальное давление также
        //   уменьшается на ту же величину (начальное значение девиатора).
        //   Это обеспечивает сохранение равенства
        //   девиатор = вертикальное давление - всестороннее давление
        // - вертикальная деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек вертикальной деформации вычитается величина
        //   вертикальной деформации, которая была в 0-ой точке до сдвига.
        // - отн. верт. деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек отн. верт. деформации вычитается величина
        //   отн. верт. деформации, которая была в 0-ой точке до сдвига.

        data_point.Deviator_kPa           = data_point.Deviator_kPa           - begin_deviator;
        data_point.CellPress_kPa          = data_point.CellPress_kPa;
        data_point.VerticalPress_kPa      = data_point.VerticalPress_kPa      - begin_deviator;
        data_point.VerticalDeformation_mm = data_point.VerticalDeformation_mm - begin_vertical;
        data_point.Epsylon1               = data_point.Epsylon1               - begin_epsylon1;
        data_point.EpsylonV               = data_point.EpsylonV               - begin_epsylonv;
//      data_point.Epsylon3               = data_point.Epsylon3               - begin_epsylon3;
        Q_UNUSED (begin_sigma1);
/*
        data_point.ShearDeform_mm         = data_point.ShearDeform_mm         - begin_shear_deform;
        data_point.ShearPressure_kPa      = data_point.ShearPressure_kPa      - begin_shear_pressure;
*/
        Data.replace (i, data_point);
    }

}
/*------------------------------------------------------------------*/
/* замена участка данных сглаженным аппроксимирующим фрагментом     */
/* (с наложением шума)                                              */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_SmoothInterval     (int IdxFrom, int IdxTo)
{
    int sel_row_first = IdxFrom;
    int sel_row_last  = IdxTo  ;

    const int POINTS_AS_BASE_TO_SMOOTH = ExperimentDataPrepareConfig.GetSmooth_PointsAsBase ();

    // ----- выбор эталонных участков, находящихся слева и справа от сглаживаемого ----- //

    QVector <DataPoint_TriaxialCompression> reference;
    int data_count = Data.count ();
    int left_begin = 0, left_end = 0, right_begin = 0, right_end = 0;
    int tmp_result = false;

    tmp_result = IndexesOfReferencePoints_ForApproximateDataInterval (data_count, sel_row_first, sel_row_last, POINTS_AS_BASE_TO_SMOOTH,
                                                         left_begin, left_end, right_begin, right_end);
    if (!tmp_result) return;

    // копирование данных из исходного массива в эталонные
    reference.clear ();
    if ((left_begin >= 0) && (left_end >= 0))
    {
        for (int i=left_begin; i<=left_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_TriaxialCompression data_point = Data.at(i);
            reference.append (data_point);
        }
    }
    if ((right_begin >= 0) && (right_end >= 0))
    {
        for (int i=right_begin; i<=right_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_TriaxialCompression data_point = Data.at(i);
            reference.append (data_point);
        }
    }

    // ----- для каждого независимого параметра эксперимента ----- //
    // ----- по эталонным участкам находятся коэффициенты    ----- //
    // ----- аппроксимирующего полинома                      ----- //
    {
        TMathMethods MathMethods;

        int n = reference.count();
        double x_r[n];
        double y_r[n];

        double val;
        double rand_val;
        double rand_min = 0.0;
        double rand_max = 0.0;

        const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
        double polynom_coef [POLYNOM_POWER + 1];

        for (int i=0; i<n; i++) x_r[i] = reference[i].TimeSec;

        // заполнение параметра VerticalDeformation_mm
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalDeformation_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalDeformation_mm = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PorePress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].PorePress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PorePress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PoreVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].PoreVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PoreVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра VerticalPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра Deviator_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].Deviator_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
//          rand_val = rand_val * 0.0;
            data_point.Deviator_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра ShearDeform_mm
/*
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearDeform_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearDeform_mm = val + rand_val;
            Data.replace (i, data_point);
        }
*/
#ifdef __DELETED_FRAGMENT__
        // заполнение параметра ShearPressure_kPa
        for (int i=0; i<n; i++) x_r[i] = reference[i].ShearDeform_mm;
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearPressure_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
//      FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

//          val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            val = Polynom (data_point.ShearDeform_mm, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearPressure_kPa = val + rand_val;
            Data.replace (i, data_point);
        }
#endif /*__DELETED_FRAGMENT__*/

        // расчёт зависимых параметров
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
/*
            double sigma3   = PreparedData[i].Data.CellPress_kPa;
            double deviator = PreparedData[i].Data.VerticalPress_kPa - sigma3;
            PreparedData[i].Data.Deviator_kPa = deviator;
*/
            DataPoint_TriaxialCompression data_point = Data.at (i);
            double h        = Data.at(i).SampleHeight_mm;
            if (h < 1.0e-2) continue;
            double epsylon1 = Data.at(i).VerticalDeformation_mm / h;
            data_point.Epsylon1 = epsylon1;
            Data.replace (i, data_point);
        }
    }

}
/*------------------------------------------------------------------*/
/* расчёт отсутствующих значений параметров, там, где это возможно  */
/*------------------------------------------------------------------*/
void TExperimentData_Prs3 :: Prepare_AutoCalc           (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // ----- Алгоритм 1: расчёт вертикальных напряжений по ----- //
    // ----- девиатору и боковому давлению                 ----- //

    // определяется факт наличия следующей ситуации:
    // данные по девиатору и боковому давлению имеются, а по вертикальному
    // напряжению отсутствуют.
    // если это так, то проводим перерасчёт вертикальных напряжений
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_TriaxialCompression data_point = Data.at (i);

        if ( (data_point.Deviator_kPa      >  0.0) &&
             (data_point.CellPress_kPa     >  0.0) &&
             (data_point.VerticalPress_kPa <= 0.0)  )
        {
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.VerticalPress_kPa;
            Data.replace (i, data_point);
        }
    }

}

/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 1                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: Prepare_Combo001           (                      )
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereEpsylon1LessThanPrevious ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия "выбросов", начального участка под-  ----- */
    /* ----- водки, не относящегося к эксперименту, а также определе- ----- */
    /* ----- ние и устранение других дефектов на основе кусочной      ----- */
    /* ----- аппроксимации графика. То есть, график делится на интер- ----- */
    /* ----- валы, эти интервалы аппроксимируются и далее сравнивают- ----- */
    /* ----- ся исходные и аппроксимированные значения, делаются      ----- */
    /* ----- выводы о наличии дефектов, дефекты по возможности устра- ----- */
    /* ----- няются.                                                  ----- */
    /* ----- Интервалы, на которые разбивается график, первоначально  ----- */
    /* ----- имеют стандартный размер, но в процессе обработки они    ----- */
    /* ----- могут быть дополнительно разделены, чтобы точно выде-    ----- */
    /* ----- лить участки графика с различными дефектами.             ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    etap2_result_step1 = InitialMakeIntervalsOfData (data_count);
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов) */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    etap2_result_step2 = ApproximateXYByIntervals ();
    if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Поиск интервалов (при текущем разбиении), на которых       */
    /*        отклонения аппроксимированных значений от исходных слишком */
    /*        значительны. Это такие интервалы, где максимальное откло-  */
    /*        нение более чем в K1 раз (например, в 1.2 раза) больше чем */
    /*        у K2 (например, у 80%) других интервалов, имеющих меньшие  */
    /*        отклонения.                                                */
    etap2_result_step3 = MarkIntervalsWithBigDeviation ();
    if (!etap2_result_step3) {result = false; goto END;}

    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}

    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/



    GetFromPrepXYDataArray ();

    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 2                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: Prepare_Combo002           (                      )
// Подготовка Combo002 в данном случае обрабатывает данные так,
// как будто это данные эксперимента одноплоскостного среза, а
// не трёхосного сжатия
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;
    Q_UNUSED (etap2_result_step4);
    Q_UNUSED (etap2_result_step5);

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereDeformationLessThanPrevious_Shear ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия выбросов с использованием скользя-   ----- */
    /* ----- щей кусочной аппроксимации                               ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray_Shear ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Определение наличия выбросов по аргументу данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        аргумента от номера точки. Там, где появляется большое     */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по аргументу - удаляются     */
    etap2_result_step1 = DeletePointsWithWrongArgument ();
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Повторный запуск процедуры определения наличия выбросов по */
    /*        аргументу. Повторное срабатывание позволяет обнаружить     */
    /*        некоторые выбросы, неудалённые в первый раз.               */
//  etap2_result_step2 = DeletePointsWithWrongArgument ();
//  if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Определение наличия выбросов по значениям данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        значений данных от аргумента. Там, где появляется большое  */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по значению заменяются       */
    /*        точками с аппроксимированными значениями                   */
    etap2_result_step3 = ApproximatePointsWithWrongValues ();
    if (!etap2_result_step3) {result = false; goto END;}

#ifdef __DELETED_FRAGMENT__
    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}
#endif /*__DELETED_FRAGMENT__*/

    GetFromPrepXYDataArray_Shear ();


    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/


    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* Установка нижней  границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: Prepare_ScaleLowLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (x_max - Value) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_TriaxialCompression::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // DEVIATOR - Девиатор напряжения в кПа
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_TriaxialCompression::colidxDEVIATOR)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            double x_cur = data_point.Deviator_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.Deviator_kPa = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.CellPress_kPa;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}

/*------------------------------------------------------------------*/
/* Установка верхней границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: Prepare_ScaleHighLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (Value - x_min) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_TriaxialCompression::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // DEVIATOR - Девиатор напряжения в кПа
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_TriaxialCompression::colidxDEVIATOR)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            double x_cur = data_point.Deviator_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.Deviator_kPa = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at(i);
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.CellPress_kPa;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/
/* поиск максимальных/минимальных значений данных                   */
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Prs3 :: GetParamMaxValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_max; PointIdx = i_max;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
bool TExperimentData_Prs3 :: GetParamMinValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_min; PointIdx = i_min;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
#endif /*__DELETED_FRAGMENT__*/
bool TExperimentData_Prs3 :: GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx)
{   /*
VAR: */
    bool result = false;
    int    i_min, i_max;
    double x_min, x_max;
BEGIN:

    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // находим точки максимального и минимального значений выбранного параметра
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_TriaxialCompression data_point = Data.at(i);
        double x_cur, x_new;

        if (0);
        else if (ParIdx == DataPoint_TriaxialCompression::colidxTIME                ) x_cur = data_point.TimeSec     ;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxSAMPLE_HEIGHT       ) x_cur = data_point.SampleHeight_mm;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxSAMPLE_DIAMETER     ) x_cur = data_point.SampleDiameter_mm;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxVERTICAL_DEFORMATION) x_cur = data_point.VerticalDeformation_mm;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxEPSYLON1            ) x_cur = data_point.Epsylon1    ;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxVERTICAL_PRESS      ) x_cur = data_point.VerticalPress_kPa;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxDEVIATOR            ) x_cur = data_point.Deviator_kPa;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxCELL_PRESS          ) x_cur = data_point.CellPress_kPa;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxCELL_VOLUME         ) x_cur = data_point.CellVolume_mm3;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxPORE_PRESS          ) x_cur = data_point.PorePress_kPa;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxPORE_VOLUME         ) x_cur = data_point.PoreVolume_mm3;
        else if (ParIdx == DataPoint_TriaxialCompression::colidxEPSYLONV            ) x_cur = data_point.EpsylonV;
//      else if (ParIdx == DataPoint_TriaxialCompression::colidxTRAJECTORY          ) x_cur = data_point.Deviator_kPa;
//      else if (ParIdx == DataPoint_TriaxialCompression::colidxACTION              ) x_cur = data_point.Deviator_kPa;
//      else if (ParIdx == DataPoint_TriaxialCompression::colidxACTION_CHANGED      ) x_cur = data_point.Deviator_kPa;
        else goto END;
        x_new = x_cur;

        if (i==0)
        {
            i_min = i; x_min = x_cur;
            i_max = i; x_max = x_cur;
            continue;
        }

        if (x_cur > x_max) {x_max = x_cur; i_max = i;}
        if (x_cur < x_min) {x_min = x_cur; i_min = i;}
    }

    MinValue = x_min;
    MaxValue = x_max;
    MinPointIdx = i_min;
    MaxPointIdx = i_max;

    result = true ;

END:
    return result;
}

/*------------------------------------------------------------------*/

void TExperimentData_Prs3 :: StoreToPrepXYDataArray ()
{
    PrepXYDataArray.clear   ();
    PrepXYDataArray.squeeze ();
    int i_max = Data.count() - 1;
    for (int i=0; i<=i_max; i++)
    {
        TPrepXYDataPoint xy_point;
        xy_point.X = Data[i].TimeSec;
        xy_point.Y = Data[i].Deviator_kPa;
        xy_point.Enabled = true ;
        PrepXYDataArray.append (xy_point);
    }
}
void TExperimentData_Prs3 :: GetFromPrepXYDataArray ()
{
    int cnt = Data.count();
    QVector <DataPoint_TriaxialCompression> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        DataPoint_TriaxialCompression tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
}

#ifdef __DELETED_FRAGMENT__
void TExperimentData_Prs3 :: StoreToPrepXYDataArray_Shear ()
{
    PrepXYDataArray.clear   ();
    PrepXYDataArray.squeeze ();
    int i_max = Data.count() - 1;
    for (int i=0; i<=i_max; i++)
    {
        TPrepXYDataPoint xy_point;
        xy_point.X = Data[i].ShearDeform_mm;
        xy_point.Y = Data[i].ShearPressure_kPa;
        xy_point.Enabled = true ;
        PrepXYDataArray.append (xy_point);
    }
}

void TExperimentData_Prs3 :: GetFromPrepXYDataArray_Shear ()
{
    int cnt = Data.count();
    QVector <DataPoint_TriaxialCompression> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        tmp_data[i].ShearDeform_mm    = PrepXYDataArray[i].X;
        tmp_data[i].ShearPressure_kPa = PrepXYDataArray[i].Y;

        DataPoint_TriaxialCompression tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
}
#endif /*__DELETED_FRAGMENT__*/

bool TExperimentData_Prs3 :: DeletePointsWhereEpsylon1LessThanPrevious ()
{
    QProgressDialog *progress_dialog = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    int substep = 0;

    bool exit_flag = true;
    do
    {
        exit_flag = true;
        int i_max = Data.count()-1;

        substep ++ ;
/*
        QString progress_bar_label_text = "Обработка данных\nЭтап 1, Шаг " + QString::number (substep);
        progress_dialog->setLabelText (progress_bar_label_text);
        progress_dialog->setValue (0);
        progress_dialog->setMaximum (i_max);
*/
        for (int i=1; i<i_max; i++)
        {
            DataPoint_TriaxialCompression data_point_prev ;
            DataPoint_TriaxialCompression data_point_curr ;
            DataPoint_TriaxialCompression data_point_next ;
            DataPoint_TriaxialCompression data_point_prev2;
            DataPoint_TriaxialCompression data_point_next2;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);

            // если текущее значение Epsylon1 меньше чем в предыдущей точке, то
            if (data_point_curr.Epsylon1 < data_point_prev.Epsylon1)
            {
                // если следующая точка ещё меньше, значит это не выброс, а участок разгрузки
                if (data_point_next.Epsylon1 < data_point_curr.Epsylon1) continue;

                // если предыдущая точка меньше чем пред-предыдущая, то это тоже
                // говорит о том, что мы имеем дело не с выбросом, а с участком разгрузки
                if (data_point_prev.Epsylon1 < data_point_prev2.Epsylon1) continue;

                // удаление записи
                if (data_point_next.Epsylon1 < data_point_prev.Epsylon1) Prepare_DeletePointsFromTo (i-1, i-1);
                else                                                     Prepare_DeletePointsFromTo (i  , i  );

                exit_flag = false;
            }

            i_max = Data.count()-1;
/*
            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (i);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                SlotPrepUndoAll ();
//              goto END;
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                return;
            }
*/
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (!exit_flag);

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return true ;
}

#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Prs3 :: DeletePointsWhereDeformationLessThanPrevious_Shear ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых деформация среза меньше чем                 ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

#ifdef __DELETED_FRAGMENT__
    /* ----- Проверка на неубывание аргумента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    substep = 0;

    // индекс последней нормальной точки = 0
    int last_normal_idx = 0;

    // Нужен повторный проход
    bool need_new_pass;
    do
    {
        // Нужен повторный проход = FALSE
        need_new_pass = false;
        // индекс последней нормальной точки = 0
//      int last_normal_idx = 0;

        substep ++ ;

        // Цикл по всем точкам
        int i_max = Data.count()-1;
        for (int i=last_normal_idx+1; i<i_max; i++)
        {
            // вспомогательные значения
            DataPoint_TriaxialCompression data_point_prev ;
            DataPoint_TriaxialCompression data_point_curr ;
            DataPoint_TriaxialCompression data_point_next ;
            DataPoint_TriaxialCompression data_point_prev2;
            DataPoint_TriaxialCompression data_point_next2;
            DataPoint_TriaxialCompression data_point_last_normal;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);
            data_point_last_normal = Data.at (last_normal_idx);

            double val_curr        = data_point_curr       .ShearDeform_mm;
            double val_last_normal = data_point_last_normal.ShearDeform_mm;

            // если текущее значение Deformation меньше чем в предыдущей нормальной точке, то
            if (val_curr < val_last_normal)
            {
                // Удаление i-ой точки
                Prepare_DeletePointsFromTo (i, i);
                // Нужен повторный проход = TRUE
                need_new_pass = true ;
                // завершение текущего прохода
                break;
            }

            last_normal_idx = i;

        } // Конец цикла по всем точкам

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (need_new_pass); // Нужен повторный проход?

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

#endif /*__DELETED_FRAGMENT__*/

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: DeletePointsWithWrongArgument ()
{
    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ArgPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ArgMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ArgDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ArgMaxWrongPointsCount ();

    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* Определение наличия выбросов по аргументу данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* аргумента от номера точки. Там, где появляется большое     */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по аргументу - удаляются     */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power             = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
                            a_approx [k] = (double) j;
                            b_approx [k] = PrepXYDataArray[j].X;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                // Построение аппроксимирующего полинома для x по предыдущим
                // polynom_base_points_count точкам
/*
                double a_approx [polynom_base_points_count];
                double b_approx [polynom_base_points_count];

                for (int k=0; k<polynom_base_points_count; k++)
                {
                    int j = i - k - 1;
                    if (j <  0) continue;
                    if (j >= i) continue;
//                  a_approx [k] = (double) j;
//                  b_approx [k] = Data.at(j).ShearDeform_mm;
                    a_approx [k] = (double) j;
                    b_approx [k] = PrepXYDataArray[j].X;
                }
*/
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для x [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 20.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // x [ i ] в пределах границ ?
//              val_real   = Data.at (i).ShearDeform_mm;
                val_real   = PrepXYDataArray[i].X;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для x [ i ]
            val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // x [ i ] в пределах границ ?
//          val_real   = Data.at (i).ShearDeform_mm;
            val_real   = PrepXYDataArray[i].X;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
//              if (deviated_points_count > 20)
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // x [ i ] оказался в пределах границ
            {
                // удаление всех точек от начала подозрительного
                // участка до i - 1
//              Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                for (int j=begin_of_trouble_area; j<i; j++) PrepXYDataArray[j].Enabled = false;
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;

                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
bool TExperimentData_Prs3 :: ApproximatePointsWithWrongValues ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ValPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ValMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ValDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ValMaxWrongPointsCount ();

    /* Определение наличия выбросов по значениям данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* значений данных от аргумента. Там, где появляется большое  */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по значению заменяются       */
    /* точками с аппроксимированными значениями                   */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
//  const int polynom_power = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
//                          a_approx [k] = (double) j;
//                          b_approx [k] = PrepXYDataArray[j].X;
                            a_approx [k] = PrepXYDataArray[j].X;
                            b_approx [k] = PrepXYDataArray[j].Y;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для y [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 15.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // y [ i ] в пределах границ ?
//              val_real   = Data.at(i).ShearPressure_kPa;
                val_real   = PrepXYDataArray[i].Y;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для y [ i ]
            val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // y [ i ] в пределах границ ?
//          val_real   = Data.at(i).ShearPressure_kPa;
            val_real   = PrepXYDataArray[i].Y;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // y [ i ] оказался в пределах границ
            {
/*
                // удаление всех точек от начала подозрительного
                // участка до i - 1
                Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;
*/
                // Аппроксимация значений подозрительного участка
                for (int j=begin_of_trouble_area; j<i; j++)
                {
                    val_approx = Polynom (PrepXYDataArray[j].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                    PrepXYDataArray[j].Y = val_approx;
                }
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
/* Удаление начального незначащего уачстка графика (данных,         */
/* относящихся к подводке штока, то есть, не являющихся, на         */
/* самом деле, данными эксперимента). Отсеиваются интервалы         */
/* от первого и далее пока не появится интервал, на котором         */
/* изменение по Y будет заметно больше 0.                           */
bool TExperimentData_Prs3 :: DeleteFirstNonActualIntervals ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = DeviationLimit;
    const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];
    TMathMethods math_methods;
    bool etap2_break_error = false;
BEGIN:
    intervals_count = ApproxIntervals.count();
    last_idx        = PrepXYDataArray.count() - 1;

    Q_UNUSED (last_idx    );
    Q_UNUSED (polynom_coef);

    {
        int first_signed_point = 0;

        // расчёт диапазона значений координат исходного графика
        double x_min = PrepXYDataArray[0].X;
        double x_max = PrepXYDataArray[0].X;
        double y_min = PrepXYDataArray[0].Y;
        double y_max = PrepXYDataArray[0].Y;
        double diapazon_x = 0.0;
        double diapazon_y = 0.0;
        for (int i=0; i<PrepXYDataArray.count(); i++)
        {
            double x = PrepXYDataArray[i].X;
            double y = PrepXYDataArray[i].Y;
            if (x < x_min) x_min = x;
            if (x > x_max) x_max = x;
            if (y < y_min) y_min = y;
            if (y > y_max) y_max = y;
        }
        diapazon_x = x_max - x_min;
        diapazon_y = y_max - y_min;
        if (diapazon_x < 1.0e-5) etap2_break_error = true;
        if (diapazon_y < 1.0e-5) etap2_break_error = true;

        if (!etap2_break_error)
        {
            double xy_coef;
            xy_coef = diapazon_y / diapazon_x;

            // проход по интервалам, начиная с первого, и поиск первого,
            // диапазон ординат на котором превысит 0.05 диапазона ординат
            // всего графика. Такой интервал и будет 1-ым значащим интервалом
//          qDebug () << "intervals_count=" << intervals_count << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();
            for (int i=0; i<intervals_count; i++)
            {
                if (ApproxIntervals.at(i).deleted) continue;

                int interval_begin_idx = ApproxIntervals[i].begin;
                int interval_end_idx   = ApproxIntervals[i].end  ;

//              qDebug () << "i=" << i << ", interval indexes: " << interval_begin_idx << "..." << interval_end_idx << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();

                if (interval_begin_idx <  0                      ) continue;
                if (interval_begin_idx >= PrepXYDataArray.count()) continue;
                if (interval_end_idx   <  0                      ) continue;
                if (interval_end_idx   >= PrepXYDataArray.count()) continue;

                double x_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).X;
                double x_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).X;
                double y_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).Y_approx;
                double y_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).Y_approx;
                double delta_x = x_end_point_of_interval - x_begin_point_of_interval;
                double delta_y = y_end_point_of_interval - y_begin_point_of_interval;
//              double delta_y = y_end_point_of_interval - y_min;                        // вместо dy интервала анализируем абсолютную высоту на его конце
//              if (delta_y > diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF)
                Q_UNUSED (delta_x);
//              Q_UNUSED (delta_y);
                Q_UNUSED (xy_coef);
//              double minimal_delta_y = diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF;
                double minimal_delta_y = diapazon_y * ExperimentDataPrepareConfig.GetPrs3Combo_SignedInterval_DiapazonRatio ();
                if (minimal_delta_y < dev_limit) minimal_delta_y = dev_limit;
                if (delta_y > minimal_delta_y)
                {
//                  if ((delta_y / delta_x) < (xy_coef * 0.1))
                    {
                        first_signed_point = ApproxIntervals[i].begin;
                        break;
                    }
                }
            }

//          qDebug () << "after cycle";

            // удаление интервалов, которые оказались незначащами
/*          if (first_signed_point > 0) IntervalPrepare_Delete (0, first_signed_point); */
            if (first_signed_point > 0) Prepare_DeletePointsTo (first_signed_point);
        }

    } // конец шага 5 - удаления начального незначащего уачстка графика

    goto END;
END:
    return result;
}



/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и заканчивая */
/* индексом IdxTo включительно                                      */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo)
{
    // удаление записей

    // сначала во временный буфер копируем те данные, которые НЕ удаляются,
    // потом подготовленные данные очищаются и в них переносятся все
    // данные из временного буфера
    QVector <DataPoint_OedometricCompression> tmp_data;
    tmp_data.clear ();
    int data_count    ;
    int tmp_data_count;

    data_count = Data.count ();

    for (int i=0; (i<IdxFrom) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    for (int i=(IdxTo+1); (i>=0) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    ClearData ();

    tmp_data_count = tmp_data.count ();
    for (int i=0; i<tmp_data_count; i++)
    {
        Data.append (tmp_data[i]);
    }

}
/*------------------------------------------------------------------*/
/* удаление элементов данных от начала данных и заканчивая индексом */
/* IdxTo включительно                                               */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_DeletePointsTo     (             int IdxTo)
{
    Prepare_DeletePointsFromTo (-1, (IdxTo-1));
}
/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и до конца   */
/* данных                                                           */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_DeletePointsFrom   (int IdxFrom           )
{
    Prepare_DeletePointsFromTo ((IdxFrom+1), Data.count());
}
/*------------------------------------------------------------------*/
/* смещение данных так, чтобы первая точка была в начале координат  */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_MoveBeginToZero    (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // находим смещение начальной точки относительно начала координат
    double begin_time     = Data.at(0).TimeSec     ;
    double begin_epsylon1 = Data.at(0).Epsylon1    ;
    double begin_deviator = Data.at(0).Deviator_kPa;
    double begin_vertical = Data.at(0).VerticalDeformation_mm;
    double begin_sigma1   = Data.at(0).VerticalPress_kPa;

    Q_UNUSED (begin_deviator)

    // смещаем все точки графика на соответствующую величину
    // также пересчитываем Ϭ1i = Ϭ1i - Ϭ10 и аналогично
    // вертикальную деформацию
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_OedometricCompression data_point = Data.at(i);

        data_point.TimeSec                = data_point.TimeSec                - begin_time;

        data_point.Epsylon1               = data_point.Epsylon1               - begin_epsylon1;
//      data_point.Deviator_kPa           = data_point.Deviator_kPa           - begin_deviator;

        data_point.VerticalDeformation_mm = data_point.VerticalDeformation_mm - begin_vertical;
        data_point.VerticalPress_kPa      = data_point.VerticalPress_kPa      - begin_sigma1  ;

        Data.replace (i, data_point);
    }
}
/*------------------------------------------------------------------*/
/* замена участка данных сглаженным аппроксимирующим фрагментом     */
/* (с наложением шума)                                              */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_SmoothInterval     (int IdxFrom, int IdxTo)
{
    int sel_row_first = IdxFrom;
    int sel_row_last  = IdxTo  ;

    const int POINTS_AS_BASE_TO_SMOOTH = ExperimentDataPrepareConfig.GetSmooth_PointsAsBase ();

    // ----- выбор эталонных участков, находящихся слева и справа от сглаживаемого ----- //

    QVector <DataPoint_OedometricCompression> reference;
    int data_count = Data.count ();
    int left_begin = 0, left_end = 0, right_begin = 0, right_end = 0;
    int tmp_result = false;

    tmp_result = IndexesOfReferencePoints_ForApproximateDataInterval (data_count, sel_row_first, sel_row_last, POINTS_AS_BASE_TO_SMOOTH,
                                                         left_begin, left_end, right_begin, right_end);
    if (!tmp_result) return;

    // копирование данных из исходного массива в эталонные
    reference.clear ();
    if ((left_begin >= 0) && (left_end >= 0))
    {
        for (int i=left_begin; i<=left_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_OedometricCompression data_point = Data.at(i);
            reference.append (data_point);
        }
    }
    if ((right_begin >= 0) && (right_end >= 0))
    {
        for (int i=right_begin; i<=right_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_OedometricCompression data_point = Data.at(i);
            reference.append (data_point);
        }
    }

    // ----- для каждого независимого параметра эксперимента ----- //
    // ----- по эталонным участкам находятся коэффициенты    ----- //
    // ----- аппроксимирующего полинома                      ----- //
    {
        TMathMethods MathMethods;

        int n = reference.count();
        double x_r[n];
        double y_r[n];

        double val;
        double rand_val;
        double rand_min = 0.0;
        double rand_max = 0.0;

        const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
        double polynom_coef [POLYNOM_POWER + 1];

        for (int i=0; i<n; i++) x_r[i] = reference[i].TimeSec;

        // заполнение параметра VerticalPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = 0.0;
            data_point.VerticalPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра Epsylon1
        for (int i=0; i<n; i++) y_r[i] = reference[i].Epsylon1;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = 0.0;
            data_point.Epsylon1 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра VerticalDeformation_mm
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalDeformation_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalDeformation_mm = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PorePress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].PorePress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PorePress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PoreVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].PoreVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PoreVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра Deviator_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].Deviator_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.Deviator_kPa = val + rand_val;
            Data.replace (i, data_point);
        }
/*
        // расчёт зависимых параметров
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_OedometricCompression data_point = PreparedData.GetData()->at (i);
            double h        = PreparedData.GetData()->at(i).SampleHeight_mm;
            if (h < 1.0e-2) continue;
            double epsylon1 = PreparedData.GetData()->at(i).VerticalDeformation_mm / h;
            data_point.Epsylon1 = epsylon1;
            PreparedData.GetData()->replace (i, data_point);
        }
*/
    }
}
/*------------------------------------------------------------------*/
/* расчёт отсутствующих значений параметров, там, где это возможно  */
/*------------------------------------------------------------------*/
void TExperimentData_Cmprs :: Prepare_AutoCalc           (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // ----- Алгоритм 1: расчёт вертикальных напряжений по ----- //
    // ----- девиатору и боковому давлению                 ----- //

    // определяется факт наличия следующей ситуации:
    // данные по девиатору и боковому давлению имеются, а по вертикальному
    // напряжению отсутствуют.
    // если это так, то проводим перерасчёт вертикальных напряжений
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_OedometricCompression data_point = Data.at (i);
/*
        if ( (data_point.Deviator_kPa      >  0.0) &&
             (data_point.CellPress_kPa     >  0.0) &&
             (data_point.VerticalPress_kPa <= 0.0)  )
        {
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.VerticalPress_kPa;
            Data.replace (i, data_point);
        }
*/
    }
}
/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 1                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: Prepare_Combo001           (                      )
// Подготовка Combo001 в данном случае пока не используется
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */
#ifdef __DELETED_FRAGMENT__
    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereEpsylon1LessThanPrevious ();
    if (!etap1_result) {result = false; goto END;}
#endif /*__DELETED_FRAGMENT__*/

    /* ----- ЭТАП 2 ----- */
#ifdef __DELETED_FRAGMENT__
    /* ----- Определение наличия "выбросов", начального участка под-  ----- */
    /* ----- водки, не относящегося к эксперименту, а также определе- ----- */
    /* ----- ние и устранение других дефектов на основе кусочной      ----- */
    /* ----- аппроксимации графика. То есть, график делится на интер- ----- */
    /* ----- валы, эти интервалы аппроксимируются и далее сравнивают- ----- */
    /* ----- ся исходные и аппроксимированные значения, делаются      ----- */
    /* ----- выводы о наличии дефектов, дефекты по возможности устра- ----- */
    /* ----- няются.                                                  ----- */
    /* ----- Интервалы, на которые разбивается график, первоначально  ----- */
    /* ----- имеют стандартный размер, но в процессе обработки они    ----- */
    /* ----- могут быть дополнительно разделены, чтобы точно выде-    ----- */
    /* ----- лить участки графика с различными дефектами.             ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    etap2_result_step1 = InitialMakeIntervalsOfData (data_count);
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов) */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    etap2_result_step2 = ApproximateXYByIntervals ();
    if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Поиск интервалов (при текущем разбиении), на которых       */
    /*        отклонения аппроксимированных значений от исходных слишком */
    /*        значительны. Это такие интервалы, где максимальное откло-  */
    /*        нение более чем в K1 раз (например, в 1.2 раза) больше чем */
    /*        у K2 (например, у 80%) других интервалов, имеющих меньшие  */
    /*        отклонения.                                                */
    etap2_result_step3 = MarkIntervalsWithBigDeviation ();
    if (!etap2_result_step3) {result = false; goto END;}

    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}
#endif /*__DELETED_FRAGMENT__*/

    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    Q_UNUSED (etap1_result);
    Q_UNUSED (etap2_result_step0);
    Q_UNUSED (etap2_result_step1);
    Q_UNUSED (etap2_result_step2);
    Q_UNUSED (etap2_result_step3);
    Q_UNUSED (etap2_result_step4);
    Q_UNUSED (etap2_result_step5);

    result = true ;
    goto END;
END:
    procedure_now_is_running = false;

    return result;
}
/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 2                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: Prepare_Combo002           (                      )
// Подготовка Combo002 в данном случае пока не используется
{/*
VAR: */
    bool result = false;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}
/*------------------------------------------------------------------*/
/* Установка нижней  границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: Prepare_ScaleLowLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (x_max - Value) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_OedometricCompression::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_OedometricCompression::colidxVERTICAL_PRESS)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            double x_cur = data_point.VerticalPress_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.VerticalPress_kPa = x_new;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/
/* Установка верхней границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Cmprs :: Prepare_ScaleHighLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (Value - x_min) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_OedometricCompression::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_OedometricCompression::colidxVERTICAL_PRESS)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_OedometricCompression data_point = Data.at(i);
            double x_cur = data_point.VerticalPress_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.VerticalPress_kPa = x_new;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* поиск максимальных/минимальных значений данных                   */
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Cmprs :: GetParamMaxValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_max; PointIdx = i_max;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
bool TExperimentData_Cmprs :: GetParamMinValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_min; PointIdx = i_min;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
#endif /*__DELETED_FRAGMENT__*/
bool TExperimentData_Cmprs :: GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx)
{   /*
VAR: */
    bool result = false;
    int    i_min, i_max;
    double x_min, x_max;
BEGIN:

    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // находим точки максимального и минимального значений выбранного параметра
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_OedometricCompression data_point = Data.at(i);
        double x_cur, x_new;

        if (0);
        else if (ParIdx == DataPoint_OedometricCompression::colidxTIME                ) x_cur = data_point.TimeSec     ;
        else if (ParIdx == DataPoint_OedometricCompression::colidxSAMPLE_HEIGHT       ) x_cur = data_point.SampleHeight_mm;
        else if (ParIdx == DataPoint_OedometricCompression::colidxSAMPLE_DIAMETER     ) x_cur = data_point.SampleDiameter_mm;
        else if (ParIdx == DataPoint_OedometricCompression::colidxVERTICAL_DEFORMATION) x_cur = data_point.VerticalDeformation_mm;
        else if (ParIdx == DataPoint_OedometricCompression::colidxEPSYLON1            ) x_cur = data_point.Epsylon1    ;
        else if (ParIdx == DataPoint_OedometricCompression::colidxVERTICAL_PRESS      ) x_cur = data_point.VerticalPress_kPa;
//      else if (ParIdx == DataPoint_OedometricCompression::colidxSTEP_NO             ) x_cur = data_point.Deviator_kPa;
        else goto END;
        x_new = x_cur;

        if (i==0)
        {
            i_min = i; x_min = x_cur;
            i_max = i; x_max = x_cur;
            continue;
        }

        if (x_cur > x_max) {x_max = x_cur; i_max = i;}
        if (x_cur < x_min) {x_min = x_cur; i_min = i;}
    }

    MinValue = x_min;
    MaxValue = x_max;
    MinPointIdx = i_min;
    MaxPointIdx = i_max;

    result = true ;

END:
    return result;
}

void TExperimentData_Cmprs :: StoreToPrepXYDataArray () {}
void TExperimentData_Cmprs :: GetFromPrepXYDataArray () {}


/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и заканчивая */
/* индексом IdxTo включительно                                      */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo)
{
    // удаление записей

    // сначала во временный буфер копируем те данные, которые НЕ удаляются,
    // потом подготовленные данные очищаются и в них переносятся все
    // данные из временного буфера
    QVector <DataPoint_DirectShear> tmp_data;
    tmp_data.clear ();
    int data_count    ;
    int tmp_data_count;

    data_count = Data.count ();

    for (int i=0; (i<IdxFrom) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    for (int i=(IdxTo+1); (i>=0) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    ClearData ();

    tmp_data_count = tmp_data.count ();
    for (int i=0; i<tmp_data_count; i++)
    {
        Data.append (tmp_data[i]);
    }

}
/*------------------------------------------------------------------*/
/* удаление элементов данных от начала данных и заканчивая индексом */
/* IdxTo включительно                                               */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_DeletePointsTo     (             int IdxTo)
{
    Prepare_DeletePointsFromTo (-1, (IdxTo-1));
}
/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и до конца   */
/* данных                                                           */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_DeletePointsFrom   (int IdxFrom           )
{
    Prepare_DeletePointsFromTo ((IdxFrom+1), Data.count());
}
/*------------------------------------------------------------------*/
/* смещение данных так, чтобы первая точка была в начале координат  */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_MoveBeginToZero    (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // находим смещение начальной точки относительно начала координат
    double begin_epsylon1 = Data.at(0).Epsylon1    ;
    double begin_deviator = Data.at(0).Deviator_kPa;
    double begin_vertical = Data.at(0).VerticalDeformation_mm;
    double begin_sigma1   = Data.at(0).VerticalPress_kPa;

    double begin_shear_deform   = Data.at(0).ShearDeform_mm;
    double begin_shear_pressure = Data.at(0).ShearPressure_kPa;

    // смещаем все точки графика на соответствующую величину
    // также пересчитываем Ϭ1i = Ϭ1i - Ϭ10 и аналогично
    // вертикальную деформацию
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_DirectShear data_point = Data.at(i);

        // при приведении графика девиатор к 0 делается следующее:
        // - девиатор сдвигается так, чтобы в начальной точке его значение стало 0.
        //   То есть, из всех точек девиатора вычитается величина девиатора,
        //   которая была в 0-ой точке до сдвига.
        // - всестороннее давление не меняется
        // - так как всестороннее давление не меняется, а девиатор уменьшается
        //   на свою начальную величину, то вертикальное давление также
        //   уменьшается на ту же величину (начальное значение девиатора).
        //   Это обеспечивает сохранение равенства
        //   девиатор = вертикальное давление - всестороннее давление
        // - вертикальная деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек вертикальной деформации вычитается величина
        //   вертикальной деформации, которая была в 0-ой точке до сдвига.
        // - отн. верт. деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек отн. верт. деформации вычитается величина
        //   отн. верт. деформации, которая была в 0-ой точке до сдвига.

        data_point.Deviator_kPa           = data_point.Deviator_kPa           - begin_deviator;
        data_point.CellPress_kPa          = data_point.CellPress_kPa;
        data_point.VerticalPress_kPa      = data_point.VerticalPress_kPa      - begin_deviator;
        data_point.VerticalDeformation_mm = data_point.VerticalDeformation_mm - begin_vertical;
        data_point.Epsylon1               = data_point.Epsylon1               - begin_epsylon1;
        Q_UNUSED (begin_sigma1);

        data_point.ShearDeform_mm         = data_point.ShearDeform_mm         - begin_shear_deform;
        data_point.ShearPressure_kPa      = data_point.ShearPressure_kPa      - begin_shear_pressure;

        Data.replace (i, data_point);
    }

}
/*------------------------------------------------------------------*/
/* замена участка данных сглаженным аппроксимирующим фрагментом     */
/* (с наложением шума)                                              */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_SmoothInterval     (int IdxFrom, int IdxTo)
{
    int sel_row_first = IdxFrom;
    int sel_row_last  = IdxTo  ;

    const int POINTS_AS_BASE_TO_SMOOTH = ExperimentDataPrepareConfig.GetSmooth_PointsAsBase ();

    // ----- выбор эталонных участков, находящихся слева и справа от сглаживаемого ----- //

    QVector <DataPoint_DirectShear> reference;
    int data_count = Data.count ();
    int left_begin = 0, left_end = 0, right_begin = 0, right_end = 0;
    int tmp_result = false;

    tmp_result = IndexesOfReferencePoints_ForApproximateDataInterval (data_count, sel_row_first, sel_row_last, POINTS_AS_BASE_TO_SMOOTH,
                                                         left_begin, left_end, right_begin, right_end);
    if (!tmp_result) return;

    // копирование данных из исходного массива в эталонные
    reference.clear ();
    if ((left_begin >= 0) && (left_end >= 0))
    {
        for (int i=left_begin; i<=left_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_DirectShear data_point = Data.at(i);
            reference.append (data_point);
        }
    }
    if ((right_begin >= 0) && (right_end >= 0))
    {
        for (int i=right_begin; i<=right_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_DirectShear data_point = Data.at(i);
            reference.append (data_point);
        }
    }

    // ----- для каждого независимого параметра эксперимента ----- //
    // ----- по эталонным участкам находятся коэффициенты    ----- //
    // ----- аппроксимирующего полинома                      ----- //
    {
        TMathMethods MathMethods;

        int n = reference.count();
        double x_r[n];
        double y_r[n];

        double val;
        double rand_val;
        double rand_min = 0.0;
        double rand_max = 0.0;

        const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
        double polynom_coef [POLYNOM_POWER + 1];

        for (int i=0; i<n; i++) x_r[i] = reference[i].TimeSec;

        // заполнение параметра VerticalDeformation_mm
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalDeformation_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalDeformation_mm = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PorePress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].PorePress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PorePress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PoreVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].PoreVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PoreVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра VerticalPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра Deviator_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].Deviator_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
//          rand_val = rand_val * 0.0;
            data_point.Deviator_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра ShearDeform_mm
/*
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearDeform_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_TriaxialCompression data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearDeform_mm = val + rand_val;
            Data.replace (i, data_point);
        }
*/
        // заполнение параметра ShearPressure_kPa
        for (int i=0; i<n; i++) x_r[i] = reference[i].ShearDeform_mm;
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearPressure_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
//      FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_DirectShear data_point = Data.at (i);

//          val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            val = Polynom (data_point.ShearDeform_mm, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearPressure_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // расчёт зависимых параметров
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
/*
            double sigma3   = PreparedData[i].Data.CellPress_kPa;
            double deviator = PreparedData[i].Data.VerticalPress_kPa - sigma3;
            PreparedData[i].Data.Deviator_kPa = deviator;
*/
            DataPoint_DirectShear data_point = Data.at (i);
            double h        = Data.at(i).SampleHeight_mm;
            if (h < 1.0e-2) continue;
            double epsylon1 = Data.at(i).VerticalDeformation_mm / h;
            data_point.Epsylon1 = epsylon1;
            Data.replace (i, data_point);
        }
    }

}
/*------------------------------------------------------------------*/
/* расчёт отсутствующих значений параметров, там, где это возможно  */
/*------------------------------------------------------------------*/
void TExperimentData_Shear :: Prepare_AutoCalc           (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // ----- Алгоритм 1: расчёт вертикальных напряжений по ----- //
    // ----- девиатору и боковому давлению                 ----- //

    // определяется факт наличия следующей ситуации:
    // данные по девиатору и боковому давлению имеются, а по вертикальному
    // напряжению отсутствуют.
    // если это так, то проводим перерасчёт вертикальных напряжений
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_DirectShear data_point = Data.at (i);

        if ( (data_point.Deviator_kPa      >  0.0) &&
             (data_point.CellPress_kPa     >  0.0) &&
             (data_point.VerticalPress_kPa <= 0.0)  )
        {
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.VerticalPress_kPa;
            Data.replace (i, data_point);
        }
    }

}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 1                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: Prepare_Combo001           (                      )
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereEpsylon1LessThanPrevious ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия "выбросов", начального участка под-  ----- */
    /* ----- водки, не относящегося к эксперименту, а также определе- ----- */
    /* ----- ние и устранение других дефектов на основе кусочной      ----- */
    /* ----- аппроксимации графика. То есть, график делится на интер- ----- */
    /* ----- валы, эти интервалы аппроксимируются и далее сравнивают- ----- */
    /* ----- ся исходные и аппроксимированные значения, делаются      ----- */
    /* ----- выводы о наличии дефектов, дефекты по возможности устра- ----- */
    /* ----- няются.                                                  ----- */
    /* ----- Интервалы, на которые разбивается график, первоначально  ----- */
    /* ----- имеют стандартный размер, но в процессе обработки они    ----- */
    /* ----- могут быть дополнительно разделены, чтобы точно выде-    ----- */
    /* ----- лить участки графика с различными дефектами.             ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    etap2_result_step1 = InitialMakeIntervalsOfData (data_count);
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов) */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    etap2_result_step2 = ApproximateXYByIntervals ();
    if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Поиск интервалов (при текущем разбиении), на которых       */
    /*        отклонения аппроксимированных значений от исходных слишком */
    /*        значительны. Это такие интервалы, где максимальное откло-  */
    /*        нение более чем в K1 раз (например, в 1.2 раза) больше чем */
    /*        у K2 (например, у 80%) других интервалов, имеющих меньшие  */
    /*        отклонения.                                                */
    etap2_result_step3 = MarkIntervalsWithBigDeviation ();
    if (!etap2_result_step3) {result = false; goto END;}

    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}

    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/



    GetFromPrepXYDataArray ();

    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 2                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: Prepare_Combo002           (                      )
// Подготовка Combo002 в данном случае обрабатывает данные так,
// как будто это данные эксперимента одноплоскостного среза, а
// не трёхосного сжатия
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;
    Q_UNUSED (etap2_result_step2);
    Q_UNUSED (etap2_result_step4);
    Q_UNUSED (etap2_result_step5);

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereDeformationLessThanPrevious ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия выбросов с использованием скользя-   ----- */
    /* ----- щей кусочной аппроксимации                               ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Определение наличия выбросов по аргументу данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        аргумента от номера точки. Там, где появляется большое     */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по аргументу - удаляются     */
    etap2_result_step1 = DeletePointsWithWrongArgument ();
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Повторный запуск процедуры определения наличия выбросов по */
    /*        аргументу. Повторное срабатывание позволяет обнаружить     */
    /*        некоторые выбросы, неудалённые в первый раз.               */
//  etap2_result_step2 = DeletePointsWithWrongArgument ();
//  if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Определение наличия выбросов по значениям данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        значений данных от аргумента. Там, где появляется большое  */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по значению заменяются       */
    /*        точками с аппроксимированными значениями                   */
    etap2_result_step3 = ApproximatePointsWithWrongValues ();
    if (!etap2_result_step3) {result = false; goto END;}

#ifdef __DELETED_FRAGMENT__
    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}
#endif /*__DELETED_FRAGMENT__*/

    GetFromPrepXYDataArray ();


    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/


    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}

/*------------------------------------------------------------------*/
/* поиск максимальных/минимальных значений данных                   */
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Shear :: GetParamMaxValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_max; PointIdx = i_max;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
bool TExperimentData_Shear :: GetParamMinValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_min; PointIdx = i_min;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
#endif /*__DELETED_FRAGMENT__*/
bool TExperimentData_Shear :: GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx)
{   /*
VAR: */
    bool result = false;
    int    i_min, i_max;
    double x_min, x_max;
BEGIN:

    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // находим точки максимального и минимального значений выбранного параметра
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_DirectShear data_point = Data.at(i);
        double x_cur, x_new;

        if (0);
/*
        else if (ParIdx == DataPoint_DirectShear::colidxTIME                ) x_cur = data_point.TimeSec     ;
        else if (ParIdx == DataPoint_DirectShear::colidxSAMPLE_HEIGHT       ) x_cur = data_point.SampleHeight_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxSAMPLE_DIAMETER     ) x_cur = data_point.SampleDiameter_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxVERTICAL_DEFORMATION) x_cur = data_point.VerticalDeformation_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxEPSYLON1            ) x_cur = data_point.Epsylon1    ;
        else if (ParIdx == DataPoint_DirectShear::colidxVERTICAL_PRESS      ) x_cur = data_point.VerticalPress_kPa;
        else if (ParIdx == DataPoint_DirectShear::colidxDEVIATOR            ) x_cur = data_point.Deviator_kPa;
        else if (ParIdx == DataPoint_DirectShear::colidxCELL_PRESS          ) x_cur = data_point.CellPress_kPa;
        else if (ParIdx == DataPoint_DirectShear::colidxCELL_VOLUME         ) x_cur = data_point.CellVolume_mm3;
        else if (ParIdx == DataPoint_DirectShear::colidxPORE_PRESS          ) x_cur = data_point.PorePress_kPa;
        else if (ParIdx == DataPoint_DirectShear::colidxPORE_VOLUME         ) x_cur = data_point.PoreVolume_mm3;
*/
        else if (ParIdx == DataPoint_DirectShear::colidxTIME                ) x_cur = data_point.TimeSec     ;
        else if (ParIdx == DataPoint_DirectShear::colidxSAMPLE_HEIGHT       ) x_cur = data_point.SampleHeight_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxSAMPLE_DIAMETER     ) x_cur = data_point.SampleDiameter_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_DEFORMATION   ) x_cur = data_point.ShearDeform_mm;
        else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_PRESS         ) x_cur = data_point.ShearPressure_kPa;

        else goto END;
        x_new = x_cur;

        if (i==0)
        {
            i_min = i; x_min = x_cur;
            i_max = i; x_max = x_cur;
            continue;
        }

        if (x_cur > x_max) {x_max = x_cur; i_max = i;}
        if (x_cur < x_min) {x_min = x_cur; i_min = i;}
    }

    MinValue = x_min;
    MaxValue = x_max;
    MinPointIdx = i_min;
    MaxPointIdx = i_max;

    result = true ;

END:
    return result;
}

/*------------------------------------------------------------------*/
/* Установка нижней  границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: Prepare_ScaleLowLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (x_max - Value) / (x_max - x_min);

    if (0);

    // ShearDeform - горизонтальная деформация в мм
    else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_DEFORMATION)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_DirectShear data_point = Data.at(i);
            double x_cur = data_point.ShearDeform_mm;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.ShearDeform_mm = x_new;
            Data.replace (i, data_point);
        }
    }

    // SHEAR_PRESS - Касательноe напряжение в кПа
    else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_PRESS)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_DirectShear data_point = Data.at(i);
            double x_cur = data_point.ShearPressure_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.ShearPressure_kPa = x_new;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/
/* Установка верхней границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: Prepare_ScaleHighLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (Value - x_min) / (x_max - x_min);

    if (0);

    // ShearDeform - горизонтальная деформация в мм
    else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_DEFORMATION)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_DirectShear data_point = Data.at(i);
            double x_cur = data_point.ShearDeform_mm;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.ShearDeform_mm = x_new;
            Data.replace (i, data_point);
        }
    }

    // SHEAR_PRESS - Касательноe напряжение в кПа
    else if (ParIdx == DataPoint_DirectShear::colidxSHEAR_PRESS)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_DirectShear data_point = Data.at(i);
            double x_cur = data_point.ShearPressure_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.ShearPressure_kPa = x_new;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/

void TExperimentData_Shear :: StoreToPrepXYDataArray ()
{
    PrepXYDataArray.clear   ();
    PrepXYDataArray.squeeze ();
    int i_max = Data.count() - 1;
    for (int i=0; i<=i_max; i++)
    {
        TPrepXYDataPoint xy_point;
        xy_point.X = Data[i].ShearDeform_mm;
        xy_point.Y = Data[i].ShearPressure_kPa;
        xy_point.Enabled = true ;
        PrepXYDataArray.append (xy_point);
    }
}
void TExperimentData_Shear :: GetFromPrepXYDataArray ()
{
/*
    int cnt = Data.count();
    QVector <DataPoint_DirectShear> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        DataPoint_DirectShear tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
*/
    int cnt = Data.count();
    QVector <DataPoint_DirectShear> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        tmp_data[i].ShearDeform_mm    = PrepXYDataArray[i].X;
        tmp_data[i].ShearPressure_kPa = PrepXYDataArray[i].Y;

        DataPoint_DirectShear tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
}

#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Shear :: DeletePointsWhereEpsylon1LessThanPrevious ()
{
    QProgressDialog *progress_dialog = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    int substep = 0;

    bool exit_flag = true;
    do
    {
        exit_flag = true;
        int i_max = Data.count()-1;

        substep ++ ;
/*
        QString progress_bar_label_text = "Обработка данных\nЭтап 1, Шаг " + QString::number (substep);
        progress_dialog->setLabelText (progress_bar_label_text);
        progress_dialog->setValue (0);
        progress_dialog->setMaximum (i_max);
*/
        for (int i=1; i<i_max; i++)
        {
            DataPoint_DirectShear data_point_prev ;
            DataPoint_DirectShear data_point_curr ;
            DataPoint_DirectShear data_point_next ;
            DataPoint_DirectShear data_point_prev2;
            DataPoint_DirectShear data_point_next2;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);

            // если текущее значение Epsylon1 меньше чем в предыдущей точке, то
            if (data_point_curr.Epsylon1 < data_point_prev.Epsylon1)
            {
                // если следующая точка ещё меньше, значит это не выброс, а участок разгрузки
                if (data_point_next.Epsylon1 < data_point_curr.Epsylon1) continue;

                // если предыдущая точка меньше чем пред-предыдущая, то это тоже
                // говорит о том, что мы имеем дело не с выбросом, а с участком разгрузки
                if (data_point_prev.Epsylon1 < data_point_prev2.Epsylon1) continue;

                // удаление записи
                if (data_point_next.Epsylon1 < data_point_prev.Epsylon1) Prepare_DeletePointsFromTo (i-1, i-1);
                else                                                     Prepare_DeletePointsFromTo (i  , i  );

                exit_flag = false;
            }

            i_max = Data.count()-1;
/*
            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (i);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                SlotPrepUndoAll ();
//              goto END;
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                return;
            }
*/
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (!exit_flag);

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return true ;
}
#endif /*__DELETED_FRAGMENT__*/

bool TExperimentData_Shear :: DeletePointsWhereDeformationLessThanPrevious ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых деформация среза меньше чем                 ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

#ifdef __DELETED_FRAGMENT__
    /* ----- Проверка на неубывание аргумента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    substep = 0;

    // индекс последней нормальной точки = 0
    int last_normal_idx = 0;

    // Нужен повторный проход
    bool need_new_pass;
    do
    {
        // Нужен повторный проход = FALSE
        need_new_pass = false;
        // индекс последней нормальной точки = 0
//      int last_normal_idx = 0;

        substep ++ ;

        // Цикл по всем точкам
        int i_max = Data.count()-1;
        for (int i=last_normal_idx+1; i<i_max; i++)
        {
            // вспомогательные значения
            DataPoint_TriaxialCompression data_point_prev ;
            DataPoint_TriaxialCompression data_point_curr ;
            DataPoint_TriaxialCompression data_point_next ;
            DataPoint_TriaxialCompression data_point_prev2;
            DataPoint_TriaxialCompression data_point_next2;
            DataPoint_TriaxialCompression data_point_last_normal;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);
            data_point_last_normal = Data.at (last_normal_idx);

            double val_curr        = data_point_curr       .ShearDeform_mm;
            double val_last_normal = data_point_last_normal.ShearDeform_mm;

            // если текущее значение Deformation меньше чем в предыдущей нормальной точке, то
            if (val_curr < val_last_normal)
            {
                // Удаление i-ой точки
                Prepare_DeletePointsFromTo (i, i);
                // Нужен повторный проход = TRUE
                need_new_pass = true ;
                // завершение текущего прохода
                break;
            }

            last_normal_idx = i;

        } // Конец цикла по всем точкам

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (need_new_pass); // Нужен повторный проход?

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

#endif /*__DELETED_FRAGMENT__*/

    Q_UNUSED (substep);

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}


/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: DeletePointsWithWrongArgument ()
{
    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ArgPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ArgMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ArgDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ArgMaxWrongPointsCount ();

    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* Определение наличия выбросов по аргументу данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* аргумента от номера точки. Там, где появляется большое     */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по аргументу - удаляются     */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power             = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
                            a_approx [k] = (double) j;
                            b_approx [k] = PrepXYDataArray[j].X;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                // Построение аппроксимирующего полинома для x по предыдущим
                // polynom_base_points_count точкам
/*
                double a_approx [polynom_base_points_count];
                double b_approx [polynom_base_points_count];

                for (int k=0; k<polynom_base_points_count; k++)
                {
                    int j = i - k - 1;
                    if (j <  0) continue;
                    if (j >= i) continue;
//                  a_approx [k] = (double) j;
//                  b_approx [k] = Data.at(j).ShearDeform_mm;
                    a_approx [k] = (double) j;
                    b_approx [k] = PrepXYDataArray[j].X;
                }
*/
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для x [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 20.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // x [ i ] в пределах границ ?
//              val_real   = Data.at (i).ShearDeform_mm;
                val_real   = PrepXYDataArray[i].X;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для x [ i ]
            val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // x [ i ] в пределах границ ?
//          val_real   = Data.at (i).ShearDeform_mm;
            val_real   = PrepXYDataArray[i].X;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
//              if (deviated_points_count > 20)
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // x [ i ] оказался в пределах границ
            {
                // удаление всех точек от начала подозрительного
                // участка до i - 1
//              Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                for (int j=begin_of_trouble_area; j<i; j++) PrepXYDataArray[j].Enabled = false;
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;

                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
bool TExperimentData_Shear :: ApproximatePointsWithWrongValues ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ValPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ValMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ValDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ValMaxWrongPointsCount ();

    /* Определение наличия выбросов по значениям данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* значений данных от аргумента. Там, где появляется большое  */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по значению заменяются       */
    /* точками с аппроксимированными значениями                   */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
//  const int polynom_power = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
//                          a_approx [k] = (double) j;
//                          b_approx [k] = PrepXYDataArray[j].X;
                            a_approx [k] = PrepXYDataArray[j].X;
                            b_approx [k] = PrepXYDataArray[j].Y;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для y [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 15.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // y [ i ] в пределах границ ?
//              val_real   = Data.at(i).ShearPressure_kPa;
                val_real   = PrepXYDataArray[i].Y;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для y [ i ]
            val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // y [ i ] в пределах границ ?
//          val_real   = Data.at(i).ShearPressure_kPa;
            val_real   = PrepXYDataArray[i].Y;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // y [ i ] оказался в пределах границ
            {
/*
                // удаление всех точек от начала подозрительного
                // участка до i - 1
                Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;
*/
                // Аппроксимация значений подозрительного участка
                for (int j=begin_of_trouble_area; j<i; j++)
                {
                    val_approx = Polynom (PrepXYDataArray[j].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                    PrepXYDataArray[j].Y = val_approx;
                }
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
/* Удаление начального незначащего уачстка графика (данных,         */
/* относящихся к подводке штока, то есть, не являющихся, на         */
/* самом деле, данными эксперимента). Отсеиваются интервалы         */
/* от первого и далее пока не появится интервал, на котором         */
/* изменение по Y будет заметно больше 0.                           */
bool TExperimentData_Shear :: DeleteFirstNonActualIntervals ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = DeviationLimit;
    const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];
    TMathMethods math_methods;
    bool etap2_break_error = false;
BEGIN:
    intervals_count = ApproxIntervals.count();
    last_idx        = PrepXYDataArray.count() - 1;

    Q_UNUSED (last_idx    );
    Q_UNUSED (polynom_coef);

    {
        int first_signed_point = 0;

        // расчёт диапазона значений координат исходного графика
        double x_min = PrepXYDataArray[0].X;
        double x_max = PrepXYDataArray[0].X;
        double y_min = PrepXYDataArray[0].Y;
        double y_max = PrepXYDataArray[0].Y;
        double diapazon_x = 0.0;
        double diapazon_y = 0.0;
        for (int i=0; i<PrepXYDataArray.count(); i++)
        {
            double x = PrepXYDataArray[i].X;
            double y = PrepXYDataArray[i].Y;
            if (x < x_min) x_min = x;
            if (x > x_max) x_max = x;
            if (y < y_min) y_min = y;
            if (y > y_max) y_max = y;
        }
        diapazon_x = x_max - x_min;
        diapazon_y = y_max - y_min;
        if (diapazon_x < 1.0e-5) etap2_break_error = true;
        if (diapazon_y < 1.0e-5) etap2_break_error = true;

        if (!etap2_break_error)
        {
            double xy_coef;
            xy_coef = diapazon_y / diapazon_x;

            // проход по интервалам, начиная с первого, и поиск первого,
            // диапазон ординат на котором превысит 0.05 диапазона ординат
            // всего графика. Такой интервал и будет 1-ым значащим интервалом
//          qDebug () << "intervals_count=" << intervals_count << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();
            for (int i=0; i<intervals_count; i++)
            {
                if (ApproxIntervals.at(i).deleted) continue;

                int interval_begin_idx = ApproxIntervals[i].begin;
                int interval_end_idx   = ApproxIntervals[i].end  ;

//              qDebug () << "i=" << i << ", interval indexes: " << interval_begin_idx << "..." << interval_end_idx << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();

                if (interval_begin_idx <  0                      ) continue;
                if (interval_begin_idx >= PrepXYDataArray.count()) continue;
                if (interval_end_idx   <  0                      ) continue;
                if (interval_end_idx   >= PrepXYDataArray.count()) continue;

                double x_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).X;
                double x_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).X;
                double y_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).Y_approx;
                double y_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).Y_approx;
                double delta_x = x_end_point_of_interval - x_begin_point_of_interval;
                double delta_y = y_end_point_of_interval - y_begin_point_of_interval;
//              double delta_y = y_end_point_of_interval - y_min;                        // вместо dy интервала анализируем абсолютную высоту на его конце
//              if (delta_y > diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF)
                Q_UNUSED (delta_x);
//              Q_UNUSED (delta_y);
                Q_UNUSED (xy_coef);
//              double minimal_delta_y = diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF;
                double minimal_delta_y = diapazon_y * ExperimentDataPrepareConfig.GetPrs3Combo_SignedInterval_DiapazonRatio ();
                if (minimal_delta_y < dev_limit) minimal_delta_y = dev_limit;
                if (delta_y > minimal_delta_y)
                {
//                  if ((delta_y / delta_x) < (xy_coef * 0.1))
                    {
                        first_signed_point = ApproxIntervals[i].begin;
                        break;
                    }
                }
            }

//          qDebug () << "after cycle";

            // удаление интервалов, которые оказались незначащами
/*          if (first_signed_point > 0) IntervalPrepare_Delete (0, first_signed_point); */
            if (first_signed_point > 0) Prepare_DeletePointsTo (first_signed_point);
        }

    } // конец шага 5 - удаления начального незначащего уачстка графика

    goto END;
END:
    return result;
}


/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и заканчивая */
/* индексом IdxTo включительно                                      */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_DeletePointsFromTo (int IdxFrom, int IdxTo)
{
    // удаление записей

    // сначала во временный буфер копируем те данные, которые НЕ удаляются,
    // потом подготовленные данные очищаются и в них переносятся все
    // данные из временного буфера
    QVector <DataPoint_Universal> tmp_data;
    tmp_data.clear ();
    int data_count    ;
    int tmp_data_count;

    data_count = Data.count ();

    for (int i=0; (i<IdxFrom) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    for (int i=(IdxTo+1); (i>=0) && (i<data_count); i++)
    {
        tmp_data.append (Data[i]);
    }
    ClearData ();

    tmp_data_count = tmp_data.count ();
    for (int i=0; i<tmp_data_count; i++)
    {
        Data.append (tmp_data[i]);
    }

}
/*------------------------------------------------------------------*/
/* удаление элементов данных от начала данных и заканчивая индексом */
/* IdxTo включительно                                               */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_DeletePointsTo     (             int IdxTo)
{
    Prepare_DeletePointsFromTo (-1, (IdxTo-1));
}
/*------------------------------------------------------------------*/
/* удаление элементов данных начиная с индекса IdxFrom и до конца   */
/* данных                                                           */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_DeletePointsFrom   (int IdxFrom           )
{
    Prepare_DeletePointsFromTo ((IdxFrom+1), Data.count());
}
/*------------------------------------------------------------------*/
/* смещение данных так, чтобы первая точка была в начале координат  */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_MoveBeginToZero    (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // находим смещение начальной точки относительно начала координат
    double begin_epsylon1 = Data.at(0).Epsylon1    ;
    double begin_deviator = Data.at(0).Deviator_kPa;
    double begin_vertical = Data.at(0).VerticalDeformation_mm;
    double begin_sigma1   = Data.at(0).VerticalPress_kPa;
    double begin_epsylonv = Data.at(0).EpsylonV    ;
//  double begin_epsylon3 = Data.at(0).Epsylon3    ;
/*
    double begin_shear_deform   = Data.at(0).ShearDeform_mm;
    double begin_shear_pressure = Data.at(0).ShearPressure_kPa;
*/
    // смещаем все точки графика на соответствующую величину
    // также пересчитываем Ϭ1i = Ϭ1i - Ϭ10 и аналогично
    // вертикальную деформацию
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_Universal data_point = Data.at(i);

        // при приведении графика девиатор к 0 делается следующее:
        // - девиатор сдвигается так, чтобы в начальной точке его значение стало 0.
        //   То есть, из всех точек девиатора вычитается величина девиатора,
        //   которая была в 0-ой точке до сдвига.
        // - всестороннее давление не меняется
        // - так как всестороннее давление не меняется, а девиатор уменьшается
        //   на свою начальную величину, то вертикальное давление также
        //   уменьшается на ту же величину (начальное значение девиатора).
        //   Это обеспечивает сохранение равенства
        //   девиатор = вертикальное давление - всестороннее давление
        // - вертикальная деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек вертикальной деформации вычитается величина
        //   вертикальной деформации, которая была в 0-ой точке до сдвига.
        // - отн. верт. деформация сдвигается так, чтобы в начальной точке её
        //   значение стало 0.
        //   То есть, из всех точек отн. верт. деформации вычитается величина
        //   отн. верт. деформации, которая была в 0-ой точке до сдвига.

        data_point.Deviator_kPa           = data_point.Deviator_kPa           - begin_deviator;
        data_point.CellPress_kPa          = data_point.CellPress_kPa;
        data_point.VerticalPress_kPa      = data_point.VerticalPress_kPa      - begin_deviator;
        data_point.VerticalDeformation_mm = data_point.VerticalDeformation_mm - begin_vertical;
        data_point.Epsylon1               = data_point.Epsylon1               - begin_epsylon1;
        data_point.EpsylonV               = data_point.EpsylonV               - begin_epsylonv;
//      data_point.Epsylon3               = data_point.Epsylon3               - begin_epsylon3;
        Q_UNUSED (begin_sigma1);
/*
        data_point.ShearDeform_mm         = data_point.ShearDeform_mm         - begin_shear_deform;
        data_point.ShearPressure_kPa      = data_point.ShearPressure_kPa      - begin_shear_pressure;
*/
        Data.replace (i, data_point);
    }

}
/*------------------------------------------------------------------*/
/* замена участка данных сглаженным аппроксимирующим фрагментом     */
/* (с наложением шума)                                              */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_SmoothInterval     (int IdxFrom, int IdxTo)
{
    int sel_row_first = IdxFrom;
    int sel_row_last  = IdxTo  ;

    const int POINTS_AS_BASE_TO_SMOOTH = ExperimentDataPrepareConfig.GetSmooth_PointsAsBase ();

    // ----- выбор эталонных участков, находящихся слева и справа от сглаживаемого ----- //

    QVector <DataPoint_Universal> reference;
    int data_count = Data.count ();
    int left_begin = 0, left_end = 0, right_begin = 0, right_end = 0;
    int tmp_result = false;

    tmp_result = IndexesOfReferencePoints_ForApproximateDataInterval (data_count, sel_row_first, sel_row_last, POINTS_AS_BASE_TO_SMOOTH,
                                                         left_begin, left_end, right_begin, right_end);
    if (!tmp_result) return;

    // копирование данных из исходного массива в эталонные
    reference.clear ();
    if ((left_begin >= 0) && (left_end >= 0))
    {
        for (int i=left_begin; i<=left_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_Universal data_point = Data.at(i);
            reference.append (data_point);
        }
    }
    if ((right_begin >= 0) && (right_end >= 0))
    {
        for (int i=right_begin; i<=right_end; i++)
        {
            if (i <  0         ) continue;
            if (i >= data_count) continue;
            DataPoint_Universal data_point = Data.at(i);
            reference.append (data_point);
        }
    }

    // ----- для каждого независимого параметра эксперимента ----- //
    // ----- по эталонным участкам находятся коэффициенты    ----- //
    // ----- аппроксимирующего полинома                      ----- //
    {
        TMathMethods MathMethods;

        int n = reference.count();
        double x_r[n];
        double y_r[n];

        double val;
        double rand_val;
        double rand_min = 0.0;
        double rand_max = 0.0;

        const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
        double polynom_coef [POLYNOM_POWER + 1];

        for (int i=0; i<n; i++) x_r[i] = reference[i].TimeSec;

        // заполнение параметра VerticalDeformation_mm
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalDeformation_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalDeformation_mm = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра CellVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].CellVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.CellVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PorePress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].PorePress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PorePress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра PoreVolume_mm3
        for (int i=0; i<n; i++) y_r[i] = reference[i].PoreVolume_mm3;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.PoreVolume_mm3 = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра VerticalPress_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].VerticalPress_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
            data_point.VerticalPress_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра Deviator_kPa
        for (int i=0; i<n; i++) y_r[i] = reference[i].Deviator_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
            rand_val = rand_val * 0.78;
//          rand_val = rand_val * 0.0;
            data_point.Deviator_kPa = val + rand_val;
            Data.replace (i, data_point);
        }

        // заполнение параметра ShearDeform_mm
/*
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearDeform_mm;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
        FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

            val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearDeform_mm = val + rand_val;
            Data.replace (i, data_point);
        }
*/
#ifdef __DELETED_FRAGMENT__
        // заполнение параметра ShearPressure_kPa
        for (int i=0; i<n; i++) x_r[i] = reference[i].ShearDeform_mm;
        for (int i=0; i<n; i++) y_r[i] = reference[i].ShearPressure_kPa;
        MathMethods.PolynomApproximation (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef);
//      FluctuationRangeAboutPolynom (n, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)polynom_coef, rand_min, rand_max);
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
            DataPoint_Universal data_point = Data.at (i);

//          val = Polynom (data_point.TimeSec, POLYNOM_POWER, (double *)polynom_coef);
            val = Polynom (data_point.ShearDeform_mm, POLYNOM_POWER, (double *)polynom_coef);
            rand_val = MathMethods.GaussRandWithRange (rand_min, rand_max, false) * 1.5;
//          rand_val = ((double) qrand ()) / RAND_MAX * (rand_max - rand_min) + rand_min;
//          rand_val = rand_val * 0.78;
            rand_val = rand_val * 0.00;
            data_point.ShearPressure_kPa = val + rand_val;
            Data.replace (i, data_point);
        }
#endif /*__DELETED_FRAGMENT__*/

        // расчёт зависимых параметров
        for (int i=sel_row_first; i<=sel_row_last; i++)
        {
/*
            double sigma3   = PreparedData[i].Data.CellPress_kPa;
            double deviator = PreparedData[i].Data.VerticalPress_kPa - sigma3;
            PreparedData[i].Data.Deviator_kPa = deviator;
*/
            DataPoint_Universal data_point = Data.at (i);
            double h        = Data.at(i).SampleHeight_mm;
            if (h < 1.0e-2) continue;
            double epsylon1 = Data.at(i).VerticalDeformation_mm / h;
            data_point.Epsylon1 = epsylon1;
            Data.replace (i, data_point);
        }
    }

}
/*------------------------------------------------------------------*/
/* расчёт отсутствующих значений параметров, там, где это возможно  */
/*------------------------------------------------------------------*/
void TExperimentData_Universal :: Prepare_AutoCalc           (                      )
{
    // если нет обрабатываемых данных - выход
    if (Data.count() <= 0) return;

    // ----- Алгоритм 1: расчёт вертикальных напряжений по ----- //
    // ----- девиатору и боковому давлению                 ----- //

    // определяется факт наличия следующей ситуации:
    // данные по девиатору и боковому давлению имеются, а по вертикальному
    // напряжению отсутствуют.
    // если это так, то проводим перерасчёт вертикальных напряжений
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_Universal data_point = Data.at (i);

        if ( (data_point.Deviator_kPa      >  0.0) &&
             (data_point.CellPress_kPa     >  0.0) &&
             (data_point.VerticalPress_kPa <= 0.0)  )
        {
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.VerticalPress_kPa;
            Data.replace (i, data_point);
        }
    }

}

/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 1                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: Prepare_Combo001           (                      )
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereEpsylon1LessThanPrevious ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия "выбросов", начального участка под-  ----- */
    /* ----- водки, не относящегося к эксперименту, а также определе- ----- */
    /* ----- ние и устранение других дефектов на основе кусочной      ----- */
    /* ----- аппроксимации графика. То есть, график делится на интер- ----- */
    /* ----- валы, эти интервалы аппроксимируются и далее сравнивают- ----- */
    /* ----- ся исходные и аппроксимированные значения, делаются      ----- */
    /* ----- выводы о наличии дефектов, дефекты по возможности устра- ----- */
    /* ----- няются.                                                  ----- */
    /* ----- Интервалы, на которые разбивается график, первоначально  ----- */
    /* ----- имеют стандартный размер, но в процессе обработки они    ----- */
    /* ----- могут быть дополнительно разделены, чтобы точно выде-    ----- */
    /* ----- лить участки графика с различными дефектами.             ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    etap2_result_step1 = InitialMakeIntervalsOfData (data_count);
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов) */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    etap2_result_step2 = ApproximateXYByIntervals ();
    if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Поиск интервалов (при текущем разбиении), на которых       */
    /*        отклонения аппроксимированных значений от исходных слишком */
    /*        значительны. Это такие интервалы, где максимальное откло-  */
    /*        нение более чем в K1 раз (например, в 1.2 раза) больше чем */
    /*        у K2 (например, у 80%) других интервалов, имеющих меньшие  */
    /*        отклонения.                                                */
    etap2_result_step3 = MarkIntervalsWithBigDeviation ();
    if (!etap2_result_step3) {result = false; goto END;}

    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}

    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/



    GetFromPrepXYDataArray ();

    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* комбинированная автоматическая обработка, тип 2                  */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: Prepare_Combo002           (                      )
// Подготовка Combo002 в данном случае обрабатывает данные так,
// как будто это данные эксперимента одноплоскостного среза, а
// не трёхосного сжатия
{/*
VAR: */
    bool result = false;
    bool etap1_result       = false;
    bool etap2_result_step0 = false;
    bool etap2_result_step1 = false;
    bool etap2_result_step2 = false;
    bool etap2_result_step3 = false;
    bool etap2_result_step4 = false;
    bool etap2_result_step5 = false;
    Q_UNUSED (etap2_result_step4);
    Q_UNUSED (etap2_result_step5);

    int data_count;

    // защита от повторного вызова в процессе исполнения
    static int procedure_now_is_running = 0;
BEGIN:
    if (procedure_now_is_running) {result = true; goto END;}
    procedure_now_is_running = true;

    data_count = Data.count ();

    // если нет обрабатываемых данных - выход
    if (data_count <= 0) {result = false; goto END;}

    /* ----- ЭТАП 1 ----- */

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    etap1_result = DeletePointsWhereDeformationLessThanPrevious_Shear ();
    if (!etap1_result) {result = false; goto END;}

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия выбросов с использованием скользя-   ----- */
    /* ----- щей кусочной аппроксимации                               ----- */

    etap2_result_step0 = true ;
    StoreToPrepXYDataArray_Shear ();
    data_count = PrepXYDataArray.count ();
    if (!etap2_result_step0) {result = false; goto END;}

    /* Шаг 1: Определение наличия выбросов по аргументу данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        аргумента от номера точки. Там, где появляется большое     */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по аргументу - удаляются     */
    etap2_result_step1 = DeletePointsWithWrongArgument ();
    if (!etap2_result_step1) {result = false; goto END;}

    /* Шаг 2: Повторный запуск процедуры определения наличия выбросов по */
    /*        аргументу. Повторное срабатывание позволяет обнаружить     */
    /*        некоторые выбросы, неудалённые в первый раз.               */
//  etap2_result_step2 = DeletePointsWithWrongArgument ();
//  if (!etap2_result_step2) {result = false; goto END;}

    /* Шаг 3: Определение наличия выбросов по значениям данных           */
    /*        Проводится скользящая кусочная аппроксимация зависимости   */
    /*        значений данных от аргумента. Там, где появляется большое  */
    /*        отклонение точки от аппроксимирующей кривой, возможен      */
    /*        выброс. Точки, имеющие выброс по значению заменяются       */
    /*        точками с аппроксимированными значениями                   */
    etap2_result_step3 = ApproximatePointsWithWrongValues ();
    if (!etap2_result_step3) {result = false; goto END;}

#ifdef __DELETED_FRAGMENT__
    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
//  qDebug () << "Prepare_Combo001: etap2_result_step4";
    etap2_result_step4 = DivideIntervalsWithBigDeviation ();
//  qDebug () << "Prepare_Combo001: etap2_result_step4 = " << etap2_result_step4;
    if (!etap2_result_step4) {result = false; goto END;}

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
//  qDebug () << "Prepare_Combo001: etap2_result_step5";
    etap2_result_step5 = DeleteFirstNonActualIntervals ();
//  qDebug () << "Prepare_Combo001: etap2_result_step5 = " << etap2_result_step5;
    if (!etap2_result_step5) {result = false; goto END;}
#endif /*__DELETED_FRAGMENT__*/

    GetFromPrepXYDataArray_Shear ();


    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */

    Prepare_MoveBeginToZero ();

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/


    result = true ;
END:
    procedure_now_is_running = false;

    return result;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* Установка нижней  границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: Prepare_ScaleLowLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (x_max - Value) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_Universal::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // DEVIATOR - Девиатор напряжения в кПа
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_Universal::colidxDEVIATOR)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            double x_cur = data_point.Deviator_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + Value;
            data_point.Deviator_kPa = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.CellPress_kPa;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}

/*------------------------------------------------------------------*/
/* Установка верхней границы параметра с масштабированием всех      */
/* необходимых значений                                             */
/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: Prepare_ScaleHighLimit      (int ParIdx, double Value)
{   /*
VAR: */
    bool result = false;

    int    i_min, i_max;
    double x_min, x_max;
    double k;

    bool tmp_result;
BEGIN:
    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // ----- Масщтабирование значений в зависимости от выбранного параметра ----- //

    // сначала находим точки максимального и минимального значений выбранного параметра
    tmp_result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (!tmp_result) goto END;

    // находим коэффициент пересчёта
    if (fabs (x_max - x_min) < 1.0e-5) goto END;
    k = (Value - x_min) / (x_max - x_min);

    if (0);

    // Epsylon1 - относительная вертикальная деформация
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_DEFORMATION - Вертикальная деформация в мм
    else if (ParIdx == DataPoint_Universal::colidxEPSYLON1)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            double x_cur = data_point.Epsylon1;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.Epsylon1 = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            data_point.VerticalDeformation_mm = data_point.Epsylon1 * data_point.SampleHeight_mm;
            Data.replace (i, data_point);
        }
    }

    // DEVIATOR - Девиатор напряжения в кПа
    // когда пересчитывается этот параметр, вместе с ним пересчитываются:
    // - VERTICAL_PRESS - Вертикальное напряжение в кПа
    else if (ParIdx == DataPoint_Universal::colidxDEVIATOR)
    {
        // пересчёт и замена выбранного параметра
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            double x_cur = data_point.Deviator_kPa;
            double x_new = x_cur;

            x_new = (x_cur - x_min) * k + x_min;
            data_point.Deviator_kPa = x_new;
            Data.replace (i, data_point);
        }

        // пересчёт и замена параметров, зависящих от выбранного
        for (int i=0; i<Data.count(); i++)
        {
            DataPoint_Universal data_point = Data.at(i);
            data_point.VerticalPress_kPa = data_point.Deviator_kPa + data_point.CellPress_kPa;
            Data.replace (i, data_point);
        }
    }

    result = true ;

END:
    return result;
}
/*------------------------------------------------------------------*/
/* поиск максимальных/минимальных значений данных                   */
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Universal :: GetParamMaxValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_max; PointIdx = i_max;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
bool TExperimentData_Universal :: GetParamMinValue (int ParIdx, double &Value, int &PointIdx)
{
    int    i_min, i_max;
    double x_min, x_max;
    bool result = GetParamMinMaxValues (ParIdx, x_min, i_min, x_max, i_max);
    if (result) {Value = x_min; PointIdx = i_min;}
    else        {Value = 0.0  ; PointIdx = -1   ;}
    return result;
}
#endif /*__DELETED_FRAGMENT__*/
bool TExperimentData_Universal :: GetParamMinMaxValues (int ParIdx, double &MinValue, int &MinPointIdx, double &MaxValue, int &MaxPointIdx)
{   /*
VAR: */
    bool result = false;
    int    i_min, i_max;
    double x_min, x_max;
BEGIN:

    // если нет или слишком мало обрабатываемых данных - выход
    if (Data.count() < 2) goto END;

    // находим точки максимального и минимального значений выбранного параметра
    for (int i=0; i<Data.count(); i++)
    {
        DataPoint_Universal data_point = Data.at(i);
        double x_cur, x_new;

        if (0);
        else if (ParIdx == DataPoint_Universal::colidxTIME                ) x_cur = data_point.TimeSec     ;
        else if (ParIdx == DataPoint_Universal::colidxSAMPLE_HEIGHT       ) x_cur = data_point.SampleHeight_mm;
        else if (ParIdx == DataPoint_Universal::colidxSAMPLE_DIAMETER     ) x_cur = data_point.SampleDiameter_mm;
        else if (ParIdx == DataPoint_Universal::colidxVERTICAL_DEFORMATION) x_cur = data_point.VerticalDeformation_mm;
        else if (ParIdx == DataPoint_Universal::colidxEPSYLON1            ) x_cur = data_point.Epsylon1    ;
        else if (ParIdx == DataPoint_Universal::colidxVERTICAL_PRESS      ) x_cur = data_point.VerticalPress_kPa;
        else if (ParIdx == DataPoint_Universal::colidxDEVIATOR            ) x_cur = data_point.Deviator_kPa;
        else if (ParIdx == DataPoint_Universal::colidxCELL_PRESS          ) x_cur = data_point.CellPress_kPa;
        else if (ParIdx == DataPoint_Universal::colidxCELL_VOLUME         ) x_cur = data_point.CellVolume_mm3;
        else if (ParIdx == DataPoint_Universal::colidxPORE_PRESS          ) x_cur = data_point.PorePress_kPa;
        else if (ParIdx == DataPoint_Universal::colidxPORE_VOLUME         ) x_cur = data_point.PoreVolume_mm3;
        else if (ParIdx == DataPoint_Universal::colidxEPSYLONV            ) x_cur = data_point.EpsylonV;
//      else if (ParIdx == DataPoint_Universal::colidxTRAJECTORY          ) x_cur = data_point.Deviator_kPa;
//      else if (ParIdx == DataPoint_Universal::colidxACTION              ) x_cur = data_point.Deviator_kPa;
//      else if (ParIdx == DataPoint_Universal::colidxACTION_CHANGED      ) x_cur = data_point.Deviator_kPa;
        else if (ParIdx == DataPoint_Universal::colidxSHEAR_DEFORMATION   ) x_cur = data_point.ShearDeformation_mm;
        else if (ParIdx == DataPoint_Universal::colidxSHEAR_PRESS         ) x_cur = data_point.ShearPress_kPa;
        else goto END;
        x_new = x_cur;

        if (i==0)
        {
            i_min = i; x_min = x_cur;
            i_max = i; x_max = x_cur;
            continue;
        }

        if (x_cur > x_max) {x_max = x_cur; i_max = i;}
        if (x_cur < x_min) {x_min = x_cur; i_min = i;}
    }

    MinValue = x_min;
    MaxValue = x_max;
    MinPointIdx = i_min;
    MaxPointIdx = i_max;

    result = true ;

END:
    return result;
}

/*------------------------------------------------------------------*/

void TExperimentData_Universal :: StoreToPrepXYDataArray ()
{
    PrepXYDataArray.clear   ();
    PrepXYDataArray.squeeze ();
    int i_max = Data.count() - 1;
    for (int i=0; i<=i_max; i++)
    {
        TPrepXYDataPoint xy_point;
        xy_point.X = Data[i].TimeSec;
        xy_point.Y = Data[i].Deviator_kPa;
        xy_point.Enabled = true ;
        PrepXYDataArray.append (xy_point);
    }
}
void TExperimentData_Universal :: GetFromPrepXYDataArray ()
{
    int cnt = Data.count();
    QVector <DataPoint_Universal> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        DataPoint_Universal tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
}

#ifdef __DELETED_FRAGMENT__
void TExperimentData_Universal :: StoreToPrepXYDataArray_Shear ()
{
    PrepXYDataArray.clear   ();
    PrepXYDataArray.squeeze ();
    int i_max = Data.count() - 1;
    for (int i=0; i<=i_max; i++)
    {
        TPrepXYDataPoint xy_point;
        xy_point.X = Data[i].ShearDeform_mm;
        xy_point.Y = Data[i].ShearPressure_kPa;
        xy_point.Enabled = true ;
        PrepXYDataArray.append (xy_point);
    }
}

void TExperimentData_Universal :: GetFromPrepXYDataArray_Shear ()
{
    int cnt = Data.count();
    QVector <DataPoint_Universal> tmp_data;
    tmp_data.clear ();
    for (int i=0; i<cnt; i++) tmp_data.append (Data[i]);
    Data.clear ();
    Data.squeeze ();
    if (cnt > PrepXYDataArray.count()) cnt = PrepXYDataArray.count();
    for (int i=0; i<cnt; i++)
    {
        if (!PrepXYDataArray[i].Enabled) continue;

        tmp_data[i].ShearDeform_mm    = PrepXYDataArray[i].X;
        tmp_data[i].ShearPressure_kPa = PrepXYDataArray[i].Y;

        DataPoint_Universal tmp_point = tmp_data[i];
        Data.append (tmp_point);
    }
}
#endif /*__DELETED_FRAGMENT__*/

bool TExperimentData_Universal :: DeletePointsWhereEpsylon1LessThanPrevious ()
{
    QProgressDialog *progress_dialog = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых отн. вертикальная деформация меньше чем     ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    int substep = 0;

    bool exit_flag = true;
    do
    {
        exit_flag = true;
        int i_max = Data.count()-1;

        substep ++ ;
/*
        QString progress_bar_label_text = "Обработка данных\nЭтап 1, Шаг " + QString::number (substep);
        progress_dialog->setLabelText (progress_bar_label_text);
        progress_dialog->setValue (0);
        progress_dialog->setMaximum (i_max);
*/
        for (int i=1; i<i_max; i++)
        {
            DataPoint_Universal data_point_prev ;
            DataPoint_Universal data_point_curr ;
            DataPoint_Universal data_point_next ;
            DataPoint_Universal data_point_prev2;
            DataPoint_Universal data_point_next2;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);

            // если текущее значение Epsylon1 меньше чем в предыдущей точке, то
            if (data_point_curr.Epsylon1 < data_point_prev.Epsylon1)
            {
                // если следующая точка ещё меньше, значит это не выброс, а участок разгрузки
                if (data_point_next.Epsylon1 < data_point_curr.Epsylon1) continue;

                // если предыдущая точка меньше чем пред-предыдущая, то это тоже
                // говорит о том, что мы имеем дело не с выбросом, а с участком разгрузки
                if (data_point_prev.Epsylon1 < data_point_prev2.Epsylon1) continue;

                // удаление записи
                if (data_point_next.Epsylon1 < data_point_prev.Epsylon1) Prepare_DeletePointsFromTo (i-1, i-1);
                else                                                     Prepare_DeletePointsFromTo (i  , i  );

                exit_flag = false;
            }

            i_max = Data.count()-1;
/*
            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (i);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                SlotPrepUndoAll ();
//              goto END;
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                return;
            }
*/
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (!exit_flag);

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return true ;
}

#ifdef __DELETED_FRAGMENT__
bool TExperimentData_Universal :: DeletePointsWhereDeformationLessThanPrevious_Shear ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* ----- поиск точек, являющихся выбросами и их удаление. В данном случае - ----- */
    /* ----- поиск точек, в которых деформация среза меньше чем                 ----- */
    /* ----- её значения на предыдущих точках и удаление этих точек             ----- */

#ifdef __DELETED_FRAGMENT__
    /* ----- Проверка на неубывание аргумента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
    progress_dialog->setMaximum (Data.count()-1);
    substep = 0;

    // индекс последней нормальной точки = 0
    int last_normal_idx = 0;

    // Нужен повторный проход
    bool need_new_pass;
    do
    {
        // Нужен повторный проход = FALSE
        need_new_pass = false;
        // индекс последней нормальной точки = 0
//      int last_normal_idx = 0;

        substep ++ ;

        // Цикл по всем точкам
        int i_max = Data.count()-1;
        for (int i=last_normal_idx+1; i<i_max; i++)
        {
            // вспомогательные значения
            DataPoint_Universal data_point_prev ;
            DataPoint_Universal data_point_curr ;
            DataPoint_Universal data_point_next ;
            DataPoint_Universal data_point_prev2;
            DataPoint_Universal data_point_next2;
            DataPoint_Universal data_point_last_normal;

            data_point_prev = Data.at(i-1);
            data_point_curr = Data.at(i  );
            data_point_next = Data.at(i+1);
            if (i<2) data_point_prev2 = data_point_prev;
            else     data_point_prev2 = Data.at(i-2);
            if (i>i_max-2) data_point_next2 = data_point_next;
            else           data_point_next2 = Data.at(i+2);
            data_point_last_normal = Data.at (last_normal_idx);

            double val_curr        = data_point_curr       .ShearDeform_mm;
            double val_last_normal = data_point_last_normal.ShearDeform_mm;

            // если текущее значение Deformation меньше чем в предыдущей нормальной точке, то
            if (val_curr < val_last_normal)
            {
                // Удаление i-ой точки
                Prepare_DeletePointsFromTo (i, i);
                // Нужен повторный проход = TRUE
                need_new_pass = true ;
                // завершение текущего прохода
                break;
            }

            last_normal_idx = i;

        } // Конец цикла по всем точкам

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } while (need_new_pass); // Нужен повторный проход?

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

#endif /*__DELETED_FRAGMENT__*/

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: DeletePointsWithWrongArgument ()
{
    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ArgPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ArgMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ArgDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ArgMaxWrongPointsCount ();

    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    /* Определение наличия выбросов по аргументу данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* аргумента от номера точки. Там, где появляется большое     */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по аргументу - удаляются     */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power             = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
                            a_approx [k] = (double) j;
                            b_approx [k] = PrepXYDataArray[j].X;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                // Построение аппроксимирующего полинома для x по предыдущим
                // polynom_base_points_count точкам
/*
                double a_approx [polynom_base_points_count];
                double b_approx [polynom_base_points_count];

                for (int k=0; k<polynom_base_points_count; k++)
                {
                    int j = i - k - 1;
                    if (j <  0) continue;
                    if (j >= i) continue;
//                  a_approx [k] = (double) j;
//                  b_approx [k] = Data.at(j).ShearDeform_mm;
                    a_approx [k] = (double) j;
                    b_approx [k] = PrepXYDataArray[j].X;
                }
*/
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для x [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 20.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // x [ i ] в пределах границ ?
//              val_real   = Data.at (i).ShearDeform_mm;
                val_real   = PrepXYDataArray[i].X;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для x [ i ]
            val_approx = Polynom ((double) i, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // x [ i ] в пределах границ ?
//          val_real   = Data.at (i).ShearDeform_mm;
            val_real   = PrepXYDataArray[i].X;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
//              if (deviated_points_count > 20)
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // x [ i ] оказался в пределах границ
            {
                // удаление всех точек от начала подозрительного
                // участка до i - 1
//              Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                for (int j=begin_of_trouble_area; j<i; j++) PrepXYDataArray[j].Enabled = false;
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;

                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
bool TExperimentData_Universal :: ApproximatePointsWithWrongValues ()
{
    QProgressDialog *progress_dialog = 0;
    int substep = 0;

    ExperimentDataPrepareConfig.ReadValuesFromAppSettings ();

    const int    SETTINGS_POLYNOM_POWER             = ExperimentDataPrepareConfig.GetShearCombo_ValPolynomPower ();
    const int    SETTINGS_POLYNOM_BASE_POINTS_COUNT = ExperimentDataPrepareConfig.GetShearCombo_ValMinimalPointsForLocalApprox ();
    const double SETTINGS_DEV_COEF                  = ExperimentDataPrepareConfig.GetShearCombo_ValDeviationDetectCoef ();
    const int    SETTINGS_DEV_POINTS_COUNT_NO_WRONG = ExperimentDataPrepareConfig.GetShearCombo_ValMaxWrongPointsCount ();

    /* Определение наличия выбросов по значениям данных           */
    /* Проводится скользящая кусочная аппроксимация зависимости   */
    /* значений данных от аргумента. Там, где появляется большое  */
    /* отклонение точки от аппроксимирующей кривой, возможен      */
    /* выброс. Точки, имеющие выброс по значению заменяются       */
    /* точками с аппроксимированными значениями                   */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Обработка данных\nЭтап 1", "&Отмена", 0, 100, GetParentWidget());
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);
//  progress_dialog->setMaximum (Data.count()-1);
    progress_dialog->setMaximum (PrepXYDataArray.count()-1);
    substep = 0;

    double val_approx = 0.0;
    double val_real   = 0.0;
    double val_allowed_max = 0.0;
    double val_allowed_min = 0.0;

    // число точек данных, используемых при локальной аппроксимации
//  const int polynom_base_points_count = SETTINGS_POLYNOM_BASE_POINTS_COUNT;
//  const int polynom_power = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
//  const int polynom_power = SETTINGS_POLYNOM_POWER;
    double polynom_coef [SETTINGS_POLYNOM_POWER + 1];
    double allowed_approx_deviation = 0.0;
    TMathMethods math_methods;

    // признак того, является ли текущий участок нормальным или подозрительным
    bool it_is_normal_area = true ;
    // счётчик точек, отклонившихся от аппроксимирующей кривой
    int deviated_points_count = 0;
    // индекс точки начала подозрительного участка
    int begin_of_trouble_area = -1;

    // Цикл по всем точкам
//  int i_max = Data.count()-1;
    int i_max = PrepXYDataArray.count()-1;
    int enabled_points_before_i = 0;
    for (int i=0; i<i_max; i++)
    {
        // Текущий участок - нормальный

        if (it_is_normal_area)
        {
            // счётчик отклонившихся точек = 0
            deviated_points_count = 0;

            bool   there_is_enough_data_to_approximate = true ;
            double a_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];
            double b_approx [SETTINGS_POLYNOM_BASE_POINTS_COUNT];

            // проверка того, что аппроксимация возможна и, если да, заполнение
            // массивов точек для проведения аппроксимации
            if (i <= SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
            else
            {
                // подсчёт числа неудалённых точек перед текущей
                enabled_points_before_i = 0;
                for (int j=0; j<i; j++) if (PrepXYDataArray[j].Enabled) enabled_points_before_i ++ ;
                if (enabled_points_before_i < SETTINGS_POLYNOM_BASE_POINTS_COUNT) there_is_enough_data_to_approximate = false;
                else
                {
                    // заполнение массивов точек для аппроксимации
                    int k = SETTINGS_POLYNOM_BASE_POINTS_COUNT - 1;
                    int j = i - 1;
                    while (k >= 0)
                    {
                        if (PrepXYDataArray[j].Enabled)
                        {
//                          a_approx [k] = (double) j;
//                          b_approx [k] = PrepXYDataArray[j].X;
                            a_approx [k] = PrepXYDataArray[j].X;
                            b_approx [k] = PrepXYDataArray[j].Y;
                            k -- ;
                        }
                        j -- ;
                        if (j < 0)
                        {
                            there_is_enough_data_to_approximate = false;
                            break;
                        }
                    }
                }
            }

            if (there_is_enough_data_to_approximate)
            {
                math_methods.PolynomApproximation (SETTINGS_POLYNOM_BASE_POINTS_COUNT, (double *)a_approx, (double *)b_approx,
                                                   SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                // Нахождение границ допустимого значения для y [ i ]
                double delta_x = 0.0;
                for (int k=0; k<SETTINGS_POLYNOM_BASE_POINTS_COUNT; k++)
                {
                    val_approx = Polynom (a_approx[k], SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
//                  val_real   = Data.at (j).ShearDeform_mm;
                    val_real   = b_approx [k];
                    double cur_delta_x = fabs (val_real - val_approx);
                    if (cur_delta_x > delta_x) delta_x = cur_delta_x;
                }
//              delta_x = delta_x * 2.5;
//              delta_x = delta_x * 15.0;
                delta_x = delta_x * SETTINGS_DEV_COEF;
                allowed_approx_deviation = delta_x;
                val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                val_allowed_max = val_approx + allowed_approx_deviation;
                val_allowed_min = val_approx - allowed_approx_deviation;

                // y [ i ] в пределах границ ?
//              val_real   = Data.at(i).ShearPressure_kPa;
                val_real   = PrepXYDataArray[i].Y;
                if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
                {
                    // счётчик отклонившихся точек = 1
                    deviated_points_count = 1;
                    // Индекс начала подозрительного участка = i
                    begin_of_trouble_area = i;
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
                else
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }

            }
            else // i <= polynom_base_points_count
            {
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // Текущий участок - подозрительный

        else
        {
            // Нахождение границ допустимого значения для y [ i ]
            val_approx = Polynom (PrepXYDataArray[i].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
            val_allowed_max = val_approx + allowed_approx_deviation;
            val_allowed_min = val_approx - allowed_approx_deviation;

            // y [ i ] в пределах границ ?
//          val_real   = Data.at(i).ShearPressure_kPa;
            val_real   = PrepXYDataArray[i].Y;
            if ((val_real < val_allowed_min) || (val_real > val_allowed_max))
            {
                // Если слишком много точек подряд отклоняется
                // от аппроксимированных значений, то считаем, что
                // это не выброс, а график действительно имеет такой вид

                // счётчик отклонившихся точек ++
                deviated_points_count ++ ;
                // счётчик отклонившихся точек > max
                if (deviated_points_count > SETTINGS_DEV_POINTS_COUNT_NO_WRONG)
                {
                    // Текущий участок = нормальный
                    it_is_normal_area = true ;
                }
                else
                {
                    // Текущий участок = подозрительный
                    it_is_normal_area = false;
                }
            }
            else // y [ i ] оказался в пределах границ
            {
/*
                // удаление всех точек от начала подозрительного
                // участка до i - 1
                Prepare_DeletePointsFromTo (begin_of_trouble_area, i-1);
                // Пересчёт числа оставшихся точек
//              i_max = Data.count()-1;
                i_max = PrepXYDataArray.count()-1;
*/
                // Аппроксимация значений подозрительного участка
                for (int j=begin_of_trouble_area; j<i; j++)
                {
                    val_approx = Polynom (PrepXYDataArray[j].X, SETTINGS_POLYNOM_POWER, (double *)polynom_coef);
                    PrepXYDataArray[j].Y = val_approx;
                }
                // Текущий участок = нормальный
                it_is_normal_area = true ;
            }

        }

        // end if normal / trouble area

        substep ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (substep);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            return false;
        }

    } // Конец цикла по всем точкам

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    return true ;
}

/*------------------------------------------------------------------*/
/* Удаление начального незначащего уачстка графика (данных,         */
/* относящихся к подводке штока, то есть, не являющихся, на         */
/* самом деле, данными эксперимента). Отсеиваются интервалы         */
/* от первого и далее пока не появится интервал, на котором         */
/* изменение по Y будет заметно больше 0.                           */
bool TExperimentData_Universal :: DeleteFirstNonActualIntervals ()
{   /*
VAR: */
    bool   result = true ;
    int intervals_count = 0;
    int last_idx = 0;
    double dev_limit = DeviationLimit;
    const int POLYNOM_POWER = ExperimentDataPrepareConfig.GetCommon_PolynomPower ();
    double polynom_coef [POLYNOM_POWER + 1];
    TMathMethods math_methods;
    bool etap2_break_error = false;
BEGIN:
    intervals_count = ApproxIntervals.count();
    last_idx        = PrepXYDataArray.count() - 1;

    Q_UNUSED (last_idx    );
    Q_UNUSED (polynom_coef);

    {
        int first_signed_point = 0;

        // расчёт диапазона значений координат исходного графика
        double x_min = PrepXYDataArray[0].X;
        double x_max = PrepXYDataArray[0].X;
        double y_min = PrepXYDataArray[0].Y;
        double y_max = PrepXYDataArray[0].Y;
        double diapazon_x = 0.0;
        double diapazon_y = 0.0;
        for (int i=0; i<PrepXYDataArray.count(); i++)
        {
            double x = PrepXYDataArray[i].X;
            double y = PrepXYDataArray[i].Y;
            if (x < x_min) x_min = x;
            if (x > x_max) x_max = x;
            if (y < y_min) y_min = y;
            if (y > y_max) y_max = y;
        }
        diapazon_x = x_max - x_min;
        diapazon_y = y_max - y_min;
        if (diapazon_x < 1.0e-5) etap2_break_error = true;
        if (diapazon_y < 1.0e-5) etap2_break_error = true;

        if (!etap2_break_error)
        {
            double xy_coef;
            xy_coef = diapazon_y / diapazon_x;

            // проход по интервалам, начиная с первого, и поиск первого,
            // диапазон ординат на котором превысит 0.05 диапазона ординат
            // всего графика. Такой интервал и будет 1-ым значащим интервалом
//          qDebug () << "intervals_count=" << intervals_count << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();
            for (int i=0; i<intervals_count; i++)
            {
                if (ApproxIntervals.at(i).deleted) continue;

                int interval_begin_idx = ApproxIntervals[i].begin;
                int interval_end_idx   = ApproxIntervals[i].end  ;

//              qDebug () << "i=" << i << ", interval indexes: " << interval_begin_idx << "..." << interval_end_idx << ", PrepXYDataArray.count()=" << PrepXYDataArray.count();

                if (interval_begin_idx <  0                      ) continue;
                if (interval_begin_idx >= PrepXYDataArray.count()) continue;
                if (interval_end_idx   <  0                      ) continue;
                if (interval_end_idx   >= PrepXYDataArray.count()) continue;

                double x_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).X;
                double x_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).X;
                double y_begin_point_of_interval = PrepXYDataArray.at(interval_begin_idx).Y_approx;
                double y_end_point_of_interval   = PrepXYDataArray.at(interval_end_idx  ).Y_approx;
                double delta_x = x_end_point_of_interval - x_begin_point_of_interval;
                double delta_y = y_end_point_of_interval - y_begin_point_of_interval;
//              double delta_y = y_end_point_of_interval - y_min;                        // вместо dy интервала анализируем абсолютную высоту на его конце
//              if (delta_y > diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF)
                Q_UNUSED (delta_x);
//              Q_UNUSED (delta_y);
                Q_UNUSED (xy_coef);
//              double minimal_delta_y = diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF;
                double minimal_delta_y = diapazon_y * ExperimentDataPrepareConfig.GetPrs3Combo_SignedInterval_DiapazonRatio ();
                if (minimal_delta_y < dev_limit) minimal_delta_y = dev_limit;
                if (delta_y > minimal_delta_y)
                {
//                  if ((delta_y / delta_x) < (xy_coef * 0.1))
                    {
                        first_signed_point = ApproxIntervals[i].begin;
                        break;
                    }
                }
            }

//          qDebug () << "after cycle";

            // удаление интервалов, которые оказались незначащами
/*          if (first_signed_point > 0) IntervalPrepare_Delete (0, first_signed_point); */
            if (first_signed_point > 0) Prepare_DeletePointsTo (first_signed_point);
        }

    } // конец шага 5 - удаления начального незначащего уачстка графика

    goto END;
END:
    return result;
}
/*------------------------------------------------------------------*/






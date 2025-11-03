#include <QtCore>
#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QXmlStreamReader>
#include "import_triaxialcompression_csv_readsaveparams.h"
#include "physicalunits.h"


ReadSaveParams :: ReadSaveParams ()
{

}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*         Считывание настроек отчёта из файла формата XML          */
/*------------------------------------------------------------------*/
bool ReadSaveParams :: Read (QVector <TDataImportParams> &Params)
{
    PhysicalUnits phys_units;

    QString tmp = QApplication :: applicationDirPath ();

    // первоначальная очистка списка наборов параметров
    Params.clear ();

    // создаётся пустая структура для одного набора параметров
    TDataImportParams curr_params;

    // Проверка имени для файла из которого будут считываться параметры импорта
    if ((XMLFileName == "") || (XMLFileName == 0) || (XMLFileName == QString())) return false;

    // Открытие
    QFile file (XMLFileName);
    bool  tmp_result;

    /* открытие читаемого XML-файла */
    tmp_result = file.open (QFile::ReadOnly | QFile::Text);

    if (!tmp_result)
    {
        QMessageBox::warning (0,
                              "Ошибка файла",
                              QString ("Не удалось открыть файл\n") + XMLFileName,
                              QMessageBox::Ok);
        return false;
    }

    /* Создаётся объект, с помощью которого осуществляется чтение из файла */
    QXmlStreamReader xmlReader;
    xmlReader.setDevice (&file);
    xmlReader.readNext ();   // Переход к первому элементу в файле

    /* Цикл до тех пор, пока не будет достигнут конец документа */
    while (!xmlReader.atEnd ())
    {
        /* Проверка, является ли данный элемент началом тега */
        if (xmlReader.isStartElement ())
        {
            bool already_found = true;

            // Считывается тег первого элемента
            if (xmlReader.name () == "ImportParams")
            {
            }

            // Считывается тег, означающий начало нового набора параметров
            else if (xmlReader.name () == "ParamSet")
            {
                // инициализируем набор данных
                curr_params.Clear ();

                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name") {curr_params.Name = attr.value().toString ();}
                }
            }

            // Считывается тег с параметрами импорта номера точки
            else if (xmlReader.name () == "PointNo")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта времени
            else if (xmlReader.name () == "Time")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Time", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта высоты образца
            else if (xmlReader.name () == "SampleHeight")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта диаметра образца
            else if (xmlReader.name () == "SampleDiameter")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта девиатора
            else if (xmlReader.name () == "Deviator")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта вертикальной деформации
            else if (xmlReader.name () == "VerticalDeformation")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта давления в камере
            else if (xmlReader.name () == "CellPress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёма жидкости, подаваемой в камеру
            else if (xmlReader.name () == "CellVolume")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта порового давления
            else if (xmlReader.name () == "PorePress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёма жидкости, подаваемой в образец
            else if (xmlReader.name () == "PoreVolume")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта вертикального давления
            else if (xmlReader.name () == "VerticalPress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта относительной вертикальной деформации
            else if (xmlReader.name () == "RelVerticalDeform")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёмной деформации
            else if (xmlReader.name () == "VolumeDeformation")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта относительной объёмной деформации
            else if (xmlReader.name () == "RelVerticalDeform")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }

        } // end if isStartElement

        /* Проверка, является ли данный элемент концом тега */
        else if (xmlReader.isEndElement ())
        {
            // Считывается тег, означающий окончание текущего набора параметров
            if (xmlReader.name () == "ParamSet")
            {
                // добавляем считанный набор параметров в список
                Params.append (curr_params);

                // на всякий случай сбрасываем текущий набор данных
                curr_params.Clear ();
            }

        }

        xmlReader.readNext (); // Переход к следующему элементу XML-файла
    }

    file.close (); // Закрытие файла

    return true;
}
/*------------------------------------------------------------------*/
/*           Сохранение настроек отчёта в файл формата XML          */
/*------------------------------------------------------------------*/
bool ReadSaveParams :: Save (QVector <TDataImportParams> &Params)
{
    PhysicalUnits phys_units;

    // создаётся пустая структура для одного набора параметров
    TDataImportParams curr_params;

    // Проверка имени для файла из которого будут считываться параметры импорта
    if ((XMLFileName == "") || (XMLFileName == 0) || (XMLFileName == QString())) return false;

    // Открытие
    QFile file (XMLFileName);
    file.open (QIODevice::WriteOnly);

    /* Создаем объект, с помощью которого осуществляется запись в файл XML */
    QXmlStreamWriter xmlWriter   (&file);
    xmlWriter.setAutoFormatting  (true);  // Устанавливается автоформатирование текста
    xmlWriter.writeStartDocument ();      // Запускается запись в документ
    xmlWriter.writeStartElement  ("ImportParams");   // Записывается первый элемент с его именем

    // Проход по всем наборам параметров и запись их значений в файл
    for (int i=0; i<Params.count(); i++)
    {
        xmlWriter.writeStartElement ("ParamSet");  // Записывается тег с именем набора параметров
        xmlWriter.writeAttribute    ("name" , Params[i].Name);

        // Записывается тег с параметрами импорта номера точки
        xmlWriter.writeStartElement ("PointNo");
        xmlWriter.writeAttribute    ("use"   , (Params[i].PointNo.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].PointNo.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", Params[i].PointNo.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта времени
        xmlWriter.writeStartElement ("Time");
        xmlWriter.writeAttribute    ("use"   , (Params[i].Time.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].Time.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Time", Params[i].Time.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта высоты образца
        xmlWriter.writeStartElement ("SampleHeight");
        xmlWriter.writeAttribute    ("use"   , (Params[i].SampleHeight.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].SampleHeight.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", Params[i].SampleHeight.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта диаметра образца
        xmlWriter.writeStartElement ("SampleDiameter");
        xmlWriter.writeAttribute    ("use"   , (Params[i].SampleDiameter.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].SampleDiameter.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", Params[i].SampleDiameter.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта девиатора
        xmlWriter.writeStartElement ("Deviator");
        xmlWriter.writeAttribute    ("use"   , (Params[i].Deviator.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].Deviator.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", Params[i].Deviator.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта вертикальной деформации
        xmlWriter.writeStartElement ("VerticalDeformation");
        xmlWriter.writeAttribute    ("use"   , (Params[i].VerticalDeformation.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].VerticalDeformation.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", Params[i].VerticalDeformation.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта давления в камере
        xmlWriter.writeStartElement ("CellPress");
        xmlWriter.writeAttribute    ("use"   , (Params[i].CellPress.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].CellPress.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", Params[i].CellPress.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта объёма жидкости, подаваемой в камеру
        xmlWriter.writeStartElement ("CellVolume");
        xmlWriter.writeAttribute    ("use"   , (Params[i].CellVolume.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].CellVolume.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", Params[i].CellVolume.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта порового давления
        xmlWriter.writeStartElement ("PorePress");
        xmlWriter.writeAttribute    ("use"   , (Params[i].PorePress.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].PorePress.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", Params[i].PorePress.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта объёма жидкости, подаваемой в образец
        xmlWriter.writeStartElement ("PoreVolume");
        xmlWriter.writeAttribute    ("use"   , (Params[i].PoreVolume.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].PoreVolume.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", Params[i].PoreVolume.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта вертикального давления
        xmlWriter.writeStartElement ("VerticalPress");
        xmlWriter.writeAttribute    ("use"   , (Params[i].VerticalPress.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].VerticalPress.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", Params[i].VerticalPress.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта относительной вертикальной деформации
        xmlWriter.writeStartElement ("RelVerticalDeform");
        xmlWriter.writeAttribute    ("use"   , (Params[i].RelVerticalDeform.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].RelVerticalDeform.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", Params[i].RelVerticalDeform.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта объёмной деформации
        xmlWriter.writeStartElement ("VolumeDeformation");
        xmlWriter.writeAttribute    ("use"   , (Params[i].VolumeDeformation.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].VolumeDeformation.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", Params[i].VolumeDeformation.UnitsIdx));
        xmlWriter.writeEndElement   ();

        // Записывается тег с параметрами импорта относительной объёмной деформации
        xmlWriter.writeStartElement ("RelVerticalDeform");
        xmlWriter.writeAttribute    ("use"   , (Params[i].RelVerticalDeform.Use) ? "true" : "false");
        xmlWriter.writeAttribute    ("column", QString::number (Params[i].RelVerticalDeform.Column));
        xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", Params[i].RelVerticalDeform.UnitsIdx));
        xmlWriter.writeEndElement   ();


        xmlWriter.writeEndElement   ();            // Тег с именем набора параметров закрывается
    }

    /* Закрывается тег первого элемента */
    xmlWriter.writeEndElement ();
    /* Завершается запись в алемент */
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл
}
/*------------------------------------------------------------------*/
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
/*         Считывание настроек отчёта из файла формата XML          */
/*------------------------------------------------------------------*/
bool ReadSaveParams :: ReadParamsProfile (TDataImportParams &ParamsProfile)
{
    PhysicalUnits phys_units;

    QString tmp = QApplication :: applicationDirPath ();

    // первоначальная очистка списка наборов параметров
    ParamsProfile.Clear ();

    // создаётся пустая структура для одного набора параметров
    TDataImportParams curr_params;

    // Проверка имени для файла из которого будут считываться параметры импорта
    if ((XMLFileName == "") || (XMLFileName == 0) || (XMLFileName == QString())) return false;

    // Открытие
    QFile file (XMLFileName);
    bool  tmp_result;

    /* открытие читаемого XML-файла */
    tmp_result = file.open (QFile::ReadOnly | QFile::Text);

    if (!tmp_result)
    {
        QMessageBox::warning (0,
                              "Ошибка файла",
                              QString ("Не удалось открыть файл\n") + XMLFileName,
                              QMessageBox::Ok);
        return false;
    }

    /* Создаётся объект, с помощью которого осуществляется чтение из файла */
    QXmlStreamReader xmlReader;
    xmlReader.setDevice (&file);
    xmlReader.readNext ();   // Переход к первому элементу в файле

    /* Цикл до тех пор, пока не будет достигнут конец документа */
    while (!xmlReader.atEnd ())
    {
        /* Проверка, является ли данный элемент началом тега */
        if (xmlReader.isStartElement ())
        {
            bool already_found = true;

            // Считывается тег первого элемента
            if (xmlReader.name () == "ImportParams")
            {
            }

            // Считывается тег, означающий начало нового набора параметров
            else if (xmlReader.name () == "ParamSet")
            {
                // инициализируем набор данных
                curr_params.Clear ();

                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name") {curr_params.Name = attr.value().toString ();}
                }
            }

            // Считывается тег с параметрами импорта номера точки
            else if (xmlReader.name () == "PointNo")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PointNo.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PointNo.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PointNo.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта времени
            else if (xmlReader.name () == "Time")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.Time.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.Time.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.Time.UnitsIdx =  phys_units.FindIdxByName ("Time", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта высоты образца
            else if (xmlReader.name () == "SampleHeight")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.SampleHeight.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.SampleHeight.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.SampleHeight.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта диаметра образца
            else if (xmlReader.name () == "SampleDiameter")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.SampleDiameter.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.SampleDiameter.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.SampleDiameter.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта девиатора
            else if (xmlReader.name () == "Deviator")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.Deviator.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.Deviator.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.Deviator.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта вертикальной деформации
            else if (xmlReader.name () == "VerticalDeformation")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.VerticalDeformation.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.VerticalDeformation.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.VerticalDeformation.UnitsIdx =  phys_units.FindIdxByName ("Size", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта давления в камере
            else if (xmlReader.name () == "CellPress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.CellPress.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.CellPress.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.CellPress.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёма жидкости, подаваемой в камеру
            else if (xmlReader.name () == "CellVolume")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.CellVolume.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.CellVolume.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.CellVolume.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта порового давления
            else if (xmlReader.name () == "PorePress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PorePress.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PorePress.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PorePress.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёма жидкости, подаваемой в образец
            else if (xmlReader.name () == "PoreVolume")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.PoreVolume.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.PoreVolume.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.PoreVolume.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта вертикального давления
            else if (xmlReader.name () == "VerticalPress")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.VerticalPress.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.VerticalPress.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.VerticalPress.UnitsIdx =  phys_units.FindIdxByName ("Pressure", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта относительной вертикальной деформации
            else if (xmlReader.name () == "RelVerticalDeform")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.RelVerticalDeform.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.RelVerticalDeform.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.RelVerticalDeform.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта объёмной деформации
            else if (xmlReader.name () == "VolumeDeformation")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.VolumeDeformation.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.VolumeDeformation.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.VolumeDeformation.UnitsIdx =  phys_units.FindIdxByName ("Volume", attr.value().toString ());}
                }
            }
            // Считывается тег с параметрами импорта относительной объёмной деформации
            else if (xmlReader.name () == "RelVolumeDeform")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.RelVolumeDeform.Use      = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "column") {curr_params.RelVolumeDeform.Column   =  attr.value().toInt    ()           ;}
                    if (attr.name().toString() == "units" ) {curr_params.RelVolumeDeform.UnitsIdx =  phys_units.FindIdxByName ("", attr.value().toString ());}
                }
            }


            // Считывается тег с параметрами разделителя символов
            else if (xmlReader.name () == "Delimiter")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    QString delimiter_string = "";
                    if (attr.name().toString() == "symbol")
                    {
                        delimiter_string = attr.value().toString ();
                        if      (delimiter_string == "tab"      ) curr_params.Delimiter = TDataImportParams::delimTAB      ;
                        else if (delimiter_string == "semicolon") curr_params.Delimiter = TDataImportParams::delimSEMICOLON;
                        else                                      curr_params.Delimiter = TDataImportParams::delimTAB      ;
                    }
                }
            }

            // Считывается тег с параметрами символа десятчной точки
            else if (xmlReader.name () == "DecimalPoint")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    QString decpoint_string = "";
                    if (attr.name().toString() == "symbol")
                    {
                        decpoint_string = attr.value().toString ();
                        if      (decpoint_string == "tab"      ) curr_params.DecimalPoint = TDataImportParams::decpointCOMMA;
                        else if (decpoint_string == "semicolon") curr_params.DecimalPoint = TDataImportParams::decpointPOINT;
                        else                                     curr_params.DecimalPoint = TDataImportParams::decpointCOMMA;
                    }
                }
            }

            // Считывается тег с параметрами номера строки, с которой начинается импорт
            else if (xmlReader.name () == "UseLineFrom")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    QString usefrom_string = "";
                    if (attr.name().toString() == "type")
                    {
                        usefrom_string = attr.value().toString ();
                        if      (usefrom_string == "bof"   ) curr_params.UseLineFromType = TDataImportParams::usefromBOF   ;
                        else if (usefrom_string == "lineno") curr_params.UseLineFromType = TDataImportParams::usefromLINENO;
                        else                                 curr_params.UseLineFromType = TDataImportParams::usefromBOF   ;
                    }
                    if (attr.name().toString() == "line") {curr_params.UseLineFromIndex = attr.value().toInt ();}
                }
            }

            // Считывается тег с параметрами номера строки, на которой заканчивается импорт
            else if (xmlReader.name () == "UseLineTo")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    QString useto_string = "";
                    if (attr.name().toString() == "type")
                    {
                        useto_string = attr.value().toString ();
                        if      (useto_string == "eof"   ) curr_params.UseLineToType = TDataImportParams::usetoEOF   ;
                        else if (useto_string == "lineno") curr_params.UseLineToType = TDataImportParams::usetoLINENO;
                        else                               curr_params.UseLineToType = TDataImportParams::usetoEOF   ;
                    }
                    if (attr.name().toString() == "line") {curr_params.UseLineToIndex = attr.value().toInt ();}
                }
            }

            // Считывается тег с параметрами фильтрации строк при импорте
            else if (xmlReader.name () == "UseLineWithFiltr")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "use"   ) {curr_params.UseLineWithFiltrFlag   = (attr.value().toString () == "true");}
                    if (attr.name().toString() == "text"  ) {curr_params.UseLineWithFiltrText   =  attr.value().toString ();}
                    if (attr.name().toString() == "column") {curr_params.UseLineWithFiltrColumn =  attr.value().toInt    ();}
                }
            }

        } // end if isStartElement

        /* Проверка, является ли данный элемент концом тега */
        else if (xmlReader.isEndElement ())
        {
            // Считывается тег, означающий окончание текущего набора параметров
            if (xmlReader.name () == "ParamSet")
            {
                // добавляем считанный набор параметров в список
                ParamsProfile = curr_params;

                // на всякий случай сбрасываем текущий набор данных
                curr_params.Clear ();
            }

        }

        xmlReader.readNext (); // Переход к следующему элементу XML-файла
    }

    file.close (); // Закрытие файла

    return true;
}
/*------------------------------------------------------------------*/
/*           Сохранение настроек отчёта в файл формата XML          */
/*------------------------------------------------------------------*/
bool ReadSaveParams :: SaveParamsProfile (TDataImportParams &ParamsProfile)
{
    PhysicalUnits phys_units;

    // создаётся пустая структура для одного набора параметров
//  TDataImportParams curr_params;

    // Проверка имени для файла из которого будут считываться параметры импорта
    if ((XMLFileName == "") || (XMLFileName == 0) || (XMLFileName == QString())) return false;

    // Открытие
    QFile file (XMLFileName);
    file.open (QIODevice::WriteOnly);

    /* Создаем объект, с помощью которого осуществляется запись в файл XML */
    QXmlStreamWriter xmlWriter   (&file);
    xmlWriter.setAutoFormatting  (true);  // Устанавливается автоформатирование текста
    xmlWriter.writeStartDocument ();      // Запускается запись в документ
    xmlWriter.writeStartElement  ("ImportParams");   // Записывается первый элемент с его именем

    // Проход по всему набору параметров и запись их значений в файл

    xmlWriter.writeStartElement ("ParamSet");  // Записывается тег с именем набора параметров
    xmlWriter.writeAttribute    ("name" , ParamsProfile.Name);

    // Записывается тег с параметрами импорта номера точки
    xmlWriter.writeStartElement ("PointNo");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.PointNo.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.PointNo.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", ParamsProfile.PointNo.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта времени
    xmlWriter.writeStartElement ("Time");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.Time.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.Time.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Time", ParamsProfile.Time.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта высоты образца
    xmlWriter.writeStartElement ("SampleHeight");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.SampleHeight.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.SampleHeight.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", ParamsProfile.SampleHeight.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта диаметра образца
    xmlWriter.writeStartElement ("SampleDiameter");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.SampleDiameter.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.SampleDiameter.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", ParamsProfile.SampleDiameter.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта девиатора
    xmlWriter.writeStartElement ("Deviator");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.Deviator.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.Deviator.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", ParamsProfile.Deviator.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта вертикальной деформации
    xmlWriter.writeStartElement ("VerticalDeformation");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.VerticalDeformation.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.VerticalDeformation.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Size", ParamsProfile.VerticalDeformation.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта давления в камере
    xmlWriter.writeStartElement ("CellPress");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.CellPress.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.CellPress.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", ParamsProfile.CellPress.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта объёма жидкости, подаваемой в камеру
    xmlWriter.writeStartElement ("CellVolume");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.CellVolume.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.CellVolume.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", ParamsProfile.CellVolume.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта порового давления
    xmlWriter.writeStartElement ("PorePress");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.PorePress.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.PorePress.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", ParamsProfile.PorePress.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта объёма жидкости, подаваемой в образец
    xmlWriter.writeStartElement ("PoreVolume");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.PoreVolume.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.PoreVolume.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", ParamsProfile.PoreVolume.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта вертикального давления
    xmlWriter.writeStartElement ("VerticalPress");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.VerticalPress.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.VerticalPress.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Pressure", ParamsProfile.VerticalPress.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта относительной вертикальной деформации
    xmlWriter.writeStartElement ("RelVerticalDeform");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.RelVerticalDeform.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.RelVerticalDeform.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", ParamsProfile.RelVerticalDeform.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта объёмной деформации
    xmlWriter.writeStartElement ("VolumeDeformation");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.VolumeDeformation.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.VolumeDeformation.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("Volume", ParamsProfile.VolumeDeformation.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами импорта относительной объёмной деформации
    xmlWriter.writeStartElement ("RelVolumeDeform");
    xmlWriter.writeAttribute    ("use"   , (ParamsProfile.RelVolumeDeform.Use) ? "true" : "false");
    xmlWriter.writeAttribute    ("column", QString::number (ParamsProfile.RelVolumeDeform.Column));
    xmlWriter.writeAttribute    ("units" , phys_units.GetNameByIdx ("", ParamsProfile.RelVolumeDeform.UnitsIdx));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами разделителя символов
    xmlWriter.writeStartElement ("Delimiter");
    QString delimiter_string = "";
    if      (ParamsProfile.Delimiter == TDataImportParams::delimTAB      ) delimiter_string = "tab";
    else if (ParamsProfile.Delimiter == TDataImportParams::delimSEMICOLON) delimiter_string = "semicolon";
    else                                                                   delimiter_string = "tab";
    xmlWriter.writeAttribute    ("symbol", delimiter_string);
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами символа десятчной точки
    xmlWriter.writeStartElement ("DecimalPoint");
    QString decpoint_string = "";
    if      (ParamsProfile.DecimalPoint == TDataImportParams::decpointCOMMA) decpoint_string = "comma";
    else if (ParamsProfile.DecimalPoint == TDataImportParams::decpointPOINT) decpoint_string = "point";
    else                                                                     decpoint_string = "comma";
    xmlWriter.writeAttribute    ("symbol", decpoint_string);
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами номера строки, с которой начинается импорт
    xmlWriter.writeStartElement ("UseLineFrom");
    QString usefrom_string = "bof";
    if      (ParamsProfile.UseLineFromType == TDataImportParams::usefromBOF   ) usefrom_string = "bof";
    else if (ParamsProfile.UseLineFromType == TDataImportParams::usefromLINENO) usefrom_string = "lineno";
    else                                                                        usefrom_string = "bof";
    xmlWriter.writeAttribute    ("type", usefrom_string);
    if (usefrom_string == "lineno") xmlWriter.writeAttribute ("line", QString::number (ParamsProfile.UseLineFromIndex));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами номера строки, на которой заканчивается импорт
    xmlWriter.writeStartElement ("UseLineTo");
    QString useto_string = "eof";
    if      (ParamsProfile.UseLineToType == TDataImportParams::usetoEOF   ) useto_string = "eof";
    else if (ParamsProfile.UseLineToType == TDataImportParams::usetoLINENO) useto_string = "lineno";
    else                                                                    useto_string = "eof";
    xmlWriter.writeAttribute    ("type", useto_string);
    if (useto_string == "lineno") xmlWriter.writeAttribute ("line", QString::number (ParamsProfile.UseLineToIndex));
    xmlWriter.writeEndElement   ();

    // Записывается тег с параметрами фильтрации строк при импорте
    xmlWriter.writeStartElement ("UseLineWithFiltr");
    xmlWriter.writeAttribute    ("use", (ParamsProfile.UseLineWithFiltrFlag) ? "true" : "false");
    if (ParamsProfile.UseLineWithFiltrFlag) xmlWriter.writeAttribute ("text"  , ParamsProfile.UseLineWithFiltrText);
    if (ParamsProfile.UseLineWithFiltrFlag) xmlWriter.writeAttribute ("column", QString::number(ParamsProfile.UseLineWithFiltrColumn));
    xmlWriter.writeEndElement   ();


    xmlWriter.writeEndElement   ();            // Тег с именем набора параметров закрывается


    /* Закрывается тег первого элемента */
    xmlWriter.writeEndElement ();
    /* Завершается запись в алемент */
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл
}


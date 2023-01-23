/** *****************************************************************
 ** @file    report.cpp
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 17.02.2022
 ** @brief   LigaProc
 ** @details implementation of reports make
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "report.h"
#include <QProgressDialog>

#define BEGIN goto _BEGIN_LABEL; _BEGIN_LABEL

static const double HEIGHT_LINE_1 = 4.0;
static const double HEIGHT_LINE_2 = 6.0;
static const double HEIGHT_LINE_3 = 8.0;
static const double LINE_INTERVAL_1 = 0.5;
static const double LINE_INTERVAL_2 = 2.0;
static const double LINE_INTERVAL_3 = 1.5;
static const int MAX_EXPERIMENTS_COUNT = 6;

static void scale (double scale_x, double scale_y,
                   double   x_a, double   x_b, double   y_a, double   y_b, double   height, double   width,
                   double &sx_a, double &sx_b, double &sy_a, double &sy_b, double &sheight, double &swidth);

static bool paint_report          (QPrinter *pPrinter, TReportParams_OLD ReportParams,  bool Method1, bool Method2);
static bool paint_report_ms_word  (QString FileName  , TReportParams_OLD ReportParams,  bool Method1, bool Method2);
static bool paint_report_ms_excel (QString FileName  , TReportParams_OLD ReportParams,  bool Method1, bool Method2);


static bool compare_two_experiments_by_sigma3 (const TReportExperimentData_Prs3  &exp1, const TReportExperimentData_Prs3  &exp2);
static bool compare_two_experiments_by_sigma  (const TReportExperimentData_Shear &exp1, const TReportExperimentData_Shear &exp2);

//static bool paint_report_blank (QPrinter *pPrinter, TReportParamsCommon ReportParams);

static QString ValueTextWithFormat    (double Value, QString CurrUnitName, TReportValueFormat Format, bool ShowUnit = true );
static QString ValueToStrWithFormat   (double Value, int Precision);
static QString ValueTextWithoutFormat (double Value, QString CurrUnitName);
static QString UnitNameWithFormat     (              QString CurrUnitName, TReportValueFormat Format);
static int     PrecisionWithFormat    (              QString CurrUnitName, TReportValueFormat Format);
static double  ValueWithFormat        (double Value, QString CurrUnitName, TReportValueFormat Format);


//static QWidget * GetParentWidget () {return 0;} // !!!ATT!!! временно

/*------------------------------------------------------------------*/
/**
 * @brief ReportToFile
 *        формирование отчёта для заданного метода в файл с заданным именем
 * @param FileName
 *        имя файла (формат pdf), куда будет сформирован отчёт
 * @param Method1
 *        признак, строить ли отчёт по результатам обработки методом 1
 * @param Method2
 *        признак, строить ли отчёт по результатам обработки методом 2
 * @return
 *        true - если отчёт сформирован и ошибок не возникло
 *        false - если при формировании отчёта возникли ошибки
 */
bool ReportToFile (TReportParams_OLD ReportParams, QString FileName, bool Method1, bool Method2)
{
    bool result = true;

    // простая предварительная проверка

    if ((!Method1) && (!Method2)) {result = false; return result;}
    if (FileName == "")           {result = false; return result;}

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (ReportParams.FileFormat_Name == QString ("MSWord"))
    {
        result = paint_report_ms_word (FileName, ReportParams, Method1, Method2);
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (ReportParams.FileFormat_Name == QString ("MSExcel"))
    {
        result = paint_report_ms_excel (FileName, ReportParams, Method1, Method2);
        return result;
    }


    // формирование отчёта
/*
    int methods_cnt = 0;
    bool new_page_created = false;
    bool tmp_result;
*/
    QPrinter printer;
//  QPainter painter;
/*
    QPen     pen;
    QFont    font;
    QRect    rect;
    QPixmap *ppixmap;
    QTextDocument text_doc;
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;

    int y_results_top, y_results_bottom;
*/
    QErrorMessage err_msg;


    printer.setOutputFormat   (QPrinter::PdfFormat);
    printer.setPageSize       (QPrinter::A4);
//  printer.setOrientation    (QPrinter::Landscape);
    printer.setPageMargins    (0, 0, 0, 0, QPrinter::Millimeter);
    printer.setOutputFileName (FileName);

//  font.setFamily ("System");
//  font.setFamily ("Arial");
//  font.setFamily ("Times");
//  font.setFamily ("Times New Roman");
//  font.setFamily ("Courier New");
//  font.setFamily ("Microsoft Sans Serif");
//  font.setStretch (QFont::SemiCondensed);
//  font.setLetterSpacing (QFont::PercentageSpacing, 180);
//  if (font.kerning()) font.setKerning (false);
//  else                font.setKerning (true );


    if (!paint_report (&printer, ReportParams,  Method1, Method2))
    {
        result = false;
        return result;
    }

    return result;

}
/*
bool ReportToFile_Cmprs (TReportParamsCommon ReportParams, QString FileName, TReportParamsCmprs CmprsParams)
{
    bool result = true;

    // простая предварительная проверка

    if (FileName == "")           {result = false; return result;}

    // формирование отчёта
    QPrinter printer;
    QErrorMessage err_msg;


    printer.setOutputFormat   (QPrinter::PdfFormat);
    printer.setPageSize       (QPrinter::A4);
//  printer.setOrientation    (QPrinter::Landscape);
    printer.setPageMargins    (0, 0, 0, 0, QPrinter::Millimeter);
    printer.setOutputFileName (FileName);

    if (!paint_report_blank (&printer, ReportParams))
    {
        result = false;
        return result;
    }

    return result;
}
*/
/*------------------------------------------------------------------*/
static void scale (double scale_x, double scale_y,
                   double   x_a, double   x_b, double   y_a, double   y_b, double   height, double   width,
                   double &sx_a, double &sx_b, double &sy_a, double &sy_b, double &sheight, double &swidth)
{
    sx_a = x_a * scale_x; sx_b = x_b * scale_x;  swidth =  width * scale_x;
    sy_a = y_a * scale_y; sy_b = y_b * scale_y; sheight = height * scale_y;
}
/*------------------------------------------------------------------*/
static bool paint_report (QPrinter *pPrinter, TReportParams_OLD ReportParams, bool Method1, bool Method2)
{
    bool result = true;

    // формирование отчёта

    int process_pages_cnt = 0;
    bool new_page_created = false;
    bool tmp_result;

    QPainter painter;
    QPen     pen;
    QFont    font;
    QRect    rect;
    QPixmap *ppixmap;
    QTextDocument text_doc;
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;

    int y_results_top, y_results_bottom;

    QErrorMessage err_msg;

//  font.setFamily ("System");
//  font.setFamily ("Arial");
//  font.setFamily ("Times");
//  font.setFamily ("Times New Roman");
//  font.setFamily ("Courier New");
//  font.setFamily ("Microsoft Sans Serif");
//  font.setStretch (QFont::SemiCondensed);
//  font.setLetterSpacing (QFont::PercentageSpacing, 180);
//  if (font.kerning()) font.setKerning (false);
//  else                font.setKerning (true );


    if (! painter.begin (pPrinter))
    {
        // failed to open file
        qWarning ("failed to open file, is it writable?");
        TDataManager :: ShowErr (QString ("Ошибка!\n") +
                    QString ("Невозможно открыть для записи файл ") + pPrinter->outputFileName());
        result = false;
        return result;
    }

    // установка масштабирования для painter как для листа A4 в миллиметрах
    double scale_x = double (painter.device()->width ()) / 210.0;
    double scale_y = double (painter.device()->height()) / 297.0;
//  painter.scale (scale_x, scale_y);

    font.setFamily ("Arial");
//  font.setFamily ("Times");
//  font.setFamily ("Times New Roman");
//  font.setFamily ("Courier New");
//  font.setFamily ("Microsoft Sans Serif");

//  font.setStretch (QFont::SemiCondensed);
//  font.setLetterSpacing (QFont::PercentageSpacing, 120);
    font.setLetterSpacing (QFont::PercentageSpacing, 115);
//  font.setLetterSpacing (QFont::PercentageSpacing, 105);
    font.setWordSpacing   (3);
    if (font.kerning()) font.setKerning (false);
    else                font.setKerning (true );
//  font.setStyleHint (QFont::TypeWriter);

    font.setPointSize (font.pointSize()+2);
//  font.setPointSize (font.pointSize()+1);

    font.setPointSize (10);

    painter.setFont (font);


    new_page_created = true;

    // проход по всем методам, которые могут быть представлены в отчете
    // всего сейчас в отчёте может быть 5 страниц
    // 1 - fi, c
    // 2 - e50
    // 3 - e
    // 4 - cu
    // 5 - puasson
    // 6 - eur
    // 7 - dilatan
    for (process_pages_cnt = 1; process_pages_cnt <= 7; process_pages_cnt ++)
    {
        //-------------------------------------------------------------
        // подготовительные операции
        //-------------------------------------------------------------

        if (0);

        else if (process_pages_cnt == 1) // проверка, делать ли отчёт для расчёта 1 - fi, c
        {
//          if (!Method1) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_FiC) use_flag = true ;
            }
            else if (Method1) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 2) // проверка, делать ли отчёт для расчёта 2 - e50
        {
//          if (!Method2) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_E50) use_flag = true ;
            }
            else if (Method2 && (ReportParams.E50 >= 0.0)) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 3) // проверка, делать ли отчёт для расчёта 3 - e
        {
//          if (!Method2) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_Etangent) use_flag = true ;
            }
            else if (Method2 && (ReportParams.E50 < 0.0)) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 4) // проверка, делать ли отчёт для расчёта 4 - cu
        {
//          if (!Method1) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_Cu) use_flag = true ;
            }
            else if (Method1 && ReportParams.ShowCu_on_FiC) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 5) // проверка, делать ли отчёт для расчёта 5 - puasson
        {
//          if (!Method1) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_Puasson) use_flag = true ;
            }
//          else if (Method1 && ReportParams.ShowCu_on_FiC) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 6) // проверка, делать ли отчёт для расчёта 6 - eur
        {
//          if (!Method1) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_Eur) use_flag = true ;
            }
//          else if (Method1 && ReportParams.ShowCu_on_FiC) use_flag = true ;
            if (!use_flag) continue;
        }
        else if (process_pages_cnt == 7) // проверка, делать ли отчёт для расчёта 7 - dilatan
        {
//          if (!Method1) continue;
            bool use_flag = false;
            if (ReportParams.PagesByUserChoice)
            {
                if (ReportParams.UserChoiceUsePage_Dilatan) use_flag = true ;
            }
//          else if (Method1 && ReportParams.ShowCu_on_FiC) use_flag = true ;
            if (!use_flag) continue;
        }
        else continue;

        // если требуется, создаётся новая страница в отчёте
//      qDebug () << "Printer Valid: " << pPrinter->isValid () << ", Active: " << pPrinter->Active << ", AllPages: " << pPrinter->AllPages;
        if (!new_page_created) tmp_result = pPrinter->newPage ();
        else                   tmp_result = true;
//      qDebug () << "new page result: " << tmp_result << ", AllPages: " << pPrinter->AllPages;
//      qDebug () << "Printer Valid: " << pPrinter->isValid () << ", Active: " << pPrinter->Active << ", AllPages: " << pPrinter->AllPages;
//      qDebug () << "Printer FileName: " << pPrinter->outputFileName();
        if (!tmp_result)
        {
            qWarning ("failed in flushing page to disk, disk full?");
            TDataManager :: ShowErr (QString ("Ошибка!\nНе удаётся сохранить отчёт на диск"));
            result = false;
            return result;
        }




//      painter.drawText(10, 10, "Test");
/*
        // установка масштабирования для painter как для листа A4 в миллиметрах
        double scale_x = double (painter.device()->width ()) / 210.0;
        double scale_y = double (painter.device()->height()) / 297.0;
        painter.scale (scale_x, scale_y);
*/
        //-------------------------------------------------------------
        // рисование оформления ГОСТ (рамка + штамп)
        //-------------------------------------------------------------

        // рисование рамки
        pen.setColor (Qt::darkBlue);
        pen.setWidth (2);
        painter.setPen (pen);
        x_a = 20; y_a = 5; x_b = 210 - 5; y_b = 297 - 5;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        // рисование штампика
        y_a = y_b - 15;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);


        x_b = x_a + 7;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);


        x_a = x_b;
        x_b = x_a + 10;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        x_a = x_b;
        x_b = x_a + 23;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        x_a = x_b;
        x_b = x_a + 15;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        x_a = x_b;
        x_b = x_a + 10;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        x_a = x_b;
        x_b = x_a + 110;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        painter.drawLine (sx_a, sy_b, sx_b, sy_b);

        pen.setWidth (0);
        painter.setPen (pen);
        x_a = 20;
        y_a = 297 - 5 - 5;
        x_b = x_a + 7 + 10 + 23 + 15 + 10;
        y_b = y_a;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_b);
        y_a = y_a - 5;
        y_b = y_a;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_b);
        x_a = 210 - 5 - 10;
        y_a = 297 - 5 - 8;
        x_b = 210 - 5;
        y_b = y_a;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawLine (sx_a, sy_a, sx_b, sy_b);

//      font.setPixelSize (3);
//      painter.setFont (font);
        x_a = 20;
        y_a = 297 - 5 - 2;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "Изм.");
        x_a = x_a + 8;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "Лист");
        x_a = x_a + 10;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "№ докум.");
        x_a = x_a + 23;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "Подп.");
        x_a = x_a + 15;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "Дата");
        x_a = 210 - 5 - 10;
        y_a = 297 - 5 -8 - 2;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(sx_a, sy_a, "Лист");


        //-------------------------------------------------------------
        // вывод параметров отчёта (одинаковых для всех методов и
        // независящих от результатов обработки) и элементов оформлению
        //-------------------------------------------------------------

        // подготовка
        pen.setColor (Qt::black);
        painter.setPen (pen);

        x_l_right = (210 - 5);                              // координата x (в мм) правого края листа с учётом полей
        x_l_left  = (20);                                   // координата x (в мм) левого  края листа с учётом полей
        x_l_mid   = (x_l_right - x_l_left) / 2 + x_l_left;  // координата x (в мм) середины     листа с учётом полей

        // рисование (вывод) шапки-логотипа
        x_a = 20 + 2; y_a = 5 + 2; // height = 25; width = 210 - 5 - x_a - 2;
        ppixmap = new QPixmap (ReportParams.LogoImagePath);
        height = ppixmap->heightMM ();
        height_min = 20;                if (height < height_min) height = height_min;
        height_max = 35;                if (height > height_max) height = height_max;
        width  = ppixmap->widthMM  ();
        width_min = 20;                 if (width < width_min) width = width_min;
        width_max = 210 - 5 - x_a - 2;  if (width > width_max) width = width_max;
        x_a = x_a + (width_max - width) / 2; // выравнивание логотипа по центру
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawPixmap (sx_a, sy_a, swidth, sheight, (QPixmap (ReportParams.LogoImagePath)));
        delete ppixmap;

        // вывод текста "протокол испытаний № ..."
//      font.setPixelSize (4);
        font.setBold (true);
        painter.setFont (font);
        width = x_l_right - x_l_left;
        x_a = x_l_left + width / 4 + 8; y_a = y_a + height + 2; height = HEIGHT_LINE_1;
        tmp_str = "Протокол испытаний № ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        font.setBold (false);
        painter.setFont (font);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a - 2;
        tmp_str = ReportParams.ProtocolNo;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "Определение параметров консолидации грунтова"
        font.setBold (true);
        painter.setFont (font);
        x_a = x_l_left + 2; y_a = y_a + height + 2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
        tmp_str = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ ТРЁХОСНОГО СЖАТИЯ (ГОСТ12248-2010)";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
        font.setBold (false);
        painter.setFont (font);

//      font.setPixelSize (3);
//      painter.setFont (font);

        // вывод текста "лабораторный № ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + 2; height = HEIGHT_LINE_1;
        tmp_str = "Лабораторный № ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        tmp_str = ReportParams.LaborNo;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
//      painter.drawText(QRect(x_a, y_a, width, height), Qt::AlignLeft, tmp_str);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
/*
                text_doc.setDefaultFont (font);
                text_doc.setHtml(tmp_str);
                painter.save ();
                painter.translate(QPointF(x_a, y_a-height));
                text_doc.drawContents (&painter);
                painter.restore ();
*/

        // вывод текста "заказчик ..."
/*
        x_a = x_a + width + 2 + 2;
//      width = x_l_right - x_l_left;
        width = x_l_right - x_a;
        tmp_str = "Заказчик: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = ReportParams.Zakazchik;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
*/
        if (ReportParams.Zakazchik != "")
        {
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1;
        tmp_str = "Заказчик: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; height = 12; width = x_l_right - x_a - 2;
        tmp_str = ReportParams.Zakazchik;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
        }

        // вывод текста "объект ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1;
        tmp_str = "Объект: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; height = 12; width = x_l_right - x_a - 2;
        tmp_str = ReportParams.ObjectName;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);

        // вывод текста "наименование выработки ..."
        width = x_l_right - x_l_left;
        x_a = 20 + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Наименование выработки: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = ReportParams.SkvazhinaName;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "Глубина отбора ..."
        width = x_l_right - x_l_left;
        x_a = 20 + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Глубина отбора: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        tmp_str = (QString :: number (ReportParams.Deep)).replace (".", ",") + " м";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "ИГЭ ..."
        x_a = x_a + width + 2 + 2;
        width = x_l_right - x_l_left;
        tmp_str = "ИГЭ: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = (ReportParams.IGE) + "";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "наименование грунта ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Наименование грунта: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, width, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        tmp_str = ReportParams.GruntName;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "состояние грунта ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Состояние грунта: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        tmp_str = ReportParams.GruntState;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "схема проведения опыта ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Схема проведения опыта: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
//      x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = ReportParams.ExperimentSchema;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "режим испытаний ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Режим испытаний: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = ReportParams.ExperimentMode;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "диаметр образца ..."
        width = (x_l_right - x_l_left) / 2.0;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        tmp_str = "Диаметр образца: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
        tmp_str = (QString :: number (ReportParams.ObrazecDiameter)).replace (".", ",") + " мм";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "высота образца ..."
//      width = x_l_right - x_l_left;
//      x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
        x_a = x_a + width + 2 + 2;
        width = x_l_right - x_a;
        tmp_str = "Высота образца: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = (QString :: number (ReportParams.ObrazecHeight)).replace (".", ",") + " мм";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "всестороннее давление ..."
        width = x_l_right - x_l_left;
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
//      x_a = x_a + width + 2 + 2;
//      width = x_l_right - x_l_left;
        tmp_str = "Всестороннее давление: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
//      if      (methods_cnt == 1) tmp_str = QString :: number (ReportParams.ConsPressMpa_FiC) + " МПа";
//      else if (methods_cnt == 2) tmp_str = QString :: number (ReportParams.ConsPressMpa_E50) + " МПа";
//      else                       tmp_str = QString ("____")                                  + " МПа";
        if      (process_pages_cnt == 1) tmp_str = ValueTextWithFormat (ReportParams.ConsPressMpa_FiC,  "МПа", ReportParams.Format_PRS3_ConsPressMpa_FiC);
        else if (process_pages_cnt == 2) tmp_str = ValueTextWithFormat (ReportParams.ConsPressMpa_E50,  "МПа", ReportParams.Format_PRS3_ConsPressMpa_E50);
//      else                             tmp_str = QString ("____")                                  + " МПа";
        else                             tmp_str = ValueTextWithFormat (ReportParams.ConsPressMpa_FiC,  "МПа", ReportParams.Format_PRS3_ConsPressMpa_FiC);
        tmp_str = tmp_str.replace (".", ",");
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "Оборудование ..."
        x_a = x_a + width + 2 + 2;
        width = x_l_right - x_l_left;
        tmp_str = "Оборудование: ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        rect = painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
        painter.drawText(rect, Qt::AlignLeft, tmp_str);
        x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_right - x_a;
        tmp_str = ReportParams.EquipmentName;
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод текста "Характеристики грунтова"
//      font.setPixelSize (4);
        font.setBold (true);
        painter.setFont (font);
        x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
        tmp_str = "ХАРАКТЕРИСТИКИ ГРУНТА";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
        font.setBold (false);
        painter.setFont (font);

        // вывод характеристик грунта
//      font.setPixelSize (3);
        font.setFamily ("Arial");
        font.setPointSize (font.pointSize()-1);
        painter.setFont (font);
        pen.setWidth (0);
        painter.setPen (pen);
        x_a = x_l_left + 3;
        x_b = x_a + 15;
        y_a = y_a + height + 2;
        y_b = y_a + 10;
        for (int i = 0; i<10; i++)
        {
            // рисуются рамки для отдельных характеристик грунта
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

            // вывод названий параметров
            if (0)
            {   // 1-ый вариант вывода заголовков, не позволяющий использовать форматированный текст
                tmp_str = ReportParams.GruntParam[i].Name;
                scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                rect = QRect (sx_a+1, sy_a+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                painter.drawText(rect, Qt::AlignCenter, tmp_str);
            }
            else
            {   // 2-ой вариант вывода заголовков, позволяющий использовать html-форматированный текст
                text_doc.setDefaultFont (font);
                text_doc.setHtml(ReportParams.GruntParam[i].Name);
                painter.save ();
                scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                painter.translate(QPointF(sx_a-3, sy_a-3));
                text_doc.drawContents (&painter);
                painter.restore ();
            }

            // вывод значений параметров
            if (ReportParams.GruntParam[i].ValueUse                ) tmp_str = ReportParams.GruntParam[i].Value;
            else                                                     tmp_str = " - ";
            tmp_str = tmp_str.replace (".", ",");
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            painter.drawText(rect, Qt::AlignCenter, tmp_str);

            x_a = x_b + 3;
            x_b = x_a + 15;
        }
        font.setPointSize (font.pointSize() + 1);
        painter.setFont (font);

        // вывод текста "результаты испытаний"
        font.setFamily ("Arial");
//      font.setPixelSize (4);
        font.setBold (true );
        painter.setFont (font);
        x_a = x_l_left + 2; y_a = y_b + LINE_INTERVAL_2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
        tmp_str = "РЕЗУЛЬТАТЫ ИСПЫТАНИЙ";
        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
        font.setBold (false);
        painter.setFont (font);

//      font.setPixelSize (3);
//      painter.setFont (font);

        // запоминаем координату по высоте, после которой будет начинаться область результатов
        y_results_top = y_a + height + 10;


        // вывод подписей внизу отчёта
        // неизвестно заранее, сколько в высоту будут занимать подписи, поэтому сначала находим их размеры, потом отрисовываем
        double podpis_height [4];
        double height_sum = 0;
        height_max = 20;
        width_max  = x_l_right - x_l_mid - 1;
        for (int i=0; i<4; i++)
        {
            if (ReportParams.Podpis[i].Enabled != true) continue;

            tmp_str = ReportParams.Podpis[i].RightPart;
            rect = painter.boundingRect (QRect(1, 1, width_max*scale_x, height_max*scale_y), Qt::AlignLeft | Qt::TextWordWrap, tmp_str);
            podpis_height [i] = rect.height () / scale_y;
            height_sum = height_sum + podpis_height [i] + LINE_INTERVAL_3;
        }
        y_a = 297 - 5 - 15 - height_sum;
        for (int i=0; i<4; i++)
        {
            if (ReportParams.Podpis[i].Enabled != true) continue;

            // вывод левых частей подписей
            x_a = 20 + 2; height = podpis_height [i]; width = x_l_mid - x_l_left - 2;
            tmp_str = ReportParams.Podpis[i].LeftPart + ":";
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

            // вывод правых частей подписей
            x_a = x_l_mid + 1; height = podpis_height [i]; width = x_l_mid - x_l_left - 1;
            tmp_str = ReportParams.Podpis[i].RightPart;
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap, tmp_str);

            y_a = y_a + height + LINE_INTERVAL_3;
        }


        // запоминаем координату по высоте, до которой простирается область результатов
        y_results_bottom = 297 - 5 - 15 - height_sum;


        //-------------------------------------------------------------
        // вывод собственно результатов испытаний
        //-------------------------------------------------------------
        do
        {
        int scale_iteration_count = 0;

        // проверка наличия достоверных окончательных результатов по текущему методу обработки
        // попутно производится запись изображения графика текущего метода в переменную ppixmap
#ifdef __DELETED_FRAGMENT__
//      if      (process_pages_cnt == 1)    // 1 - fi, c
        if      ((process_pages_cnt == 1) || (process_pages_cnt == 4))   // 1 - fi, c, 4 - cu
        {
            ppixmap = &(ReportParams.PlotFiC);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
#endif /*__DELETED_FRAGMENT__*/
        if (0);

        else if (process_pages_cnt == 1)    // 1 - fi
        {
            ppixmap = &(ReportParams.PlotFiC);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else if (process_pages_cnt == 4)    // 4 - cu
        {
            ppixmap = &(ReportParams.PlotCu);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
#ifdef __DELETED_FRAGMENT__
//      else if (process_pages_cnt == 2)
        else if ((process_pages_cnt == 2) || (process_pages_cnt == 3) || (process_pages_cnt == 5))    // 2 - e50, 3 - e, 5 - puasson
        {
            ppixmap = &(ReportParams.PlotE50);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
#endif /*__DELETED_FRAGMENT__*/
        else if (process_pages_cnt == 2)    // 2 - e50
        {
            ppixmap = &(ReportParams.PlotE50);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else if (process_pages_cnt == 3)    // 3 - e
        {
            ppixmap = &(ReportParams.PlotEtangent);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else if (process_pages_cnt == 5)    // 5 - puasson
        {
            ppixmap = &(ReportParams.PlotPuasson);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else if (process_pages_cnt == 6)    // 6 - eur
        {
            ppixmap = &(ReportParams.PlotEur);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else if (process_pages_cnt == 7)    // 7 - dilatan
        {
            ppixmap = &(ReportParams.PlotDilatan_EpsylonV);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
            ppixmap = &(ReportParams.PlotDilatan_Deviator);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }
        }
        else
        {
            break;
        }

        // вывод графика
        x_a = x_l_left + 5;
        y_a = y_results_top;
        width  = ppixmap->widthMM  ();
        height = ppixmap->heightMM ();

        width_min  = 50;
        width_max  = x_l_right - x_l_left - 20;
        height_min = 50;
        height_max = y_results_bottom - y_results_top - 10;
        if (process_pages_cnt == 1)
        {
            double k = 0.55;
            x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
            width_max  = width_max  * k;
            height_max = height_max * k;
        }

        bool flag_w_hi = false;
        bool flag_w_lo = false;
        bool flag_h_hi = false;
        bool flag_h_lo = false;
        double k_scale = width / height;
        scale_iteration_count = 0;
        while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
        {
            // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
            if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
            if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
            if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
            if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
            if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
            scale_iteration_count ++ ;
        }
        if (width  > width_max ) width  = width_max ;
        if (height > height_max) height = height_max;
        if (width  < width_min ) width  = width_min ;
        if (height < height_min) height = height_min;

        scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        painter.drawPixmap (sx_a, sy_a, swidth, sheight, *ppixmap);
        painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

        // для листа отчёта по Fi, C рисуется также второй график - девиатор/напряжение
//      if (process_pages_cnt == 1)
        if ((process_pages_cnt == 1) || (process_pages_cnt == 4))   // 1 - fi, c, 4 - cu
        {
            ppixmap = &(ReportParams.PlotDeviatorEpsylon);
            if (ppixmap == (QPixmap *) 0)
            {
                break;
            }

            // вывод графика
            x_a = x_l_left + 5;
            y_a = y_a + height + 4;
            width  = ppixmap->widthMM  ();
            height = ppixmap->heightMM ();

            width_min  = 50;
            width_max  = x_l_right - x_l_left - 20;
            height_min = 50;
            height_max = y_results_bottom - y_a - 10;
/*
            if (methods_cnt == 1)
            {
                double k = 0.57;
                x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
                width_max  = width_max  * k;
                height_min = height_min * k;
            }
*/
/*
            bool flag_w_hi = false;
            bool flag_w_lo = false;
            bool flag_h_hi = false;
            bool flag_h_lo = false;
            double k_scale = width / height;
            scale_iteration_count = 0;
            while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
            {
                // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
                if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
                if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
                if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
                if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
                if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
                scale_iteration_count ++ ;
            }
*/
            if (width  > width_max ) width  = width_max ;
            if (height > height_max) height = height_max;
            if (width  < width_min ) width  = width_min ;
            if (height < height_min) height = height_min;

            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawPixmap (sx_a, sy_a, swidth, sheight, *ppixmap);
            painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

        }

        // вывод результатов расчёта
//      if      (process_pages_cnt == 1)
        if      ((process_pages_cnt == 1) || (process_pages_cnt == 4))   // 1 - fi, c, 4 - cu
        {
            int used_experiments_count = 0;
/*
            y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
            tmp_str = QString ("Угол внутреннего трения φ, град:   ") + QString::number (ReportParams.Fi);
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignHCenter, tmp_str);

            y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
            tmp_str = QString ("Удельное сцепление c, кПа:   ") + QString::number (ReportParams.C);
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignHCenter, tmp_str);
*/
            // боковая табличка со значениями sigma3 и девиатора слева от графика Кулона-Мора
//          width = 35;
            width = (!ReportParams.ShowPporeFlag) ? 35 : 25;
            height = 5;
            x_a = x_l_left + 5;
            y_a = y_results_top;
            x_b = x_a + width ;
            y_b = y_a + height;

            int tbl1_columns_cnt = (!ReportParams.ShowPporeFlag) ? 2 : 3;

            for (int i = 0; i<tbl1_columns_cnt; i++) // 2 столбца значений (для sigma3 и девиатора), если показывать P поровое - то ещё один
            {
                // рисуются рамки заголовка
                scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//              painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                // вывод надписи заголовка
                text_doc.setDefaultFont (font);
//              if (i == 0) text_doc.setHtml ("<p><b><pre>   &sigma;</pre></b><sub>3</sub>, кПа</p>");
//              else        text_doc.setHtml ("<p><b>&sigma;</b><sub>3</sub><pre>-</pre<p><b>&sigma;</b><sub>3</sub>, кПа</p>");
                QString experiment_data_units = UnitNameWithFormat ("kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b><sub>3</sub>, "               ) + experiment_data_units + QString("</p>"));
                else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;<b>&sigma;</b><sub>1</sub>-<b>&sigma;</b><sub>3</sub>, ") + experiment_data_units + QString("</p>"));
                else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;<b>U</b><sub> </sub>, "                                 ) + experiment_data_units + QString("</p>"));
                else             text_doc.setHtml (QString("<p></p>"));
                painter.save ();
                scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                painter.translate(QPointF(sx_a-3, sy_a-3));
//              QRectF rectf = QRectF (sx_a+1, sy_a/*(sy_a + sy_b)/2+1*/, (sx_b-sx_a-1), (sy_b-sy_a-1)/*((sy_b-sy_a)/2-1)*/);
//              QRectF rectf = QRectF (0.0, 0.0, 10000.0, 1000.0);
//              text_doc.drawContents (&painter, rectf);
                text_doc.drawContents (&painter);
                painter.restore ();

                // для каждого эксперимента (один под другим) выводятся значения параметров в рамках
                // эти данные выводятся в порядке возрастания sigma3
                double tmp_y_a = y_a     + height;
                double tmp_y_b = tmp_y_a + height;
                QList <TReportExperimentData_Prs3> sorted_experiment_data = ReportParams.ExperimentData;
                std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
                used_experiments_count = 0;
//              for (int j=0; (j<ReportParams.ExperimentData.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
                for (int j=0; (j<sorted_experiment_data.count()) && (used_experiments_count<MAX_EXPERIMENTS_COUNT); j++)
                {
                    // если данные эксперимента не используются в расчёте Fi, C, то они пропускаются
//                  if (!ReportParams.ExperimentData[j].UsedInFiC) continue;
                    if (!sorted_experiment_data[j].UsedInFiC) continue;
                    used_experiments_count ++ ;

                    // рисуются рамки значений параметров для каждого эксперимента
                    scale (scale_x, scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                    painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                    painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                    painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//                  painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                    // вывод значений параметров
//                  if (i == 0) tmp_str = QString::number (ReportParams.ExperimentData[j].Sigma3  );
//                  else        tmp_str = QString::number (ReportParams.ExperimentData[j].Deviator);
/*
                    if      (i == 0) tmp_str = QString::number (sorted_experiment_data[j].Sigma3  );
                    else if (i == 1) tmp_str = QString::number (sorted_experiment_data[j].Deviator);
//                  else if (i == 2) tmp_str = QString::number (sorted_experiment_data[j].Ppore   );
                    else if (i == 2) tmp_str = (sorted_experiment_data[j].Ppore > 0.0) ? QString::number (sorted_experiment_data[j].Ppore) : "-";
                    else             tmp_str = "";
*/
                    QString str_sigma3  ;    double val_sigma3  ;    int precision_sigma3  ;
                    QString str_deviator;    double val_deviator;    int precision_deviator;
                    QString str_p_pore  ;    double val_p_pore  ;    int precision_p_pore  ;
                    val_sigma3         = ValueWithFormat     (sorted_experiment_data[j].Sigma3  , "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    val_deviator       = ValueWithFormat     (sorted_experiment_data[j].Deviator, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    val_p_pore         = ValueWithFormat     (sorted_experiment_data[j].Ppore   , "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    precision_sigma3   = PrecisionWithFormat (                                    "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    precision_deviator = PrecisionWithFormat (                                    "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    precision_p_pore   = PrecisionWithFormat (                                    "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    str_sigma3   = QString :: number (val_sigma3  , 'f', precision_sigma3  ).replace (".", ",");
                    str_deviator = QString :: number (val_deviator, 'f', precision_deviator).replace (".", ",");
                    str_p_pore   = QString :: number (val_p_pore  , 'f', precision_p_pore  ).replace (".", ",");
                    if      (i == 0) tmp_str = str_sigma3  ;
                    else if (i == 1) tmp_str = str_deviator;
                    else if (i == 2) tmp_str = (sorted_experiment_data[j].Ppore > 0.0) ? str_p_pore : "-";
                    else             tmp_str = "";

                    scale (scale_x, scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//                  pen.setColor (ReportParams.ExperimentData[j].Color);
                    pen.setColor (sorted_experiment_data[j].Color);
                    painter.setPen (pen);
                    painter.drawText(rect, Qt::AlignCenter, tmp_str);
                    pen.setColor (Qt::black);
                    painter.setPen (pen);
                    tmp_y_a = tmp_y_a + height;
                    tmp_y_b = tmp_y_a + height;
                }
                x_a = x_b;
                x_b = x_a + width;
            }

            // боковая табличка со значениями результатов Fi и С слева от графика Кулона-Мора
//          int tmp_table_lines_before = 1 + (ReportParams.ExperimentData.count() < MAX_EXPERIMENTS_COUNT) ? ReportParams.ExperimentData.count() : MAX_EXPERIMENTS_COUNT;
            int tmp_table_lines_before = 1 + (used_experiments_count              < MAX_EXPERIMENTS_COUNT) ? used_experiments_count              : MAX_EXPERIMENTS_COUNT;
            x_a = x_l_left + 5;
            y_a = y_results_top + height * (tmp_table_lines_before) + 10;
            width = 35;
            height = 5;
            x_b = x_a + width ;
            y_b = y_a + height;

//          if (!ReportParams.ShowCu_on_FiC)
            if ((!ReportParams.ShowCu_on_FiC) && (process_pages_cnt != 4))   // 4 - cu
            {

                for (int i = 0; i<2; i++) // 2 столбца значений (для Fi и C)
                {
                    // рисуются рамки заголовка
                    scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                    painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                    painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                    painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                    // вывод надписи заголовка
                    text_doc.setDefaultFont (font);
//                  if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//                  else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
                    QString str_fi_units = UnitNameWithFormat ("degree", ReportParams.Format_PRS3_Fi);
                    QString str_c_units  = UnitNameWithFormat ("kPa"   , ReportParams.Format_PRS3_C );
                    if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, ") + str_fi_units + QString("</p>" ));
                    else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, ") + str_c_units  + QString(" </p>"));

                    painter.save ();
                    scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.translate(QPointF(sx_a-3, sy_a-3));
                    text_doc.drawContents (&painter);
                    painter.restore ();

                    // рисуются рамки значений параметров
                    scale (scale_x, scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                    painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                    painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                    painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                    // вывод значений результирующих параметров
//                  if (i == 0) tmp_str = QString::number (ReportParams.Fi);
//                  else        tmp_str = QString::number (ReportParams.C );
                    QString str_fi;    double val_fi;    int precision_fi;
                    QString str_c ;    double val_c ;    int precision_c ;
                    val_fi       = ValueWithFormat     (ReportParams.Fi, "degree", ReportParams.Format_PRS3_Fi);
                    val_c        = ValueWithFormat     (ReportParams.C , "kPa"   , ReportParams.Format_PRS3_C );
                    precision_fi = PrecisionWithFormat (                 "degree", ReportParams.Format_PRS3_Fi);
                    precision_c  = PrecisionWithFormat (                 "kPa"   , ReportParams.Format_PRS3_C );
                    str_fi = QString :: number (val_fi, 'f', precision_fi).replace (".", ",");
                    str_c  = QString :: number (val_c , 'f', precision_c ).replace (".", ",");
                    if (i == 0) tmp_str = str_fi;
                    else        tmp_str = str_c ;
                    scale (scale_x, scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                    painter.drawText(rect, Qt::AlignCenter, tmp_str);

                    x_a = x_b;
                    x_b = x_a + width;
                }

            }
            else // ReportParams.ShowCu_on_FiC - режим отчёта по Cu, а не по Fi и C
            {
                for (int i = 0; i<1; i++) // 1 столбец значений (для Cu)
                {
                    // рисуются рамки заголовка
                    scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                    painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                    painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                    painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                    // вывод надписи заголовка
                    text_doc.setDefaultFont (font);
//                  if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//                  else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
                    QString str_cu_units = UnitNameWithFormat ("kPa", ReportParams.Format_PRS3_Cu);
                    text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>Сu   </b>, ") + str_cu_units + QString(" </p>"));
                    painter.save ();
                    scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.translate(QPointF(sx_a-3, sy_a-3));
                    text_doc.drawContents (&painter);
                    painter.restore ();

                    // рисуются рамки значений параметров
                    scale (scale_x, scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                    painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                    painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                    painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                    // вывод значений результирующих параметров
//                  if (i == 0) tmp_str = QString::number (ReportParams.Fi);
//                  else        tmp_str = QString::number (ReportParams.C );
//                  tmp_str = QString::number (ReportParams.Cu);
                    QString str_cu;    double val_cu;    int precision_cu;
                    val_cu       = ValueWithFormat     (ReportParams.Cu, "kPa", ReportParams.Format_PRS3_Cu);
                    precision_cu = PrecisionWithFormat (                 "kPa", ReportParams.Format_PRS3_Cu);
                    str_cu = QString :: number (val_cu, 'f', precision_cu).replace (".", ",");
                    tmp_str = str_cu;
                    scale (scale_x, scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                    rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                    painter.drawText(rect, Qt::AlignCenter, tmp_str);

                    x_a = x_b;
                    x_b = x_a + width;
                }
            }

        }
//      else if (process_pages_cnt == 2)
        else if ((process_pages_cnt == 2) || (process_pages_cnt == 3) || (process_pages_cnt == 5))    // 2 - e50, 3 - e, 5 - puasson
        {
            x_a = x_l_left + 5;
            y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
            width = x_l_right - x_a - 5;
/*
            tmp_str = QString ("Модуль общей деформации E50, МПа:   ") + QString::number (ReportParams.E50);
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignHCenter, tmp_str);
*/
            text_doc.setDefaultFont (font);
//          text_doc.setHtml (QString("<p>Модуль общей деформации <b>E</b><sub>50</sub>, МПа:   ") + QString::number (ReportParams.E50) + "</p>");
//          if (ReportParams.E50 > 0.0) text_doc.setHtml (QString("<p>Модуль общей деформации <b>E</b><sub>50</sub>, МПа:   ") + QString::number ( ReportParams.E50) + "</p>");
//          else                        text_doc.setHtml (QString("<p>Модуль общей деформации <b>E</b>, МПа:   "             ) + QString::number (-ReportParams.E50) + "</p>");

#ifdef __TEMPORARY_DELETED_11_09_2020__
            double  e_e50_report_val = ReportParams.E50;
            int     e_e50_precision = 4;
            QString e_e50_lbl_unit_text = "";
            if (ReportParams.E50 < 0.0)
            {
                e_e50_lbl_title1_text  = "<p>Модуль общей деформации <b>E</b>, ";
                e_e50_report_val = -ReportParams.E50;
            }
            e_e50_lbl_unit_text = UnitNameWithFormat  (                  "МПа", ReportParams.Format_PRS3_E50);
            e_e50_precision     = PrecisionWithFormat (                  "МПа", ReportParams.Format_PRS3_E50);
            e_e50_report_val    = ValueWithFormat     (e_e50_report_val, "МПа", ReportParams.Format_PRS3_E50);
            text_doc.setHtml (e_e50_lbl_title1_text + e_e50_lbl_unit_text + e_e50_lbl_title2_text + QString::number(e_e50_report_val, 'f', e_e50_precision) + e_e50_lbl_title3_text);
#endif /*__TEMPORARY_DELETED_11_09_2020__*/
//          if ((process_pages_cnt == 2) || (process_pages_cnt == 3) || (process_pages_cnt == 2))    // 2 - e50, 3 - e, 5 - puasson
            if ((process_pages_cnt == 2))
            {
                QString e50_lbl_title1_text = "<p>Модуль общей деформации <b>E</b><sub>50</sub>, ";
                QString e50_lbl_title2_text = ":   ";
                QString e50_lbl_title3_text = "</p>";

//              double  e50_report_val = TVoidValueWork::GetValue ();
                double  e50_report_val = fabs (ReportParams.E50);
                int     e50_precision = 4;
                QString e50_lbl_unit_text = "";
                e50_lbl_unit_text = UnitNameWithFormat  (                "МПа", ReportParams.Format_PRS3_E50);
                e50_precision     = PrecisionWithFormat (                "МПа", ReportParams.Format_PRS3_E50);
                e50_report_val    = ValueWithFormat     (e50_report_val, "МПа", ReportParams.Format_PRS3_E50);
                text_doc.setHtml (e50_lbl_title1_text + e50_lbl_unit_text + e50_lbl_title2_text + QString::number(e50_report_val, 'f', e50_precision).replace (".", ",") + e50_lbl_title3_text);
            }
            else if ((process_pages_cnt == 3))
            {
                QString e_lbl_title1_text = "<p>Модуль общей деформации <b>E</b>, ";
                QString e_lbl_title2_text = ":   ";
                QString e_lbl_title3_text = "</p>";

                double  e_report_val = fabs (ReportParams.Etangent);
                int     e_precision = 4;
                QString e_lbl_unit_text = "";
                e_lbl_unit_text = UnitNameWithFormat  (              "МПа", ReportParams.Format_PRS3_E50);
                e_precision     = PrecisionWithFormat (              "МПа", ReportParams.Format_PRS3_E50);
                e_report_val    = ValueWithFormat     (e_report_val, "МПа", ReportParams.Format_PRS3_E50);
                text_doc.setHtml (e_lbl_title1_text + e_lbl_unit_text + e_lbl_title2_text + QString::number(e_report_val, 'f', e_precision).replace (".", ",") + e_lbl_title3_text);
            }

            else if ((process_pages_cnt == 5))
            {
/*
                QString e_lbl_title1_text = "<p>Модуль общей деформации <b>E</b>, ";
                QString e_lbl_title2_text = ":   ";
                QString e_lbl_title3_text = "</p>";

                double  e_report_val = fabs (ReportParams.Etangent);
                int     e_precision = 4;
                QString e_lbl_unit_text = "";
                e_lbl_unit_text = UnitNameWithFormat  (              "МПа", ReportParams.Format_PRS3_E50);
                e_precision     = PrecisionWithFormat (              "МПа", ReportParams.Format_PRS3_E50);
                e_report_val    = ValueWithFormat     (e_report_val, "МПа", ReportParams.Format_PRS3_E50);
                text_doc.setHtml (e_lbl_title1_text + e_lbl_unit_text + e_lbl_title2_text + QString::number(e_report_val, 'f', e_precision) + e_lbl_title3_text);
*/
                QString puasson_lbl_title1_text = "<p>Коэффициент Пуассона <b>ν</b>, ";
                QString puasson_lbl_title2_text = ":   ";
                QString puasson_lbl_title3_text = "</p>";

                double  puasson_report_val = fabs (ReportParams.Puasson);
                int     puasson_precision = 4;
                QString puasson_lbl_unit_text = "";
                puasson_lbl_unit_text = UnitNameWithFormat  (                    "д.е.", ReportParams.Format_PRS3_PUASSON);
                puasson_precision     = PrecisionWithFormat (                    "д.е.", ReportParams.Format_PRS3_PUASSON);
                puasson_report_val    = ValueWithFormat     (puasson_report_val, "д.е.", ReportParams.Format_PRS3_PUASSON);
                text_doc.setHtml (puasson_lbl_title1_text + puasson_lbl_unit_text + puasson_lbl_title2_text + QString::number(puasson_report_val, 'f', puasson_precision).replace (".", ",") + puasson_lbl_title3_text);
            }




            painter.save ();
            scale (scale_x, scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&painter);
            painter.restore ();

        }

        }
        while (false);
        //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

        new_page_created = false;

    }

    painter.end();


    return result;

}
/*------------------------------------------------------------------*/
static bool compare_two_experiments_by_sigma3 (const TReportExperimentData_Prs3  &exp1, const TReportExperimentData_Prs3  &exp2)
{
    if (exp1.Sigma3 <= exp2.Sigma3) return true ;
    else                            return false;
}
/*------------------------------------------------------------------*/
static bool compare_two_experiments_by_sigma  (const TReportExperimentData_Shear &exp1, const TReportExperimentData_Shear &exp2)
{
    if (exp1.Sigma  <= exp2.Sigma ) return true ;
    else                            return false;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*   Формирование отчёта в формате MS Word по шаблону пользователя  */
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#include <QAxObject>
#include <QClipboard>

#include "msoffice_vba.h"

#define wdActiveEndPageNumber                        3 // Возвращает номер страницы, содержащий активный конец указанного выбора или диапазона, считая от начала документа. Любые ручные настройки в нумерации страниц не учитываются (в отличие от wdActiveEndAdjustedPageNumber).
#define wdActiveEndSectionNumber                     2 // Возвращает количество разделе, который содержит активный конец указанного выбора или диапазона.
#define wdAtEndOfRowMarker                          31 // Возвращает True, если указанный выбор или диапазон находится в конце - из - строки отметки в таблице.
#define wdCapsLock                                  21 // Возвращает True, если Caps Lock включен.
#define wdEndOfRangeColumnNumber                    17 // Возвращает номер столбца таблицы , который содержит конец указанного выбора или диапазона.
#define wdEndOfRangeRowNumber                       14 // Возвращает таблицу номер строки , которая содержит конец указанного выбора или диапазона.
#define wdFirstCharacterColumnNumber                 9 // Возвращает позицию символа первого символа в указанном выборе или диапазона. Если выбор или диапазон свернут, количество символов непосредственно справа от диапазона или выделения возвращается ( это то же самое , как номер столбца характер отображаемой в строке состояния после " Col ").
#define wdFirstCharacterLineNumber                  10 // Возвращает позицию символа первого символа в указанном выборе или диапазона. Если выбор или диапазон свернут, количество символов непосредственно справа от диапазона или выделения возвращается ( это то же самое , как число символов строки отображается в строке состояния после " Ln ").
#define wdFrameIsSelected                           11 // Возвращает True , если выбор или диапазон весь кадр или текстовое поле .
#define wdHeaderFooterType                          33 // Возвращает значение, указывающее тип колонтитулов , содержащий указанный выбор или диапазон.
#define wdHorizontalPositionRelativeToPage           5 // Возвращает горизонтальное положение в пунктах указанного выбора или диапазона , это расстояние от левого края отбора или диапазона до левого края страницы. Если выбор или диапазон не входит в область экрана, возвращает - 1 .
#define wdHorizontalPositionRelativeToTextBoundary   7 // Возвращает горизонтальное положение в пунктах указанного выбора или диапазона по отношению к левому краю ближайшей границы текста ограждающих его. Если выбор или диапазон не входит в область экрана, возвращает - 1 .
#define wdInClipboard                               38 // Для получения информации о этой константы, обратитесь к справке по Microsoft Office Macintosh Edition.
#define wdInCommentPane                             26 // Возвращает True , если указанный выбор или диапазон находится в комментарий панели.
#define wdInEndnote                                 36 // Возвращает True , если указанный выбор или диапазон находится в концевой области в режиме предварительного просмотра или в концевой панели в обычном режиме .
#define wdInFootnote                                35 // Возвращает True , если указанный выбор или диапазон находится в сноске области в режиме предварительного просмотра или в сноске панели в обычном режиме .
#define wdInFootnoteEndnotePane                     25 // Возвращает True , если указанный выбор или диапазон находится в сноски или концевой панели в обычном режиме или в сноске или концевой области в режиме предварительного просмотра . Для получения дополнительной информации см. описания wdInFootnote и wdInEndnote в предыдущих пунктах .
#define wdInHeaderFooter                            28 // Возвращает True , если выбор или диапазон находится в верхнем или нижнем колонтитуле панели или в верхний или нижний колонтитул в режиме предварительного просмотра .
#define wdInMasterDocument                          34 // Возвращает True , если выбор или диапазон находится в главном документе (то есть, это документ, который содержит по крайней мере один вложенный документ ).
#define wdInWordMail                                37 // Возвращает True , если выбор или диапазон находится в верхнем или нижнем колонтитуле панели или в верхний или нижний колонтитул в режиме предварительного просмотра .
#define wdMaximumNumberOfColumns                    18 // Возвращает наибольшее число столбцов таблицы в пределах любой строки в выборе или диапазона.
#define wdMaximumNumberOfRows                       15 // Возвращает наибольшее число строк таблицы в таблице в указанном выборе или диапазона.
#define wdNumberOfPagesInDocument                    4 // Возвращает количество страниц в документе , связанного с выбором или диапазона.
#define wdNumLock                                   22 // Возвращает True , если Num Lock включен .
#define wdOverType                                  23 // Возвращает True , если включен режим замены. Свойство Overtype можно использовать , чтобы изменить состояние режима замены .
#define wdReferenceOfType                           32 // Возвращает значение, указывающее, где выбор по отношению к сноске , сноски , или комментарий справки, как показано в таблице в раздел примечаний .
#define wdRevisionMarking                           24 // Возвращает True , если действует отслеживание изменений.
#define wdSelectionMode                             20 // Возвращает значение, указывающее, текущий режим выбора.
#define wdStartOfRangeColumnNumber                  16 // Возвращает номер столбца таблицы, содержащей начало выделения или диапазона.
#define wdStartOfRangeRowNumber                     13 // Возвращает номер строки таблицы, которая содержит начало выделения или диапазона.
#define wdVerticalPositionRelativeToPage             6 // Возвращает в пунктах вертикальное положение выбора или диапазона , это расстояние от верхнего края выбора к верхнему краю страницы. Если выбор в окне документа отсутствует, возвращает - 1 .
#define wdVerticalPositionRelativeToTextBoundary     8 // Возвращает в пунктах вертикальное положение выбора или диапазона по отношению к верхнему краю ближайшей границы текста ограждающей его. Если выбор отсутствует, возвращает - 1 .
#define wdWithInTable                               12 // Возвращает True , если выбор находится в таблице.
#define wdZoomPercentage                            19 // Возвращает текущий масштаб в процентах.
/*
#define EXPERIMENT_TABLE_SIGN "@ET"
#define MSWORD_TAG_EXPERIMENT_TABLE_SIGMA3   "SIGMA3"    // Давление 3, МПа
#define MSWORD_TAG_EXPERIMENT_TABLE_SIGMA1   "SIGMA1"    // Давление 1, МПа
#define MSWORD_TAG_EXPERIMENT_TABLE_DEVIATOR "DEVIATOR"  // Девиатор 1-3, МПа
#define MSWORD_TAG_EXPERIMENT_TABLE_DELTA_L  "DEF"       // Деформация, мм
#define MSWORD_TAG_EXPERIMENT_TABLE_EPSYLON1 "DEFR"      // Отн. деформация, д.е.
#define MSWORD_TAG_EXPERIMENT_TABLE_E        "E"         // Модуль деформации.,МПа
#define MSWORD_TAG_EXPERIMENT_TABLE_V        "V"         // Коэффициент поперечной деформации

#define MSWORD_TAG_RO            "Ro"       // Плотность грунта, г/см3
#define MSWORD_TAG_RO_D          "RoD"      // Плотность сухого грунта, г/см3
#define MSWORD_TAG_RO_S          "RoS"      // Плотность частиц, г/см3

#define MSWORD_TAG_KPOR          "Kpor"     // Коэф. пористости
#define MSWORD_TAG_PORIST_N      "PoristN"  // Коэф. пористости
#define MSWORD_TAG_PORIST_E      "PoristE"  // Коэф. пористости

#define MSWORD_TAG_WLAZHN_SR     "Sr"       // Коэф. водонасыщения д.е.
#define MSWORD_TAG_WLAZHN_W      "W"        // Влажность, % природная
#define MSWORD_TAG_WLAZHN_WL     "Wl"       // Влажность, % на границе текучести
#define MSWORD_TAG_WLAZHN_WP     "Wp"       // Влажность, % на границе раскат.

#define MSWORD_TAG_PLAST_IP      "Ip"       // Число пластич-ности, %
#define MSWORD_TAG_PLAST_IL      "IL"       // Показатель текучести

#define MSWORD_TAG_GRAN_P10      "GGR10"      // Грансостав
#define MSWORD_TAG_GRAN_10_5     "G10_5"      // Грансостав
#define MSWORD_TAG_GRAN_5_2      "G5_2"       // Грансостав
#define MSWORD_TAG_GRAN_2_1      "G2_1"       // Грансостав
#define MSWORD_TAG_GRAN_1_05     "G1_05"      // Грансостав
#define MSWORD_TAG_GRAN_05_025   "G05_025"    // Грансостав
#define MSWORD_TAG_GRAN_025_01   "G025_01"    // Грансостав
#define MSWORD_TAG_GRAN_01_005   "G01_005"    // Грансостав
#define MSWORD_TAG_GRAN_005_001  "G005_001"   // Грансостав
#define MSWORD_TAG_GRAN_001_0005 "G001_0005"  // Грансостав
#define MSWORD_TAG_GRAN_m0005    "G0002"      // Грансостав

#define MSWORD_TAG_GRAPH_EPSYLON_DEVIATOR "CM3GRAPH1"
#define MSWORD_TAG_GRAPH_COLOUMB_MOHR     "CM3GRAPH2"
#define MSWORD_TAG_GRAPH_E_E50            "CM3GRAPH3"

#define MSWORD_TAG_ENDGRAPH_EPSYLON_DEVIATOR "CM3ENDGRAPH1"
#define MSWORD_TAG_ENDGRAPH_COLOUMB_MOHR     "CM3ENDGRAPH2"
#define MSWORD_TAG_ENDGRAPH_E_E50            "CM3ENDGRAPH3"

#define MSWORD_TAG_NO_VYRABOTKI "NSKV"          // Номер выработки
#define MSWORD_TAG_DEEP         "DEEP"          // Глубина отбора
#define MSWORD_TAG_DEEP_FROM    "GLUB_OT"       // Интервал отбора, м ОТ
#define MSWORD_TAG_DEEP_TO      "GLUB_DO"       // Интервал отбора, м ДО
#define MSWORD_TAG_LAB_NO       "LABNO"         // Лабораторный номер
#define MSWORD_TAG_IGE          "IGE"           // ИГЭ №
#define MSWORD_TAG_GRUNT        "GRUNT"         // Наименование грунта
#define MSWORD_TAG_PRIBOR       "CM3PRIBOR"     // Испытание произведено на приборах
#define MSWORD_TAG_SIZE_H       "H"             // Высота образца, мм
#define MSWORD_TAG_SIZE_D       "D"             // Диаметр образца, мм
#define MSWORD_TAG_SIZE_S       "S"             // Площадь образца, мм2
#define MSWORD_TAG_STOCK        "STOCK"         // площадь штока, мм2
#define MSWORD_TAG_CAPTION      "CAPTION"       // испытание (описание типа эксперимента)
#define MSWORD_TAG_LAB_OPERATOR "$$LABOPER"     // Подпись: Составил
#define MSWORD_TAG_LAB_CONTROL  "$$LABCONT"     // Подпись: Проверил
#define MSWORD_TAG_PAGE_BREAK   "$PgBreak"      // Перевод страницы
#define MSWORD_TAG_LOBJECT      "LOBJECT1"      // Описание объекта (для вписывания в штамп)
#define MSWORD_TAG_STRESS       "STRESS"        // Напряжение
#define MSWORD_TAG_FI           "FI"            // Угол внутр. трения, град.
#define MSWORD_TAG_C            "C"             // Удельн. сцепление
#define MSWORD_TAG_E            "E"             // Модуль деформации E, МПа
#define MSWORD_TAG_E50          "E50"           // Модуль деформации E50, МПа
#define MSWORD_TAG_CU           "CU"            // Cu
#define MSWORD_TAG_SIGMA3A      "SIGMA3A"       // Sigma3 в заголовке 1-ой страницы отчёта
#define MSWORD_TAG_SIGMA3B      "SIGMA3B"       // Sigma3 в заголовке 2-ой страницы отчёта
#define MSWORD_TAG_UNIT_ADH     "ADH_UNIT"      // ADH_UNIT - единицы измерения C
#define MSWORD_TAG_UNIT_IFR     "IFR_UNIT"      // IFR_UNIT - единицы измерения Fi
#define MSWORD_TAG_UNIT_E_E50   "EE50_UNIT"     // EE50_UNIT - единицы измерения E, E50
#define MSWORD_TAG_UNIT_CU      "CU_UNIT"       // CU_UNIT - единицы измерения Cu
#define MSWORD_TAG_UNIT_SIGMA3A "SIGMA3A_UNIT"  // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
#define MSWORD_TAG_UNIT_SIGMA3B "SIGMA3B_UNIT"  // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
#define MSWORD_TAG_UNIT_PRESS   "PRS_UNIT"      // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта
*/

QMimeData * copyMimeData(const QMimeData * mimeReference);

void FillReplacingMap (QMap <QString, QString> &map, TReportParams_OLD ReportParams)
{
    QString str_key, str_val;

    str_key = REP_TEMPLATE_TAG_RO  ;
    str_val = ReportParams.GruntParam_Ro           .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_RO_S;
    str_val = ReportParams.GruntParam_RoS          .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_RO_D;
    str_val = ReportParams.GruntParam_RoD          .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_KPOR    ;
    str_val = ReportParams.GruntParam_Kpor         .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PORIST_N;
    str_val = ReportParams.GruntParam_Porist_N     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PORIST_E;
    str_val = ReportParams.GruntParam_Porist_E     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_SR;
    str_val = ReportParams.GruntParam_Sr           .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_W ;
    str_val = ReportParams.GruntParam_Wlazhn_W     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_WL;
    str_val = ReportParams.GruntParam_Wlazhn_Wl    .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_WP;
    str_val = ReportParams.GruntParam_Wlazhn_Wp    .Value.replace (".", ",");
    map.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_WLAZHN_WP;
//  str_val = ReportParams.GruntParam_Wlazhn_Wp    .Value;
//  map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PLAST_IP;
    str_val = ReportParams.GruntParam_Plast_Ip     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PLAST_IL;
    str_val = ReportParams.GruntParam_Plast_IL     .Value.replace (".", ",");
    map.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SKALN_SIGMA_SZH ;
    str_val = ReportParams.GruntParam_SKALN_SIGMA_SZH .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SKALN_SIGMA_RAST;
    str_val = ReportParams.GruntParam_SKALN_SIGMA_RAST.Value.replace (".", ",");
    map.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRAN_P10     ;
    str_val = ReportParams.GruntParam_Gran_P10     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_10_5    ;
    str_val = ReportParams.GruntParam_Gran_10_5    .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_5_2     ;
    str_val = ReportParams.GruntParam_Gran_5_2     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_2_1     ;
    str_val = ReportParams.GruntParam_Gran_2_1     .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_1_05    ;
    str_val = ReportParams.GruntParam_Gran_1_05    .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_05_025  ;
    str_val = ReportParams.GruntParam_Gran_05_025  .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_025_01  ;
    str_val = ReportParams.GruntParam_Gran_025_01  .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_01_005  ;
    str_val = ReportParams.GruntParam_Gran_01_005  .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_005_001 ;
    str_val = ReportParams.GruntParam_Gran_005_001 .Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_001_0005;
    str_val = ReportParams.GruntParam_Gran_001_0005.Value.replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_m0005   ;
    str_val = ReportParams.GruntParam_Gran_m0005   .Value.replace (".", ",");
    map.insert (str_key, str_val);
/*
    str_key = REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR;
    str_val = "";
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR;
    str_val = "";
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAPH_E_E50;
    str_val = "";
    map.insert (str_key, str_val);
*/
    str_key = REP_TEMPLATE_TAG_NO_VYRABOTKI;
    str_val = ReportParams.SkvazhinaName;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP;
    str_val = (QString :: number (ReportParams.Deep)).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP_FROM;
    str_val = (QString :: number (ReportParams.Deep)).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP_TO;
    str_val = (QString :: number (ReportParams.Deep)).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_NO;
    str_val = ReportParams.LaborNo;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_IGE;
    str_val = ReportParams.IGE;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRUNT;
    str_val = ReportParams.GruntName;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRIBOR;
    str_val = ReportParams.EquipmentName;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRUNT_STATE;
    str_val = ReportParams.GruntState;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_D;
    str_val = (QString :: number (ReportParams.ObrazecDiameter)).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_H;
    str_val = (QString :: number (ReportParams.ObrazecHeight  )).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_S;
    str_val = (QString :: number (ReportParams.ObrazecDiameter * ReportParams.ObrazecDiameter * 3.14159265354 / 4.0)).replace (".", ",");
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CAPTION;
    str_val = ReportParams.ExperimentSchema;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_STOCK;
    str_val = "";
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_OPERATOR;
    str_val = ReportParams.Podpis[0].RightPart;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_CONTROL;
    str_val = ReportParams.Podpis[1].RightPart;
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PAGE_BREAK;
    str_val = "\n";
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LOBJECT;
    str_val = ReportParams.ObjectName;
    map.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_STRESS;
    str_val = "";
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FI;
//  str_val = QString :: number (ReportParams.Fi);
    {
        double data_val       = ValueWithFormat     (ReportParams.Fi, "degree", ReportParams.Format_PRS3_Fi);
        int    data_precision = PrecisionWithFormat (                 "degree", ReportParams.Format_PRS3_Fi);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_C;
//  str_val = QString :: number (ReportParams.C);
    {
        double data_val       = ValueWithFormat     (ReportParams.C, "kPa", ReportParams.Format_PRS3_C);
        int    data_precision = PrecisionWithFormat (                "kPa", ReportParams.Format_PRS3_C);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E;
//  str_val = QString :: number (ReportParams.E50);
    {
//      double data_val       = ValueWithFormat     (ReportParams.E50, "МПа", ReportParams.Format_PRS3_E50);
        double data_val       = ValueWithFormat     (ReportParams.Etangent, "МПа", ReportParams.Format_PRS3_E50);
        if (data_val < 0) data_val = - data_val;
        int    data_precision = PrecisionWithFormat (                  "МПа", ReportParams.Format_PRS3_E50);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50;
//  str_val = QString :: number (ReportParams.E50);
    {
#ifdef __TEMPORARY_DELETED_11_09_2020__
        double data_val       = ValueWithFormat     (ReportParams.E50, "МПа", ReportParams.Format_PRS3_E50);
        int    data_precision = PrecisionWithFormat (                  "МПа", ReportParams.Format_PRS3_E50);
        str_val = QString :: number (data_val, 'f', data_precision);
#endif /* __TEMPORARY_DELETED_11_09_2020__ */
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU;
//  str_val = QString :: number (ReportParams.Cu);
    {
        double data_val       = ValueWithFormat     (ReportParams.Cu, "kPa", ReportParams.Format_PRS3_Cu);
        int    data_precision = PrecisionWithFormat (                 "kPa", ReportParams.Format_PRS3_Cu);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_SIGMA3A;
//  str_val = QString :: number (ReportParams.ConsPressMpa_FiC);
    {
        double data_val       = ValueWithFormat     (ReportParams.ConsPressMpa_FiC, "МПа", ReportParams.Format_PRS3_ConsPressMpa_FiC);
        int    data_precision = PrecisionWithFormat (                               "МПа", ReportParams.Format_PRS3_ConsPressMpa_FiC);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_SIGMA3B;
//  str_val = QString :: number (ReportParams.ConsPressMpa_E50);
    {
        double data_val       = ValueWithFormat     (ReportParams.ConsPressMpa_FiC, "МПа", ReportParams.Format_PRS3_ConsPressMpa_E50);
        int    data_precision = PrecisionWithFormat (                               "МПа", ReportParams.Format_PRS3_ConsPressMpa_E50);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_PUASSON;
//  str_val = QString :: number (ReportParams.E50);
    {
        double data_val       = ValueWithFormat     (ReportParams.Puasson, "д.е.", ReportParams.Format_PRS3_PUASSON);
        int    data_precision = PrecisionWithFormat (                      "д.е.", ReportParams.Format_PRS3_PUASSON);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN;
//  str_val = QString :: number (ReportParams.E50);
    {
        double data_val       = ValueWithFormat     (ReportParams.Dilatan, "д.е.", ReportParams.Format_PRS3_DILATAN);
        int    data_precision = PrecisionWithFormat (                      "д.е.", ReportParams.Format_PRS3_DILATAN);
        str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
    }
    map.insert (str_key, str_val);


    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_ADH; // ADH_UNIT - единицы измерения C
//  str_val = ReportParams.Format_PRS3_C.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_C.UnitName, ReportParams.Format_PRS3_C);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_IFR; // IFR_UNIT - единицы измерения Fi
//  str_val = ReportParams.Format_PRS3_Fi.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_Fi.UnitName, ReportParams.Format_PRS3_Fi);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_E_E50; // EE50_UNIT - единицы измерения E, E50
//  str_val = ReportParams.Format_PRS3_E50.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_E50.UnitName, ReportParams.Format_PRS3_E50);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_CU; // CU_UNIT - единицы измерения Cu
//  str_val = ReportParams.Format_PRS3_Cu.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_Cu.UnitName, ReportParams.Format_PRS3_Cu);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3A; // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
//  str_val = ReportParams.Format_PRS3_ConsPressMpa_FiC.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_ConsPressMpa_FiC.UnitName, ReportParams.Format_PRS3_ConsPressMpa_FiC);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3B; // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
//  str_val = ReportParams.Format_PRS3_ConsPressMpa_E50.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_ConsPressMpa_E50.UnitName, ReportParams.Format_PRS3_ConsPressMpa_E50);
    map.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_PRESS; // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта
//  str_val = ReportParams.Format_PRS3_ExperimentData_Pressure.UnitName;
    str_val = UnitNameWithFormat (ReportParams.Format_PRS3_ExperimentData_Pressure.UnitName, ReportParams.Format_PRS3_ExperimentData_Pressure);
    map.insert (str_key, str_val);

    return;
}


static bool paint_report_ms_word (QString FileName  , TReportParams_OLD ReportParams,  bool Method1, bool Method2)
{   /*
VAR: */

    bool result = false;

    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    Q_UNUSED (Method1)
    Q_UNUSED (Method2)

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (ReportParams.FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", FileName);
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    do
    {
        // поиск места, где находится тег - признак таблиц с данными эксперимента

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и стлобца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
        for (int i=0; i<ReportParams.ExperimentData.count(); i++)
        {
            // добавляются строки только для экспериментов, используемых в расчёте fi, c
            if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // подготовка отсортированного по sigma3 списка данных экспериментов

        QList <TReportExperimentData_Prs3> sorted_experiment_data = ReportParams.ExperimentData;
        std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<ReportParams.ExperimentData.count(); i++)
        {
//          int row = first_experiment_row + i;
            int row = first_experiment_row + curr_used_experiment_idx;

//          if (!ReportParams.ExperimentData[i].UsedInFiC) continue;
            if (!sorted_experiment_data     [i].UsedInFiC) continue;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3))
                {
//                  data_val       = ReportParams.ExperimentData[i].Sigma3;
                    data_val       = sorted_experiment_data[i].Sigma3;
                    data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1))
                {
//                  data_val       = ReportParams.ExperimentData[i].Deviator + ReportParams.ExperimentData[i].Sigma3;
                    data_val       = sorted_experiment_data[i].Deviator + sorted_experiment_data[i].Sigma3;
                    data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR))
                {
//                  data_val       = ReportParams.ExperimentData[i].Deviator;
                    data_val       = sorted_experiment_data[i].Deviator;
                    data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                    str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L )) str = QString (" - ");
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1)) str = QString (" - ");
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E       )) str = QString (" - ");
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V       )) str = QString (" - ");
                else                                                                                           str = QString (" - ");
                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);
//              if (j==3) range->setProperty ("Font", experiment_table_line_formats[0]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);
//  while (table_search_result.toBool());


    /* ----- Проход по всем имеющимся в документе гиперссылкам и их замена на нужные значения ----- */
/*
    phyperlinks = pfullselection->querySubObject ("Hyperlinks");
    if (phyperlinks)
    {
        QVariant hyperlinks_count = phyperlinks->property ("Count");
        for (int i=1; i<=hyperlinks_count.toInt(); i++)
        {
            QAxObject *phyperlink = pdoc->querySubObject ("Hyperlinks(const QVariant)", i);
            if (!phyperlink) continue;
            QVariant hyperlink_name = phyperlink->property ("Name");

            qDebug() << "Hyperlink [" << i << "].Name = " << hyperlink_name.toString();

            if (phyperlink) {delete phyperlink; phyperlink = 0;}
        }
    }
*/

    /* ----- Поиск и замена всех тегов на значения ----- */

    pfind->dynamicCall ("ClearFormatting()");

    {
        QMap <QString, QString> replacing_map;
        FillReplacingMap (replacing_map, ReportParams);

        for (int i=0; i<replacing_map.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = replacing_map.keys().at(i);
            val_str   = replacing_map.value (key_str);

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    /* ----- Вставка графиков ----- */

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR;
                     is_graph = true;
                     break;
#ifdef __DELETED_FRAGMENT__
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_E_E50;
                     is_graph = true;
                     break;
#endif /*__DELETED_FRAGMENT__*/
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_E50;
                     is_graph = true;
                     break;
            case 53: key_str  = REP_TEMPLATE_TAG_GRAPH_E;
                     is_graph = true;
                     break;
            case 54: key_str  = REP_TEMPLATE_TAG_GRAPH_PUASSON;
                     is_graph = true;
                     break;
            case 55: key_str  = REP_TEMPLATE_TAG_GRAPH_CU;
                     is_graph = true;
                     break;
            case 56: key_str  = REP_TEMPLATE_TAG_GRAPH_EUR;
                     is_graph = true;
                     break;
            case 57: key_str  = REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV;
                     is_graph = true;
                     break;
            case 58: key_str  = REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV ;
                     is_graph = true;
                     break;

            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                     break;
            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR;
                     break;
#ifdef __DELETED_FRAGMENT__
            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E_E50;
                     break;
#endif /*__DELETED_FRAGMENT__*/
            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E50;
                     break;
            case 13: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E;
                     break;
            case 14: key_str = REP_TEMPLATE_TAG_ENDGRAPH_PUASSON;
                     break;
            case 15: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CU;
                     break;
            case 16: key_str = REP_TEMPLATE_TAG_ENDGRAPH_EUR;
                     break;
            case 17: key_str = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV;
                     break;
            case 18: key_str = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV ;
                     break;

            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (ReportParams.PlotDeviatorEpsylon );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (ReportParams.PlotFiC             );
//              else if (key_str == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (ReportParams.PlotE50             );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_E50             ) mime_new.setImageData (ReportParams.PlotE50             );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_E               ) mime_new.setImageData (ReportParams.PlotEtangent        );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) mime_new.setImageData (ReportParams.PlotPuasson         );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CU              ) mime_new.setImageData (ReportParams.PlotCu              );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_EUR             ) mime_new.setImageData (ReportParams.PlotEur             );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) mime_new.setImageData (ReportParams.PlotDilatan_EpsylonV);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) mime_new.setImageData (ReportParams.PlotDilatan_Deviator);

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

    /* ----- Завершающее закрытие документа ----- */

    result = true;

END:

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}

    return result;
}
/*------------------------------------------------------------------*/
#define EXCEL_MAX_ROW_IDX 200
#define EXCEL_MAX_COL_IDX 100

static bool paint_report_ms_excel (QString FileName  , TReportParams_OLD ReportParams,  bool Method1, bool Method2)
{   /*
VAR: */

    bool result = false;

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;
//  QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

BEGIN:

    Q_UNUSED (Method1);
    Q_UNUSED (Method2);
    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (ReportParams.FileFormat_MSExcelTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", FileName);
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

//  QAxObject *excel     = new QAxObject ("Excel.Application");
//  QAxObject *workbooks = excel->querySubObject ("Workbooks");
//  QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
//  QAxObject *sheets    = workbook->querySubObject ("Worksheets");
//  QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
{
    /* Доступ к списку страниц в файле excel */
    QAxBase* p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    QAxBase* p_main_sheet = p_sheets->querySubObject( "Item( int )", 1 );

    /* выяснение используемого диапазона данных */
    int rows_count = 0;
    int cols_count = 0;
    QAxObject *p_used_range = 0;
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells( int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


    QMap <QString, QString> replacing_map;
    FillReplacingMap (replacing_map, ReportParams);


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, ReportParams.ParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    do
    {
    bool found_flag = false;

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

                    // experiment_table_sign_row = rowcntr; // pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
                    // experiment_table_sign_col = colcntr; // pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
                    // qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();
                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, ReportParams.ParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
//      p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", experiment_table_sign_row.toInt(), cell_col);
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

//      QAxObject *formattt = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: " << formattt->property ("Name").toString () << ", bold = " << formattt->property ("Bold").toBool ();

        if (p_used_range) delete p_used_range; p_used_range = 0;
//      if (cell ) delete cell ; cell  = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- подготовка отсортированного по sigma3 списка данных экспериментов ----- //

    QList <TReportExperimentData_Prs3> sorted_experiment_data = ReportParams.ExperimentData;
    std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);

    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, ReportParams.ParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (ReportParams.ExperimentData.count());

    curr_used_experiment_idx = 0;
    for (int i=0; i<ReportParams.ExperimentData.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

//      if (!ReportParams.ExperimentData[i].UsedInFiC) continue;
        if (!sorted_experiment_data     [i].UsedInFiC) continue;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {

            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;

            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }

            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3))
            {
//              data_val       = ReportParams.ExperimentData[i].Sigma3;
                data_val       = sorted_experiment_data[i].Sigma3;
                data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1))
            {
//              data_val       = ReportParams.ExperimentData[i].Deviator + ReportParams.ExperimentData[i].Sigma3;
                data_val       = sorted_experiment_data[i].Deviator + sorted_experiment_data[i].Sigma3;
                data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR))
            {
//              data_val       = ReportParams.ExperimentData[i].Deviator;
                data_val       = sorted_experiment_data[i].Deviator;
                data_val       = ValueWithFormat     (data_val, "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                data_precision = PrecisionWithFormat (          "kPa", ReportParams.Format_PRS3_ExperimentData_Pressure);
                str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L )) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1)) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E       )) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V       )) str = QString (" - ");
            else                                                                                           str = QString (" - ");

//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);



/*
    typedef enum
    {
        xlCellTypeBlanks               = 4,
        xlCellTypeConstants            = 2,
        xlCellTypeFormulas             = -4123,
        xlCellTypeLastCell             = 11,
        xlCellTypeComments             = -4144,
        xlCellTypeVisible              = 12,
        xlCellTypeAllFormatConditions  = -4172,
        xlCellTypeSameFormatConditions = -4173,
        xlCellTypeAllValidation        = -4174,
        xlCellTypeSameValidation       = -4175
    }
    XlCellType;
*/

    /* ----- проход по всем ячейкам листа и замена тегов на значения ----- */

//  QString curr_cell_text;

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, ReportParams.ParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // замена тегов на значения

                for (int i=0; i<replacing_map.keys().count (); i++)
                {

                    QString key_i = replacing_map.keys().at(i);
                    QString full_text; // The initial string.
                    QString val_text ; // Replacement string.

                    if (curr_cell_text.indexOf (key_i) >= 0)
                    {
                        full_text = p_used_range->property ("Value").toString ();
                        val_text = replacing_map.value (key_i);

//                      qDebug () << "Replacing: " << "full_text = " << full_text << ", " << "key = " << key_i << ", " << "val_text = " << val_text;

                        // example of substring replacement see at:
                        // http://qaru.site/questions/1181533/qstring-replace-only-first-occurrence
                        full_text.replace (full_text.indexOf (key_i), key_i.size (), val_text);
//                      p_used_range->setProperty ("Value", QString ("'") + full_text);
                        p_used_range->setProperty ("Value",                 full_text);

                        break;
                    }
                }

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

//  QString curr_cell_text;

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, ReportParams.ParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) ||
//                     (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) ||
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;
                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (ReportParams.PlotDeviatorEpsylon );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (ReportParams.PlotFiC             );
//                  else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (ReportParams.PlotE50             );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) mime_new.setImageData (ReportParams.PlotE50             );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) mime_new.setImageData (ReportParams.PlotEtangent        );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) mime_new.setImageData (ReportParams.PlotPuasson         );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) mime_new.setImageData (ReportParams.PlotCu              );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) mime_new.setImageData (ReportParams.PlotEur             );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) mime_new.setImageData (ReportParams.PlotDilatan_EpsylonV);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) mime_new.setImageData (ReportParams.PlotDilatan_Deviator);
                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
//                      else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E50             ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E               ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_PUASSON         ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CU              ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EUR             ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV     ;

                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



/*
    // setup a range of 700 rows and 10 columns
    QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
    QString word = REP_TEMPLATE_TAG_RO;

    Q_UNUSED (range);
    Q_UNUSED (word );
*/

//  range->dynamicCall ("Replace", word, "barpam");


    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;
}


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return result;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*                 объект формирующий файл с отчётом                */
/*------------------------------------------------------------------*/
/* Использует для формирования отчёта данные из глобальных структур */
/* TDataManager :: ReportParamsCommon,                              */
/* TDataManager :: ReportParamsPrs3,                                */
/* TDataManager :: ReportParamsCmprs и т.д.                         */
/*------------------------------------------------------------------*/
// конструктор
TReportToFile :: TReportToFile ()
{
    FileName = "";

    PageNo    = 0;
    PageNoMax = 0;

    pPixmap = 0;

    Scale_x = 1.0;
    Scale_y = 1.0;
/*
    pReportParamsCommon = & (TDataManager :: ReportParamsCommon);
    pReportParamsPrs3   = & (TDataManager :: ReportParamsPrs3  );
    pReportParamsCmprs  = & (TDataManager :: ReportParamsCmprs );
    pReportParamsShear  = & (TDataManager :: ReportParamsShear );
*/
    pReportParamsCommon      = 0;
    pReportParamsPrs3        = 0;
    pReportParamsCmprs       = 0;
    pReportParamsShear       = 0;
    pReportParamsFrozenCmprs = 0;
    pReportParamsSlump       = 0;

    pParentWidget = 0;
}

// деструктор
TReportToFile :: ~TReportToFile ()
{
    PageNo    = 0;
    PageNoMax = 0;

    pPixmap = 0;
}

// сформировать отчёт по эксперименту трёхосного сжатия,
// расчёт Fi, C, E, E50, Eur, Cu, Puasson, Dilatan
bool TReportToFile :: Prs3 ()
{
    bool result = true;

//  qDebug () << "TReportToFile / Prs3 / 1.0.0";

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsPrs3->FileFormat_Name == QString ("MSWord"))
    {
        result = MSWord_ReportPrs3 ();
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsPrs3->FileFormat_Name == QString ("MSExcel"))
    {
        result = MSExcel_ReportPrs3 ();
        return result;
    }
    else
    {
        bool no_pages_yet = true;

        DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ ТРЁХОСНОГО СЖАТИЯ (ГОСТ12248-2010)";

        if (pReportParamsPrs3->UserChoiceUsePage_FiC)
        {
//          Pdf_InitPrintDevice   ();
//          Pdf_MakeFirstPage     ();
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_FiC ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_E50)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_E50 ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_Etangent)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_Etangent ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_Cu)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_Cu ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_Puasson)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_Puasson ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_Eur)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_Eur ();
        }

        if (pReportParamsPrs3->UserChoiceUsePage_Dilatan)
        {
            if (no_pages_yet)
            {
                Pdf_InitPrintDevice   ();
                Pdf_MakeFirstPage     ();
                no_pages_yet = false;
            }
            else
            {
                Pdf_MakeNextPage     ();
            }
            Pdf_PaintGOSTFrame    ();
            Pdf_PaintCommonParams ();
            Pdf_PaintResultsPrs3_Dilatan ();
        }

        if (!no_pages_yet) Pdf_EndPaint ();

        return result;
    }
}

// сформировать отчёт по эксперименту компрессионного сжатия,
// расчёт Eoed, Eoed_ref, m
bool TReportToFile :: Cmprs ()
{
    bool result = true;

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsCmprs->FileFormat_Name == QString ("MSWord"))
    {
        result = MSWord_ReportCmprs ();
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsCmprs->FileFormat_Name == QString ("MSExcel"))
    {
        result = MSExcel_ReportCmprs ();
        return result;
    }
    else
    {
        Pdf_InitPrintDevice ();
        Pdf_MakeFirstPage ();
        Pdf_PaintGOSTFrame ();
//      DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ ТРЁХОСНОГО СЖАТИЯ (ГОСТ12248-2010)";
        DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ КОМПРЕССИОННОГО СЖАТИЯ (ГОСТ12248-2010)";
        Pdf_PaintCommonParams ();
        Pdf_PaintResultsCmprs ();
        Pdf_EndPaint ();

        return result;
    }
}

// сформировать отчёт по эксперименту одноплоскостного среза,
// расчёт Fi, C
bool TReportToFile :: Shear ()
{
    bool result = true;

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsShear->FileFormat_Name == QString ("MSWord"))
    {
        result = MSWord_ReportShear ();
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsShear->FileFormat_Name == QString ("MSExcel"))
    {
        result = MSExcel_ReportShear ();
        return result;
    }
    else
    {
        Pdf_InitPrintDevice ();
        Pdf_MakeFirstPage ();
        Pdf_PaintGOSTFrame ();
//      DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ ТРЁХОСНОГО СЖАТИЯ (ГОСТ12248-2010)";
        DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ ОДНОПЛОСКОСТНОГО СРЕЗА (ГОСТ12248-2010)";
        Pdf_PaintCommonParams ();
        Pdf_PaintResultsShear ();
        Pdf_EndPaint ();

        return result;
    }
}

// сформировать отчёт по эксперименту компрессионного сжатия мерзл. грунтов,
// расчёт Ef, mf, Ath, mth и т.д.
bool TReportToFile :: FrozenCmprs ()
{
    bool result = true;

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsFrozenCmprs->FileFormat_Name == QString ("MSWord"))
    {
        result = MSWord_ReportFrozenCmprs ();
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsFrozenCmprs->FileFormat_Name == QString ("MSExcel"))
    {
        result = MSExcel_ReportFrozenCmprs ();
        return result;
    }
    else
    {
        Pdf_InitPrintDevice ();
        Pdf_MakeFirstPage ();
        Pdf_PaintGOSTFrame ();
        DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ МЕТОДОМ КОМПРЕССИОННОГО\nСЖАТИЯ МЁРЗЛОГО ГРУНТА (ГОСТ12248.10)";
        Pdf_PaintCommonParams ();
        Pdf_PaintResultsFrozenCmprs ();
        Pdf_EndPaint ();

        return result;
    }
}

// сформировать отчёт по эксперименту определения свойств просадочности
bool TReportToFile :: Slump ()
{
    bool result = true;

    if (0);
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsSlump->FileFormat_Name == QString ("MSWord"))
    {
        result = MSWord_ReportSlump ();
        return result;
    }
    // для формата MS Word производится вызывается свой метод
    // формирования отчёта
    else if (pReportParamsSlump->FileFormat_Name == QString ("MSExcel"))
    {
        result = MSExcel_ReportSlump ();
        return result;
    }
    else
    {
        Pdf_InitPrintDevice ();
        Pdf_MakeFirstPage ();
        Pdf_PaintGOSTFrame ();
        DocumentTitle = "ИСПЫТАНИЯ ГРУНТОВ ДЛЯ ОПРЕДЕЛЕНИЯ\nСВОЙСТВ ПРОСАДОЧНОСТИ (ГОСТ 23161-2012)";
        Pdf_PaintCommonParams ();
        Pdf_PaintResultsSlump ();
        Pdf_EndPaint ();

        return result;
    }
}

bool TReportToFile :: Pdf_InitPrintDevice ()
{
    // простая предварительная проверка

    if (FileName == "") {/*ErrMsg*/ return false;}

    Printer.setOutputFormat   (QPrinter::PdfFormat);
    Printer.setPageSize       (QPrinter::A4);
//  Printer.setOrientation    (QPrinter::Landscape);
    Printer.setPageMargins    (0, 0, 0, 0, QPrinter::Millimeter);
    Printer.setOutputFileName (FileName);

    return true;
}

bool TReportToFile :: Pdf_MakeFirstPage ()
{
    bool result = true;
//  bool new_page_created = false;

//  int y_results_top, y_results_bottom;

    if (! Painter.begin (&Printer))
    {
        // failed to open file
        qWarning ("failed to open file, is it writable?");
        TDataManager :: ShowErr (QString ("Ошибка!\n") +
                    QString ("Невозможно открыть для записи файл ") + Printer.outputFileName());
        result = false;
        return result;
    }

    // установка масштабирования для painter как для листа A4 в миллиметрах
    Scale_x = double (Painter.device()->width ()) / 210.0;
    Scale_y = double (Painter.device()->height()) / 297.0;
//  painter.scale (scale_x, scale_y);

    Font.setFamily ("Arial");
//  Font.setFamily ("Times");
//  Font.setFamily ("Times New Roman");
//  Font.setFamily ("Courier New");
//  Font.setFamily ("Microsoft Sans Serif");

//  Font.setStretch (QFont::SemiCondensed);
//  Font.setLetterSpacing (QFont::PercentageSpacing, 120);
    Font.setLetterSpacing (QFont::PercentageSpacing, 115);
//  Font.setLetterSpacing (QFont::PercentageSpacing, 105);
    Font.setWordSpacing   (3);
    if (Font.kerning()) Font.setKerning (false);
    else                Font.setKerning (true );
//  Font.setStyleHint (QFont::TypeWriter);

    Font.setPointSize (Font.pointSize()+2);
//  Font.setPointSize (Font.pointSize()+1);

    Font.setPointSize (10);

    Painter.setFont (Font);

//  new_page_created = true;
    PageNo = 1;

    return true;
}
bool TReportToFile ::  Pdf_MakeNextPage ()
{
    bool result = true;
//  bool new_page_created = false;

//  int y_results_top, y_results_bottom;

//  qDebug () << "Printer Valid: " << Printer.isValid () << ", Active: " << Printer.Active << ", AllPages: " << Printer.AllPages;
    bool new_page_result = Printer.newPage ();
//  qDebug () << "new page result: " << new_page_result << ", AllPages: " << Printer.AllPages;
//  qDebug () << "Printer Valid: " << Printer.isValid () << ", Active: " << Printer.Active << ", AllPages: " << Printer.AllPages;
//  qDebug () << "Printer FileName: " << Printer.outputFileName();
/*
    if (! Painter.begin (&Printer))
    {
        // failed to open file
        qWarning ("failed to open file, is it writable?");
        TDataManager :: ShowErr (QString ("Ошибка!\n") +
                    QString ("Невозможно открыть для записи файл ") + Printer.outputFileName());
        result = false;
        return result;
    }
*/
/*
    // установка масштабирования для painter как для листа A4 в миллиметрах
    Scale_x = double (Painter.device()->width ()) / 210.0;
    Scale_y = double (Painter.device()->height()) / 297.0;
//  painter.scale (scale_x, scale_y);

    Font.setFamily ("Arial");
//  Font.setFamily ("Times");
//  Font.setFamily ("Times New Roman");
//  Font.setFamily ("Courier New");
//  Font.setFamily ("Microsoft Sans Serif");

//  Font.setStretch (QFont::SemiCondensed);
//  Font.setLetterSpacing (QFont::PercentageSpacing, 120);
    Font.setLetterSpacing (QFont::PercentageSpacing, 115);
//  Font.setLetterSpacing (QFont::PercentageSpacing, 105);
    Font.setWordSpacing   (3);
    if (Font.kerning()) Font.setKerning (false);
    else                Font.setKerning (true );
//  Font.setStyleHint (QFont::TypeWriter);

    Font.setPointSize (Font.pointSize()+2);
//  Font.setPointSize (Font.pointSize()+1);

    Font.setPointSize (10);

    Painter.setFont (Font);
*/
//  new_page_created = true;
//  PageNo = 1;
    PageNo++;

    return true;
}
bool TReportToFile :: Pdf_PaintGOSTFrame ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
/*
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
*/
    height = 0.0;
    width  = 0.0;

    //-------------------------------------------------------------
    // рисование оформления ГОСТ (рамка + штамп)
    //-------------------------------------------------------------

    // рисование рамки
    Pen.setColor (Qt::darkBlue);
    Pen.setWidth (2);
    Painter.setPen (Pen);
    x_a = 20; y_a = 5; x_b = 210 - 5; y_b = 297 - 5;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    // рисование штампика
    y_a = y_b - 15;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);


    x_b = x_a + 7;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);


    x_a = x_b;
    x_b = x_a + 10;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    x_a = x_b;
    x_b = x_a + 23;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    x_a = x_b;
    x_b = x_a + 15;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    x_a = x_b;
//  x_b = x_a + 10;
    x_b = x_a + 15; // чтобы вместилась дата
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    x_a = x_b;
//  x_b = x_a + 110;
    x_b = x_a + 105; // чтобы вместилась дата
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
    Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
    Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
    Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

    Pen.setWidth (0);
    Painter.setPen (Pen);
    x_a = 20;
    y_a = 297 - 5 - 5;
//  x_b = x_a + 7 + 10 + 23 + 15 + 10;
    x_b = x_a + 7 + 10 + 23 + 15 + 15; // чтобы вместилась дата
    y_b = y_a;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_b);
    y_a = y_a - 5;
    y_b = y_a;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_b);
    x_a = 210 - 5 - 10;
    y_a = 297 - 5 - 8;
    x_b = 210 - 5;
    y_b = y_a;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawLine (sx_a, sy_a, sx_b, sy_b);

//  Font.setPixelSize (3);
    Font.setPixelSize (12);
    Painter.setFont (Font);
    x_a = 20;
    y_a = 297 - 5 - 2;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "Изм.");
    x_a = x_a + 8;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "Лист");
    x_a = x_a + 10;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "№ докум.");
    x_a = x_a + 23;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "Подп.");
    x_a = x_a + 15;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "Дата");

    // вывод даты над ячейкою с надписью "Дата"
    Font.setPixelSize (8);
    Painter.setFont (Font);
    y_a = y_a - 5;
    y_b = y_b - 5;
    QString tmp_str = QDateTime::currentDateTime ().toString ("dd.MM.yyyy");
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
//  Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(sx_a, sy_a, tmp_str);
    Font.setPixelSize (12);
    Painter.setFont (Font);
    y_a = y_a + 5;
    y_b = y_b + 5;

    x_a = 210 - 5 - 10;
    y_a = 297 - 5 -8 - 2;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(sx_a, sy_a, "Лист");

    return true;
}
/*
bool TReportToFile :: PaintTitleText (QString TitleText)
{
    return true;
}
*/
bool TReportToFile :: Pdf_PaintCommonParams ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    //-------------------------------------------------------------
    // вывод параметров отчёта (одинаковых для всех методов и
    // независящих от результатов обработки) и элементов оформлению
    //-------------------------------------------------------------

    // подготовка
    Pen.setColor (Qt::black);
    Painter.setPen (Pen);

    x_l_right = (210 - 5);                              // координата x (в мм) правого края листа с учётом полей
    x_l_left  = (20);                                   // координата x (в мм) левого  края листа с учётом полей
    x_l_mid   = (x_l_right - x_l_left) / 2 + x_l_left;  // координата x (в мм) середины     листа с учётом полей

    XLRight = x_l_right;
    XLLeft  = x_l_left ;
    XLMid   = x_l_mid  ;

    // рисование (вывод) шапки-логотипа
    x_a = 20 + 2; y_a = 5 + 2; // height = 25; width = 210 - 5 - x_a - 2;
    x_b = x_a; y_b = y_a;
    pPixmap = new QPixmap (pReportParamsCommon->LogoImagePath);
    height = pPixmap->heightMM ();
    height_min = 20;                if (height < height_min) height = height_min;
    height_max = 35;                if (height > height_max) height = height_max;
    width  = pPixmap->widthMM  ();
    width_min = 20;                 if (width < width_min) width = width_min;
    width_max = 210 - 5 - x_a - 2;  if (width > width_max) width = width_max;
    x_a = x_a + (width_max - width) / 2; // выравнивание логотипа по центру
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, (QPixmap (pReportParamsCommon->LogoImagePath)));
    delete pPixmap;

    // вывод текста "протокол испытаний № ..."
//  Font.setPixelSize (4);
    Font.setBold (true);
    Painter.setFont (Font);
    width = x_l_right - x_l_left;
    x_a = x_l_left + width / 4 + 8; y_a = y_a + height + 2; height = HEIGHT_LINE_1;
    tmp_str = "Протокол испытаний № ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    Font.setBold (false);
    Painter.setFont (Font);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a - 2;
    tmp_str = pReportParamsCommon->ProtocolNo;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "Определение параметров консолидации грунтова"
#ifdef __DELETED_FRAGMENT__
    Font.setBold (true);
    Painter.setFont (Font);
    x_a = x_l_left + 2; y_a = y_a + height + 2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
    tmp_str = DocumentTitle;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
    Font.setBold (false);
    Painter.setFont (Font);
#endif /*__DELETED_FRAGMENT__*/

    Font.setBold (true);
    Painter.setFont (Font);
    QStringList title_str_list = DocumentTitle.split ('\n');
    for (int i_lst=0; i_lst<title_str_list.count(); i_lst++)
    {
        x_a = x_l_left + 2; y_a = y_a + height + 2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
        tmp_str = title_str_list.at (i_lst);
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
//      Painter.drawText(sx_a, sy_a, tmp_str);
    }
    Font.setBold (false);
    Painter.setFont (Font);

//  font.setPixelSize (3);
//  Painter.setFont (font);

    // вывод текста "лабораторный № ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + 2; height = HEIGHT_LINE_1;
    tmp_str = "Лабораторный № ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = pReportParamsCommon->LaborNo;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
//  Painter.drawText(QRect(x_a, y_a, width, height), Qt::AlignLeft, tmp_str);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "заказчик ..."
    if (pReportParamsCommon->Zakazchik != "")
    {
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1;
    tmp_str = "Заказчик: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; height = 12; width = x_l_right - x_a - 2;
    tmp_str = pReportParamsCommon->Zakazchik;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
    }

    // вывод текста "объект ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; //height = HEIGHT_LINE_1;
    tmp_str = "Объект: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; height = 12; width = x_l_right - x_a - 2;
    tmp_str = pReportParamsCommon->ObjectName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap | Qt::TextWrapAnywhere, tmp_str, &Rect);
    height = Rect.height () / Scale_y;

    // вывод текста "наименование выработки ..."
    width = x_l_right - x_l_left;
//  x_a = 20 + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Наименование выработки: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
    tmp_str = pReportParamsCommon->SkvazhinaName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "Глубина отбора ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Глубина отбора: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
//  tmp_str = (QString :: number (pReportParamsCommon->Deep)).replace (".", ",") + " м";
    tmp_str = ValueTextWithoutFormat (pReportParamsCommon->Deep, "м");
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "ИГЭ ..."
    x_a = x_a + width + 2 + 2;
    width = x_l_right - x_l_left;
    tmp_str = "ИГЭ: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
    tmp_str = (pReportParamsCommon->IGE) + "";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "наименование грунта ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Наименование грунта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, width, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = pReportParamsCommon->GruntName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

#ifdef __DELETED_FRAGMENT__
    // вывод текста "состояние грунта ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Состояние грунта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = pReportParamsCommon->GruntState;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "схема проведения опыта ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Схема проведения опыта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
//  tmp_str = pReportParamsCommon->ExperimentSchema;
    tmp_str = "?????";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "режим испытаний ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Режим испытаний: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
    tmp_str = pReportParamsCommon->ExperimentMode;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "диаметр образца ..."
    width = (x_l_right - x_l_left) / 2.0;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Диаметр образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = QString :: number (pReportParamsCommon->ObrazecDiameter) + " мм";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "высота образца ..."
//  width = x_l_right - x_l_left;
//  x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    x_a = x_a + width + 2 + 2;
    width = x_l_right - x_a;
    tmp_str = "Высота образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
    tmp_str = QString :: number (pReportParamsCommon->ObrazecHeight) + " мм";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
/*
    // вывод текста "всестороннее давление ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
//  x_a = x_a + width + 2 + 2;
//  width = x_l_right - x_l_left;
    tmp_str = "Всестороннее давление: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
    if      (methods_cnt == 1) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_FiC) + " МПа";
    else if (methods_cnt == 2) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_E50) + " МПа";
    else                       tmp_str = QString ("____")                                  + " МПа";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
*/

    // вывод текста "Оборудование ..."
//  x_a = x_a + width + 2 + 2;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    width = x_l_right - x_l_left;
    tmp_str = "Оборудование: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
    tmp_str = pReportParamsCommon->EquipmentName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

#endif /*__DELETED_FRAGMENT__*/

    // смещение вниз, чтобы оставить место для вывода некоторых параметров,
    // зависящих от текущего расчёта и участвующего(их) в нём эксперименте(тов):
    // - текста "схема проведения опыта ..."
    // - текста "режим испытаний ..."
    // - текста "диаметр образца ..."
    // - текста "высота образца ..."
    // - текста "всестороннее давление ..."
    // - текста "Оборудование ..."

    x_a = x_l_left + 2;
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "схема проведения опыта ..."
    Pdf_ExperimentSchema_Xa = x_a;
    Pdf_ExperimentSchema_Ya = y_a;
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "состояние грунта ..."
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "режим испытаний ..."
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "диаметр образца ..."
//  y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "всестороннее давление ..."
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "Оборудование ..."
    y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1; // "Дата проведения эксперимента ..."

/*
    // !!!ATT!!! пробный вывод для тестирования функции Pdf_PaintGeneralExpParams
    Pdf_PaintGeneralExpParams ("?????"                             , //QString argExperimentSchema,
                               pReportParamsCommon->ExperimentMode , //QString argExperimentMode  ,
                               pReportParamsCommon->ObrazecDiameter, //double  argObrazecDiameter ,
                               pReportParamsCommon->ObrazecHeight  , //double  argObrazecHeight   ,
                               0.0                                 , //double  argConsPressMpa    ,
                               pReportParamsCommon->EquipmentName    //QString argEquipmentName
                               );
*/

    // вывод текста "Характеристики грунтова"
//  font.setPixelSize (4);
    Font.setBold (true);
    Painter.setFont (Font);
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
    tmp_str = "ХАРАКТЕРИСТИКИ ГРУНТА";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
    Font.setBold (false);
    Painter.setFont (Font);

    // вывод характеристик грунта
//  font.setPixelSize (3);
    Font.setFamily ("Arial");
    Font.setPointSize (Font.pointSize()-1);
    Painter.setFont (Font);
    Pen.setWidth (0);
    Painter.setPen (Pen);
    x_a = x_l_left + 3;
    x_b = x_a + 15;
    y_a = y_a + height + 2;
    y_b = y_a + 10;
    for (int i = 0; i<10; i++)
    {
        // рисуются рамки для отдельных характеристик грунта
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
        Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
        Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
        Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
        Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

        // вывод названий параметров
        if (0)
        {   // 1-ый вариант вывода заголовков, не позволяющий использовать форматированный текст
            tmp_str = pReportParamsCommon->GruntParam[i].Name;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Rect = QRect (sx_a+1, sy_a+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
        }
        else
        {   // 2-ой вариант вывода заголовков, позволяющий использовать html-форматированный текст
            text_doc.setDefaultFont (Font);
            text_doc.setHtml(pReportParamsCommon->GruntParam[i].Name);
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
        }

        // вывод значений параметров
        if (pReportParamsCommon->GruntParam[i].ValueUse                ) tmp_str = pReportParamsCommon->GruntParam[i].Value;
        else                                                             tmp_str = " - ";
        tmp_str = tmp_str.replace (".", ",");
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
        Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

        x_a = x_b + 3;
        x_b = x_a + 15;
    }
    Font.setPointSize (Font.pointSize() + 1);
    Painter.setFont (Font);

    // вывод текста "результаты испытаний"
    Font.setFamily ("Arial");
//  Font.setPixelSize (4);
    Font.setBold (true );
    Painter.setFont (Font);
    x_a = x_l_left + 2; y_a = y_b + LINE_INTERVAL_2; height = HEIGHT_LINE_1; width = x_l_right - x_a - 2;
    tmp_str = "РЕЗУЛЬТАТЫ ИСПЫТАНИЙ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignCenter, tmp_str);
    Font.setBold (false);
    Painter.setFont (Font);

//  font.setPixelSize (3);
//  Painter.setFont (font);

    // запоминаем координату по высоте, после которой будет начинаться область результатов
    YResultsTop = y_a + height + 10;


    // вывод подписей внизу отчёта
    // неизвестно заранее, сколько в высоту будут занимать подписи, поэтому сначала находим их размеры, потом отрисовываем
    double podpis_height [4];
    double height_sum = 0;
    height_max = 20;
    width_max  = x_l_right - x_l_mid - 1;
    for (int i=0; i<4; i++)
    {
        if (pReportParamsCommon->Podpis[i].Enabled != true) continue;

        tmp_str = pReportParamsCommon->Podpis[i].RightPart;
        Rect = Painter.boundingRect (QRect(1, 1, width_max*Scale_x, height_max*Scale_y), Qt::AlignLeft | Qt::TextWordWrap, tmp_str);
        podpis_height [i] = Rect.height () / Scale_y;
        height_sum = height_sum + podpis_height [i] + LINE_INTERVAL_3;
    }
    y_a = 297 - 5 - 15 - height_sum;
    for (int i=0; i<4; i++)
    {
        if (pReportParamsCommon->Podpis[i].Enabled != true) continue;

        // вывод левых частей подписей
        x_a = 20 + 2; height = podpis_height [i]; width = x_l_mid - x_l_left - 2;
        tmp_str = pReportParamsCommon->Podpis[i].LeftPart + ":";
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

        // вывод правых частей подписей
        x_a = x_l_mid + 1; height = podpis_height [i]; width = x_l_mid - x_l_left - 1;
        tmp_str = pReportParamsCommon->Podpis[i].RightPart;
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft | Qt::TextWordWrap, tmp_str);

        y_a = y_a + height + LINE_INTERVAL_3;
    }


    // запоминаем координату по высоте, до которой простирается область результатов
    YResultsBottom = 297 - 5 - 15 - height_sum;


    return true;
}

#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
bool TReportToFile :: Pdf_PaintGeneralExpParams (QString argExperimentSchema,
                                                 QString argExperimentMode  ,
                                                 double  argObrazecDiameter ,
                                                 double  argObrazecHeight   ,
                                                 double  argConsPressMpa    ,
                                                 QString argEquipmentName   )
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
/*
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;
*/
    x_a = Pdf_ExperimentSchema_Xa;
    y_a = Pdf_ExperimentSchema_Ya;

    //-------------------------------------------------------------
    // вывод параметров отчёта (одинаковых для всех методов и
    // независящих от результатов обработки) и элементов оформлению
    //-------------------------------------------------------------

    // подготовка
    Pen.setColor (Qt::black);
    Painter.setPen (Pen);

    x_l_right = (210 - 5);                              // координата x (в мм) правого края листа с учётом полей
    x_l_left  = (20);                                   // координата x (в мм) левого  края листа с учётом полей
    x_l_mid   = (x_l_right - x_l_left) / 2 + x_l_left;  // координата x (в мм) середины     листа с учётом полей

    XLRight = x_l_right;
    XLLeft  = x_l_left ;
    XLMid   = x_l_mid  ;

    // вывод текста "схема проведения опыта ..."
    width = x_l_right - x_l_left;
    height = HEIGHT_LINE_1;
    tmp_str = "Схема проведения опыта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
//  tmp_str = pReportParamsCommon->ExperimentSchema;
//  tmp_str = "?????";
    tmp_str = argExperimentSchema;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "режим испытаний ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Режим испытаний: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->ExperimentMode;
    tmp_str = argExperimentMode;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "диаметр образца ..."
    width = (x_l_right - x_l_left) / 2.0;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Диаметр образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
//  tmp_str = QString :: number (pReportParamsCommon->ObrazecDiameter) + " мм";
    tmp_str = QString :: number (argObrazecDiameter) + " мм";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "высота образца ..."
//  width = x_l_right - x_l_left;
//  x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    x_a = x_a + width + 2 + 2;
    width = x_l_right - x_a;
    tmp_str = "Высота образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = QString :: number (pReportParamsCommon->ObrazecHeight) + " мм";
    tmp_str = QString :: number (argObrazecHeight) + " мм";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
/*
    // вывод текста "всестороннее давление ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
//  x_a = x_a + width + 2 + 2;
//  width = x_l_right - x_l_left;
    tmp_str = "Всестороннее давление: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
//  if      (methods_cnt == 1) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_FiC) + " МПа";
//  else if (methods_cnt == 2) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_E50) + " МПа";
//  else                       tmp_str = QString ("____")                                  + " МПа";
    tmp_str = QString :: number (argConsPressMpa) + " МПа";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
*/

    // вывод текста "Оборудование ..."
//  x_a = x_a + width + 2 + 2;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    width = x_l_right - x_l_left;
    tmp_str = "Оборудование: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->EquipmentName;
    tmp_str = argEquipmentName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    return true;
}
#endif /*__DELETED_FRAGMENT__*/

bool TReportToFile :: Pdf_PaintGeneralExpParams (TReportParamsExperimentCommon argParams)
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;

    x_a = Pdf_ExperimentSchema_Xa;
    y_a = Pdf_ExperimentSchema_Ya;

    //-------------------------------------------------------------
    // вывод параметров отчёта (одинаковых для всех методов и
    // независящих от результатов обработки) и элементов оформлению
    //-------------------------------------------------------------

    // подготовка
    Pen.setColor (Qt::black);
    Painter.setPen (Pen);

    x_l_right = (210 - 5);                              // координата x (в мм) правого края листа с учётом полей
    x_l_left  = (20);                                   // координата x (в мм) левого  края листа с учётом полей
    x_l_mid   = (x_l_right - x_l_left) / 2 + x_l_left;  // координата x (в мм) середины     листа с учётом полей

    XLRight = x_l_right;
    XLLeft  = x_l_left ;
    XLMid   = x_l_mid  ;

    // вывод текста "состояние грунта ..."
    width = x_l_right - x_l_left;
    height = HEIGHT_LINE_1;
    tmp_str = "Состояние грунта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = argParams.SoilState;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "схема проведения опыта ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Схема проведения опыта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
//  x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->ExperimentSchema;
//  tmp_str = "?????";
    tmp_str = argParams.Schema;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "режим испытаний ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Режим испытаний: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->ExperimentMode;
    tmp_str = argParams.Mode;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "диаметр образца ..."
    width = (x_l_right - x_l_left) / 2.0;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    tmp_str = "Диаметр образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
//  tmp_str = (QString :: number (argParams.ObrazecDiameter)).replace (".", ",") + " мм";
    tmp_str = ValueTextWithoutFormat (argParams.ObrazecDiameter, "мм");
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "высота образца ..."
//  width = x_l_right - x_l_left;
//  x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    x_a = x_a + width + 2 + 2;
    width = x_l_right - x_a;
    tmp_str = "Высота образца: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = (QString :: number (argParams.ObrazecHeight)).replace (".", ",") + " мм";
    tmp_str = ValueTextWithoutFormat (argParams.ObrazecHeight, "мм");
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
/*
    // вывод текста "всестороннее давление ..."
    width = x_l_right - x_l_left;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
//  x_a = x_a + width + 2 + 2;
//  width = x_l_right - x_l_left;
    tmp_str = "Всестороннее давление: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + rect.width()/scale_x + 2; y_a = rect.y()/scale_y; width = x_l_mid - x_a;
//  if      (methods_cnt == 1) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_FiC) + " МПа";
//  else if (methods_cnt == 2) tmp_str = QString :: number (pReportParamsCommon->ConsPressMpa_E50) + " МПа";
//  else                       tmp_str = QString ("____")                                  + " МПа";
    tmp_str = QString :: number (argConsPressMpa) + " МПа";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
*/

    // вывод текста "Оборудование ..."
//  x_a = x_a + width + 2 + 2;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    width = x_l_right - x_l_left;
    tmp_str = "Оборудование: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->EquipmentName;
    tmp_str = argParams.EquipmentName;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    // вывод текста "Дата проведения эксперимента ..."
//  x_a = x_a + width + 2 + 2;
    x_a = x_l_left + 2; y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    width = x_l_right - x_l_left;
    tmp_str = "Дата проведения эксперимента: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_right - x_a;
//  tmp_str = pReportParamsCommon->EquipmentName;
    tmp_str = argParams.DATE.toString ("dd.MM.yyyy");
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    return true;
}


bool TReportToFile :: Pdf_PaintResultsPrs3_FiC  ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_FiC, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_FiC  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_FiC , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_FiC   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_FiC    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_FiC     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_FiC);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotFiC);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
//  if (methods_cnt == 1)
    {
        double k = 0.55;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
        height_max = height_max * k;
    }
    x_b = x_a;
    y_b = y_a;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;


    // для листа отчёта по Fi, C рисуется также второй график - tau / l
    pPixmap = &(pReportParamsPrs3->PlotFiCDeviatorEpsylon);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = y_a + height + 4;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - y_a - 10;

    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    // вывод числовых результатов расчёта
    {
        int used_experiments_count = 0; // число экспериментов, реально участвующих в отчёте

        // боковая табличка со значениями sigma и tau слева от графика
        width = 35;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop ;
        x_b = x_a + width ;
        y_b = y_a + height;

        QString unit_name_fi = UnitNameWithFormat ("град", pReportParamsPrs3->Format_Fi);
        QString unit_name_c  = UnitNameWithFormat ("кПа" , pReportParamsPrs3->Format_C );
        QString unit_name_p  = UnitNameWithFormat ("кПа" , pReportParamsPrs3->Format_ExperimentData_Pressure);

//      int tbl1_columns_cnt = (!pReportParamsPrs3->ShowPporeFlag) ? 2 : 3;
        int tbl1_columns_cnt = (/*!pReportParamsPrs3->ShowPporeFlag*/1) ? 2 : 3;

//      for (int i = 0; i<2; i++) // 2 столбца значений (для sigma3 и девиатора)
        for (int i = 0; i<tbl1_columns_cnt; i++) // 2 столбца значений (для sigma3 и девиатора), если показывать P поровое - то ещё один
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//          Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml ("<p><b><pre>   &sigma;</pre></b><sub>3</sub>, кПа</p>");
//          else        text_doc.setHtml ("<p><b>&sigma;</b><sub>3</sub><pre>-</pre<p><b>&sigma;</b><sub>3</sub>, кПа</p>");
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, кПа</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, кПа</p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, ") + unit_name_p + QString("</p>"));
            else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
//          QRectF rectf = QRectF (sx_a+1, sy_a/*(sy_a + sy_b)/2+1*/, (sx_b-sx_a-1), (sy_b-sy_a-1)/*((sy_b-sy_a)/2-1)*/);
//          QRectF rectf = QRectF (0.0, 0.0, 10000.0, 1000.0);
//          text_doc.drawContents (&painter, rectf);
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждого эксперимента (один под другим) выводятся значения параметров в рамках
            // эти данные выводятся в порядке возрастания sigma3
            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;
            QList <TReportExperimentData_Prs3> sorted_experiment_data = pReportParamsPrs3->ExperimentData_FiC;
//          std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma);
            used_experiments_count = 0;
//          for (int j=0; (j<ReportParams.ExperimentData.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
            for (int j=0; (j<sorted_experiment_data.count()) && (used_experiments_count<MAX_EXPERIMENTS_COUNT); j++)
            {
                // если данные эксперимента не используются в расчёте Fi, C, то они пропускаются
//              if (!ReportParams.ExperimentData[j].UsedInFiC) continue;
                if (!sorted_experiment_data[j].UsedInFiC) continue;
                used_experiments_count ++ ;

                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//              Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                // вывод значений параметров
/*
                QString str_sigma;    double val_sigma;    int precision_sigma;
                QString str_tau  ;    double val_tau  ;    int precision_tau  ;
                val_sigma       = ValueWithFormat     (sorted_experiment_data[j].Sigma3, "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                val_tau         = ValueWithFormat     (sorted_experiment_data[j].Tau   , "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_sigma = PrecisionWithFormat (                                  "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_tau   = PrecisionWithFormat (                                  "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                str_sigma = QString :: number (val_sigma, 'f', precision_sigma);
                str_tau   = QString :: number (val_tau  , 'f', precision_tau  );
//              if (i == 0) tmp_str = QString::number (ReportParams.ExperimentData[j].Sigma3  );
//              else        tmp_str = QString::number (ReportParams.ExperimentData[j].Deviator);
//              if (i == 0) tmp_str = QString::number (sorted_experiment_data[j].Sigma   );
//              else        tmp_str = QString::number (sorted_experiment_data[j].Tau     );
                if (i == 0) tmp_str = str_sigma;
                else        tmp_str = str_tau  ;
*/
/*
                QString str_sigma3  ;    double val_sigma3  ;    int precision_sigma3  ;
                QString str_deviator;    double val_deviator;    int precision_deviator;
                QString str_p_pore  ;    double val_p_pore  ;    int precision_p_pore  ;

                val_sigma3         = ValueWithFormat     (sorted_experiment_data[j].Sigma3  , "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                val_deviator       = ValueWithFormat     (sorted_experiment_data[j].Deviator, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                val_p_pore         = ValueWithFormat     (sorted_experiment_data[j].Ppore   , "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_sigma3   = PrecisionWithFormat (                                    "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_deviator = PrecisionWithFormat (                                    "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_p_pore   = PrecisionWithFormat (                                    "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                str_sigma3   = QString :: number (val_sigma3  , 'f', precision_sigma3  ).replace (".", ",");
                str_deviator = QString :: number (val_deviator, 'f', precision_deviator).replace (".", ",");
                str_p_pore   = QString :: number (val_p_pore  , 'f', precision_p_pore  ).replace (".", ",");
*/
                QString str_sigma3   = ValueTextWithFormat (sorted_experiment_data[j].Sigma3  , "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                QString str_deviator = ValueTextWithFormat (sorted_experiment_data[j].Deviator, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                QString str_p_pore   = ValueTextWithFormat (sorted_experiment_data[j].Ppore   , "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);

                if      (i == 0) tmp_str = str_sigma3  ;
                else if (i == 1) tmp_str = str_deviator;
                else if (i == 2) tmp_str = (sorted_experiment_data[j].Ppore > 0.0) ? str_p_pore : "-";
                else             tmp_str = "";
//              tmp_str = "bububu";
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//              Pen.setColor (ReportParams.ExperimentData[j].Color);
                Pen.setColor (sorted_experiment_data[j].Color);
                Painter.setPen (Pen);
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
                Pen.setColor (Qt::black);
                Painter.setPen (Pen);
                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }
            x_a = x_b;
            x_b = x_a + width;
        }


        // боковая табличка со значениями результатов Fi и С слева от графика tau / sigma
        int tmp_table_lines_before = 1 + (used_experiments_count > MAX_EXPERIMENTS_COUNT) ? MAX_EXPERIMENTS_COUNT : used_experiments_count;
        x_a = x_l_left + 5;
        y_a = YResultsTop + height * (tmp_table_lines_before) + 10;
        width = 35;
        height = 5;
        x_b = x_a + width ;
        y_b = y_a + height;

        for (int i = 0; i<2; i++) // 2 столбца значений (для Fi и C)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, ") + unit_name_fi + QString("</p>" ));
            else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, ") + unit_name_c  + QString(" </p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // рисуются рамки значений параметров
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод значений результирующих параметров
/*
            QString str_fi;    double val_fi;    int precision_fi;
            QString str_c ;    double val_c ;    int precision_c ;
            val_fi       = ValueWithFormat     (pReportParamsPrs3->Fi, "degree", pReportParamsPrs3->Format_Fi);
            val_c        = ValueWithFormat     (pReportParamsPrs3->C , "kPa"   , pReportParamsPrs3->Format_C );
            precision_fi = PrecisionWithFormat (                       "degree", pReportParamsPrs3->Format_Fi);
            precision_c  = PrecisionWithFormat (                       "kPa"   , pReportParamsPrs3->Format_C );
            str_fi = QString :: number (val_fi, 'f', precision_fi).replace (".", ",");
            str_c  = QString :: number (val_c , 'f', precision_c ).replace (".", ",");
*/
            QString str_fi = ValueTextWithFormat (pReportParamsPrs3->Fi, "degree", pReportParamsPrs3->Format_Fi, false);
            QString str_c  = ValueTextWithFormat (pReportParamsPrs3->C , "kPa"   , pReportParamsPrs3->Format_C , false);

//          if (i == 0) tmp_str = QString::number (pReportParamsPrs3->Fi);
//          else        tmp_str = QString::number (pReportParamsPrs3->C );
            if (i == 0) tmp_str = str_fi;
            else        tmp_str = str_c ;
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width;
        }

        Font.setPixelSize (12);
        Painter.setFont (Font);

    } // конец вывода числовых результатов

    }
    while (false);
    //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  new_page_created = false;

//  Painter.end();

    return true ;
}

bool TReportToFile :: Pdf_PaintResultsPrs3_E50      ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)
/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_E50, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_E50  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_E50 , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_E50   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_E50    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_E50     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_E50);


    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotE50);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод числовых результатов расчёта

    x_a = x_l_left + 5;
    y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
    width = x_l_right - x_a - 5;

    text_doc.setDefaultFont (Font);

    {
        QString e50_lbl_title1_text = "<p>Модуль общей деформации <b>E</b><sub>50</sub>, ";
        QString e50_lbl_title2_text = ":   ";
        QString e50_lbl_title3_text = "</p>";

        double  e50_report_val = fabs (pReportParamsPrs3->E50);
        int     e50_precision = 4;
        QString e50_lbl_unit_text = "";
        e50_lbl_unit_text = UnitNameWithFormat  (                "МПа", pReportParamsPrs3->Format_E50);
        e50_precision     = PrecisionWithFormat (                "МПа", pReportParamsPrs3->Format_E50);
        e50_report_val    = ValueWithFormat     (e50_report_val, "МПа", pReportParamsPrs3->Format_E50);
        text_doc.setHtml (e50_lbl_title1_text + e50_lbl_unit_text + e50_lbl_title2_text + QString::number(e50_report_val, 'f', e50_precision).replace (".", ",") + e50_lbl_title3_text);
    }

    Painter.save ();
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.translate(QPointF(sx_a-3, sy_a-3));
    text_doc.drawContents (&Painter);
    Painter.restore ();

    }
    while (false);
    //-------------------------------------------------------------

    return true ;
}

bool TReportToFile :: Pdf_PaintResultsPrs3_Etangent ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)
/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_ENU, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_ENU  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_ENU , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_ENU   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_ENU    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_ENU     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_ENU);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotEtangent);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод числовых результатов расчёта

    x_a = x_l_left + 5;
    y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
    width = x_l_right - x_a - 5;

    text_doc.setDefaultFont (Font);

    {
        QString e_lbl_title1_text = "<p>Модуль общей деформации <b>E</b>, ";
        QString e_lbl_title2_text = ":   ";
        QString e_lbl_title3_text = "</p>";

        double  e_report_val = fabs (pReportParamsPrs3->Etangent);
        int     e_precision = 4;
        QString e_lbl_unit_text = "";
        e_lbl_unit_text = UnitNameWithFormat  (              "МПа", pReportParamsPrs3->Format_E50);
        e_precision     = PrecisionWithFormat (              "МПа", pReportParamsPrs3->Format_E50);
        e_report_val    = ValueWithFormat     (e_report_val, "МПа", pReportParamsPrs3->Format_E50);
        text_doc.setHtml (e_lbl_title1_text + e_lbl_unit_text + e_lbl_title2_text + QString::number(e_report_val, 'f', e_precision).replace (".", ",") + e_lbl_title3_text);
    }

    Painter.save ();
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.translate(QPointF(sx_a-3, sy_a-3));
    text_doc.drawContents (&Painter);
    Painter.restore ();

    }
    while (false);
    //-------------------------------------------------------------

    return true ;
}

bool TReportToFile :: Pdf_PaintResultsPrs3_Cu       ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)
/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_CU, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_CU  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_CU , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_CU   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_CU    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_CU     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_CU);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotCu);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
//  if (methods_cnt == 1)
    {
        double k = 0.55;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
        height_max = height_max * k;
    }
    x_b = x_a;
    y_b = y_a;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;


    // для листа отчёта по Fi, C рисуется также второй график - tau / l
    pPixmap = &(pReportParamsPrs3->PlotCuDeviatorEpsylon);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = y_a + height + 4;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - y_a - 10;

    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    // вывод числовых результатов расчёта
    {
        int used_experiments_count = 0; // число экспериментов, реально участвующих в отчёте

        // боковая табличка со значениями sigma и tau слева от графика
        width = 35;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop ;
        x_b = x_a + width ;
        y_b = y_a + height;

        QString unit_name_fi = UnitNameWithFormat ("град", pReportParamsPrs3->Format_Fi);
        QString unit_name_c  = UnitNameWithFormat ("кПа" , pReportParamsPrs3->Format_C );
        QString unit_name_p  = UnitNameWithFormat ("кПа" , pReportParamsPrs3->Format_ExperimentData_Pressure);

        for (int i = 0; i<2; i++) // 2 столбца значений (для sigma3 и девиатора)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//          Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml ("<p><b><pre>   &sigma;</pre></b><sub>3</sub>, кПа</p>");
//          else        text_doc.setHtml ("<p><b>&sigma;</b><sub>3</sub><pre>-</pre<p><b>&sigma;</b><sub>3</sub>, кПа</p>");
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, кПа</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, кПа</p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, ") + unit_name_p + QString("</p>"));
            else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
//          QRectF rectf = QRectF (sx_a+1, sy_a/*(sy_a + sy_b)/2+1*/, (sx_b-sx_a-1), (sy_b-sy_a-1)/*((sy_b-sy_a)/2-1)*/);
//          QRectF rectf = QRectF (0.0, 0.0, 10000.0, 1000.0);
//          text_doc.drawContents (&painter, rectf);
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждого эксперимента (один под другим) выводятся значения параметров в рамках
            // эти данные выводятся в порядке возрастания sigma3
            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;
            QList <TReportExperimentData_Prs3> sorted_experiment_data;
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_CU);
//          std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma);
            used_experiments_count = 0;
//          for (int j=0; (j<ReportParams.ExperimentData.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
            for (int j=0; (j<sorted_experiment_data.count()) && (used_experiments_count<MAX_EXPERIMENTS_COUNT); j++)
            {
                // если данные эксперимента не используются в расчёте Fi, C, то они пропускаются
//              if (!ReportParams.ExperimentData[j].UsedInFiC) continue;
                if (!sorted_experiment_data[j].UsedInFiC) continue;
                used_experiments_count ++ ;

                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//              Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                // вывод значений параметров
/*
                QString str_sigma;    double val_sigma;    int precision_sigma;
                QString str_tau  ;    double val_tau  ;    int precision_tau  ;
                val_sigma       = ValueWithFormat     (sorted_experiment_data[j].Sigma3  , "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                val_tau         = ValueWithFormat     (sorted_experiment_data[j].Deviator, "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_sigma = PrecisionWithFormat (                                    "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                precision_tau   = PrecisionWithFormat (                                    "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure);
                str_sigma = QString :: number (val_sigma, 'f', precision_sigma).replace (".", ",");
                str_tau   = QString :: number (val_tau  , 'f', precision_tau  ).replace (".", ",");
*/
                QString str_sigma = ValueTextWithFormat (sorted_experiment_data[j].Sigma3  , "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                QString str_tau   = ValueTextWithFormat (sorted_experiment_data[j].Deviator, "кПа", pReportParamsPrs3->Format_ExperimentData_Pressure, false);

//              if (i == 0) tmp_str = QString::number (ReportParams.ExperimentData[j].Sigma3  );
//              else        tmp_str = QString::number (ReportParams.ExperimentData[j].Deviator);
//              if (i == 0) tmp_str = QString::number (sorted_experiment_data[j].Sigma   );
//              else        tmp_str = QString::number (sorted_experiment_data[j].Tau     );
                if (i == 0) tmp_str = str_sigma;
                else        tmp_str = str_tau  ;
//              tmp_str = "bububu";
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//              Pen.setColor (ReportParams.ExperimentData[j].Color);
                Pen.setColor (sorted_experiment_data[j].Color);
                Painter.setPen (Pen);
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
                Pen.setColor (Qt::black);
                Painter.setPen (Pen);
                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }
            x_a = x_b;
            x_b = x_a + width;
        }


        // боковая табличка со значениями результатов Fi и С слева от графика tau / sigma
        int tmp_table_lines_before = 1 + (used_experiments_count > MAX_EXPERIMENTS_COUNT) ? MAX_EXPERIMENTS_COUNT : used_experiments_count;
        x_a = x_l_left + 5;
        y_a = YResultsTop + height * (tmp_table_lines_before) + 10;
        width = 35;
        height = 5;
        x_b = x_a + width ;
        y_b = y_a + height;

#ifdef __DELETED_FRAGMENT__
        for (int i = 0; i<2; i++) // 2 столбца значений (для Fi и C)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, ") + unit_name_fi + QString("</p>" ));
            else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, ") + unit_name_c  + QString(" </p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // рисуются рамки значений параметров
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод значений результирующих параметров
            QString str_fi;    double val_fi;    int precision_fi;
            QString str_c ;    double val_c ;    int precision_c ;
            val_fi       = ValueWithFormat     (pReportParamsPrs3->Fi, "degree", pReportParamsPrs3->Format_Fi);
            val_c        = ValueWithFormat     (pReportParamsPrs3->C , "kPa"   , pReportParamsPrs3->Format_C );
            precision_fi = PrecisionWithFormat (                       "degree", pReportParamsPrs3->Format_Fi);
            precision_c  = PrecisionWithFormat (                       "kPa"   , pReportParamsPrs3->Format_C );
            str_fi = QString :: number (val_fi, 'f', precision_fi);
            str_c  = QString :: number (val_c , 'f', precision_c );
//          if (i == 0) tmp_str = QString::number (pReportParamsPrs3->Fi);
//          else        tmp_str = QString::number (pReportParamsPrs3->C );
            if (i == 0) tmp_str = str_fi;
            else        tmp_str = str_c ;
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width;
        }
#endif /*__DELETED_FRAGMENT__*/
        for (int i = 0; i<1; i++) // 1 столбец значений (для Cu)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
            QString str_cu_units = UnitNameWithFormat ("kPa", pReportParamsPrs3->Format_Cu);
            text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>Сu   </b>, ") + str_cu_units + QString(" </p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // рисуются рамки значений параметров
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод значений результирующих параметров
//          if (i == 0) tmp_str = QString::number (ReportParams.Fi);
//          else        tmp_str = QString::number (ReportParams.C );
//          tmp_str = QString::number (ReportParams.Cu);
/*
            QString str_cu;    double val_cu;    int precision_cu;
            val_cu       = ValueWithFormat     (pReportParamsPrs3->Cu, "kPa", pReportParamsPrs3->Format_Cu);
            precision_cu = PrecisionWithFormat (                       "kPa", pReportParamsPrs3->Format_Cu);
            str_cu = QString :: number (val_cu, 'f', precision_cu).replace (".", ",");
*/
            QString str_cu = ValueTextWithFormat (pReportParamsPrs3->Cu, "kPa", pReportParamsPrs3->Format_Cu, false);

            tmp_str = str_cu;
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width;
        }

        Font.setPixelSize (12);
        Painter.setFont (Font);

    } // конец вывода числовых результатов

    }
    while (false);
    //-------------------------------------------------------------


    return true ;
}


bool TReportToFile :: Pdf_PaintResultsPrs3_Puasson  ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)
/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_ENU, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_ENU  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_ENU , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_ENU   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_ENU    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_ENU     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_ENU);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotPuasson);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод числовых результатов расчёта

    x_a = x_l_left + 5;
    y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
    width = x_l_right - x_a - 5;

    text_doc.setDefaultFont (Font);

    {
        QString puasson_lbl_title1_text = "<p>Коэффициент Пуассона <b>ν</b>, ";
        QString puasson_lbl_title2_text = ":   ";
        QString puasson_lbl_title3_text = "</p>";

        double  puasson_report_val = fabs (pReportParamsPrs3->Puasson);
        int     puasson_precision = 4;
        QString puasson_lbl_unit_text = "";
        puasson_lbl_unit_text = UnitNameWithFormat  (                    "д.е.", pReportParamsPrs3->Format_PUASSON);
        puasson_precision     = PrecisionWithFormat (                    "д.е.", pReportParamsPrs3->Format_PUASSON);
        puasson_report_val    = ValueWithFormat     (puasson_report_val, "д.е.", pReportParamsPrs3->Format_PUASSON);
        text_doc.setHtml (puasson_lbl_title1_text + puasson_lbl_unit_text + puasson_lbl_title2_text + QString::number(puasson_report_val, 'f', puasson_precision).replace (".", ",") + puasson_lbl_title3_text);
    }

    Painter.save ();
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.translate(QPointF(sx_a-3, sy_a-3));
    text_doc.drawContents (&Painter);
    Painter.restore ();

    }
    while (false);
    //-------------------------------------------------------------

    return true ;
}

bool TReportToFile :: Pdf_PaintResultsPrs3_Eur      ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)
/*
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentSchema_EUR, //QString argExperimentSchema,
                               pReportParamsPrs3->ExperimentMode_EUR  , //QString argExperimentMode  ,
                               pReportParamsPrs3->ObrazecDiameter_EUR , //double  argObrazecDiameter ,
                               pReportParamsPrs3->ObrazecHeight_EUR   , //double  argObrazecHeight   ,
                               pReportParamsPrs3->ConsPressMpa_EUR    , //double  argConsPressMpa    ,
                               pReportParamsPrs3->EquipmentName_EUR     //QString argEquipmentName
                               );
*/
    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_EUR);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotEur);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод числовых результатов расчёта

    x_a = x_l_left + 5;
    y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
    width = x_l_right - x_a - 5;

    text_doc.setDefaultFont (Font);

    {
        QString eur_lbl_title1_text = "<p>Модуль деформации повторного нагружения <b>E</b><sub>ur</sub>, ";
        QString eur_lbl_title2_text = ":   ";
        QString eur_lbl_title3_text = "</p>";

        double  eur_report_val = fabs (pReportParamsPrs3->Eur);
        int     eur_precision = 4;
        QString eur_lbl_unit_text = "";
        eur_lbl_unit_text = UnitNameWithFormat  (                "МПа", pReportParamsPrs3->Format_E50);
        eur_precision     = PrecisionWithFormat (                "МПа", pReportParamsPrs3->Format_E50);
        eur_report_val    = ValueWithFormat     (eur_report_val, "МПа", pReportParamsPrs3->Format_E50);
        text_doc.setHtml (eur_lbl_title1_text + eur_lbl_unit_text + eur_lbl_title2_text + QString::number(eur_report_val, 'f', eur_precision).replace (".", ",") + eur_lbl_title3_text);
    }

    Painter.save ();
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.translate(QPointF(sx_a-3, sy_a-3));
    text_doc.drawContents (&Painter);
    Painter.restore ();

    }
    while (false);
    //-------------------------------------------------------------

    return true ;
}

bool TReportToFile :: Pdf_PaintResultsPrs3_Dilatan  ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsPrs3->ExperimentCommonParams_DILATAN);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsPrs3->PlotDilatan_EpsylonV);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }
    // для дилатансии дополнительно отображается второй график - дeвиатора от epsylon1
    QPixmap *p_graph_deviator = &(pReportParamsPrs3->PlotDilatan_Deviator);
    if (p_graph_deviator == (QPixmap *) 0)
    {
        break;
    }

    // вывод дополнительного графика дeвиатора от epsylon1
    {
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = p_graph_deviator->widthMM  ();
    height = p_graph_deviator->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
    height_max = height_max / 2;    // Здесь доступная высота уменьшается вдвое, потому что у нас будут 2 графика, олдин под другим

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *p_graph_deviator);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;
    }

    // вывод графика
    x_a = x_l_left + 5;
//  y_a = YResultsTop;
    y_a = BottomOfGraph;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
    height_max = height_max / 2;    // Здесь доступная высота уменьшается вдвое, потому что у нас будут 2 графика, олдин под другим

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод числовых результатов расчёта

    x_a = x_l_left + 5;
    y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
    width = x_l_right - x_a - 5;

    text_doc.setDefaultFont (Font);

    {
        QString dilatan_lbl_title1_text = "<p>угол дилатансии <b>Ψ</b>, ";
        QString dilatan_lbl_title2_text = ":   ";
        QString dilatan_lbl_title3_text = "</p>";

        double  dilatan_report_val = fabs (pReportParamsPrs3->Dilatan);
        int     dilatan_precision = 4;
        QString dilatan_lbl_unit_text = "";
        dilatan_lbl_unit_text = UnitNameWithFormat  (                    "°", pReportParamsPrs3->Format_DILATAN);
        dilatan_precision     = PrecisionWithFormat (                    "°", pReportParamsPrs3->Format_DILATAN);
        dilatan_report_val    = ValueWithFormat     (dilatan_report_val, "°", pReportParamsPrs3->Format_DILATAN);
        text_doc.setHtml (dilatan_lbl_title1_text + dilatan_lbl_unit_text + dilatan_lbl_title2_text + QString::number(dilatan_report_val, 'f', dilatan_precision).replace (".", ",") + dilatan_lbl_title3_text);
    }

    Painter.save ();
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.translate(QPointF(sx_a-3, sy_a-3));
    text_doc.drawContents (&Painter);
    Painter.restore ();

    }
    while (false);
    //-------------------------------------------------------------

    return true ;
}

/*------------------------------------------------------------------*/

bool TReportToFile :: Pdf_PaintResultsCmprs ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsCmprs->ExperimentCommonParams);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsCmprs->PlotEpsylonEoed);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
//  if (methods_cnt == 1)
    {
        double k = 0.55;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
        height_max = height_max * k;
    }
    x_b = x_a;
    y_b = y_a;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод результатов расчёта
    {
        int n = pReportParamsCmprs->Pressure.count ();
        if (n > pReportParamsCmprs->Epsylon .count ()) n = pReportParamsCmprs->Epsylon .count ();
        if (n > pReportParamsCmprs->Eoed    .count ()) n = pReportParamsCmprs->Eoed    .count ();

        // боковая табличка с данными эксперимента и результатами по интервалам слева от графика Epsylon (P)
        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа" , pReportParamsCmprs->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е.", pReportParamsCmprs->Format_Epsylon);
        QString unit_name_eoed    = UnitNameWithFormat ("кПа" , pReportParamsCmprs->Format_Eoed   );
        QString unit_name_delta_h = UnitNameWithFormat ("мм"  , pReportParamsCmprs->Format_DeltaH );

        for (int i = 0; i<4; i++) // 4 столбца значений (для P, Epsylon, интервала и Eoed)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//          Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

//          if (i == 0) text_doc.setHtml ("<p><b><pre>   &sigma;</pre></b><sub>3</sub>, кПа</p>");
//          else        text_doc.setHtml ("<p><b>&sigma;</b><sub>3</sub><pre>-</pre<p><b>&sigma;</b><sub>3</sub>, кПа</p>");
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b><sub>3</sub>, кПа</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;<b>&sigma;</b><sub>1</sub>-<b>&sigma;</b><sub>3</sub>, кПа</p>"));

//          if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, кПа</p>"));
//          else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b>, д.е.</p>"));
//          else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, кПа</p>"));
//          else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, кПа</p>"));

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "         ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b>, " ) + unit_name_epsylon + QString("</p>"));
            else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p       + QString("</p>"));
            else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, " ) + unit_name_eoed    + QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
//          QRectF rectf = QRectF (sx_a+1, sy_a/*(sy_a + sy_b)/2+1*/, (sx_b-sx_a-1), (sy_b-sy_a-1)/*((sy_b-sy_a)/2-1)*/);
//          QRectF rectf = QRectF (0.0, 0.0, 10000.0, 1000.0);
//          text_doc.drawContents (&painter, rectf);
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа" , pReportParamsCmprs->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е.", pReportParamsCmprs->Format_Epsylon);
            int precision_eoed    = PrecisionWithFormat ("кПа" , pReportParamsCmprs->Format_Eoed   );

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsCmprs->Pressure[j  ], "кПа" , pReportParamsCmprs->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsCmprs->Epsylon [j  ], "д.е.", pReportParamsCmprs->Format_Epsylon);
                double value_eoed    = ValueWithFormat (pReportParamsCmprs->Eoed    [j  ], "кПа" , pReportParamsCmprs->Format_Eoed   );
                double value_p_1;
                if (j > 0) value_p_1 = ValueWithFormat (pReportParamsCmprs->Pressure[j-1], "кПа" , pReportParamsCmprs->Format_P      );

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      ); //tmp_str = QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon); //tmp_str = QString::number (value_epsylon, 'f', precision_epsylon).replace (".", ",");
                else if (i == 2)
                {
                    if (j == 0)  tmp_str = "-";
                    else         tmp_str = ValueToStrWithFormat (value_p_1    , precision_p      )  //tmp_str = QString::number (value_p_1    , 'f', precision_p      ).replace (".", ",")
                                         + QString ("...")
                                         + ValueToStrWithFormat (value_p      , precision_p      ); //QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                }
                else if (i == 3) tmp_str = ValueToStrWithFormat (value_eoed   , precision_eoed   ); //tmp_str = QString::number (value_eoed   , 'f', precision_eoed   ).replace (".", ",");

                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//              Pen.setColor (ReportParams.ExperimentData[j].Color);
//              Pen.setColor (sorted_experiment_data[j].Color);
//              Painter.setPen (Pen);
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
//              Pen.setColor (Qt::black);
//              Painter.setPen (Pen);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

#ifdef __DELETED_FRAGMENT__
            // для каждого эксперимента (один под другим) выводятся значения параметров в рамках
            // эти данные выводятся в порядке возрастания sigma3
            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;
            QList <TReportExperimentData> sorted_experiment_data = ReportParamsCmprs.ExperimentData;
            std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
//          for (int j=0; (j<ReportParams.ExperimentData.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
//          for (int j=0; (j<sorted_experiment_data.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
            for (int j=0; (j<sorted_experiment_data.count()) && (used_experiments_count<MAX_EXPERIMENTS_COUNT); j++)
            {
                // если данные эксперимента не используются в расчёте Fi, C, то они пропускаются
//              if (!ReportParams.ExperimentData[j].UsedInFiC) continue;
                if (!sorted_experiment_data[j].UsedInFiC) continue;

                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//              Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                // вывод значений параметров
//              if (i == 0) tmp_str = QString::number (ReportParams.ExperimentData[j].Sigma3  );
//              else        tmp_str = QString::number (ReportParams.ExperimentData[j].Deviator);
                if (i == 0) tmp_str = QString::number (sorted_experiment_data[j].Sigma3  );
                else        tmp_str = QString::number (sorted_experiment_data[j].Deviator);
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//              Pen.setColor (ReportParams.ExperimentData[j].Color);
                Pen.setColor (sorted_experiment_data[j].Color);
                Painter.setPen (Pen);
                Painter.drawText(rect, Qt::AlignCenter, tmp_str);
                Pen.setColor (Qt::black);
                Painter.setPen (Pen);
                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }
#endif /*__DELETED_FRAGMENT__*/
/*
            if (i == 1) width = 35;
            else        width = 15;
*/
            if (i == 1) width = 30;
            else        width = 15;

            x_a = x_b;
            x_b = x_a + width;
        }

        // табличка под графиком Epsylon (P) с результатами по выбранному интервалу и Pref
        // Табличка имеет следующий вид:
        // 1-ая строка - 1 столбец заголовка: "Значения для интервала P"
        // 2-ая строка - 2 столбца подзаголовка под столбцом 1-ой строки
        // 3-я строка - 2 столбца с собственно значениями
        // Итого:
        // +-------------------------------+                .
        // \    Значения для интервала P   \                .
        // +------------------+------------+                .
        // \ Интервал P (кПа) \ Eoed (кПа) \                .
        // +------------------+------------+                .
        // \ ##### ... #####  \ #####      \                .
        // +------------------+------------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col_1 = 50;
            double width_col_2 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = BottomOfGraph + 2;
            x_b = x_a + width_col_1 + width_col_2;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Значения для интервала P";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 2-ой строки заголовка (подзаголовок) и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p + QString("</p>"));
//          text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, кПа</p>"));
//          text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, кПа</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
//          tmp_str = "Интервал P, кПа";
//          Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
//          Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
//          text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, кПа</p>"));
//          text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, кПа</p>"));
            text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, ") + unit_name_eoed + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
//          tmp_str = "Eoed, кПа";
//          Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
//          Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ........................................................................
            // рисуются рамки 3-ей строки (строка значений)  и в них выводятся значения
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_p = PrecisionWithFormat (                                  "кПа", pReportParamsCmprs->Format_P);
            double value_p     = ValueWithFormat     (pReportParamsCmprs->Pressure_i  , "кПа", pReportParamsCmprs->Format_P);
            double value_p_1   = ValueWithFormat     (pReportParamsCmprs->Pressure_i_1, "кПа", pReportParamsCmprs->Format_P);

            tmp_str = ValueToStrWithFormat (value_p_1    , precision_p      )     //QString::number (value_p_1, 'f', precision_p).replace (".", ",")
                    + QString ("...")
                    + ValueToStrWithFormat (value_p      , precision_p      );    //QString::number (value_p  , 'f', precision_p).replace (".", ",");
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_eoed = PrecisionWithFormat (                            "кПа", pReportParamsCmprs->Format_Eoed);
            double value_eoed     = ValueWithFormat     (pReportParamsCmprs->Eoed_i, "кПа", pReportParamsCmprs->Format_Eoed);

            tmp_str = ValueToStrWithFormat (value_eoed, precision_eoed);    //QString::number (value_eoed, 'f', precision_eoed).replace (".", ",");
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

        }

        Font.setPixelSize (12);
        Painter.setFont (Font);

        // нижняя табличка с результатами по выбранному Pref ниже таблички результатов по интервалу
        // Табличка имеет следующий вид:
        // 1-ая строка - 1 столбец заголовка: "Значения для Pref"
        // 2-ая строка - 3 столбца подзаголовка под столбцом 1-ой строки
        // 3-я строка - 3 столбца с собственно значениями
        // Итого:
        // +----------------------------------+                .
        // \        Значения для Pref         \                .
        // +------------+------------+--------+                .
        // \ Pref (кПа) \ Eoed (кПа) \    m   \                .
        // +------------+------------+--------+                .
        // \ #####      \ #####      \ #####  \                .
        // +------------+------------+--------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col_3 = 20;
            double width_col_4 = 20;
            double width_col_5 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b + 2;
            x_b = x_a + width_col_3 + width_col_4 + width_col_5;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp; &nbsp; &nbsp; Значения для <b>P</b><sup>ref</sup></p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
//          tmp_str = "Значения для Pref";
//          Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
//          Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 2-ой строки заголовка (подзаголовок) и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_3;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
//          text_doc.setHtml (QString("<p>&nbsp;<b>P</b><sup>ref</sup>, кПа</p>"));
            text_doc.setHtml (QString("<p>&nbsp;<b>P</b><sup>ref</sup>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_4;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
//          text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub><sup>ref</sup>, кПа</p>"));
            text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub><sup>ref</sup>, ") + unit_name_eoed + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_5;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;&nbsp;<b>m</b></p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // ........................................................................
            // рисуются рамки 3-ей строки (строка значений)  и в них выводятся значения
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_3;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_p = PrecisionWithFormat (                          "кПа", pReportParamsCmprs->Format_P);
            double value_p     = ValueWithFormat     (pReportParamsCmprs->Pref, "кПа", pReportParamsCmprs->Format_P);
            tmp_str = ValueToStrWithFormat (value_p,  precision_p);    //QString::number (value_p, 'f', precision_p).replace (".", ",");
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_4;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_eoed = PrecisionWithFormat (                              "кПа", pReportParamsCmprs->Format_Eoed);
            double value_eoed     = ValueWithFormat     (pReportParamsCmprs->Eoed_ref, "кПа", pReportParamsCmprs->Format_Eoed);
            tmp_str = ValueToStrWithFormat (value_eoed, precision_eoed);    //QString::number (value_eoed, 'f', precision_eoed).replace (".", ",");
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_5;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_m = PrecisionWithFormat (                       "", pReportParamsCmprs->Format_m);
            double value_m     = ValueWithFormat     (pReportParamsCmprs->m, "", pReportParamsCmprs->Format_m);
            tmp_str = ValueToStrWithFormat (value_p, precision_p);    //QString::number (value_m, 'f', precision_m).replace (".", ",");
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
        }

        Font.setPixelSize (12);
        Painter.setFont (Font);
    }

    }
    while (false);
    //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  new_page_created = false;

//  Painter.end();

    return true ;
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/

bool TReportToFile :: Pdf_PaintResultsShear ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsShear->ExperimentCommonParams);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    pPixmap = &(pReportParamsShear->PlotFiC);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
//  if (methods_cnt == 1)
    {
        double k = 0.55;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
        height_max = height_max * k;
    }
    x_b = x_a;
    y_b = y_a;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;


    // для листа отчёта по Fi, C рисуется также второй график - tau / l
    pPixmap = &(pReportParamsShear->PlotSigmaEpsylon);
    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = y_a + height + 4;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - y_a - 10;

    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    // вывод числовых результатов расчёта
    {
        int used_experiments_count = 0; // число экспериментов, реально участвующих в отчёте

        // боковая табличка со значениями sigma и tau слева от графика
        width = 35;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop ;
        x_b = x_a + width ;
        y_b = y_a + height;

        QString unit_name_fi = UnitNameWithFormat ("град", pReportParamsShear->Format_Fi);
        QString unit_name_c  = UnitNameWithFormat ("кПа" , pReportParamsShear->Format_C );
        QString unit_name_p  = UnitNameWithFormat ("кПа" , pReportParamsShear->Format_ExperimentData_Pressure);

        for (int i = 0; i<2; i++) // 2 столбца значений (для sigma3 и девиатора)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//          Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml ("<p><b><pre>   &sigma;</pre></b><sub>3</sub>, кПа</p>");
//          else        text_doc.setHtml ("<p><b>&sigma;</b><sub>3</sub><pre>-</pre<p><b>&sigma;</b><sub>3</sub>, кПа</p>");
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, кПа</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, кПа</p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&sigma;</b>, ") + unit_name_p + QString("</p>"));
            else        text_doc.setHtml (QString("<p>&nbsp;<b>&tau;</b><sub>max</sub>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
//          QRectF rectf = QRectF (sx_a+1, sy_a/*(sy_a + sy_b)/2+1*/, (sx_b-sx_a-1), (sy_b-sy_a-1)/*((sy_b-sy_a)/2-1)*/);
//          QRectF rectf = QRectF (0.0, 0.0, 10000.0, 1000.0);
//          text_doc.drawContents (&painter, rectf);
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждого эксперимента (один под другим) выводятся значения параметров в рамках
            // эти данные выводятся в порядке возрастания sigma3
            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;
            QList <TReportExperimentData_Shear> sorted_experiment_data = pReportParamsShear->ExperimentData;
            std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma);
            used_experiments_count = 0;
//          for (int j=0; (j<ReportParams.ExperimentData.count()) && (j<MAX_EXPERIMENTS_COUNT); j++)
            for (int j=0; (j<sorted_experiment_data.count()) && (used_experiments_count<MAX_EXPERIMENTS_COUNT); j++)
            {
                // если данные эксперимента не используются в расчёте Fi, C, то они пропускаются
//              if (!ReportParams.ExperimentData[j].UsedInFiC) continue;
                if (!sorted_experiment_data[j].UsedInFiC) continue;
                used_experiments_count ++ ;

                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
//              Painter.drawLine (sx_a, (sy_a + sy_b) / 2, sx_b, (sy_a + sy_b) / 2);

                // вывод значений параметров
/*
                QString str_sigma;    double val_sigma;    int precision_sigma;
                QString str_tau  ;    double val_tau  ;    int precision_tau  ;
                val_sigma       = ValueWithFormat     (sorted_experiment_data[j].Sigma, "кПа", pReportParamsShear->Format_ExperimentData_Pressure);
                val_tau         = ValueWithFormat     (sorted_experiment_data[j].Tau  , "кПа", pReportParamsShear->Format_ExperimentData_Pressure);
                precision_sigma = PrecisionWithFormat (                                 "кПа", pReportParamsShear->Format_ExperimentData_Pressure);
                precision_tau   = PrecisionWithFormat (                                 "кПа", pReportParamsShear->Format_ExperimentData_Pressure);
                str_sigma = QString :: number (val_sigma, 'f', precision_sigma).replace (".", ",");
                str_tau   = QString :: number (val_tau  , 'f', precision_tau  ).replace (".", ",");
*/
                QString str_sigma = ValueTextWithFormat (sorted_experiment_data[j].Sigma, "кПа", pReportParamsShear->Format_ExperimentData_Pressure, false);
                QString str_tau   = ValueTextWithFormat (sorted_experiment_data[j].Tau  , "кПа", pReportParamsShear->Format_ExperimentData_Pressure, false);

//              if (i == 0) tmp_str = QString::number (ReportParams.ExperimentData[j].Sigma3  );
//              else        tmp_str = QString::number (ReportParams.ExperimentData[j].Deviator);
//              if (i == 0) tmp_str = QString::number (sorted_experiment_data[j].Sigma   );
//              else        tmp_str = QString::number (sorted_experiment_data[j].Tau     );
                if (i == 0) tmp_str = str_sigma;
                else        tmp_str = str_tau  ;
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
//              Pen.setColor (ReportParams.ExperimentData[j].Color);
                Pen.setColor (sorted_experiment_data[j].Color);
                Painter.setPen (Pen);
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);
                Pen.setColor (Qt::black);
                Painter.setPen (Pen);
                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }
            x_a = x_b;
            x_b = x_a + width;
        }


        // боковая табличка со значениями результатов Fi и С слева от графика tau / sigma
        int tmp_table_lines_before = 1 + (used_experiments_count > MAX_EXPERIMENTS_COUNT) ? MAX_EXPERIMENTS_COUNT : used_experiments_count;
        x_a = x_l_left + 5;
        y_a = YResultsTop + height * (tmp_table_lines_before) + 10;
        width = 35;
        height = 5;
        x_b = x_a + width ;
        y_b = y_a + height;

        for (int i = 0; i<2; i++) // 2 столбца значений (для Fi и C)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);
//          if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, град</p>"));
//          else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, кПа </p>"));
            if (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>&phi;</b>, ") + unit_name_fi + QString("</p>" ));
            else        text_doc.setHtml (QString("<p>&nbsp;&nbsp;&nbsp;<b>С    </b>, ") + unit_name_c  + QString(" </p>"));
            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // рисуются рамки значений параметров
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод значений результирующих параметров
/*
            QString str_fi;    double val_fi;    int precision_fi;
            QString str_c ;    double val_c ;    int precision_c ;
            val_fi       = ValueWithFormat     (pReportParamsShear->Fi, "degree", pReportParamsShear->Format_Fi);
            val_c        = ValueWithFormat     (pReportParamsShear->C , "kPa"   , pReportParamsShear->Format_C );
            precision_fi = PrecisionWithFormat (                        "degree", pReportParamsShear->Format_Fi);
            precision_c  = PrecisionWithFormat (                        "kPa"   , pReportParamsShear->Format_C );
            str_fi = QString :: number (val_fi, 'f', precision_fi).replace (".", ",");
            str_c  = QString :: number (val_c , 'f', precision_c ).replace (".", ",");
*/
            QString str_fi = ValueTextWithFormat (pReportParamsShear->Fi, "degree", pReportParamsShear->Format_Fi, false);
            QString str_c  = ValueTextWithFormat (pReportParamsShear->C , "kPa"   , pReportParamsShear->Format_C , false);

//          if (i == 0) tmp_str = QString::number (pReportParamsShear->Fi);
//          else        tmp_str = QString::number (pReportParamsShear->C );
            if (i == 0) tmp_str = str_fi;
            else        tmp_str = str_c ;
            scale (Scale_x, Scale_y, x_a, x_b, y_a+height-3, y_b+height, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width;
        }

        Font.setPixelSize (12);
        Painter.setFont (Font);

    } // конец вывода числовых результатов

    }
    while (false);
    //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  new_page_created = false;

//  Painter.end();

    return true ;
}

bool TReportToFile ::  Pdf_EndPaint ()
{
    Painter.end();

    return true ;
}


/*------------------------------------------------------------------*/

bool TReportToFile :: Pdf_PaintResultsFrozenCmprs ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsFrozenCmprs->ExperimentCommonParams);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
//  pPixmap = &(pReportParamsFrozenCmprs->PlotEpsylonEoed);
    if (!pReportParamsFrozenCmprs->IsThawed) pPixmap = &(pReportParamsFrozenCmprs->PlotEpsylonMfP);
    else                                     pPixmap = &(pReportParamsFrozenCmprs->PlotEpsylonThP);

    if (pPixmap == (QPixmap *) 0)
    {
        break;
    }
/*
    // вывод параметра "Температура проведения эксперимента"
    width = (x_l_right - x_l_left) / 2.0;
    x_a = x_l_left + 2; // y_a = y_a + height + LINE_INTERVAL_1; height = HEIGHT_LINE_1;
    y_a = YResultsTop;
    tmp_str = "Температура проведения опыта: ";
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Rect = Painter.boundingRect (QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);
    Painter.drawText(Rect, Qt::AlignLeft, tmp_str);
    x_a = x_a + Rect.width()/Scale_x + 2; y_a = Rect.y()/Scale_y; width = x_l_mid - x_a;
    tmp_str = pReportParamsFrozenCmprs->Temperature;
    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawText(QRect(sx_a, sy_a, swidth, sheight), Qt::AlignLeft, tmp_str);

    height = HEIGHT_LINE_1;
    YResultsTop += height + LINE_INTERVAL_1;
*/

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;
//  if (methods_cnt == 1)
    {
        double k = 0.55;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
        height_max = height_max * k;
    }
    x_b = x_a;
    y_b = y_a;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод результатов расчёта для варианта без оттаивания
    if (!pReportParamsFrozenCmprs->IsThawed)
    {
        int n = pReportParamsFrozenCmprs->Pressure .count ();
        if (n > pReportParamsFrozenCmprs->Epsylon_f.count ()) n = pReportParamsFrozenCmprs->Epsylon_f.count ();
        if (n > pReportParamsFrozenCmprs->mf       .count ()) n = pReportParamsFrozenCmprs->mf       .count ();

        // боковая табличка с данными эксперимента и результатами по интервалам слева от графика Epsylon (P)
        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е." , pReportParamsFrozenCmprs->Format_Epsylon);
        QString unit_name_delta_h = UnitNameWithFormat ("мм"   , pReportParamsFrozenCmprs->Format_DeltaH );
        QString unit_name_ef      = UnitNameWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_Ef     );
        QString unit_name_mf      = UnitNameWithFormat ("кПа-1", pReportParamsFrozenCmprs->Format_mf     );

        for (int i = 0; i<4; i++) // 4 столбца значений (для P, Epsylon, интервала и mf)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "         ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b>, " ) + unit_name_epsylon + QString("</p>"));
            else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p       + QString("</p>"));
            else if (i == 4) text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>f</sub>, "   ) + unit_name_ef      + QString("</p>"));
            else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;<b>m</b><sub>f</sub>, "   ) + unit_name_mf      + QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е." , pReportParamsFrozenCmprs->Format_Epsylon);
            int precision_ef      = PrecisionWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_Ef     );
            int precision_mf      = PrecisionWithFormat ("кПа-1", pReportParamsFrozenCmprs->Format_mf     );

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsFrozenCmprs->Pressure [j  ], "кПа" , pReportParamsFrozenCmprs->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsFrozenCmprs->Epsylon_f[j  ], "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
                double value_mf      = ValueWithFormat (pReportParamsFrozenCmprs->mf       [j  ], "кПа-1" , pReportParamsFrozenCmprs->Format_mf   );
                double value_p_1;
                if (j > 0) value_p_1 = ValueWithFormat (pReportParamsFrozenCmprs->Pressure[j-1], "кПа" , pReportParamsFrozenCmprs->Format_P      );

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      ); //QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon); //QString::number (value_epsylon, 'f', precision_epsylon).replace (".", ",");
                else if (i == 2)
                {
                    if (j == 0)  tmp_str = "-";
                    else         tmp_str = ValueToStrWithFormat (value_p_1    , precision_p      ) //QString::number (value_p_1    , 'f', precision_p      ).replace (".", ",")
                                         + QString ("...")
                                         + ValueToStrWithFormat (value_p      , precision_p      ); //QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                }
                else if (i == 3) tmp_str = ValueToStrWithFormat (value_mf     , precision_mf     ); //QString::number (value_mf     , 'f', precision_mf     ).replace (".", ",");

                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

            if      (i == 1) width = 30;
            else if (i == 2) width = 15+2;
            else             width = 15;

            x_a = x_b;
            x_b = x_a + width;
        }

        // табличка под графиком Epsylon (P) с результатами по выбранному интервалу и Pref
        // Табличка имеет следующий вид:
        // 1-ая строка - 1 столбец заголовка: "Значения для интервала P"
        // 2-ая строка - 2 столбца подзаголовка под столбцом 1-ой строки
        // 3-я строка - 2 столбца с собственно значениями
        // Итого:
        // +-------------------------------+                .
        // \    Значения для интервала P   \                .
        // +------------------+------------+                .
        // \ Интервал P (кПа) \ mf (кПа-1) \                .
        // +------------------+------------+                .
        // \ ##### ... #####  \ #####      \                .
        // +------------------+------------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col_1 = 50;
            double width_col_2 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = BottomOfGraph + 2;
            x_b = x_a + width_col_1 + width_col_2;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Значения для интервала P";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 2-ой строки заголовка (подзаголовок) и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;<b>m</b><sub>f</sub>   , ") + unit_name_mf  + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // ........................................................................
            // рисуются рамки 3-ей строки (строка значений)  и в них выводятся значения
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_p = PrecisionWithFormat (                                        "кПа", pReportParamsFrozenCmprs->Format_P);
            double value_p     = ValueWithFormat     (pReportParamsFrozenCmprs->Pressure_i  , "кПа", pReportParamsFrozenCmprs->Format_P);
            double value_p_1   = ValueWithFormat     (pReportParamsFrozenCmprs->Pressure_i_1, "кПа", pReportParamsFrozenCmprs->Format_P);

//          tmp_str = QString::number (value_p_1, 'f', precision_p).replace (".", ",")
//                  + QString ("...")
//                  + QString::number (value_p  , 'f', precision_p).replace (".", ",");
            tmp_str = ValueToStrWithFormat (value_p_1, precision_p)
                    + QString ("...")
                    + ValueToStrWithFormat (value_p  , precision_p);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_ef   = PrecisionWithFormat (                                  "кПа"  , pReportParamsFrozenCmprs->Format_Ef  );
            double value_ef       = ValueWithFormat     (pReportParamsFrozenCmprs->Ef_i  , "кПа"  , pReportParamsFrozenCmprs->Format_Ef  );
            int    precision_mf   = PrecisionWithFormat (                                  "кПа-1", pReportParamsFrozenCmprs->Format_mf  );
            double value_mf       = ValueWithFormat     (pReportParamsFrozenCmprs->mf_i  , "кПа-1", pReportParamsFrozenCmprs->Format_mf  );

//          tmp_str = QString::number (value_mf  , 'f', precision_mf  ).replace (".", ",");
            tmp_str = ValueToStrWithFormat (value_mf, precision_mf);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

        }

    }

    // вывод результатов расчёта для варианта с оттаиванием
    else // if (pReportParamsFrozenCmprs->IsThawed)
    {
        int n = pReportParamsFrozenCmprs->Pressure         .count ();
        if (n > pReportParamsFrozenCmprs->Epsylon_f        .count ()) n = pReportParamsFrozenCmprs->Epsylon_f        .count ();
        if (n > pReportParamsFrozenCmprs->Epsylon_th       .count ()) n = pReportParamsFrozenCmprs->Epsylon_th       .count ();
        if (n > pReportParamsFrozenCmprs->DeltaH           .count ()) n = pReportParamsFrozenCmprs->DeltaH           .count ();
        if (n > pReportParamsFrozenCmprs->FrozenThawedState.count ()) n = pReportParamsFrozenCmprs->FrozenThawedState.count ();

        // боковая табличка с данными эксперимента и результатами по интервалам слева от графика Epsylon (P)
        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е." , pReportParamsFrozenCmprs->Format_Epsylon);
        QString unit_name_delta_h = UnitNameWithFormat ("мм"   , pReportParamsFrozenCmprs->Format_DeltaH );
        QString unit_name_ath     = UnitNameWithFormat ("кПа-1", pReportParamsFrozenCmprs->Format_Ath    );
        QString unit_name_mth     = UnitNameWithFormat ("кПа-1", pReportParamsFrozenCmprs->Format_mth    );

        for (int i = 0; i<4; i++) // 4 столбца значений (для P, deltaH, Epsylon и состояния грунта)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "                     ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&Delta;H</b>, "              ) + unit_name_delta_h + QString("</p>"));
            else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b><sub>th</sub>, ") + unit_name_epsylon + QString("</p>"));
            else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;сост. грунта"                         ) +                     QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа"  , pReportParamsFrozenCmprs->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е." , pReportParamsFrozenCmprs->Format_Epsylon);
            int precision_delta_h = PrecisionWithFormat ("мм"   , pReportParamsFrozenCmprs->Format_DeltaH );

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsFrozenCmprs->Pressure  [j  ], "кПа" , pReportParamsFrozenCmprs->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsFrozenCmprs->Epsylon_th[j  ], "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
                double value_delta_h = ValueWithFormat (pReportParamsFrozenCmprs->DeltaH    [j  ], "мм"  , pReportParamsFrozenCmprs->Format_DeltaH );

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      );
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_delta_h, precision_delta_h);
                else if (i == 2) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon);
                else if (i == 3) tmp_str = pReportParamsFrozenCmprs->FrozenThawedState [j];
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

            if      (i == 2) width = 30;
            else             width = 15;

            x_a = x_b;
            x_b = x_a + width;
        }

        // табличка под графиком Epsylon (P) с результатами по Ath и mth
        // Табличка имеет следующий вид:
        // +-------------------------------+                .
        // \   Относительная деформация    \                .
        // \   (коэффициент) оттаивания,   \                .
        // \           Ath                 \                .
        // +------------------+------------+                .
        // \ #####                         \                .
        // +------------------+------------+                .
        // \    Коэффициент сжимаемости    \                .
        // \   при оттаивании, mth (###)   \                .
        // +------------------+------------+                .
        // \ #####                         \                .
        // +------------------+------------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col   = 50 + 20;
//          double width_col_1 = 50;
//          double width_col_2 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = BottomOfGraph + 2;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Относительная деформация";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 2-ой строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "(коэффициент) оттаивания,";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 3-й строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = " Ath ";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ........................................................................
            // рисуются рамки 4-ой строки (строка значений Ath) и в них выводится значение
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_ath = PrecisionWithFormat (                               "д.е.", pReportParamsFrozenCmprs->Format_Ath);
            double value_ath     = ValueWithFormat     (pReportParamsFrozenCmprs->Ath, "д.е.", pReportParamsFrozenCmprs->Format_Ath);
            tmp_str = ValueToStrWithFormat (value_ath, precision_ath);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 5-ой строки заголовка mth и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Коэффициент сжимаемости";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 6-й строки заголовка mth и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "при оттаивании, mth (" + unit_name_mth + ")";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ........................................................................
            // рисуются рамки 7-ой строки (строка значений mth) и в них выводится значение
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_mth = PrecisionWithFormat (                               "кПа-1", pReportParamsFrozenCmprs->Format_mth);
            double value_mth     = ValueWithFormat     (pReportParamsFrozenCmprs->mth, "кПа-1", pReportParamsFrozenCmprs->Format_mth);
            tmp_str = ValueToStrWithFormat (value_mth, precision_mth);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);







/*
            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;<b>m</b><sub>f</sub>   , ") + unit_name_mf  + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
*/
        }

    }

    }
    while (false);
    //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  new_page_created = false;

//  Painter.end();

    return true ;
}

/*------------------------------------------------------------------*/

bool TReportToFile :: Pdf_PaintResultsSlump ()
{
    double x_a , x_b , y_a , y_b , height , width ;
    double sx_a, sx_b, sy_a, sy_b, sheight, swidth;
    double x_l_right, x_l_mid, x_l_left;
    QString  tmp_str;
    int height_min;
    int height_max;
    int width_min ;
    int width_max ;
    QTextDocument text_doc;

    x_l_right = XLRight;
    x_l_left  = XLLeft ;
    x_l_mid   = XLMid  ;

    Q_UNUSED (x_l_mid)

    // печать обобщённых данных, касающихся данного расчёта в верхней части листа
    Pdf_PaintGeneralExpParams (pReportParamsSlump->ExperimentCommonParams);

    //-------------------------------------------------------------
    // вывод собственно результатов испытаний
    //-------------------------------------------------------------
    do
    {
    int scale_iteration_count = 0;

    // проверка наличия достоверных окончательных результатов по текущему методу обработки
    // попутно производится запись изображения графика текущего метода в переменную ppixmap
    switch (pReportParamsSlump->ProcessData.Scheme)
    {
        case spcExpType_SLUMP :: scheme_ONE_CURVE:       pPixmap = &(pReportParamsSlump->PlotEpsylonSigma_OneCurve);
             break;
        case spcExpType_SLUMP :: scheme_TWO_CURVE:       pPixmap = &(pReportParamsSlump->PlotEpsylonSigma_TwoCurve);
             break;
        case spcExpType_SLUMP :: scheme_COMBINED :       pPixmap = &(pReportParamsSlump->PlotEpsylonSigma_Combined);
             break;
        case spcExpType_SLUMP :: scheme_FOUR_FIVE_CURVE: pPixmap = &(pReportParamsSlump->PlotEpsylonSigma_FourFiveCurve);
             break;
        default:                                         pPixmap = (QPixmap *) 0;
    }
    if (pPixmap == (QPixmap *) 0)
    {
        // если графика, отображающего результаты расчёта нет, считаем, что расчёт произведён не был
        break;
    }

    // вывод графика
    x_a = x_l_left + 5;
    y_a = YResultsTop;
    width  = pPixmap->widthMM  ();
    height = pPixmap->heightMM ();

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    // дополнительные ограничения на размеры графика
    // - ограничение размеров графика там, где под ним выводятся результирующие данные,
    // - масштабирование размеров графика для тех вариантов, где кроме графика сбоку выводится таблица
    if (0);
    else if (pReportParamsSlump->ProcessData.Scheme == spcExpType_SLUMP :: scheme_ONE_CURVE)
    {
        width_min  = 50;
        width_max  = x_l_right - x_l_left - 20;
        height_min = 50;
        height_max = YResultsBottom - YResultsTop - 15;    // место для одной строки под графиком - eps_sl
    }
    else if (pReportParamsSlump->ProcessData.Scheme == spcExpType_SLUMP :: scheme_TWO_CURVE)
    {
        double k = 0.75;
        x_a = x_a + (x_l_right - x_l_left) * (1.0 - k);
        width_max  = width_max  * k;
//      height_max = height_max * k;
        height_max = YResultsBottom - YResultsTop - 25;    // место для двух строк под графиком - eps_sl и p_sl
    }
    x_b = x_a;
    y_b = y_a;

    width_min  = 50;
    width_max  = x_l_right - x_l_left - 20;
    height_min = 50;
    height_max = YResultsBottom - YResultsTop - 10;

    bool flag_w_hi = false;
    bool flag_w_lo = false;
    bool flag_h_hi = false;
    bool flag_h_lo = false;
    double k_scale = width / height;
    scale_iteration_count = 0;
    while (!(flag_w_hi && flag_w_lo && flag_h_hi && flag_h_lo) && (scale_iteration_count < 10))
    {
        // проход по всем ограничениям на размеры графика и попытка втиснуться в них с соблюдением пропорций
        if ((width <= width_max) && (width >= width_min) && (height <= height_max) && (height >= height_min)) break;
        if (width  > width_max ) {width  = width_max ; flag_w_hi = true; if (!flag_h_lo) height = width  / k_scale;}
        if (width  < width_min ) {width  = width_min ; flag_w_lo = true; if (!flag_h_hi) height = width  / k_scale;}
        if (height > height_max) {height = height_max; flag_h_hi = true; if (!flag_w_lo) width  = height * k_scale;}
        if (height < height_min) {height = height_min; flag_h_lo = true; if (!flag_w_hi) width  = height * k_scale;}
        scale_iteration_count ++ ;
    }
    if (width  > width_max ) width  = width_max ;
    if (height > height_max) height = height_max;
    if (width  < width_min ) width  = width_min ;
    if (height < height_min) height = height_min;

    scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
    Painter.drawPixmap (sx_a, sy_a, swidth, sheight, *pPixmap);
    Painter.drawRect   (sx_a-1, sy_a-1, swidth+1, sheight+1);

    BottomOfGraph = y_a + height + 1;

    // вывод результатов расчёта для варианта расчёта по одной кривой
    if (pReportParamsSlump->ProcessData.Scheme == spcExpType_SLUMP :: scheme_ONE_CURVE)
    {
        x_a = x_l_left + 5;
        y_a = y_a + height + 1 + 2; height = HEIGHT_LINE_1;
        width = x_l_right - x_a - 5;

        text_doc.setDefaultFont (Font);

        {
            QString eur_lbl_title1_text = "<p>Относительная просадочность грунта <b>ε</b><sub>sl</sub>, ";
            QString eur_lbl_title2_text = ":   ";
            QString eur_lbl_title3_text = "</p>";

            double  eur_report_val = fabs (pReportParamsSlump->ProcessData.EpsylonSl_d_ed);
            int     eur_precision = 4;
            QString eur_lbl_unit_text = "";
            eur_lbl_unit_text = UnitNameWithFormat  (                "д.ед.", pReportParamsSlump->Format_Epsylon);
            eur_precision     = PrecisionWithFormat (                "д.ед.", pReportParamsSlump->Format_Epsylon);
            eur_report_val    = ValueWithFormat     (eur_report_val, "д.ед.", pReportParamsSlump->Format_Epsylon);
            text_doc.setHtml (eur_lbl_title1_text + eur_lbl_unit_text + eur_lbl_title2_text + QString::number(eur_report_val, 'f', eur_precision).replace (".", ",") + eur_lbl_title3_text);
        }

        Painter.save ();
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.translate(QPointF(sx_a-3, sy_a-3));
        text_doc.drawContents (&Painter);
        Painter.restore ();

#ifdef __DELETED_FRAGMENT__

!!!ATT!!! этот фрагмент остаётся пока здесь, чтобы служить отправной точкой в
          случае если в отчёте потребуется произвести аналогичную доработку
          17.02.2022 г.

        // табличка под графиком Epsylon (P) с результатами по выбранному интервалу и Pref
        // Табличка имеет следующий вид:
        // 1-ая строка - 1 столбец заголовка: "Значения для интервала P"
        // 2-ая строка - 2 столбца подзаголовка под столбцом 1-ой строки
        // 3-я строка - 2 столбца с собственно значениями
        // Итого:
        // +-------------------------------+                .
        // \    Значения для интервала P   \                .
        // +------------------+------------+                .
        // \ Интервал P (кПа) \ mf (кПа-1) \                .
        // +------------------+------------+                .
        // \ ##### ... #####  \ #####      \                .
        // +------------------+------------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col_1 = 50;
            double width_col_2 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = BottomOfGraph + 2;
            x_b = x_a + width_col_1 + width_col_2;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Значения для интервала P";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 2-ой строки заголовка (подзаголовок) и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;<b>m</b><sub>f</sub>   , ") + unit_name_mf  + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // ........................................................................
            // рисуются рамки 3-ей строки (строка значений)  и в них выводятся значения
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_p = PrecisionWithFormat (                                  "кПа", pReportParamsSlump->Format_P);
            double value_p     = ValueWithFormat     (pReportParamsSlump->Pressure_i  , "кПа", pReportParamsSlump->Format_P);
            double value_p_1   = ValueWithFormat     (pReportParamsSlump->Pressure_i_1, "кПа", pReportParamsSlump->Format_P);

//          tmp_str = QString::number (value_p_1, 'f', precision_p).replace (".", ",")
//                  + QString ("...")
//                  + QString::number (value_p  , 'f', precision_p).replace (".", ",");
            tmp_str = ValueToStrWithFormat (value_p_1, precision_p)
                    + QString ("...")
                    + ValueToStrWithFormat (value_p  , precision_p);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_ef   = PrecisionWithFormat (                            "кПа"  , pReportParamsSlump->Format_Ef  );
            double value_ef       = ValueWithFormat     (pReportParamsSlump->Ef_i  , "кПа"  , pReportParamsSlump->Format_Ef  );
            int    precision_mf   = PrecisionWithFormat (                            "кПа-1", pReportParamsSlump->Format_mf  );
            double value_mf       = ValueWithFormat     (pReportParamsSlump->mf_i  , "кПа-1", pReportParamsSlump->Format_mf  );

//          tmp_str = QString::number (value_mf  , 'f', precision_mf  ).replace (".", ",");
            tmp_str = ValueToStrWithFormat (value_mf, precision_mf);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

        }
#endif /*__DELETED_FRAGMENT__*/

    }

    // вывод результатов расчёта для варианта расчёта по двум кривым
    else if (pReportParamsSlump->ProcessData.Scheme == spcExpType_SLUMP :: scheme_TWO_CURVE)
    {
        // боковая табличка с зависимостью относительной просадочности от давления слева от графика Epsylon (P)

        int n = pReportParamsSlump->ProcessData.EpsylonSl_P.count ();

        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа" , pReportParamsSlump->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е.", pReportParamsSlump->Format_Epsylon);

        for (int i = 0; i<2; i++) // 2 столбца значений (для P, Epsylon)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "                      ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b><sub>sl</sub>, " ) + unit_name_epsylon + QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа" , pReportParamsSlump->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е.", pReportParamsSlump->Format_Epsylon);

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsSlump->ProcessData.EpsylonSl_P [j  ].P_kPa         , "кПа"   , pReportParamsSlump->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsSlump->ProcessData.EpsylonSl_P [j  ].EpsylonSl_d_ed, "д.е."  , pReportParamsSlump->Format_Epsylon);

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      );
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon);

                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

            if      (i == 1) width = 30;
            else if (i == 2) width = 15+2;

            x_a = x_b;
            x_b = x_a + width;

        }

        x_a = x_l_left + 5;
        y_a = BottomOfGraph + 1; height = HEIGHT_LINE_1;
        width = x_l_right - x_a - 5;

        text_doc.setDefaultFont (Font);

        {
            QString eur_lbl_title1_text = "<p>Начальное просадочное давление <b>P</b><sub>sl</sub>, ";
            QString eur_lbl_title2_text = ":   ";
            QString eur_lbl_title3_text = "</p>";

            double  eur_report_val = fabs (pReportParamsSlump->ProcessData.Psl_kPa);
            int     eur_precision = 4;
            QString eur_lbl_unit_text = "";
            eur_lbl_unit_text = UnitNameWithFormat  (                "кПа", pReportParamsSlump->Format_P);
            eur_precision     = PrecisionWithFormat (                "кПа", pReportParamsSlump->Format_P);
            eur_report_val    = ValueWithFormat     (eur_report_val, "кПа", pReportParamsSlump->Format_P);
            text_doc.setHtml (eur_lbl_title1_text + eur_lbl_unit_text + eur_lbl_title2_text + QString::number(eur_report_val, 'f', eur_precision).replace (".", ",") + eur_lbl_title3_text);
        }

        Painter.save ();
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.translate(QPointF(sx_a-3, sy_a-3));
        text_doc.drawContents (&Painter);
        Painter.restore ();

        x_a = x_l_left + 5;
        y_a = y_a + height; height = HEIGHT_LINE_1 + 1;
        width = x_l_right - x_a - 5;

        {
            QString eur_lbl_title1_text = "<p>Относительная просадочность грунта <b>ε</b><sub>sl</sub>, ";
            QString eur_lbl_title2_text = ":   ";
            QString eur_lbl_title3_text = "</p>";

            double  eur_report_val = fabs (pReportParamsSlump->ProcessData.EpsylonSl_d_ed);
            int     eur_precision = 4;
            QString eur_lbl_unit_text = "";
            eur_lbl_unit_text = UnitNameWithFormat  (                "д.ед.", pReportParamsSlump->Format_Epsylon);
            eur_precision     = PrecisionWithFormat (                "д.ед.", pReportParamsSlump->Format_Epsylon);
            eur_report_val    = ValueWithFormat     (eur_report_val, "д.ед.", pReportParamsSlump->Format_Epsylon);
            text_doc.setHtml (eur_lbl_title1_text + eur_lbl_unit_text + eur_lbl_title2_text + QString::number(eur_report_val, 'f', eur_precision).replace (".", ",") + eur_lbl_title3_text);
        }

        Painter.save ();
        scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
        Painter.translate(QPointF(sx_a-3, sy_a-3));
        text_doc.drawContents (&Painter);
        Painter.restore ();

/*
!!!ATT!!! этот фрагмент остаётся пока здесь, чтобы служить отправной точкой в
          случае если в отчёте потребуется произвести аналогичную доработку
          17.02.2022 г.

        int n = pReportParamsSlump->Pressure.count ();
        if (n > pReportParamsSlump->Epsylon .count ()) n = pReportParamsSlump->Epsylon .count ();
        if (n > pReportParamsSlump->Eoed    .count ()) n = pReportParamsSlump->Eoed    .count ();

        // боковая табличка с данными эксперимента и результатами по интервалам слева от графика Epsylon (P)
        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа" , pReportParamsSlump->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е.", pReportParamsSlump->Format_Epsylon);
        QString unit_name_eoed    = UnitNameWithFormat ("кПа" , pReportParamsSlump->Format_Eoed   );
        QString unit_name_delta_h = UnitNameWithFormat ("мм"  , pReportParamsSlump->Format_DeltaH );

        for (int i = 0; i<4; i++) // 4 столбца значений (для P, Epsylon, интервала и Eoed)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "         ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b>, " ) + unit_name_epsylon + QString("</p>"));
            else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p       + QString("</p>"));
            else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;<b>E</b><sub>oed</sub>, " ) + unit_name_eoed    + QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа" , pReportParamsSlump->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е.", pReportParamsSlump->Format_Epsylon);
            int precision_eoed    = PrecisionWithFormat ("кПа" , pReportParamsSlump->Format_Eoed   );

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsSlump->Pressure [j  ], "кПа"   , pReportParamsSlump->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsSlump->Epsylon  [j  ], "д.е."  , pReportParamsSlump->Format_Epsylon);
                double value_eoed    = ValueWithFormat (pReportParamsSlump->Eoed     [j  ], "кПа"   , pReportParamsSlump->Format_Eoed   );
                double value_p_1;
                if (j > 0) value_p_1 = ValueWithFormat (pReportParamsSlump->Pressure[j-1], "кПа" , pReportParamsSlump->Format_P      );

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      ); //QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon); //QString::number (value_epsylon, 'f', precision_epsylon).replace (".", ",");
                else if (i == 2)
                {
                    if (j == 0)  tmp_str = "-";
                    else         tmp_str = ValueToStrWithFormat (value_p_1    , precision_p      ) //QString::number (value_p_1    , 'f', precision_p      ).replace (".", ",")
                                         + QString ("...")
                                         + ValueToStrWithFormat (value_p      , precision_p      ); //QString::number (value_p      , 'f', precision_p      ).replace (".", ",");
                }
                else if (i == 3) tmp_str = ValueToStrWithFormat (value_eoed   , precision_eoed   ); //tmp_str = QString::number (value_eoed   , 'f', precision_eoed   ).replace (".", ",");

                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

            if      (i == 1) width = 30;
            else if (i == 2) width = 15+2;
            else             width = 15;

            x_a = x_b;
            x_b = x_a + width;
        }
*/
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! этот фрагмент остаётся пока здесь, чтобы служить отправной точкой в
          случае если в отчёте потребуется произвести аналогичную доработку
          17.02.2022 г.

        int n = pReportParamsSlump->Pressure         .count ();
        if (n > pReportParamsSlump->Epsylon_f        .count ()) n = pReportParamsSlump->Epsylon_f        .count ();
        if (n > pReportParamsSlump->Epsylon_th       .count ()) n = pReportParamsSlump->Epsylon_th       .count ();
        if (n > pReportParamsSlump->DeltaH           .count ()) n = pReportParamsSlump->DeltaH           .count ();
        if (n > pReportParamsSlump->FrozenThawedState.count ()) n = pReportParamsSlump->FrozenThawedState.count ();

        // боковая табличка с данными эксперимента и результатами по интервалам слева от графика Epsylon (P)
        width = 35;
        width = 15;
        height = 5;
        x_a = x_l_left + 5;
        y_a = YResultsTop;
        x_b = x_a + width ;
        y_b = y_a + height;

        Font.setPixelSize (10);
        Painter.setFont (Font);

        QString unit_name_p       = UnitNameWithFormat ("кПа"  , pReportParamsSlump->Format_P      );
        QString unit_name_epsylon = UnitNameWithFormat ("д.е." , pReportParamsSlump->Format_Epsylon);
        QString unit_name_delta_h = UnitNameWithFormat ("мм"   , pReportParamsSlump->Format_DeltaH );
        QString unit_name_ath     = UnitNameWithFormat ("кПа-1", pReportParamsSlump->Format_Ath    );
        QString unit_name_mth     = UnitNameWithFormat ("кПа-1", pReportParamsSlump->Format_mth    );

        for (int i = 0; i<4; i++) // 4 столбца значений (для P, deltaH, Epsylon и состояния грунта)
        {
            // рисуются рамки заголовка
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

            // вывод надписи заголовка
            text_doc.setDefaultFont (Font);

            if      (i == 0) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>P</b>, "                     ) + unit_name_p       + QString("</p>"));
            else if (i == 1) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&Delta;H</b>, "              ) + unit_name_delta_h + QString("</p>"));
            else if (i == 2) text_doc.setHtml (QString("<p>&nbsp;&nbsp;<b>&epsilon;</b><sub>th</sub>, ") + unit_name_epsylon + QString("</p>"));
            else if (i == 3) text_doc.setHtml (QString("<p>&nbsp;сост. грунта"                         ) +                     QString("</p>"));

            Painter.save ();
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            // для каждой точки данных эксперимента (один под другим) выводятся
            // значения параметров в рамках

            double tmp_y_a = y_a     + height;
            double tmp_y_b = tmp_y_a + height;

            int precision_p       = PrecisionWithFormat ("кПа"  , pReportParamsSlump->Format_P      );
            int precision_epsylon = PrecisionWithFormat ("д.е." , pReportParamsSlump->Format_Epsylon);
            int precision_delta_h = PrecisionWithFormat ("мм"   , pReportParamsSlump->Format_DeltaH );

            for (int j=0; j<n; j++)
            {
                // рисуются рамки значений параметров для каждого эксперимента
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
                Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
                Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
                Painter.drawLine (sx_a, sy_b, sx_b, sy_b);

                // выводятся значения
                double value_p       = ValueWithFormat (pReportParamsSlump->Pressure  [j  ], "кПа" , pReportParamsSlump->Format_P      );
                double value_epsylon = ValueWithFormat (pReportParamsSlump->Epsylon_th[j  ], "д.е.", pReportParamsSlump->Format_Epsylon);
                double value_delta_h = ValueWithFormat (pReportParamsSlump->DeltaH    [j  ], "мм"  , pReportParamsSlump->Format_DeltaH );

                if      (i == 0) tmp_str = ValueToStrWithFormat (value_p      , precision_p      );
                else if (i == 1) tmp_str = ValueToStrWithFormat (value_delta_h, precision_delta_h);
                else if (i == 2) tmp_str = ValueToStrWithFormat (value_epsylon, precision_epsylon);
                else if (i == 3) tmp_str = pReportParamsSlump->FrozenThawedState [j];
                scale (Scale_x, Scale_y, x_a, x_b, tmp_y_a-3, tmp_y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
                Rect = QRect (sx_a+1, (sy_a + sy_b)/2+1, (sx_b-sx_a-1), ((sy_b-sy_a)/2-1));
                Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

                tmp_y_a = tmp_y_a + height;
                tmp_y_b = tmp_y_a + height;
            }

            if      (i == 2) width = 30;
            else             width = 15;

            x_a = x_b;
            x_b = x_a + width;
        }

        // табличка под графиком Epsylon (P) с результатами по Ath и mth
        // Табличка имеет следующий вид:
        // +-------------------------------+                .
        // \   Относительная деформация    \                .
        // \   (коэффициент) оттаивания,   \                .
        // \           Ath                 \                .
        // +------------------+------------+                .
        // \ #####                         \                .
        // +------------------+------------+                .
        // \    Коэффициент сжимаемости    \                .
        // \   при оттаивании, mth (###)   \                .
        // +------------------+------------+                .
        // \ #####                         \                .
        // +------------------+------------+                .
        {
            Font.setPixelSize (10);
            Painter.setFont (Font);

            double width_col   = 50 + 20;
//          double width_col_1 = 50;
//          double width_col_2 = 20;
            height = 5;

            // ..............................................................
            // рисуются рамки 1-ой строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = BottomOfGraph + 2;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Относительная деформация";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 2-ой строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "(коэффициент) оттаивания,";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 3-й строки заголовка Ath и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = " Ath ";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ........................................................................
            // рисуются рамки 4-ой строки (строка значений Ath) и в них выводится значение
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_ath = PrecisionWithFormat (                         "д.е.", pReportParamsSlump->Format_Ath);
            double value_ath     = ValueWithFormat     (pReportParamsSlump->Ath, "д.е.", pReportParamsSlump->Format_Ath);
            tmp_str = ValueToStrWithFormat (value_ath, precision_ath);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // .............................................................................
            // рисуются рамки 5-ой строки заголовка mth и в них выводятся надписи
            // .............................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "Коэффициент сжимаемости";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ..............................................................
            // рисуются рамки 6-й строки заголовка mth и в них выводятся надписи
            // ..............................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
//          Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            tmp_str = "при оттаивании, mth (" + unit_name_mth + ")";
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);

            // ........................................................................
            // рисуются рамки 7-ой строки (строка значений mth) и в них выводится значение
            // ........................................................................

            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            int    precision_mth = PrecisionWithFormat (                         "кПа-1", pReportParamsSlump->Format_mth);
            double value_mth     = ValueWithFormat     (pReportParamsSlump->mth, "кПа-1", pReportParamsSlump->Format_mth);
            tmp_str = ValueToStrWithFormat (value_mth, precision_mth);
            Rect = QRect (sx_a+1, (sy_a), (sx_b-sx_a-1), ((sy_b-sy_a)));
            Painter.drawText(Rect, Qt::AlignCenter, tmp_str);







/*
            x_a = XLMid + 5;
            y_a = y_b;
            x_b = x_a + width_col_1;
            y_b = y_a + height;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
//          Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;Интервал &nbsp;<b>P</b>, ") + unit_name_p + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();

            x_a = x_b;
            x_b = x_a + width_col_2;
            scale (Scale_x, Scale_y, x_a, x_b, y_a, y_b, height, width, sx_a, sx_b, sy_a, sy_b, sheight, swidth);
            // рамка
            Painter.drawLine (sx_a, sy_a, sx_b, sy_a);
            Painter.drawLine (sx_a, sy_a, sx_a, sy_b);
            Painter.drawLine (sx_b, sy_a, sx_b, sy_b);
            Painter.drawLine (sx_a, sy_b, sx_b, sy_b);
            // надпись
            text_doc.setDefaultFont (Font);
            text_doc.setHtml (QString("<p>&nbsp;<b>m</b><sub>f</sub>   , ") + unit_name_mf  + QString("</p>"));
            Painter.save ();
            Painter.translate(QPointF(sx_a-3, sy_a-3));
            text_doc.drawContents (&Painter);
            Painter.restore ();
*/
        }
#endif /*__DELETED_FRAGMENT__*/

    }

    }
    while (false);
    //-------------------------------------------------------------


#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

//  new_page_created = false;

//  Painter.end();

    return true ;
}

/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
bool TReportToFile :: MSWord_ReportPrs3 ()
{   /*
VAR: */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 1.0.0";

    bool result = false;

    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 1.0.1";

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsPrs3->FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 2.0.0";

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", QDir::toNativeSeparators(FileName));
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 3.0.0";

    for (int prs3_exp_type_index = 0; prs3_exp_type_index <= 10; prs3_exp_type_index ++)
    {
        char table_begin_sign_string [100];

        switch (prs3_exp_type_index)
        {
          case 0 /*       */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN        ); break;
          case 1 /*FIC    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC    ); break;
          case 2 /*ENU    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU    ); break;
          case 3 /*E50    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50    ); break;
          case 4 /*EUR    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR    ); break;
          case 5 /*CU     */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU     ); break;
          case 6 /*DILATAN*/ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN); break;
          default: continue;
        }

        do
        {
            // поиск места, где находится тег - признак таблиц с данными эксперимента

            find_params.clear ();
//          find_params.operator << (QVariant(QString(REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN)));    // FindText,
            find_params.operator << (QVariant(QString(table_begin_sign_string                )));    // FindText,
            find_params.operator << (QVariant("0"));          // MatchCase,
            find_params.operator << (QVariant("1"));          // MatchWholeWord,
            find_params.operator << (QVariant("0"));          // MatchWildcards,
            find_params.operator << (QVariant("0"));          // MatchSoundsLike,
            find_params.operator << (QVariant("0"));          // MatchAllWordForms,
            find_params.operator << (QVariant(true));         // Forward,
            find_params.operator << (QVariant("1"));          // Wrap,
            find_params.operator << (QVariant("0"));          // Format,
            find_params.operator << (QVariant(QString("")));    // ReplaceWith,
            find_params.operator << (QVariant("0"));          // Replace,
            find_params.operator << (QVariant("0"));          // MatchKashida,
            find_params.operator << (QVariant("0"));          // MatchDiacritics,
            find_params.operator << (QVariant("0"));          // MatchAlefHamza,
            find_params.operator << (QVariant("0"));          // MatchControl

            table_search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               find_params);

            // если таблица не была найдена, прерываем работу с таблицами экспериментов
            // и переходим к последующим пунктам формирования отчёта
            if (!table_search_result.toBool()) break;

            // определение таблицы, внутри которой находится тег-признак

            p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
            if (!p_table_with_experiment_data)
            {
//              qDebug () << "FOUND ptable not created";
                goto END;
            }
            {
                QVariant table_caption = p_table_with_experiment_data->property ("Title");
//              qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
            }

            // определение номеров строки и стлобца, где стоит тег-признак

            experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
            experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//          qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

            first_experiment_row = experiment_table_sign_row.toInt ();

            // определение общего числа столбцов и строк в таблице

            p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
            p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
            experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
            experiment_table_col_count = p_experiment_table_columns->property ("Count");
//          qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


            // проход по всем ячейкам строки, где содержится тег-признак
            // и заполнение шаблона строк данных экспериментов

            experiment_table_line_template.clear ();
            experiment_table_line_formats .clear ();

            for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                    continue;
                }
                QVariant text = range->property ("Text");
//              qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

                QString s = text.toString ();
                s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
//              s.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                s.remove (table_begin_sign_string                );    // удаление тега-признака, если он присутствует в теле ячейки
                s.remove (" ");                      // удаление пробелов
                s.remove ("\t");                     // удаление пробелов
                s.remove ("\r");                     // удаление символов перевода строки и т.п.
                s.remove ("\n");                     // удаление символов перевода строки и т.п.
                experiment_table_line_template << s;

                QVariant   format = range->property ("Font");
                experiment_table_line_formats  << format;

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;
            }
            for (int i=0; i<experiment_table_line_template.count(); i++)
            {
//              qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
            }

            // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов
            // количество добавляемых строк будет зависеть от того, сколько экспериментов участвует
            // в данном расчёте. Если это расчёт FiC, то экспериментов будет несколько (обычно три),
            // в остальных случаях эксперимент всегда один
            used_experiments_count = 0;

            if (0);
            else if ((prs3_exp_type_index == 0) || (prs3_exp_type_index == 1)) /*FIC    */
            {
//              for (int i=0; i<ReportParams.ExperimentData.count(); i++)
                for (int i=0; i<pReportParamsPrs3->ExperimentData_FiC.count(); i++)
                {
                    // добавляются строки только для экспериментов, используемых в расчёте fi, c
                    if (pReportParamsPrs3->ExperimentData_FiC[i].UsedInFiC) used_experiments_count ++ ;
                }
            }
            else if (prs3_exp_type_index == 2) /*ENU    */
            {
                used_experiments_count = 1;
            }
            else if (prs3_exp_type_index == 3) /*E50    */
            {
                used_experiments_count = 1;
            }
            else if (prs3_exp_type_index == 4) /*EUR    */
            {
                used_experiments_count = 1;
            }
            else if (prs3_exp_type_index == 5) /*CU     */
            {
                used_experiments_count = 1;
            }
            else if (prs3_exp_type_index == 6) /*DILATAN*/
            {
                used_experiments_count = 1;
            }
            // собственно добавление строк в таблицу
            if (used_experiments_count > 0)
            {
                int curr_row_count = experiment_table_row_count.toInt ();
                int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
                int needed_lines_for_experiments_data = used_experiments_count;
                int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//              qDebug () << "first_experiment_row"              << first_experiment_row;
//              qDebug () << "curr_row_count"                    << curr_row_count;
//              qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//              qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//              qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
                for (int i=1; i<=nedded_rows_to_add; i++)
                {
                    p_experiment_table_rows->dynamicCall ("Add()");
//                  qDebug () << "ADD ROW ----- ";
                }
            }

            // подготовка отсортированного по sigma3 списка данных экспериментов
            // количество строк в списке данных будет зависеть от того, сколько экспериментов участвует
            // в данном расчёте. Если это расчёт FiC, то экспериментов будет несколько (обычно три),
            // в остальных случаях эксперимент всегда один
            QList <TReportExperimentData_Prs3> sorted_experiment_data;
            sorted_experiment_data.clear ();

            if (0);
            else if ((prs3_exp_type_index == 0) || (prs3_exp_type_index == 1)) /*FIC    */
            {
//              sorted_experiment_data = pReportParamsPrs3->ExperimentData_FiC;
                for (int i=0; i<pReportParamsPrs3->ExperimentData_FiC.count(); i++)
                {
                    if (!pReportParamsPrs3->ExperimentData_FiC[i].UsedInFiC) continue;
                    sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_FiC[i]);
                }
                std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
            }
            else if (prs3_exp_type_index == 2) /*ENU    */
            {
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_ENU);
            }
            else if (prs3_exp_type_index == 3) /*E50    */
            {
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_E50);
            }
            else if (prs3_exp_type_index == 4) /*EUR    */
            {
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_EUR);
            }
            else if (prs3_exp_type_index == 5) /*CU     */
            {
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_CU );
            }
            else if (prs3_exp_type_index == 6) /*DILATAN*/
            {
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_DILATAN);
            }

            // заполнение ячеек строки данными эксперимента

            curr_used_experiment_idx = 0;
//          for (int i=0; i<pReportParamsPrs3->ExperimentData_FiC.count(); i++)
            for (int i=0; i<sorted_experiment_data.count(); i++)
            {
                int row = first_experiment_row + curr_used_experiment_idx;

//              if (!sorted_experiment_data     [i].UsedInFiC) continue;

                for (int j=1; j<=experiment_table_line_template.count(); j++)
                {
                    QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                    if (!cell)
                    {
//                      qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                        continue;
                    }
                    QAxObject *range = cell->querySubObject ("Range()");
                    if (!range)
                    {
//                      qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                        continue;
                    }


                    QString str = "";
                    double data_val;    int data_precision;
                    if (0);
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3))
                    {
                        data_val       = sorted_experiment_data[i].Sigma3;
/*
                        data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
*/
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                    }
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR))
                    {
                        data_val       = sorted_experiment_data[i].Deviator;
/*
                        data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
*/
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                    }
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1))
                    {
                        data_val       = sorted_experiment_data[i].Deviator + sorted_experiment_data[i].Sigma3;
/*
                        data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
*/
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                    }
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_PPORE))
                    {
//                      data_val       = sorted_experiment_data[i].Deviator + sorted_experiment_data[i].Sigma3;
                        data_val       = sorted_experiment_data[i].Ppore;
/*
                        data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
                        str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
*/
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                    }
/*
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L )) str = QString (" - ");
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1)) str = QString (" - ");
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E       )) str = QString (" - ");
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V       )) str = QString (" - ");
*/
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1))
                    {
                        data_val       = sorted_experiment_data[i].Epsylon1;
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = QString :: number (data_val, 'f', 2             ).replace (".", ",");    // временно выводится в долях единицы с двумя знаками после запятой
                    }
                    else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L ))
                    {
                        data_val       = sorted_experiment_data[i].DeltaH;
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = QString :: number (data_val*1000.0, 'f', 2      ).replace (".", ",");    // временно выводится в мм с двумя знаками после запятой
                    }
                    else                                                                                                      str = QString (" - ");

                    QVariant text = range->setProperty ("Text", str);
                    range->setProperty ("Font", experiment_table_line_formats[j-1]);

                    if (range) delete range; range = 0;
                    if (cell ) delete cell ; cell  = 0;

//                  qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//                  curr_used_experiment_idx ++ ;
                }

                curr_used_experiment_idx ++ ;
            }

        }
        while (0);

    } // end for (prs3_exp_type_index)


    /* ----- Поиск и замена всех тегов на значения ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 4.0.0";

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapCommon ();

        for (int i=0; i<ReplacingMapCommon.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCommon.keys().at(i);
            val_str   = ReplacingMapCommon.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapPrs3 ();

        for (int i=0; i<ReplacingMapPrs3.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapPrs3 .keys().at(i);
            val_str   = ReplacingMapPrs3 .value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }




    /* ----- Вставка графиков ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 5.0.0";

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR;
                     is_graph = true;
                     break;
#ifdef __DELETED_FRAGMENT__
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_E_E50;
                     is_graph = true;
                     break;
#endif /*__DELETED_FRAGMENT__*/
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_E50;
                     is_graph = true;
                     break;
            case 53: key_str  = REP_TEMPLATE_TAG_GRAPH_E;
                     is_graph = true;
                     break;
            case 54: key_str  = REP_TEMPLATE_TAG_GRAPH_PUASSON;
                     is_graph = true;
                     break;
            case 55: key_str  = REP_TEMPLATE_TAG_GRAPH_CU;
                     is_graph = true;
                     break;
            case 56: key_str  = REP_TEMPLATE_TAG_GRAPH_EUR;
                     is_graph = true;
                     break;
            case 57: key_str  = REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV;
                     is_graph = true;
                     break;
            case 58: key_str  = REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV ;
                     is_graph = true;
                     break;

            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                     break;
            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR;
                     break;
#ifdef __DELETED_FRAGMENT__
            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E_E50;
                     break;
#endif /*__DELETED_FRAGMENT__*/
            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E50;
                     break;
            case 13: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E;
                     break;
            case 14: key_str = REP_TEMPLATE_TAG_ENDGRAPH_PUASSON;
                     break;
            case 15: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CU;
                     break;
            case 16: key_str = REP_TEMPLATE_TAG_ENDGRAPH_EUR;
                     break;
            case 17: key_str = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV;
                     break;
            case 18: key_str = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV ;
                     break;

            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (pReportParamsPrs3->PlotFiCDeviatorEpsylon);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (pReportParamsPrs3->PlotFiC               );
//              else if (key_str == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (pReportParamsPrs3->PlotE50               );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_E50             ) mime_new.setImageData (pReportParamsPrs3->PlotE50               );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_E               ) mime_new.setImageData (pReportParamsPrs3->PlotEtangent          );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) mime_new.setImageData (pReportParamsPrs3->PlotPuasson           );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CU              ) mime_new.setImageData (pReportParamsPrs3->PlotCu                );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_EUR             ) mime_new.setImageData (pReportParamsPrs3->PlotEur               );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) mime_new.setImageData (pReportParamsPrs3->PlotDilatan_EpsylonV  );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) mime_new.setImageData (pReportParamsPrs3->PlotDilatan_Deviator  );

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

    /* ----- Завершающее закрытие документа ----- */

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 5.0.1";

    result = true;

END:

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 5.1.1";

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}

//  qDebug () << "TReportToFile / MSWord_ReportPrs3 / 5.2.0";

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSWord_ReportCmprs ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsCmprs->FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", QDir::toNativeSeparators(FileName));
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    do
    {
        // поиск места, где находится тег - признак таблицы 1 с данными эксперимента
        // (таблицы, в которой каждая строчка - интервал давления)

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_CMPRS_TABLE_1_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и стлобца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_CMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
//          qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }

        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
//      for (int i=0; i<pReportParamsCmprs->ExperimentData.count(); i++)
        for (int i=0; i<pReportParamsCmprs->Pressure.count(); i++)
        {
//          // добавляются строки только для экспериментов, используемых в расчёте fi, c
//          if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
            if (true                                    ) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

#ifdef __DELETED_FRAGMENT__
        // подготовка отсортированного по sigma3 списка данных экспериментов

        QList <TReportExperimentData_Prs3> sorted_experiment_data = ReportParams.ExperimentData;
        std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
#endif /*__DELETED_FRAGMENT__*/

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
//      for (int i=0; i<ReportParams.ExperimentData.count(); i++)
        for (int i=0; i<pReportParamsCmprs->Pressure.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;  //int data_precision;

                ExperimentTableValue_ReportCmprs (experiment_table_line_template[j-1], i, str, data_val);

                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);
//  while (table_search_result.toBool());
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    /* ----- Поиск и замена всех тегов на значения ----- */

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapCommon ();

        for (int i=0; i<ReplacingMapCommon.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCommon.keys().at(i);
            val_str   = ReplacingMapCommon.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapCmprs ();

        for (int i=0; i<ReplacingMapCmprs.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCmprs.keys().at(i);
            val_str   = ReplacingMapCmprs.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }



    /* ----- Вставка графиков ----- */

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_CMPRS1;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_CMPRS2;
                     is_graph = true;
                     break;
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_CMPRS3;
                     is_graph = true;
                     break;
            case 53: key_str  = REP_TEMPLATE_TAG_GRAPH_CMPRS4;
                     is_graph = true;
                     break;
            case 54: key_str  = REP_TEMPLATE_TAG_GRAPH_CMPRS5;
                     is_graph = true;
                     break;

            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS1;
                     break;

            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS2;
                     break;

            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS3;
                     break;

            case 13: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS4;
                     break;
            case 14: key_str = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS5;
                     break;

            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CMPRS1) mime_new.setImageData (pReportParamsCmprs->PlotEpsylonEoed);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CMPRS2) mime_new.setImageData (pReportParamsCmprs->PlotKPoristSigma);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CMPRS3) mime_new.setImageData (pReportParamsCmprs->PlottdeltaHSigma);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CMPRS4) mime_new.setImageData (pReportParamsCmprs->PlotExperimentSourceData);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_CMPRS5) mime_new.setImageData (pReportParamsCmprs->PlotEoedK);

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
    /* ----- Завершающее закрытие документа ----- */

    result = true;

END:

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}

    return result;
}
void TReportToFile :: ExperimentTableValue_ReportCmprs (QString aLineTemplate, int aIntervalIndex, QString &aStr, double &aDataVal)
{
    int i = aIntervalIndex;
    QString str = "";
    double data_val;  //int data_precision;

    if (0);
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P))
    {
        data_val = pReportParamsCmprs->Pressure [i];
        str      = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_P, false);
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_PREV))
    {
        if (i <= 0) str = QString (" - ");
        else
        {
            data_val = pReportParamsCmprs->Pressure [i-1];
            str      = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_P, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_P_INTERVAL))
    {
        if (i <= 0) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->Pressure [i-1];
            QString str1 = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_P, false);

            data_val       = pReportParamsCmprs->Pressure [i];
            QString str2 = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_P, false);

            str = str1 + "..." + str2;
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON))
    {
        if ((i < 0) || (i >= pReportParamsCmprs->Epsylon.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->Epsylon [i];
            str = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_Epsylon, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_PREV))
    {
        if (i <= 0) str = QString (" - ");
        else
        {
            data_val = pReportParamsCmprs->Epsylon [i-1];
            str      = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_Epsylon, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_EPSYLON_INTERVAL))
    {
        if (i <= 0) str = QString (" - ");
        else
        {
            data_val     = pReportParamsCmprs->Epsylon [i-1];
            QString str1 = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_Epsylon, false);

            data_val      = pReportParamsCmprs->Epsylon [i];
            QString str2 = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_Epsylon, false);

            str = str1 + "..." + str2;
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H))
    {
        if ((i < 0) || (i >= pReportParamsCmprs->DeltaH.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->DeltaH [i];
            str = ValueTextWithFormat (data_val, "mm", pReportParamsCmprs->Format_DeltaH, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_PREV))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->DeltaH.count ())) str = QString (" - ");
        else
        {
            data_val = pReportParamsCmprs->DeltaH [i-1];
            str      = ValueTextWithFormat (data_val, "mm", pReportParamsCmprs->Format_DeltaH, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->DeltaH.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->DeltaH [i-1];
            QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsCmprs->Format_DeltaH, false);

            data_val       = pReportParamsCmprs->DeltaH [i];
            QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsCmprs->Format_DeltaH, false);

            str = str1 + "..." + str2;
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST))
    {
        if ((i < 0) || (i >= pReportParamsCmprs->e_porist.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->e_porist [i];
            str = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_e_porist, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_PREV))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->e_porist.count ())) str = QString (" - ");
        else
        {
            data_val = pReportParamsCmprs->e_porist [i-1];
            str      = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_e_porist, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_PORIST_INTERVAL))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->e_porist.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->e_porist [i-1];
            QString str1 = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_e_porist, false);

            data_val       = pReportParamsCmprs->e_porist [i];
            QString str2 = ValueTextWithFormat (data_val, "д.е.", pReportParamsCmprs->Format_e_porist, false);

            str = str1 + "..." + str2;
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_OED))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->Eoed.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->Eoed [i];
            str = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_Eoed, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_E_K))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->Ek.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->Ek [i];
            str = ValueTextWithFormat (data_val, "kPa", pReportParamsCmprs->Format_Eoed, false);
        }
    }
    else if (aLineTemplate == QString(REP_TEMPLATE_TAG_CMPRS_EXPERIMENT_TABLE_1_M0))
    {
        if ((i <= 0) || (i >= pReportParamsCmprs->m0.count ())) str = QString (" - ");
        else
        {
            data_val       = pReportParamsCmprs->m0 [i];
            str = ValueTextWithFormat (data_val, "кПа-1", pReportParamsCmprs->Format_m0, false);
        }
    }

    aStr     = str;
    aDataVal = data_val;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSWord_ReportShear ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsShear->FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", QDir::toNativeSeparators(FileName));
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    do
    {
        // поиск места, где находится тег - признак таблиц с данными эксперимента

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и стлобца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
//          qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }

        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
//      for (int i=0; i<ReportParams.ExperimentData.count(); i++)
        for (int i=0; i<pReportParamsShear->ExperimentData.count(); i++)
        {
            // добавляются строки только для экспериментов, используемых в расчёте fi, c
            if (pReportParamsShear->ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // подготовка отсортированного по sigma списка данных экспериментов

        QList <TReportExperimentData_Shear> sorted_experiment_data = pReportParamsShear->ExperimentData;
        std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma);

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<pReportParamsShear->ExperimentData.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            if (!sorted_experiment_data     [i].UsedInFiC) continue;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_SIGMA))
                {
                    data_val       = sorted_experiment_data[i].Sigma;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_TAU))
                {
                    data_val       = sorted_experiment_data[i].Tau;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure, false);
                }
                else                                                                                                      str = QString (" - ");
                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);
//  while (table_search_result.toBool());

    /* ----- Поиск и замена всех тегов на значения ----- */

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapCommon ();

        for (int i=0; i<ReplacingMapCommon.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCommon.keys().at(i);
            val_str   = ReplacingMapCommon.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapShear ();

        for (int i=0; i<ReplacingMapShear.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapShear.keys().at(i);
            val_str   = ReplacingMapShear.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }




    /* ----- Вставка графиков ----- */

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_SHEAR1;
                     is_graph = true;
                     break;
/*
            case 52: key_str  = REP_TEMPLATE_TAG_GRAPH_E_E50;
                     is_graph = true;
                     break;
*/
            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                     break;
            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_SHEAR1;
                     break;
/*
            case 12: key_str = REP_TEMPLATE_TAG_ENDGRAPH_E_E50;
                     break;
*/
            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (pReportParamsShear->PlotSigmaEpsylon   );
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_SHEAR1          ) mime_new.setImageData (pReportParamsShear->PlotFiC            );
//              else if (key_str == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (pReportParamsShear->PlotE50            );

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

    /* ----- Завершающее закрытие документа ----- */

    result = true;

END:

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSWord_ReportFrozenCmprs ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsFrozenCmprs->FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", QDir::toNativeSeparators(FileName));
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента без оттаивания ----- */

    do
    {
        // поиск места, где находится тег - признак таблицы 1 с данными эксперимента
        // (таблицы, в которой каждая строчка - интервал давления)

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и стлобца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
//          // добавляются строки только для экспериментов, используемых в расчёте fi, c
//          if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
            if (true                                    ) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P))
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL))
                {
                    if (i <= 0) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Pressure [i-1];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                        data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                        str = str1 + "..." + str2;
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL))
                {
                    if ((i <= 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i-1];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                        str = str1 + "..." + str2;
                    }
                }

                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL))
                {
                    if ((i <= 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i-1];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                        str = str1 + "..." + str2;
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_f.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Epsylon_f [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->mf.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->mf [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                      data_precision = PrecisionWithFormat (          "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Ef.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Ef [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                    }
                }

                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента с оттаиванием ----- */

    do
    {
        // поиск места, где находится тег - признак таблицы 2 с данными эксперимента

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и столбца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
//          // добавляются строки только для экспериментов, используемых в расчёте fi, c
//          if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
            if (true                                    ) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P))
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_th.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Epsylon_th [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->FrozenThawedState.count ())) str = QString (" - ");
                    else
                    {
                        str = pReportParamsFrozenCmprs->FrozenThawedState [i];
                    }
                }

                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);

    /* ----- Поиск и замена всех тегов на значения ----- */

    pfind->dynamicCall ("ClearFormatting()");

    {
//      QMap <QString, QString> replacing_map;
//      FillReplacingMap (replacing_map, ReportParams);
        FillReplacingMapCommon ();

        for (int i=0; i<ReplacingMapCommon.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCommon.keys().at(i);
            val_str   = ReplacingMapCommon.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapFrozenCmprs ();

        for (int i=0; i<ReplacingMapFrozenCmprs.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapFrozenCmprs.keys().at(i);
            val_str   = ReplacingMapFrozenCmprs.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }



    /* ----- Вставка графиков ----- */

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2;
                     is_graph = true;
                     break;

            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1;
                     break;

            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2;
                     break;
            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1)
                {
                    if (!pReportParamsFrozenCmprs->IsThawed) mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonMfP);
                    else                                     mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonThP);
                }
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) mime_new.setImageData (pReportParamsFrozenCmprs->PlotKPoristSigma);

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
    /* ----- Завершающее закрытие документа ----- */

    result = true;

END:

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSWord_ReportSlump ()
{   /*
VAR: */

    bool result = false;

#ifdef __DELETED_FRAGMENT__
    QAxObject *pword = 0;
    QAxObject *pdoc  = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;

    QAxObject *p_table_with_experiment_data = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;

    QStringList      experiment_table_line_template;
    QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

BEGIN:

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsFrozenCmprs->FileFormat_MSWordTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Word и документа ----- */

    pword = new QAxObject ("Word.Application");
    if (!pword) goto END;
    pdoc  = pword->querySubObject ("Documents");
    if (!pdoc ) goto END;
    pdoc->dynamicCall ("Open(QVariant)", QDir::toNativeSeparators(FileName));
    if (!pdoc ) goto END;

    pfullselection = pword->querySubObject ("Selection");

    pwordselection = pword->querySubObject ("Selection");
    if (!pwordselection) goto END;
    pfind          = pwordselection->querySubObject ("Find");
    if (!pfind) goto END;

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента без оттаивания ----- */

    do
    {
        // поиск места, где находится тег - признак таблицы 1 с данными эксперимента
        // (таблицы, в которой каждая строчка - интервал давления)

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и стлобца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
//          // добавляются строки только для экспериментов, используемых в расчёте fi, c
//          if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
            if (true                                    ) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P))
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL))
                {
                    if (i <= 0) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Pressure [i-1];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                        data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                        str = str1 + "..." + str2;
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL))
                {
                    if ((i <= 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i-1];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                        str = str1 + "..." + str2;
                    }
                }

                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL))
                {
                    if ((i <= 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i-1];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                        str = str1 + "..." + str2;
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_f.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Epsylon_f [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->mf.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->mf [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                      data_precision = PrecisionWithFormat (          "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Ef.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Ef [i];
//                      data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                      data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                    }
                }

                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);

    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента с оттаиванием ----- */

    do
    {
        // поиск места, где находится тег - признак таблицы 2 с данными эксперимента

        find_params.clear ();
        find_params.operator << (QVariant(QString(REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN)));    // FindText,
        find_params.operator << (QVariant("0"));          // MatchCase,
        find_params.operator << (QVariant("1"));          // MatchWholeWord,
        find_params.operator << (QVariant("0"));          // MatchWildcards,
        find_params.operator << (QVariant("0"));          // MatchSoundsLike,
        find_params.operator << (QVariant("0"));          // MatchAllWordForms,
        find_params.operator << (QVariant(true));         // Forward,
        find_params.operator << (QVariant("1"));          // Wrap,
        find_params.operator << (QVariant("0"));          // Format,
        find_params.operator << (QVariant(QString("")));    // ReplaceWith,
        find_params.operator << (QVariant("0"));          // Replace,
        find_params.operator << (QVariant("0"));          // MatchKashida,
        find_params.operator << (QVariant("0"));          // MatchDiacritics,
        find_params.operator << (QVariant("0"));          // MatchAlefHamza,
        find_params.operator << (QVariant("0"));          // MatchControl

        table_search_result =
        pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,"
                           "const QVariant&,const QVariant&,const QVariant&)",
                           find_params);

        // если таблица не была найдена, прерываем работу с таблицами экспериментов
        // и переходим к последующим пунктам формирования отчёта
        if (!table_search_result.toBool()) break;

        // определение таблицы, внутри которой находится тег-признак

        p_table_with_experiment_data = pwordselection->querySubObject ("Tables(const QVariant)", QVariant(1));
        if (!p_table_with_experiment_data)
        {
//          qDebug () << "FOUND ptable not created";
            goto END;
        }
        {
            QVariant table_caption = p_table_with_experiment_data->property ("Title");
//          qDebug () << "FOUND ExperimentTable.title = " << table_caption.toString();
        }

        // определение номеров строки и столбца, где стоит тег-признак

        experiment_table_sign_row = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeRowNumber   ));
        experiment_table_sign_col = pwordselection->dynamicCall ("Information(const QVariant)", QVariant(wdEndOfRangeColumnNumber));
//      qDebug () << "ExperimentTable Sign: row = " << experiment_table_sign_row.toInt() << ", col = " << experiment_table_sign_col.toInt();

        first_experiment_row = experiment_table_sign_row.toInt ();

        // определение общего числа столбцов и строк в таблице

        p_experiment_table_rows    = p_table_with_experiment_data ->querySubObject ("Rows"   );
        p_experiment_table_columns = p_table_with_experiment_data ->querySubObject ("Columns");
        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();


        // проход по всем ячейкам строки, где содержится тег-признак
        // и заполнение шаблона строк данных экспериментов

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", experiment_table_sign_row, QVariant(cell_col));
            if (!cell)
            {
//              qDebug () << "CAN'T CREATE CELL: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QAxObject *range = cell->querySubObject ("Range()");
            if (!range)
            {
//              qDebug () << "CAN'T CREATE RANGE: Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;
                continue;
            }
            QVariant text = range->property ("Text");
//          qDebug () << "CELL TEXT = " << text.toString() << " Row=" << experiment_table_sign_row.toInt() << " Col=" << cell_col;

            QString s = text.toString ();
            s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
            s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QVariant   format = range->property ("Font");
            experiment_table_line_formats  << format;

            if (range) delete range; range = 0;
            if (cell ) delete cell ; cell  = 0;
        }
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // добавление строк в таблицу, чтобы хватило для представления данных всех экспериментов

        used_experiments_count = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
//          // добавляются строки только для экспериментов, используемых в расчёте fi, c
//          if (ReportParams.ExperimentData[i].UsedInFiC) used_experiments_count ++ ;
            if (true                                    ) used_experiments_count ++ ;
        }
        {
            int curr_row_count = experiment_table_row_count.toInt ();
            int curr_lines_for_experiments_data = curr_row_count - first_experiment_row + 1;
            int needed_lines_for_experiments_data = used_experiments_count;
            int nedded_rows_to_add = needed_lines_for_experiments_data - curr_lines_for_experiments_data;
//          qDebug () << "first_experiment_row"              << first_experiment_row;
//          qDebug () << "curr_row_count"                    << curr_row_count;
//          qDebug () << "curr_lines_for_experiments_data"   << curr_lines_for_experiments_data;
//          qDebug () << "needed_lines_for_experiments_data" << needed_lines_for_experiments_data;
//          qDebug () << "nedded_rows_to_add"                << nedded_rows_to_add;
            for (int i=1; i<=nedded_rows_to_add; i++)
            {
                p_experiment_table_rows->dynamicCall ("Add()");
//              qDebug () << "ADD ROW ----- ";
            }
        }

        // заполнение ячеек строки данными эксперимента

        curr_used_experiment_idx = 0;
        for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
        {
            int row = first_experiment_row + curr_used_experiment_idx;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {
                QAxObject *cell = p_table_with_experiment_data->querySubObject ("Cell(const QVariant,const QVariant)", QVariant(row), QVariant(j));
                if (!cell)
                {
//                  qDebug () << "CAN'T CREATE CELL: Row=" << row << " Col=" << j;
                    continue;
                }
                QAxObject *range = cell->querySubObject ("Range()");
                if (!range)
                {
//                  qDebug () << "CAN'T CREATE RANGE: Row=" << row << " Col=" << j;
                    continue;
                }


                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P))
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->H [i];
//                      data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                      data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_th.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->Epsylon_th [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                    else
                    {
                        data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                      data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                      str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                        str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                    }
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED))
                {
                    if ((i < 0) || (i >= pReportParamsFrozenCmprs->FrozenThawedState.count ())) str = QString (" - ");
                    else
                    {
                        str = pReportParamsFrozenCmprs->FrozenThawedState [i];
                    }
                }

                QVariant text = range->setProperty ("Text", str);
                range->setProperty ("Font", experiment_table_line_formats[j-1]);

                if (range) delete range; range = 0;
                if (cell ) delete cell ; cell  = 0;

//              qDebug () << "Col = " << j << ": " << experiment_table_line_template[j-1] << " = " << str;

//              curr_used_experiment_idx ++ ;
            }

            curr_used_experiment_idx ++ ;
        }

    }
    while (0);

    /* ----- Поиск и замена всех тегов на значения ----- */

    pfind->dynamicCall ("ClearFormatting()");

    {
//      QMap <QString, QString> replacing_map;
//      FillReplacingMap (replacing_map, ReportParams);
        FillReplacingMapCommon ();

        for (int i=0; i<ReplacingMapCommon.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapCommon.keys().at(i);
            val_str   = ReplacingMapCommon.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }

    pfind->dynamicCall ("ClearFormatting()");

    {
        FillReplacingMapFrozenCmprs ();

        for (int i=0; i<ReplacingMapFrozenCmprs.keys().count(); i++)
        {
            QString key_str;
            QString val_str;
            key_str   = ReplacingMapFrozenCmprs.keys().at(i);
            val_str   = ReplacingMapFrozenCmprs.value (key_str);

            if ((val_str.isEmpty ()) || (val_str == QString(""))) val_str = "-";

            QList <QVariant> params;

            // Пример поиска и замены текста в документе MSWord взят по адресу:
            // http://slow-tone.blogspot.com/2011/03/qt-search-and-replace-in-msword-using.html

            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(val_str));      // ReplaceWith,
            params.operator << (QVariant("2"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);
        }
    }



    /* ----- Вставка графиков ----- */

    for (int i=1; i<100; i++)
    {
        bool next_flag = false;
        QString key_str;
        bool is_graph = false;

        switch (i)
        {
            case 50: key_str  = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1;
                     is_graph = true;
                     break;
            case 51: key_str  = REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2;
                     is_graph = true;
                     break;

            case 10: key_str = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1;
                     break;

            case 11: key_str = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2;
                     break;
            default:
                     next_flag = true;
                     break;
        }

        if (next_flag) continue;

        QList <QVariant> params;

        // ищется тег вставки изображения графика
        // или соответствующий завершающий тег
        // в любом случае тег будет заменён пустой строкою
        {
            params.operator << (QVariant(key_str));      // FindText,
            params.operator << (QVariant("0"));          // MatchCase,
            params.operator << (QVariant("1"));          // MatchWholeWord,
            params.operator << (QVariant("0"));          // MatchWildcards,
            params.operator << (QVariant("0"));          // MatchSoundsLike,
            params.operator << (QVariant("0"));          // MatchAllWordForms,
            params.operator << (QVariant(true));         // Forward,
            params.operator << (QVariant("1"));          // Wrap,
            params.operator << (QVariant("0"));          // Format,
            params.operator << (QVariant(QString("")));  // ReplaceWith, // пустая строка, заменяющая тег
            params.operator << (QVariant("0"));          // Replace,
            params.operator << (QVariant("0"));          // MatchKashida,
            params.operator << (QVariant("0"));          // MatchDiacritics,
            params.operator << (QVariant("0"));          // MatchAlefHamza,
            params.operator << (QVariant("0"));          // MatchControl

            QVariant search_result =
            pfind->dynamicCall("Execute(const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,"
                               "const QVariant&,const QVariant&,const QVariant&)",
                               params);

            // если найденный тег был тегом вставки графика, то
            // вставляем требующийся график
            if (is_graph && search_result.toBool())
            {
//              qDebug () << "Before paste ------------- ";

                QClipboard *clip = QApplication :: clipboard ();
                QMimeData  mime_new;

                if (0);
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1)
                {
                    if (!pReportParamsFrozenCmprs->IsThawed) mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonMfP);
                    else                                     mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonThP);
                }
                else if (key_str == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) mime_new.setImageData (pReportParamsFrozenCmprs->PlotKPoristSigma);

                clip->setMimeData (&mime_new);
                pwordselection->dynamicCall ("Paste()");

//              qDebug () << "After  paste ------------- ";
            }

        }
    }

    /* ----- Завершающее закрытие документа ----- */

    result = true;

END:

    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
#endif /*__DELETED_FRAGMENT__*/

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSExcel_ReportPrs3  ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;
    QAxBase   *p_sheets;
    QAxBase   *p_main_sheet;

    QAxObject *p_table_with_experiment_data = 0;
    QAxObject *p_used_range = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;
//  QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

    int rows_count = 0;
    int cols_count = 0;

    QString tmp_title;
    int prs3_exp_types_max_count;
    bool found_flag = false;

BEGIN:

    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsPrs3->FileFormat_MSExcelTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", QDir::toNativeSeparators(FileName));
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

    /* Доступ к списку страниц в файле excel */
    p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    p_main_sheet = p_sheets->querySubObject( "Item( int )", 1 );

    /* выяснение используемого диапазона данных */
    rows_count = 0;
    cols_count = 0;
    p_used_range = 0;
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells( int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


    FillReplacingMapCommon ();
    FillReplacingMapPrs3   ();


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */


    // цикл по всем типам экспериментов - для каждого ищется признак таблицы данных
    // и, если находится, то таблица заполняется соответствующими данными
    prs3_exp_types_max_count = 10;

    for (int prs3_exp_type_index = 0; prs3_exp_type_index <= prs3_exp_types_max_count; prs3_exp_type_index ++)
    {
        char table_begin_sign_string [100];

        switch (prs3_exp_type_index)
        {
          case 0 /*       */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN        ); break;
          case 1 /*FIC    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC    ); break;
          case 2 /*ENU    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU    ); break;
          case 3 /*E50    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50    ); break;
          case 4 /*EUR    */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR    ); break;
          case 5 /*CU     */ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU     ); break;
          case 6 /*DILATAN*/ : strcpy (table_begin_sign_string, REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN); break;
          default: continue;
        }

        do // аналог try-catch
        {

        // инициализация диалога Progress Bar
        tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_type_index) + QString ("-1");
        progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
        progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
        progress_dialog->setMinimumDuration (1000);
        progress_dialog->setValue (0);

        // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

        found_flag = false;
        first_experiment_row = -1;
        first_experiment_col = -1;

        progress_dialog->setMaximum (rows_count-1);

        for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
        {
            for (int colcntr = 1; colcntr <= cols_count; colcntr++)
            {
                p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
                if (p_used_range)
                {
                    curr_cell_text = p_used_range->property ("Value").toString ();
                    if (curr_cell_text == "") continue;

//                  if (curr_cell_text.indexOf (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN) >= 0)
                    if (curr_cell_text.indexOf (table_begin_sign_string                ) >= 0)
                    {
                        // определение номеров строки и стлобца, где стоит тег-признак

//                      qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                        /* нахождение таблицы, в которую входит ячейка с меткою */
                        QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                        first_experiment_row = rowcntr;
                        first_experiment_col = colcntr;

                        // определение общего числа столбцов и строк в таблице

                        int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                        Q_UNUSED (first_col);

                        p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                        p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                        experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                        experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                      qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                        found_flag = true ;
//                      break;
                    }

                }

                if (found_flag) break;

            } // конец цикла по столбцам

            if (found_flag) break; // если искомый ntu найден, поиск завершаетсяб идём дальше

            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (rowcntr);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                goto END;
            }

        } // конец цикла по строкам


        if (progress_dialog) delete progress_dialog;
        progress_dialog = 0;


        if (!found_flag) break; // если не найден тег, выходим из do (try) и возвращаемся в поиск следующего тега
        if (first_experiment_row <= 0) break;
        if (first_experiment_col <= 0) break;


        // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
        // ----- и заполнение шаблона строк данных экспериментов           ----- //

        experiment_table_line_template.clear ();
        experiment_table_line_formats .clear ();
        experiment_table_line_fonts   .clear ();
        experiment_table_line_colors  .clear ();

//      progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
        tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_type_index) + QString ("-2");
        progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
        progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
        progress_dialog->setMinimumDuration (1000);
        progress_dialog->setValue (0);

        progress_dialog->setMaximum (experiment_table_col_count.toInt());

        for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
            if (!p_used_range) continue;

            curr_cell_text = p_used_range->property ("Value").toString ();
            if (curr_cell_text == "") continue;

//          qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

            QString s = curr_cell_text;
//          s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
//          s.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (table_begin_sign_string                );    // удаление тега-признака, если он присутствует в теле ячейки
            s.remove (" ");                      // удаление пробелов
            s.remove ("\t");                     // удаление пробелов
            s.remove ("\r");                     // удаление символов перевода строки и т.п.
            s.remove ("\n");                     // удаление символов перевода строки и т.п.
            experiment_table_line_template << s;

            QAxObject *format = p_used_range->querySubObject ("Font");
//          qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                    << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                    << ", underline = " << format->property ("Underline").toBool   ();
            experiment_table_line_formats  << format;
//          QFont font = p_used_range->property ("Font").value <QFont> ();
            QFont font;
            font.setFamily    (format->property ("Name"     ).toString ());
            font.setBold      (format->property ("Bold"     ).toBool   ());
            font.setPointSize (format->property ("Size"     ).toInt    ());
            font.setItalic    (format->property ("Italic"   ).toBool   ());
            font.setUnderline (format->property ("Underline").toBool   ());
            experiment_table_line_fonts << font;
            QColor color;
            color = format->property ("Color").value <QColor> ();
            experiment_table_line_colors << color;
//          qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

            if (p_used_range) delete p_used_range; p_used_range = 0;

            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (cell_col);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                goto END;
            }
        }

        if (progress_dialog) delete progress_dialog;
        progress_dialog = 0;
/*
        for (int i=0; i<experiment_table_line_template.count(); i++)
        {
            qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
        }
*/
        // ----- подготовка отсортированного по sigma3 списка данных экспериментов ----- //

//      QList <TReportExperimentData_Prs3> sorted_experiment_data = pReportParamsPrs3->ExperimentData_FiC;
//      std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);

        QList <TReportExperimentData_Prs3> sorted_experiment_data;
        sorted_experiment_data.clear ();

        if (0);
        else if ((prs3_exp_type_index == 0) || (prs3_exp_type_index == 1)) /*FIC    */
        {
//          sorted_experiment_data = pReportParamsPrs3->ExperimentData_FiC;
            for (int i=0; i<pReportParamsPrs3->ExperimentData_FiC.count(); i++)
            {
                if (!pReportParamsPrs3->ExperimentData_FiC[i].UsedInFiC) continue;
                sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_FiC[i]);
            }
            std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
        }
        else if (prs3_exp_type_index == 2) /*ENU    */
        {
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_ENU);
        }
        else if (prs3_exp_type_index == 3) /*E50    */
        {
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_E50);
        }
        else if (prs3_exp_type_index == 4) /*EUR    */
        {
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_EUR);
        }
        else if (prs3_exp_type_index == 5) /*CU     */
        {
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_CU );
        }
        else if (prs3_exp_type_index == 6) /*DILATAN*/
        {
            sorted_experiment_data.append (pReportParamsPrs3->ExperimentData_DILATAN);
        }


        // ----- заполнение ячеек строки данными эксперимента ----- //

        psheet->dynamicCall ("Activate");

//      progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
        tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_type_index) + QString ("-3");
        progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
        progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
        progress_dialog->setMinimumDuration (1000);
        progress_dialog->setValue (0);

//      progress_dialog->setMaximum (pReportParamsPrs3->ExperimentData_FiC.count());
        progress_dialog->setMaximum (sorted_experiment_data               .count());

//      curr_used_experiment_idx = 0;
//      for (int i=0; i<pReportParamsPrs3->ExperimentData_FiC.count(); i++)
        for (int i=0; i<sorted_experiment_data               .count(); i++)
        {
//          int row = first_experiment_row + curr_used_experiment_idx;
            int row = first_experiment_row + i;

//          if (!ReportParams.ExperimentData[i].UsedInFiC) continue;
//          if (!sorted_experiment_data     [i].UsedInFiC) continue;

            for (int j=1; j<=experiment_table_line_template.count(); j++)
            {

                p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
                if (!p_used_range) continue;

                // Нужно чтобы формат ячеек данных во всех строках таблицы
                // был таким же, как и в первой строке данных.
                // Для этого в каждую ячейку сначала копируется целиком
                // ячейка того же столбца из первой строки. Только после
                // этого заносятся собственно данные.
                // Понятно, что для ячеек 1-ой строки никакого копирования
                // не требуется - сразу данные.
                QAxObject *p_first_row_cell = 0;
                if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
                if (p_first_row_cell)
                {
                    p_first_row_cell->dynamicCall ("Select");
                    p_first_row_cell->dynamicCall ("Copy");
                    p_used_range    ->dynamicCall ("Select");
                    psheet->dynamicCall ("Paste");
                }

                QString str = "";
                double data_val;    int data_precision;
                if (0);
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA3))
                {
                    data_val       = sorted_experiment_data[i].Sigma3;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_SIGMA1))
                {
                    data_val       = sorted_experiment_data[i].Deviator + sorted_experiment_data[i].Sigma3;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DEVIATOR))
                {
                    data_val       = sorted_experiment_data[i].Deviator;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure, false);
                }
/*
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L )) str = QString (" - ");
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1)) str = QString (" - ");
*/
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_EPSYLON1))
                {
                    data_val       = sorted_experiment_data[i].Epsylon1;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = QString :: number (data_val, 'f', 2             ).replace (".", ",");    // временно выводится в долях единицы с двумя знаками после запятой
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_DELTA_L ))
                {
                    data_val       = sorted_experiment_data[i].DeltaH;
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsPrs3->Format_ExperimentData_Pressure);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = QString :: number (data_val*1000.0, 'f', 2      ).replace (".", ",");    // временно выводится в мм с двумя знаками после запятой
                }
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_E       )) str = QString (" - ");
                else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_PRS3_EXPERIMENT_TABLE_V       )) str = QString (" - ");
                else                                                                                                      str = QString (" - ");

//              p_used_range->setProperty ("Value", QString("'") + str);
                p_used_range->setProperty ("Value",                str);
                QAxObject * p_font = p_used_range->querySubObject ("Font");

                Q_UNUSED (p_font);
            }

//          curr_used_experiment_idx ++ ;

            // отрисовка диалога хода вычислений (progress bar)
            progress_dialog->setValue (i);
            qApp->processEvents ();
            if (progress_dialog->wasCanceled())
            {
                if (progress_dialog) delete progress_dialog;
                progress_dialog = 0;
                goto END;
            }
        }

        if (progress_dialog) delete progress_dialog;
        progress_dialog = 0;


        } while (0);


    } // конец цикла по типам эксперимента

    /* ----- Поиск и замена всех тегов на значения ----- */

    FillReplacingMapCommon ();

//  progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, pParentWidget);
    tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_types_max_count + 1);
    progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN        );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU     );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCommon.value (key_str);

                if (ReplacingMapCommon.contains (key_str))
                {
                    if ((val_str.isEmpty ()) || (val_str == QString(""))|| (val_str == QString())) val_str = "-";
                }

                if (val_str != QString())
                {
//                  p_used_range->setProperty ("Value", QString("'") + val_str);
                    p_used_range->setProperty ("Value",                val_str);
                }
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    FillReplacingMapPrs3 ();

//  progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_types_max_count + 2);
    progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                for (int key_idx = 0; key_idx < ReplacingMapPrs3.keys().count(); key_idx++)
                {
                    QString key       = ReplacingMapPrs3.keys().at(key_idx);
                    QString key_value = ReplacingMapPrs3.value (key);
                    int key_pos = curr_cell_text.indexOf (key);
                    if (key_pos >= 0)
                    {
                        if ((key_value.isEmpty ()) || (key_value == QString(""))) key_value = "-";

                        curr_cell_text.replace (key_pos, key.length(), key_value);
//                      p_used_range->setProperty ("Value", QString("'") + curr_cell_text);
                        p_used_range->setProperty ("Value",                curr_cell_text);
                    }
                }
/*
//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapPrs3.value (key_str);

                if (val_str != QString())
                {
                    p_used_range->setProperty ("Value", QString("'") + val_str);
                }
*/
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;




    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

//  QString curr_cell_text;

//  progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    tmp_title = QString ("Подготовка отчёта\nЭтап ") + QString::number (prs3_exp_types_max_count + 3);
    progress_dialog = new QProgressDialog (tmp_title, "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN        );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_FIC    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_ENU    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_E50    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_EUR    );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_CU     );    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (REP_TEMPLATE_PRS3_EXPERIMENT_TABLE_SIGN_DILATAN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) ||
//                     (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) ||
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;
                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (pReportParamsPrs3->PlotFiCDeviatorEpsylon);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (pReportParamsPrs3->PlotFiC               );
//                  else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (pReportParamsPrs3->PlotE50               );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) mime_new.setImageData (pReportParamsPrs3->PlotE50               );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) mime_new.setImageData (pReportParamsPrs3->PlotEtangent          );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) mime_new.setImageData (pReportParamsPrs3->PlotPuasson           );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) mime_new.setImageData (pReportParamsPrs3->PlotCu                );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) mime_new.setImageData (pReportParamsPrs3->PlotEur               );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) mime_new.setImageData (pReportParamsPrs3->PlotDilatan_EpsylonV  );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) mime_new.setImageData (pReportParamsPrs3->PlotDilatan_Deviator  );
                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
//                      else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E50             ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E50             ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E               ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E               ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_PUASSON         ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_PUASSON         ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CU              ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CU              ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EUR             ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EUR             ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_EPSV    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_EPSV    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_DILATAN_DEV     ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_DILATAN_DEV     ;

                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



/*
    // setup a range of 700 rows and 10 columns
    QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
    QString word = REP_TEMPLATE_TAG_RO;

//  range->dynamicCall ("Replace", word, "barpam");
*/

    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSExcel_ReportCmprs ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;
    QAxBase   *p_sheets;
    QAxBase   *p_main_sheet;

    QAxObject *p_table_with_experiment_data = 0;
    QAxObject *p_used_range = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

    int rows_count = 0;
    int cols_count = 0;
BEGIN:

    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsCmprs->FileFormat_MSExcelTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", QDir::toNativeSeparators(FileName));
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

    /* Доступ к списку страниц в файле excel */
    p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    p_main_sheet = p_sheets->querySubObject ("Item(int)", 1);

    /* выяснение используемого диапазона данных */
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells(int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


//  QMap <QString, QString> replacing_map;
    FillReplacingMapCommon ();
    FillReplacingMapCmprs  ();
//  FillReplacingMap (replacing_map, ReportParams);


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_CMPRS_TABLE_1_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_CMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
#ifdef __DELETED_FRAGMENT__
    // ----- подготовка отсортированного по sigma3 списка данных экспериментов ----- //

    QList <TReportExperimentData_Prs3> sorted_experiment_data = pReportParamsPrs3->ExperimentData;
    std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma3);
#endif /*__DELETED_FRAGMENT__*/

    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsCmprs->Pressure.count());

    curr_used_experiment_idx = 0;

    for (int i=0; i<pReportParamsCmprs->Pressure.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;


            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }


            QString str = "";
            double data_val;  //int data_precision;

            ExperimentTableValue_ReportCmprs (experiment_table_line_template[j-1], i, str, data_val);

//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);

    /* ----- Поиск и замена всех тегов на значения ----- */

    FillReplacingMapCommon ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_CMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCommon.value (key_str);

                if (ReplacingMapCommon.contains (key_str))
                {
                    if ((val_str.isEmpty ()) || (val_str == QString(""))|| (val_str == QString())) val_str = "-";
                }

                if (val_str != QString())
                {
//                  p_used_range->setProperty ("Value", QString("'") + val_str);
                    p_used_range->setProperty ("Value",                val_str);
                }
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    FillReplacingMapCmprs ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                for (int key_idx = 0; key_idx < ReplacingMapCmprs.keys().count(); key_idx++)
                {
                    QString key       = ReplacingMapCmprs.keys().at(key_idx);
                    QString key_value = ReplacingMapCmprs.value (key);
                    int key_pos = curr_cell_text.indexOf (key);
//                  qDebug () << "curr_cell_text = " << curr_cell_text << ", key = " << key << ", value = " << key_value << ", key_pos = " << key_pos;
                    if (key_pos >= 0)
                    {
                        if ((key_value.isEmpty ()) || (key_value == QString(""))) key_value = "-";

                        curr_cell_text.replace (key_pos, key.length(), key_value);
//                      p_used_range->setProperty ("Value", QString("'") + curr_cell_text);
                        p_used_range->setProperty ("Value",                curr_cell_text);
                    }
                }
/*
//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_CMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCmprs.value (key_str);

                if (val_str != QString())
                {
                    p_used_range->setProperty ("Value", QString("'") + val_str);
                }
*/
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 6", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
//              curr_cell_text.remove (REP_TEMPLATE_TAG_GRAPH_CMPRS1);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS1) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS2) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS3) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS4) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS5) ||
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;

                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS1) mime_new.setImageData (pReportParamsCmprs->PlotEpsylonEoed);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS2) mime_new.setImageData (pReportParamsCmprs->PlotKPoristSigma);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS3) mime_new.setImageData (pReportParamsCmprs->PlottdeltaHSigma);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS4) mime_new.setImageData (pReportParamsCmprs->PlotExperimentSourceData);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS5) mime_new.setImageData (pReportParamsCmprs->PlotEoedK);

                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS1) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS1;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS2) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS2;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS3) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS3;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS4) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS4;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_CMPRS5) search_text = REP_TEMPLATE_TAG_ENDGRAPH_CMPRS5;
/*
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
*/
                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    // setup a range of 700 rows and 10 columns
//  QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
//  QString word = REP_TEMPLATE_TAG_RO;

//  range->dynamicCall ("Replace", word, "barpam");


    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSExcel_ReportShear ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;
    QAxBase   *p_sheets;
    QAxBase   *p_main_sheet;

    QAxObject *p_table_with_experiment_data = 0;
    QAxObject *p_used_range = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;
//  QList <QVariant> experiment_table_line_formats ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

    int rows_count = 0;
    int cols_count = 0;

BEGIN:

    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsShear->FileFormat_MSExcelTemplateFile, FileName);

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", QDir::toNativeSeparators(FileName));
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

    /* Доступ к списку страниц в файле excel */
    p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    p_main_sheet = p_sheets->querySubObject( "Item( int )", 1 );

    /* выяснение используемого диапазона данных */
    rows_count = 0;
    cols_count = 0;
    p_used_range = 0;
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells( int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


    FillReplacingMapCommon ();
    FillReplacingMapShear  ();


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- подготовка отсортированного по sigma списка данных экспериментов ----- //

    QList <TReportExperimentData_Shear> sorted_experiment_data = pReportParamsShear->ExperimentData;
    std::sort (sorted_experiment_data.begin(), sorted_experiment_data.end(), compare_two_experiments_by_sigma);

    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsShear->ExperimentData.count());

    curr_used_experiment_idx = 0;
    for (int i=0; i<pReportParamsShear->ExperimentData.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

//      if (!ReportParams.ExperimentData[i].UsedInFiC) continue;
        if (!sorted_experiment_data     [i].UsedInFiC) continue;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {

            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;

            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }

            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_SIGMA))
            {
                data_val       = sorted_experiment_data[i].Sigma;
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure, false);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_TAU))
            {
                data_val       = sorted_experiment_data[i].Tau;
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure, false);
            }
/*
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_DEVIATOR))
            {
                data_val       = sorted_experiment_data[i].Deviator;
                data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
                data_precision = PrecisionWithFormat (          "kPa", pReportParamsShear->Format_ExperimentData_Pressure);
                str = QString :: number (data_val, 'f', data_precision);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_DELTA_L )) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_EPSYLON1)) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_E       )) str = QString (" - ");
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_SHEAR_EXPERIMENT_TABLE_V       )) str = QString (" - ");
            else                                                                                           str = QString (" - ");
*/
//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);

    /* ----- Поиск и замена всех тегов на значения ----- */

    FillReplacingMapCommon ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCommon.value (key_str);

                if (ReplacingMapCommon.contains (key_str))
                {
                    if ((val_str.isEmpty ()) || (val_str == QString(""))|| (val_str == QString())) val_str = "-";
                }

                if (val_str != QString())
                {
//                  p_used_range->setProperty ("Value", QString("'") + val_str);
                    p_used_range->setProperty ("Value",                val_str);
                }
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    FillReplacingMapShear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                for (int key_idx = 0; key_idx < ReplacingMapShear.keys().count(); key_idx++)
                {
                    QString key       = ReplacingMapShear.keys().at(key_idx);
                    QString key_value = ReplacingMapShear.value (key);
                    int key_pos = curr_cell_text.indexOf (key);
                    if (key_pos >= 0)
                    {
                        if ((key_value.isEmpty ()) || (key_value == QString(""))) key_value = "-";

                        curr_cell_text.replace (key_pos, key.length(), key_value);
//                      p_used_range->setProperty ("Value", QString("'") + curr_cell_text);
                        p_used_range->setProperty ("Value",                curr_cell_text);
                    }
                }
/*
//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCmprs.value (key_str);

                if (val_str != QString())
                {
                    p_used_range->setProperty ("Value", QString("'") + val_str);
                }
*/
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;




    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

//  QString curr_cell_text;

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_SHEAR_EXPERIMENT_TABLE_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_SHEAR1          ) ||
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;
                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (pReportParamsShear->PlotSigmaEpsylon   );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_SHEAR1          ) mime_new.setImageData (pReportParamsShear->PlotFiC            );
                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_SHEAR1          ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_SHEAR1          ;
/*
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
*/
                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



/*
    // setup a range of 700 rows and 10 columns
    QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
    QString word = REP_TEMPLATE_TAG_RO;

//  range->dynamicCall ("Replace", word, "barpam");
*/

    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSExcel_ReportFrozenCmprs ()
{   /*
VAR: */

    bool result = false;

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;
    QAxBase   *p_sheets;
    QAxBase   *p_main_sheet;

    QAxObject *p_table_with_experiment_data = 0;
    QAxObject *p_used_range = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

    int rows_count = 0;
    int cols_count = 0;
BEGIN:

    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsFrozenCmprs->FileFormat_MSExcelTemplateFile, QDir::toNativeSeparators(FileName));

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", FileName);
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

    /* Доступ к списку страниц в файле excel */
    p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    p_main_sheet = p_sheets->querySubObject ("Item(int)", 1);

    /* выяснение используемого диапазона данных */
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells(int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


//  QMap <QString, QString> replacing_map;
    FillReplacingMapCommon      ();
    FillReplacingMapFrozenCmprs ();
//  FillReplacingMap (replacing_map, ReportParams);


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);


    // таблица данных эксперимента для варианта без оттаивания
    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }


    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsFrozenCmprs->Pressure.count());

    curr_used_experiment_idx = 0;

    for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;

            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }

            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P))
            {
                data_val       = pReportParamsFrozenCmprs->Pressure [i];
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL))
            {
                if (i <= 0) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i-1];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL))
            {
                if ((i <= 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i-1];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL))
            {
                if ((i <= 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i-1];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_f.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Epsylon_f [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->mf.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->mf [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                  data_precision = PrecisionWithFormat (          "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Ef.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Ef [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                }
            }

//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    // таблица данных эксперимента для варианта с оттаиванием
    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();

                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsFrozenCmprs->Pressure.count());

    curr_used_experiment_idx = 0;

    for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;


            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }


            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P))
            {
                data_val       = pReportParamsFrozenCmprs->Pressure [i];
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_th.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Epsylon_th [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    str = pReportParamsFrozenCmprs->FrozenThawedState [i];
                }
            }


//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);


    /* ----- Поиск и замена всех тегов на значения ----- */

    FillReplacingMapCommon ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCommon.value (key_str);

                if (ReplacingMapCommon.contains (key_str))
                {
                    if ((val_str.isEmpty ()) || (val_str == QString(""))|| (val_str == QString())) val_str = "-";
                }

                if (val_str != QString())
                {
//                  p_used_range->setProperty ("Value", QString("'") + val_str);
                    p_used_range->setProperty ("Value",                val_str);
                }
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    FillReplacingMapFrozenCmprs ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                for (int key_idx = 0; key_idx < ReplacingMapFrozenCmprs.keys().count(); key_idx++)
                {
                    QString key       = ReplacingMapFrozenCmprs.keys().at(key_idx);
                    QString key_value = ReplacingMapFrozenCmprs.value (key);
                    int key_pos = curr_cell_text.indexOf (key);
                    if (key_pos >= 0)
                    {
                        if ((key_value.isEmpty ()) || (key_value == QString(""))) key_value = "-";

                        curr_cell_text.replace (key_pos, key.length(), key_value);
//                      p_used_range->setProperty ("Value", QString("'") + curr_cell_text);
                        p_used_range->setProperty ("Value",                curr_cell_text);
                    }
                }
/*
//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapFrozenCmprs.value (key_str);

                if (val_str != QString())
                {
                    p_used_range->setProperty ("Value", QString("'") + val_str);
                }
*/
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 6", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
//              curr_cell_text.remove (REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) ||
/*
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) ||
*/
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;

                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1)
                    {
                        if (!pReportParamsFrozenCmprs->IsThawed) mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonMfP);
                        else                                     mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonThP);
                    }
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) mime_new.setImageData (pReportParamsFrozenCmprs->PlotKPoristSigma);
/*
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (ReportParams.PlotDeviatorEpsylon);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (ReportParams.PlotFiC            );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (ReportParams.PlotE50            );
*/
                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1) search_text = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) search_text = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2;
/*
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
*/
                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    // setup a range of 700 rows and 10 columns
//  QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
//  QString word = REP_TEMPLATE_TAG_RO;

//  range->dynamicCall ("Replace", word, "barpam");


    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    return result;
}
/*------------------------------------------------------------------*/
bool TReportToFile :: MSExcel_ReportSlump ()
{   /*
VAR: */

    bool result = false;

#ifdef __DELETED_FRAGMENT__

    QAxObject *pexcel = 0;
    QAxObject *pwokrbooks = 0;
    QAxObject *pbook = 0;
    QAxObject *psheets = 0;
    QAxObject *psheet = 0;
    QAxObject *pwordselection = 0;
    QAxObject *pfind = 0;
    QAxObject *pfullselection = 0;
    QAxBase   *p_sheets;
    QAxBase   *p_main_sheet;

    QAxObject *p_table_with_experiment_data = 0;
    QAxObject *p_used_range = 0;

    QList <QVariant> find_params;

    int used_experiments_count = 0;

    QVariant experiment_table_sign_row;
    QVariant experiment_table_sign_col;
    QAxObject *p_experiment_table_rows    = 0;
    QAxObject *p_experiment_table_columns = 0;
    QVariant experiment_table_row_count;
    QVariant experiment_table_col_count;
    int first_experiment_row;
    int first_experiment_col;

    QStringList         experiment_table_line_template;
    QList <QAxObject *> experiment_table_line_formats ;
    QList <QFont>       experiment_table_line_fonts   ;
    QList <QColor>      experiment_table_line_colors  ;

    int curr_used_experiment_idx;

    QAxObject *phyperlinks = 0;

    QVariant table_search_result;

    QString curr_cell_text;

    QProgressDialog *progress_dialog = 0;

    int rows_count = 0;
    int cols_count = 0;
BEGIN:

    Q_UNUSED (pwordselection);
    Q_UNUSED (pfind);
    Q_UNUSED (pfullselection);
    Q_UNUSED (p_table_with_experiment_data);
    Q_UNUSED (find_params);
    Q_UNUSED (used_experiments_count);
    Q_UNUSED (phyperlinks);
    Q_UNUSED (table_search_result    );

    /* ----- Копирование файла-шаблона в файл отчёта ----- */

    if (QFile::exists (FileName)) QFile::remove (FileName);
    QFile::copy (pReportParamsFrozenCmprs->FileFormat_MSExcelTemplateFile, QDir::toNativeSeparators(FileName));

    /* ----- Получение хендлеров приложения Excel и документа ----- */

    // получаем указатель на Excel
    pexcel = new QAxObject ("Excel.Application");
    if (!pexcel) goto END;
    pexcel->setProperty ("DisplayAlerts", false);
    // на книги
    pwokrbooks = pexcel->querySubObject ("Workbooks");
    if (!pwokrbooks) goto END;
    pwokrbooks->setProperty ("CheckCompatibility", false);
    // на директорию, откуда грузить книг
    pbook = pwokrbooks->querySubObject ("Open(const QString&)", FileName);
    if (!pbook) goto END;
    // на листы
    psheets = pbook->querySubObject ("Worksheets");
    if (!psheets) goto END;
    // 1-ый лист книги
    psheet = psheets->querySubObject ("Item(int)", 1);
    if (!psheet) goto END;

    /* Доступ к списку страниц в файле excel */
    p_sheets = pbook->querySubObject ("Worksheets");
    /* Открытие 1-ой страницы */
    p_main_sheet = p_sheets->querySubObject ("Item(int)", 1);

    /* выяснение используемого диапазона данных */
    if (p_main_sheet)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells(int, int)", 1, 1);
        if (p_used_range)
        {
            QAxObject *p_special_cell = p_used_range->querySubObject ("SpecialCells(int)", xlCellTypeLastCell);
            if (p_special_cell)
            {
                rows_count = p_special_cell->property ("Row"   ).toInt ();
                cols_count = p_special_cell->property ("Column").toInt ();
                delete p_special_cell;
            }
        }
    }
//  qDebug () << "rows_count = " << rows_count << ", " << "cols_count = " << cols_count;


    if (rows_count > EXCEL_MAX_ROW_IDX) rows_count = EXCEL_MAX_ROW_IDX;
    if (cols_count > EXCEL_MAX_COL_IDX) cols_count = EXCEL_MAX_COL_IDX;


//  QMap <QString, QString> replacing_map;
    FillReplacingMapCommon      ();
    FillReplacingMapFrozenCmprs ();
//  FillReplacingMap (replacing_map, ReportParams);


    /* ----- Поиск в шаблоне и заполнение таблицы с данными эксперимента ----- */

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);


    // таблица данных эксперимента для варианта без оттаивания
    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }


    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsFrozenCmprs->Pressure.count());

    curr_used_experiment_idx = 0;

    for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;

            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }

            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P))
            {
                data_val       = pReportParamsFrozenCmprs->Pressure [i];
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_P_INTERVAL))
            {
                if (i <= 0) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Pressure [i-1];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                    data_val       = pReportParamsFrozenCmprs->Pressure [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_DELTA_H_INTERVAL))
            {
                if ((i <= 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i-1];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_H_INTERVAL))
            {
                if ((i <= 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i-1];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str1 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    QString str2 = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);

                    str = str1 + "..." + str2;
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_EPSYLON_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_f.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Epsylon_f [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_M_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->mf.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->mf [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                  data_precision = PrecisionWithFormat (          "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa-1", pReportParamsFrozenCmprs->Format_mf, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_E_F))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Ef.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Ef [i];
//                  data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                  data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_Ef);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_Ef, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_1_PORIST))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                }
            }

//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);

    // инициализация диалога Progress Bar
    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 1", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    // таблица данных эксперимента для варианта с оттаиванием
    do
    {

    // поиск места, где находятся теги - признаки начала и конца таблиц с данными эксперимента

    bool found_flag = false;

    progress_dialog->setMaximum (rows_count-1);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();

                if (curr_cell_text == "") continue;

                if (curr_cell_text.indexOf (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN) >= 0)
                {
                    // определение номеров строки и стлобца, где стоит тег-признак

//                  qDebug () << "EXPERIMENT_TABLE FOUND" << "row = " << rowcntr << ", " << "col = " << colcntr << ", " << "curr_cell_text = " << curr_cell_text;

                    /* нахождение таблицы, в которую входит ячейка с меткою */
                    QAxObject *p_table_with_experiment_data = p_used_range->querySubObject ("CurrentRegion");

                    first_experiment_row = rowcntr;
                    first_experiment_col = colcntr;

                    // определение общего числа столбцов и строк в таблице

                    int first_col     = p_table_with_experiment_data->property ("Column").toInt ();

                    Q_UNUSED (first_col);

                    p_experiment_table_rows    = p_table_with_experiment_data->querySubObject ("Rows"   );
                    p_experiment_table_columns = p_table_with_experiment_data->querySubObject ("Columns");
                    experiment_table_row_count = p_experiment_table_rows   ->property ("Count");
                    experiment_table_col_count = p_experiment_table_columns->property ("Count");
//                  qDebug () << "ExperimentTable, RowCount = " << experiment_table_row_count.toInt() << "ColumnCount = " << experiment_table_col_count.toInt();

                    found_flag = true ;
                    break;
                }

            }

            if (found_flag) break;
        }

        if (found_flag) break;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    if (!found_flag) break;

    // ----- проход по всем ячейкам строки, где содержится тег-признак ----- //
    // ----- и заполнение шаблона строк данных экспериментов           ----- //

    experiment_table_line_template.clear ();
    experiment_table_line_formats .clear ();
    experiment_table_line_fonts   .clear ();
    experiment_table_line_colors  .clear ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 2", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (experiment_table_col_count.toInt());

    for (int cell_col = 1; cell_col <= experiment_table_col_count.toInt(); cell_col ++)
    {
        p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + cell_col - 1);
        if (!p_used_range) continue;

        curr_cell_text = p_used_range->property ("Value").toString ();
        if (curr_cell_text == "") continue;

//      qDebug () << "CELL TEXT = " << curr_cell_text << " Row=" << first_experiment_row << " Col=" << cell_col;

        QString s = curr_cell_text;
//      s.chop   (2);                        // удаление концевых символов перевода строки и т.п.
        s.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_2_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
        s.remove (" ");                      // удаление пробелов
        s.remove ("\t");                     // удаление пробелов
        s.remove ("\r");                     // удаление символов перевода строки и т.п.
        s.remove ("\n");                     // удаление символов перевода строки и т.п.
        experiment_table_line_template << s;

        QAxObject *format = p_used_range->querySubObject ("Font");
//      qDebug () << "FONTTT!!!: "    << format->property ("Name"     ).toString ()
//                << ", bold = "      << format->property ("Bold"     ).toBool   ()
//                << ", underline = " << format->property ("Underline").toBool   ();
        experiment_table_line_formats  << format;
//      QFont font = p_used_range->property ("Font").value <QFont> ();
        QFont font;
        font.setFamily    (format->property ("Name"     ).toString ());
        font.setBold      (format->property ("Bold"     ).toBool   ());
        font.setPointSize (format->property ("Size"     ).toInt    ());
        font.setItalic    (format->property ("Italic"   ).toBool   ());
        font.setUnderline (format->property ("Underline").toBool   ());
        experiment_table_line_fonts << font;
        QColor color;
        color = format->property ("Color").value <QColor> ();
        experiment_table_line_colors << color;
//      qDebug () << "FON333!!!: " << font.family() << ", bold = " << font.bold () << ", underline = " << font.underline () << ", color = " << color;

        if (p_used_range) delete p_used_range; p_used_range = 0;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (cell_col);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;
/*
    for (int i=0; i<experiment_table_line_template.count(); i++)
    {
        qDebug () << "Table line template [" << i << "] = " << experiment_table_line_template [i];
    }
*/
    // ----- заполнение ячеек строки данными эксперимента ----- //

    psheet->dynamicCall ("Activate");

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 3", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (pReportParamsFrozenCmprs->Pressure.count());

    curr_used_experiment_idx = 0;

    for (int i=0; i<pReportParamsFrozenCmprs->Pressure.count(); i++)
    {
        int row = first_experiment_row + curr_used_experiment_idx;

        for (int j=1; j<=experiment_table_line_template.count(); j++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", row, first_experiment_col + j - 1);
            if (!p_used_range) continue;


            // Нужно чтобы формат ячеек данных во всех строках таблицы
            // был таким же, как и в первой строке данных.
            // Для этого в каждую ячейку сначала копируется целиком
            // ячейка того же столбца из первой строки. Только после
            // этого заносятся собственно данные.
            // Понятно, что для ячеек 1-ой строки никакого копирования
            // не требуется - сразу данные.
            QAxObject *p_first_row_cell = 0;
            if (i>0) p_first_row_cell = p_main_sheet->querySubObject ("Cells (int, int)", first_experiment_row, first_experiment_col + j - 1);
            if (p_first_row_cell)
            {
                p_first_row_cell->dynamicCall ("Select");
                p_first_row_cell->dynamicCall ("Copy");
                p_used_range    ->dynamicCall ("Select");
                psheet->dynamicCall ("Paste");
            }


            QString str = "";
            double data_val;    int data_precision;
            if (0);
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_P))
            {
                data_val       = pReportParamsFrozenCmprs->Pressure [i];
//              data_val       = ValueWithFormat     (data_val, "kPa", pReportParamsFrozenCmprs->Format_P);
//              data_precision = PrecisionWithFormat (          "kPa", pReportParamsFrozenCmprs->Format_P);
//              str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                str = ValueTextWithFormat (data_val, "kPa", pReportParamsFrozenCmprs->Format_P, false);
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_DELTA_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->DeltaH.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->DeltaH [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_DeltaH);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_DeltaH, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_H))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->H.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->H [i];
//                  data_val       = ValueWithFormat     (data_val, "mm", pReportParamsFrozenCmprs->Format_H);
//                  data_precision = PrecisionWithFormat (          "mm", pReportParamsFrozenCmprs->Format_H);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "mm", pReportParamsFrozenCmprs->Format_H, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_EPSYLON_TH))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->Epsylon_th.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->Epsylon_th [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_Epsylon);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_Epsylon, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_PORIST))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    data_val       = pReportParamsFrozenCmprs->e_porist [i];
//                  data_val       = ValueWithFormat     (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  data_precision = PrecisionWithFormat (          "д.е.", pReportParamsFrozenCmprs->Format_e_porist);
//                  str = QString :: number (data_val, 'f', data_precision).replace (".", ",");
                    str = ValueTextWithFormat (data_val, "д.е.", pReportParamsFrozenCmprs->Format_e_porist, false);
                }
            }
            else if (experiment_table_line_template[j-1] == QString(REP_TEMPLATE_TAG_FROZENCMPRS_EXPERIMENT_TABLE_2_FROZEN_THAWED))
            {
                if ((i < 0) || (i >= pReportParamsFrozenCmprs->e_porist.count ())) str = QString (" - ");
                else
                {
                    str = pReportParamsFrozenCmprs->FrozenThawedState [i];
                }
            }


//          p_used_range->setProperty ("Value", QString("'") + str);
            p_used_range->setProperty ("Value",                str);
            QAxObject * p_font = p_used_range->querySubObject ("Font");

            Q_UNUSED (p_font);
        }

        curr_used_experiment_idx ++ ;

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (i);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }
    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;


    } while (0);


    /* ----- Поиск и замена всех тегов на значения ----- */

    FillReplacingMapCommon ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 4", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapCommon.value (key_str);

                if (ReplacingMapCommon.contains (key_str))
                {
                    if ((val_str.isEmpty ()) || (val_str == QString(""))|| (val_str == QString())) val_str = "-";
                }

                if (val_str != QString())
                {
//                  p_used_range->setProperty ("Value", QString("'") + val_str);
                    p_used_range->setProperty ("Value",                val_str);
                }
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    FillReplacingMapFrozenCmprs ();

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 5", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                QString key_str;
                QString val_str;

                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

                for (int key_idx = 0; key_idx < ReplacingMapFrozenCmprs.keys().count(); key_idx++)
                {
                    QString key       = ReplacingMapFrozenCmprs.keys().at(key_idx);
                    QString key_value = ReplacingMapFrozenCmprs.value (key);
                    int key_pos = curr_cell_text.indexOf (key);
                    if (key_pos >= 0)
                    {
                        if ((key_value.isEmpty ()) || (key_value == QString(""))) key_value = "-";

                        curr_cell_text.replace (key_pos, key.length(), key_value);
//                      p_used_range->setProperty ("Value", QString("'") + curr_cell_text);
                        p_used_range->setProperty ("Value",                curr_cell_text);
                    }
                }
/*
//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
                curr_cell_text.remove (REP_TEMPLATE_FROZENCMPRS_TABLE_1_SIGN);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                key_str   = curr_cell_text;
                val_str   = ReplacingMapFrozenCmprs.value (key_str);

                if (val_str != QString())
                {
                    p_used_range->setProperty ("Value", QString("'") + val_str);
                }
*/
            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;



    /* ----- проход по всем ячейкам листа в поисках тегов вставки графиков ----- */
    /* ----- и собственно вставка графиков                                 ----- */

    progress_dialog = new QProgressDialog ("Подготовка отчёта\nЭтап 6", "&Отмена", 0, 100, pParentWidget);
    progress_dialog->setWindowTitle ("Пожалуйста, подождите...");
    progress_dialog->setMinimumDuration (1000);
    progress_dialog->setValue (0);

    progress_dialog->setMaximum (rows_count);

    for (int rowcntr = 1; rowcntr <= rows_count; rowcntr++)
    {
        for (int colcntr = 1; colcntr <= cols_count; colcntr++)
        {
            p_used_range = p_main_sheet->querySubObject ("Cells (int, int)", rowcntr, colcntr);
            if (p_used_range)
            {
                curr_cell_text = p_used_range->property ("Value").toString ();
                if (curr_cell_text == "") continue;

//              curr_cell_text.chop   (2);                        // удаление концевых символов перевода строки и т.п.
//              curr_cell_text.remove (REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1);    // удаление тега-признака, если он присутствует в теле ячейки
                curr_cell_text.remove (" ");                      // удаление пробелов
                curr_cell_text.remove ("\t");                     // удаление пробелов
                curr_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                curr_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                // вставка графиков если встретится соответствующий тег

                if (
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) ||
/*
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) ||
                       (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) ||
*/
                   0)
                {
                    // стираем всё, что до этого было в ячейке
                    p_used_range->setProperty ("Value", QString (""));

                    p_used_range->dynamicCall ("Select");

                    QClipboard *clip = QApplication :: clipboard ();
                    QMimeData  mime_new;

                    if (0);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1)
                    {
                        if (!pReportParamsFrozenCmprs->IsThawed) mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonMfP);
                        else                                     mime_new.setImageData (pReportParamsFrozenCmprs->PlotEpsylonThP);
                    }
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) mime_new.setImageData (pReportParamsFrozenCmprs->PlotKPoristSigma);
/*
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) mime_new.setImageData (ReportParams.PlotDeviatorEpsylon);
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) mime_new.setImageData (ReportParams.PlotFiC            );
                    else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) mime_new.setImageData (ReportParams.PlotE50            );
*/
                    clip->setMimeData (&mime_new);

                    /* вставка изображения графика */
                    {
                        int shapes_count = 0;
                        QAxObject *p_shapes = psheet->querySubObject ("Shapes");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        //                  pwordselection->dynamicCall ("Paste()");
                                            psheet->dynamicCall ("Paste");
                        shapes_count = p_shapes->property ("Count").toInt ();
                        QAxObject *p_shape = psheet->querySubObject ("Shapes(QVariant)", shapes_count);

                        /* поиск ячейки окончания графика (правой нижней ячейки, ограничивающей область графика) */

                        QString    search_text = "";
                        QAxObject *p_curr_checked_cell   ;
                        QString    curr_checked_cell_text;
                        int max_size_x = -1;
                        int max_size_y = -1;

                        if (0);
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS1) search_text = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS1;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_FROZENCMPRS2) search_text = REP_TEMPLATE_TAG_ENDGRAPH_FROZENCMPRS2;
/*
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_EPSYLON_DEVIATOR) search_text = REP_TEMPLATE_TAG_ENDGRAPH_EPSYLON_DEVIATOR;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_COLOUMB_MOHR    ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_COLOUMB_MOHR    ;
                        else if (curr_cell_text == REP_TEMPLATE_TAG_GRAPH_E_E50           ) search_text = REP_TEMPLATE_TAG_ENDGRAPH_E_E50           ;
*/
                        bool found = false;

                        for (int row_checked = rowcntr; row_checked <= rows_count; row_checked++)
                        {

                            for (int col_checked = colcntr; col_checked <= cols_count; col_checked++)
                            {
                                p_curr_checked_cell    = p_main_sheet->querySubObject ("Cells (int, int)", row_checked, col_checked);
                                curr_checked_cell_text = p_curr_checked_cell->property ("Value").toString ();

                                if (curr_checked_cell_text == "") continue;

                                curr_checked_cell_text.remove (" ");                      // удаление пробелов
                                curr_checked_cell_text.remove ("\t");                     // удаление пробелов
                                curr_checked_cell_text.remove ("\r");                     // удаление символов перевода строки и т.п.
                                curr_checked_cell_text.remove ("\n");                     // удаление символов перевода строки и т.п.

                                // если найдена ячейка, отмеченная как окончание области вывода графика, то
                                if (curr_checked_cell_text == search_text)
                                {
                                    // стираем всё, что до этого было в ячейке
                                    p_curr_checked_cell->setProperty ("Value", QString (""));

                                    // вычисляем и запоминаем размеры этой области
                                    int begin_top  = p_used_range       ->property ("Top"   ).toInt ();
                                    int begin_left = p_used_range       ->property ("Left"  ).toInt ();
                                    int end_top    = p_curr_checked_cell->property ("Top"   ).toInt ();
                                    int end_left   = p_curr_checked_cell->property ("Left"  ).toInt ();
                                    int end_height = p_curr_checked_cell->property ("Height").toInt ();
                                    int end_width  = p_curr_checked_cell->property ("Width" ).toInt ();
                                    max_size_x = end_left + (end_width  / 1) - begin_left;
                                    max_size_y = end_top  + (end_height / 2) - begin_top ;

                                    // устанавливается признак "найдена точка окончания области вывода графика"
                                    found = true;
                                }

                                if (found) break;
                            }

                            if (found) break;
                        }

                        // если найдена ячейка, отмеченная как окончание области, вывода графика,
                        // то меняем размер изображения (картинки с графиком), чтобы оно не
                        // выходило за рамки области
                        if (found)
                        {
                            int curr_shape_height = p_shape->property ("Height").toInt ();
                            int curr_shape_width  = p_shape->property ("Width" ).toInt ();
                            double k_src = (double) curr_shape_height / (double) curr_shape_width;
                            double k_rep = (double) max_size_y        / (double) max_size_x      ;
                            if (k_src >= k_rep) {p_shape->setProperty ("Height", max_size_y);}
                            else                {p_shape->setProperty ("Width" , max_size_x);}
                        }
                    }

                } // конец условия "встретился тег начала графика"

            }
        }

        // отрисовка диалога хода вычислений (progress bar)
        progress_dialog->setValue (rowcntr);
        qApp->processEvents ();
        if (progress_dialog->wasCanceled())
        {
            if (progress_dialog) delete progress_dialog;
            progress_dialog = 0;
            goto END;
        }

    }

    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

    // setup a range of 700 rows and 10 columns
//  QAxObject *range     = psheet->querySubObject ("Range(A1,Z500)");


    // find a word
//  QString word = REP_TEMPLATE_TAG_RO;

//  range->dynamicCall ("Replace", word, "barpam");


    pbook ->dynamicCall ("Save()");
    pexcel->setProperty ("DisplayAlerts", true);

    // don't forget to quit Excel
//  pbook ->dynamicCall ("Save()");
    pexcel->dynamicCall ("Quit()");
    delete pexcel;


    /* ----- Завершающее закрытие документа ----- */

    result = true;

/*
    QAxObject *excel     = new QAxObject ("Excel.Application");
    QAxObject *workbooks = excel->querySubObject ("Workbooks");
    QAxObject *workbook  = workbooks->querySubObject ("Open(const QString&)", FileName);
    QAxObject *sheets    = workbook->querySubObject ("Worksheets");
    QAxObject *sheet     = sheets->querySubObject ("Item(int)", 1);    // use first worksheet
*/

END:
/*
    // !!!ATT!!! удаление элементов QAxObject производится в обратном порядке,
    //           чтобы не уничтожить корневые элементы раньше зависимых от них
    //           и, тем самым, не вызвать ошибку при удалении зависимых
    if (phyperlinks                 ) {delete phyperlinks                 ; phyperlinks                  = 0;}
    if (p_experiment_table_rows     ) {delete p_experiment_table_rows     ; p_experiment_table_rows      = 0;}
    if (p_experiment_table_columns  ) {delete p_experiment_table_columns  ; p_experiment_table_columns   = 0;}
    if (p_table_with_experiment_data) {delete p_table_with_experiment_data; p_table_with_experiment_data = 0;}
    if (pfind                       ) {delete pfind                       ; pfind                        = 0;}
    if (pwordselection              ) {delete pwordselection              ; pwordselection               = 0;}
    if (pfullselection              ) {delete pfullselection              ; pfullselection               = 0;}
    if (pdoc                        ) {delete pdoc                        ; pdoc                         = 0;}
    if (pword)
    {
        pword->querySubObject ("ActiveDocument")->dynamicCall("Close()");
        pword->dynamicCall ("Quit()");
    }
//  if (pword                       ) {delete pword                       ; pword                        = 0;}
*/
    if (progress_dialog) delete progress_dialog;
    progress_dialog = 0;

#endif /*__DELETED_FRAGMENT__*/

    return result;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void TReportToFile :: FillReplacingMapCommon  ()
{
    QString str_key, str_val;

    ReplacingMapCommon.clear ();

    str_key = REP_TEMPLATE_TAG_RO  ;
    str_val = pReportParamsCommon->GruntParam [1]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_RO_S;
    str_val = pReportParamsCommon->GruntParam [0]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_RO_D;
    str_val = pReportParamsCommon->GruntParam [2]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_KPOR    ;
//  str_val = pReportParamsCommon->GruntParam_Kpor         .Value.replace (".", ",");    ???
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PORIST_N;
    str_val = pReportParamsCommon->GruntParam [3]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PORIST_E;
    str_val = pReportParamsCommon->GruntParam [4]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_SR;
    str_val = pReportParamsCommon->GruntParam [6]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_W ;
    str_val = pReportParamsCommon->GruntParam [5]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_WL;
    str_val = pReportParamsCommon->WLAZHN_TEKUCH                 .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_WLAZHN_WP;
    str_val = pReportParamsCommon->WLAZHN_RASKAT                 .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_WLAZHN_WP;
//  str_val = pReportParamsCommon->GruntParam_Wlazhn_Wp    .Value.replace (".", ",");    ???
//  ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PLAST_IP;
    str_val = pReportParamsCommon->GruntParam [7]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PLAST_IL;
    str_val = pReportParamsCommon->GruntParam [8]          .Value.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SKALN_SIGMA_SZH ;
    str_val = pReportParamsCommon->SKALN_SIGMA_SZH .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SKALN_SIGMA_RAST;
    str_val = pReportParamsCommon->SKALN_SIGMA_RAST.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRAN_P10     ;
    str_val = pReportParamsCommon->GRAN_P10      .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_10_5    ;
    str_val = pReportParamsCommon->GRAN_10_5     .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_5_2     ;
    str_val = pReportParamsCommon->GRAN_5_2      .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_2_1     ;
    str_val = pReportParamsCommon->GRAN_2_1      .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_1_05    ;
    str_val = pReportParamsCommon->GRAN_1_05     .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_05_025  ;
    str_val = pReportParamsCommon->GRAN_05_025   .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_025_01  ;
    str_val = pReportParamsCommon->GRAN_025_01  .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_01_005  ;
    str_val = pReportParamsCommon->GRAN_01_005  .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_005_001 ;
    str_val = pReportParamsCommon->GRAN_005_001 .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_001_0005;
    str_val = pReportParamsCommon->GRAN_001_0005.replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRAN_m0005   ;
    str_val = pReportParamsCommon->GRAN_m0005   .replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_NO_VYRABOTKI;
    str_val = pReportParamsCommon->SkvazhinaName;
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP;
    str_val = (QString :: number (pReportParamsCommon->Deep)).replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP_FROM;
    str_val = (QString :: number (pReportParamsCommon->Deep)).replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_DEEP_TO;
    str_val = (QString :: number (pReportParamsCommon->Deep)).replace (".", ",");
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_NO;
    str_val = pReportParamsCommon->LaborNo;
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_IGE;
    str_val = pReportParamsCommon->IGE;
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_GRUNT;
    str_val = pReportParamsCommon->GruntName;
    ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_PRIBOR;
//  str_val = pReportParamsCommon->EquipmentName;
//  ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_SIZE_D;
//  str_val = QString :: number (pReportParamsCommon->ObrazecDiameter);
//  ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_SIZE_H;
//  str_val = QString :: number (pReportParamsCommon->ObrazecHeight);
//  ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_SIZE_S;
//  str_val = QString :: number (pReportParamsCommon->ObrazecDiameter * pReportParamsCommon->ObrazecDiameter * 3.14159265354 / 4.0);
//  ReplacingMapCommon.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_CAPTION;
//  str_val = pReportParamsCommon->ExperimentSchema;
//  str_val = "?????";
//  ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_STOCK;
    str_val = "";
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_OPERATOR;
    str_val = pReportParamsCommon->Podpis[0].RightPart;
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LAB_CONTROL;
    str_val = pReportParamsCommon->Podpis[1].RightPart;
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PAGE_BREAK;
    str_val = "\n";
    ReplacingMapCommon.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_LOBJECT;
    str_val = pReportParamsCommon->ObjectName;
    ReplacingMapCommon.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_DATE;
    str_val = QDateTime::currentDateTime().toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);

    return;
}
/*------------------------------------------------------------------*/
void TReportToFile :: FillReplacingMapPrs3  ()
{
    QString str_key, str_val;

    str_key = REP_TEMPLATE_TAG_PRS3_STRESS;
    str_val = "";
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FI;
//  str_val = QString :: number (ReportParams.Fi);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->Fi, "degree", pReportParamsPrs3->Format_Fi);
//      int    data_precision = PrecisionWithFormat (                       "degree", pReportParamsPrs3->Format_Fi);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->Fi, "degree", pReportParamsPrs3->Format_Fi, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_C;
//  str_val = QString :: number (ReportParams.C);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->C, "kPa", pReportParamsPrs3->Format_C);
//      int    data_precision = PrecisionWithFormat (                      "kPa", pReportParamsPrs3->Format_C);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->C, "kPa", pReportParamsPrs3->Format_C, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E;
//  str_val = QString :: number (ReportParams.E50);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->E50, "МПа", pReportParamsPrs3->Format_E50);
        double data_val       = ValueWithFormat     (pReportParamsPrs3->Etangent, "МПа", pReportParamsPrs3->Format_E50);
        if (data_val < 0) data_val = - data_val;
//      int    data_precision = PrecisionWithFormat (                             "МПа", pReportParamsPrs3->Format_E50);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (data_val, "МПа", pReportParamsPrs3->Format_E50, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50;
//  str_val = QString :: number (ReportParams.E50);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->E50, "МПа", pReportParamsPrs3->Format_E50);
//      int    data_precision = PrecisionWithFormat (                        "МПа", pReportParamsPrs3->Format_E50);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->E50, "МПа", pReportParamsPrs3->Format_E50, false);
#ifdef __TEMPORARY_DELETED_11_09_2020__
#endif /*__TEMPORARY_DELETED_11_09_2020__*/
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU;
//  str_val = QString :: number (ReportParams.Cu);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->Cu, "kPa", pReportParamsPrs3->Format_Cu);
//      int    data_precision = PrecisionWithFormat (                       "kPa", pReportParamsPrs3->Format_Cu);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->Cu, "kPa", pReportParamsPrs3->Format_Cu, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_PUASSON;
//  str_val = QString :: number (ReportParams.Cu);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->Puasson, "д.е.", pReportParamsPrs3->Format_PUASSON);
//      int    data_precision = PrecisionWithFormat (                            "д.е.", pReportParamsPrs3->Format_PUASSON);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->Puasson, "д.е.", pReportParamsPrs3->Format_PUASSON, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR;
//  str_val = QString :: number (ReportParams.E50);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->Eur, "МПа", pReportParamsPrs3->Format_E50);
//      int    data_precision = PrecisionWithFormat (                        "МПа", pReportParamsPrs3->Format_E50);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->Eur, "МПа", pReportParamsPrs3->Format_E50, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN;
//  str_val = QString :: number (ReportParams.Cu);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->Dilatan, "д.е.", pReportParamsPrs3->Format_DILATAN);
//      int    data_precision = PrecisionWithFormat (                            "д.е.", pReportParamsPrs3->Format_DILATAN);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->Dilatan, "д.е.", pReportParamsPrs3->Format_DILATAN, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_SIGMA3A;
//  str_val = QString :: number (ReportParams.ConsPressMpa_FiC);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->ConsPressMpa_FiC, "МПа", pReportParamsPrs3->Format_ConsPressMpa_FiC);
//      int    data_precision = PrecisionWithFormat (                                     "МПа", pReportParamsPrs3->Format_ConsPressMpa_FiC);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->ConsPressMpa_FiC, "МПа", pReportParamsPrs3->Format_ConsPressMpa_FiC, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_SIGMA3B;
//  str_val = QString :: number (ReportParams.ConsPressMpa_E50);
    {
//      double data_val       = ValueWithFormat     (pReportParamsPrs3->ConsPressMpa_FiC, "МПа", pReportParamsPrs3->Format_ConsPressMpa_E50);
//      int    data_precision = PrecisionWithFormat (                                     "МПа", pReportParamsPrs3->Format_ConsPressMpa_E50);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsPrs3->ConsPressMpa_FiC, "МПа", pReportParamsPrs3->Format_ConsPressMpa_E50, false);
    }
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_ADH; // ADH_UNIT - единицы измерения C
//  str_val = pReportParamsPrs3->Format_C.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_C.UnitName, pReportParamsPrs3->Format_C);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_IFR; // IFR_UNIT - единицы измерения Fi
//  str_val = pReportParamsPrs3->Format_Fi.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_Fi.UnitName, pReportParamsPrs3->Format_Fi);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_E_E50; // EE50_UNIT - единицы измерения E, E50
//  str_val = pReportParamsPrs3->Format_E50.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_E50.UnitName, pReportParamsPrs3->Format_E50);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_CU; // CU_UNIT - единицы измерения Cu
//  str_val = pReportParamsPrs3->Format_Cu.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_Cu.UnitName, pReportParamsPrs3->Format_Cu);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3A; // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
//  str_val = pReportParamsPrs3->Format_ConsPressMpa_FiC.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_ConsPressMpa_FiC.UnitName, pReportParamsPrs3->Format_ConsPressMpa_FiC);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_SIGMA3B; // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
//  str_val = pReportParamsPrs3->Format_ConsPressMpa_E50.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_ConsPressMpa_E50.UnitName, pReportParamsPrs3->Format_ConsPressMpa_E50);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_PRESS; // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта
//  str_val = pReportParamsPrs3->Format_ExperimentData_Pressure.UnitName;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_ExperimentData_Pressure.UnitName, pReportParamsPrs3->Format_ExperimentData_Pressure);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_PUASSON;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_PUASSON.UnitName, pReportParamsPrs3->Format_PUASSON);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_UNIT_DILATAN;
    str_val = UnitNameWithFormat (pReportParamsPrs3->Format_DILATAN.UnitName, pReportParamsPrs3->Format_DILATAN);
    ReplacingMapPrs3.insert (str_key, str_val);


    str_key = REP_TEMPLATE_TAG_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FIC_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_FiC.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_E50_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_E50.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_E50.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_E50.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_ENU.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_ENU.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_ENU.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_CU_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_CU.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_CU.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_CU.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_EUR.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_EUR.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_EUR.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_D;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_DILATAN.ObrazecDiameter)).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_H;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_DILATAN.ObrazecHeight  )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_SIZE_S;
    str_val = (QString :: number (pReportParamsPrs3->ExperimentCommonParams_DILATAN.ObrazecArea () )).replace (".", ",");
    ReplacingMapPrs3.insert (str_key, str_val);


    str_key = REP_TEMPLATE_TAG_CAPTION;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FIC_EXPTYPE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_EXPTYPE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_E50.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_EXPTYPE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_ENU.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_EXPTYPE ;
    str_val = pReportParamsPrs3->ExperimentCommonParams_CU .Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_EXPTYPE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_EUR.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_EXPTYPE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_DILATAN.Schema;
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FIC_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_E50.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_ENU.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_PRIBOR ;
    str_val = pReportParamsPrs3->ExperimentCommonParams_CU.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_EUR.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_PRIBOR;
    str_val = pReportParamsPrs3->ExperimentCommonParams_DILATAN.EquipmentName;
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRS3_FIC_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_E50.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_ENU.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_CU.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_EUR.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_DATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_DILATAN.DATE.toString ("dd.MM.yyyy");
    ReplacingMapPrs3.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_FIC_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_FiC.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_E50_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_E50.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_ENU_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_ENU.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_CU_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_CU.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_EUR_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_EUR.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_PRS3_DILATAN_GRUNT_STATE;
    str_val = pReportParamsPrs3->ExperimentCommonParams_DILATAN.SoilState;
    ReplacingMapPrs3.insert (str_key, str_val);

    return;
}
/*------------------------------------------------------------------*/
void TReportToFile :: FillReplacingMapCmprs ()
{
    QString str_key, str_val;

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_P;
    {
        double data_val;
        int    data_precision;

//      data_val       = ValueWithFormat     (pReportParamsCmprs->Pressure_i_1, "kPa", pReportParamsCmprs->Format_P);
//      data_precision = PrecisionWithFormat (                                  "kPa", pReportParamsCmprs->Format_P);
//      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str1 = ValueTextWithFormat (pReportParamsCmprs->Pressure_i_1, "kPa", pReportParamsCmprs->Format_P, false);

//      data_val       = ValueWithFormat     (pReportParamsCmprs->Pressure_i, "kPa", pReportParamsCmprs->Format_P);
//      data_precision = PrecisionWithFormat (                                "kPa", pReportParamsCmprs->Format_P);
//      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str2 = ValueTextWithFormat (pReportParamsCmprs->Pressure_i, "kPa", pReportParamsCmprs->Format_P, false);

        str_val = str1 + "..." + str2;
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_EPSYLON;
    {
        double data_val;
        int    data_precision;
        QString str1 = ValueTextWithFormat (pReportParamsCmprs->Epsylon_i_1, "д.е.", pReportParamsCmprs->Format_Epsylon, false);
        QString str2 = ValueTextWithFormat (pReportParamsCmprs->Epsylon_i  , "д.е.", pReportParamsCmprs->Format_Epsylon, false);

        str_val = str1 + "..." + str2;
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_DELTA_H;
    {
        double data_val;
        int    data_precision;

//      data_val       = ValueWithFormat     (pReportParamsCmprs->DeltaH_i_1, "mm", pReportParamsCmprs->Format_DeltaH);
//      data_precision = PrecisionWithFormat (                                "mm", pReportParamsCmprs->Format_DeltaH);
//      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str1 = ValueTextWithFormat (pReportParamsCmprs->DeltaH_i_1, "mm", pReportParamsCmprs->Format_DeltaH, false);

//      data_val       = ValueWithFormat     (pReportParamsCmprs->DeltaH_i, "mm", pReportParamsCmprs->Format_DeltaH);
//      data_precision = PrecisionWithFormat (                              "mm", pReportParamsCmprs->Format_DeltaH);
//      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str2 = ValueTextWithFormat (pReportParamsCmprs->DeltaH_i, "mm", pReportParamsCmprs->Format_DeltaH, false);

        str_val = str1 + "..." + str2;
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_PORIST;
    {
        double data_val;
        int    data_precision;
        QString str1 = ValueTextWithFormat (pReportParamsCmprs->e_porist_i_1, "д.е.", pReportParamsCmprs->Format_e_porist, false);
        QString str2 = ValueTextWithFormat (pReportParamsCmprs->e_porist_i  , "д.е.", pReportParamsCmprs->Format_e_porist, false);

        str_val = str1 + "..." + str2;
    }
    ReplacingMapCmprs.insert (str_key, str_val);




    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_EOED;
    {
//      double data_val       = ValueWithFormat     (pReportParamsCmprs->Eoed_i, "kPa", pReportParamsCmprs->Format_Eoed);
//      int    data_precision = PrecisionWithFormat (                            "kPa", pReportParamsCmprs->Format_Eoed);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsCmprs->Eoed_i, "kPa", pReportParamsCmprs->Format_Eoed, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_E_K;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->Ek_i, "kPa", pReportParamsCmprs->Format_Eoed, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_INTERVAL_M0;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->m0_i, "кПа-1", pReportParamsCmprs->Format_m0, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);


    str_key = REP_TEMPLATE_TAG_CMPRS_PREF;
    {
//      double data_val       = ValueWithFormat     (pReportParamsCmprs->Pref, "kPa", pReportParamsCmprs->Format_P);
//      int    data_precision = PrecisionWithFormat (                          "kPa", pReportParamsCmprs->Format_P);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsCmprs->Pref, "kPa", pReportParamsCmprs->Format_P, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_EOEDREF;
    {
//      double data_val       = ValueWithFormat     (pReportParamsCmprs->Eoed_ref, "kPa", pReportParamsCmprs->Format_Eoed);
//      int    data_precision = PrecisionWithFormat (                              "kPa", pReportParamsCmprs->Format_Eoed);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsCmprs->Eoed_ref, "kPa", pReportParamsCmprs->Format_Eoed, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_M;
    {
//      str_val = QString :: number (pReportParamsCmprs->m);
//      double data_val       = ValueWithFormat     (pReportParamsCmprs->m, "", pReportParamsCmprs->Format_m);
//      int    data_precision = PrecisionWithFormat (                       "", pReportParamsCmprs->Format_m);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsCmprs->m, "", pReportParamsCmprs->Format_m, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_SIGMA_ZG;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->SigmaZG, "кПа", pReportParamsCmprs->Format_P, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_EPSYLON_ZG;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->EpsylonZG, "д.е.", pReportParamsCmprs->Format_Epsylon, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_EPSYLON_A;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->EpsylonA, "д.е.", pReportParamsCmprs->Format_Epsylon, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_EOEDK;
    {
        str_val = ValueTextWithFormat (pReportParamsCmprs->EoedK, "кПа", pReportParamsCmprs->Format_Eoed, false);
    }
    ReplacingMapCmprs.insert (str_key, str_val);


    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_P; // единицы измерения P
//  str_val = pReportParamsCmprs->Format_P.UnitName;
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_P.UnitName, pReportParamsCmprs->Format_P);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_EPSYLON; // единицы измерения Epsylon
//  str_val = pReportParamsCmprs->Format_Epsylon.UnitName;
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_Epsylon.UnitName, pReportParamsCmprs->Format_Epsylon);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_EOED; // единицы измерения Eoed
//  str_val = pReportParamsCmprs->Format_Eoed.UnitName;
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_Eoed.UnitName, pReportParamsCmprs->Format_Eoed);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_DELTA_H; // единицы измерения DeltaH
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_DeltaH.UnitName, pReportParamsCmprs->Format_DeltaH);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_PORIST; // единицы измерения Kporist (e_porist)
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_e_porist.UnitName, pReportParamsCmprs->Format_e_porist);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_UNIT_M0; // единицы измерения m0
    str_val = UnitNameWithFormat (pReportParamsCmprs->Format_m0.UnitName, pReportParamsCmprs->Format_m0);
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SIZE_D;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_H;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_S;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CMPRS_SIZE_D;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_SIZE_H;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_SIZE_S;
    str_val = QString :: number (pReportParamsCmprs->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CAPTION;
    str_val = pReportParamsCmprs->ExperimentCommonParams.Schema;
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_EXPTYPE;
    str_val = pReportParamsCmprs->ExperimentCommonParams.Schema;
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRIBOR;
    str_val = pReportParamsCmprs->ExperimentCommonParams.EquipmentName;
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_PRIBOR;
    str_val = pReportParamsCmprs->ExperimentCommonParams.EquipmentName;
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_DATE;
    str_val = pReportParamsCmprs->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_DATE;
    str_val = pReportParamsCmprs->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRUNT_STATE;
    str_val = pReportParamsCmprs->ExperimentCommonParams.SoilState;
    ReplacingMapCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_CMPRS_GRUNT_STATE;
    str_val = pReportParamsCmprs->ExperimentCommonParams.SoilState;
    ReplacingMapCmprs.insert (str_key, str_val);
}
/*------------------------------------------------------------------*/
void TReportToFile :: FillReplacingMapShear ()
{
    QString str_key, str_val;

    str_key = REP_TEMPLATE_TAG_SHEAR_STRESS;
    str_val = "";
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_FI;
    {
//      double data_val       = ValueWithFormat     (pReportParamsShear->Fi, "degree", pReportParamsShear->Format_Fi);
//      int    data_precision = PrecisionWithFormat (                        "degree", pReportParamsShear->Format_Fi);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsShear->Fi, "degree", pReportParamsShear->Format_Fi, false);
    }
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_C;
    {
//      double data_val       = ValueWithFormat     (pReportParamsShear->C, "kPa", pReportParamsShear->Format_C);
//      int    data_precision = PrecisionWithFormat (                       "kPa", pReportParamsShear->Format_C);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsShear->C, "kPa", pReportParamsShear->Format_C, false);
    }
    ReplacingMapShear.insert (str_key, str_val);
/*
    str_key = REP_TEMPLATE_TAG_SHEAR_E;
    {
        double data_val       = ValueWithFormat     (pReportParamsShear->E50, "МПа", pReportParamsShear->Format_E50);
        if (data_val < 0) data_val = - data_val;
        int    data_precision = PrecisionWithFormat (                         "МПа", pReportParamsShear->Format_E50);
        str_val = QString :: number (data_val, 'f', data_precision);
    }
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_E50;
    {
        double data_val       = ValueWithFormat     (pReportParamsShear->E50, "МПа", pReportParamsShear->Format_E50);
        int    data_precision = PrecisionWithFormat (                         "МПа", pReportParamsShear->Format_E50);
        str_val = QString :: number (data_val, 'f', data_precision);
    }
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_CU;
    {
        double data_val       = ValueWithFormat     (pReportParamsShear->Cu, "kPa", pReportParamsShear->Format_Cu);
        int    data_precision = PrecisionWithFormat (                        "kPa", pReportParamsShear->Format_Cu);
        str_val = QString :: number (data_val, 'f', data_precision);
    }
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_SIGMA_A;
    {
        double data_val       = ValueWithFormat     (pReportParamsShear->ConsPressMpa_FiC, "МПа", pReportParamsShear->Format_ConsPressMpa_FiC);
        int    data_precision = PrecisionWithFormat (                                      "МПа", pReportParamsShear->Format_ConsPressMpa_FiC);
        str_val = QString :: number (data_val, 'f', data_precision);
    }
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_SIGMA_B;
    {
        double data_val       = ValueWithFormat     (pReportParamsShear->ConsPressMpa_FiC, "МПа", pReportParamsShear->Format_ConsPressMpa_E50);
        int    data_precision = PrecisionWithFormat (                                      "МПа", pReportParamsShear->Format_ConsPressMpa_E50);
        str_val = QString :: number (data_val, 'f', data_precision);
    }
    ReplacingMapShear.insert (str_key, str_val);
*/

    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_ADH; // ADH_UNIT - единицы измерения C
    str_val = UnitNameWithFormat (pReportParamsShear->Format_C.UnitName, pReportParamsShear->Format_C);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_IFR; // IFR_UNIT - единицы измерения Fi
    str_val = UnitNameWithFormat (pReportParamsShear->Format_Fi.UnitName, pReportParamsShear->Format_Fi);
    ReplacingMapShear.insert (str_key, str_val);
/*
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_E_E50; // EE50_UNIT - единицы измерения E, E50
    str_val = UnitNameWithFormat (pReportParamsShear->Format_E50.UnitName, pReportParamsShear->Format_E50);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_CU; // CU_UNIT - единицы измерения Cu
    str_val = UnitNameWithFormat (pReportParamsShear->Format_Cu.UnitName, pReportParamsShear->Format_Cu);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA3A; // SIGMA3A_UNIT - единицы измерения Sigma3 в заголовке 1-ой страницы отчёта
    str_val = UnitNameWithFormat (pReportParamsShear->Format_ConsPressMpa_FiC.UnitName, pReportParamsShear->Format_ConsPressMpa_FiC);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_SIGMA3B; // SIGMA3B_UNIT - единицы измерения Sigma3 в заголовке 2-ой страницы отчёта
    str_val = UnitNameWithFormat (pReportParamsShear->Format_ConsPressMpa_E50.UnitName, pReportParamsShear->Format_ConsPressMpa_E50);
*/
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_UNIT_PRESS; // PRS_UNIT - единицы измерения Sigma1, девиатора, U в таблице результатов отчёта
    str_val = UnitNameWithFormat (pReportParamsShear->Format_ExperimentData_Pressure.UnitName, pReportParamsShear->Format_ExperimentData_Pressure);
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SIZE_D;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_H;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_S;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SHEAR_SIZE_D;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_SIZE_H;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_SIZE_S;
    str_val = QString :: number (pReportParamsShear->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CAPTION;
    str_val = pReportParamsShear->ExperimentCommonParams.Schema;
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_EXPTYPE;
    str_val = pReportParamsShear->ExperimentCommonParams.Schema;
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRIBOR;
    str_val = pReportParamsShear->ExperimentCommonParams.EquipmentName;
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_PRIBOR;
    str_val = pReportParamsShear->ExperimentCommonParams.EquipmentName;
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_DATE;
    str_val = pReportParamsShear->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_DATE;
    str_val = pReportParamsShear->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapShear.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRUNT_STATE;
    str_val = pReportParamsShear->ExperimentCommonParams.SoilState;
    ReplacingMapShear.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SHEAR_GRUNT_STATE;
    str_val = pReportParamsShear->ExperimentCommonParams.SoilState;
    ReplacingMapShear.insert (str_key, str_val);

    return;
}
/*------------------------------------------------------------------*/
void TReportToFile :: FillReplacingMapFrozenCmprs ()
{
    QString str_key, str_val;

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_P;
    {
        double data_val;
        int    data_precision;

//      data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->Pressure_i_1, "kPa", pReportParamsFrozenCmprs->Format_P);
//      data_precision = PrecisionWithFormat (                                        "kPa", pReportParamsFrozenCmprs->Format_P);
//      QString str1 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str1 = ValueTextWithFormat (pReportParamsFrozenCmprs->Pressure_i_1, "kPa", pReportParamsFrozenCmprs->Format_P, false);

//      data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->Pressure_i, "kPa", pReportParamsFrozenCmprs->Format_P);
//      data_precision = PrecisionWithFormat (                                      "kPa", pReportParamsFrozenCmprs->Format_P);
//      QString str2 = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        QString str2 = ValueTextWithFormat (pReportParamsFrozenCmprs->Pressure_i, "kPa", pReportParamsFrozenCmprs->Format_P, false);

        str_val = str1 + "..." + str2;
    }
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_M_F;
    {
//      double data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->mf_i, "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//      int    data_precision = PrecisionWithFormat (                                "kPa-1", pReportParamsFrozenCmprs->Format_mf);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsFrozenCmprs->mf_i, "kPa-1", pReportParamsFrozenCmprs->Format_mf, false);
    }
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_INTERVAL_E_F;
    {
//      double data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->Ef_i, "kPa", pReportParamsFrozenCmprs->Format_Ef);
//      int    data_precision = PrecisionWithFormat (                                "kPa", pReportParamsFrozenCmprs->Format_Ef);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsFrozenCmprs->Ef_i, "kPa", pReportParamsFrozenCmprs->Format_Ef, false);
    }
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_A_TH;
    {
//      double data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->Ath, "д.е.", pReportParamsFrozenCmprs->Format_Ath);
//      int    data_precision = PrecisionWithFormat (                               "д.е.", pReportParamsFrozenCmprs->Format_Ath);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsFrozenCmprs->Ath, "д.е.", pReportParamsFrozenCmprs->Format_Ath, false);
    }
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_M_TH;
    {
//      double data_val       = ValueWithFormat     (pReportParamsFrozenCmprs->mth, "kPa-1", pReportParamsFrozenCmprs->Format_mth);
//      int    data_precision = PrecisionWithFormat (                               "kPa-1", pReportParamsFrozenCmprs->Format_mth);
//      str_val = QString :: number (data_val, 'f', data_precision).replace (".", ",");
        str_val = ValueTextWithFormat (pReportParamsFrozenCmprs->mth, "kPa-1", pReportParamsFrozenCmprs->Format_mth, false);
    }
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_P; // единицы измерения P
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_P.UnitName, pReportParamsFrozenCmprs->Format_P);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_EPSYLON; // единицы измерения Epsylon
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_Epsylon.UnitName, pReportParamsFrozenCmprs->Format_Epsylon);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_DELTA_H; // единицы измерения DeltaH
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_DeltaH.UnitName, pReportParamsFrozenCmprs->Format_DeltaH);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_E_F; // единицы измерения Ef
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_Ef.UnitName, pReportParamsFrozenCmprs->Format_Ef);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_F; // единицы измерения mf
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_mf.UnitName, pReportParamsFrozenCmprs->Format_mf);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_A_TH; // единицы измерения Ath
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_Ath.UnitName, pReportParamsFrozenCmprs->Format_Ath);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_M_TH; // единицы измерения mth
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_mth.UnitName, pReportParamsFrozenCmprs->Format_mth);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_H; // единицы измерения H
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_H.UnitName, pReportParamsFrozenCmprs->Format_H);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_UNIT_PORIST; // единицы измерения Kporist (e_porist)
    str_val = UnitNameWithFormat (pReportParamsFrozenCmprs->Format_e_porist.UnitName, pReportParamsFrozenCmprs->Format_e_porist);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_SIZE_D;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_H;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapPrs3.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_SIZE_S;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_D;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecDiameter);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_H;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecHeight);
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_SIZE_S;
    str_val = QString :: number (pReportParamsFrozenCmprs->ExperimentCommonParams.ObrazecArea ());
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_CAPTION;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.Schema;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
//  str_key = REP_TEMPLATE_TAG_FROZENCMPRS_EXPTYPE;
//  str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.Schema;
//  ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_TEMPERATURE;
    str_val = pReportParamsFrozenCmprs->Temperature;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_IS_THAWED;
    str_val = (pReportParamsFrozenCmprs->IsThawed) ? "С оттаиванием" : "Без оттаивания";
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_PRIBOR;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.EquipmentName;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_PRIBOR;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.EquipmentName;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_DATE;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_DATE;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.DATE.toString ("dd.MM.yyyy");
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    str_key = REP_TEMPLATE_TAG_GRUNT_STATE;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.SoilState;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);
    str_key = REP_TEMPLATE_TAG_FROZENCMPRS_GRUNT_STATE;
    str_val = pReportParamsFrozenCmprs->ExperimentCommonParams.SoilState;
    ReplacingMapFrozenCmprs.insert (str_key, str_val);

    return;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
QString ValueToStrWithFormat (double Val, int Precision)
{
    if ( ! TVoidValueWork::HasValue (Val) ) return " - ";

    return QString::number (Val, 'f', Precision).replace (".", ",");
}
/*------------------------------------------------------------------*/
QString ValueTextWithFormat (double Value, QString CurrUnitName, TReportValueFormat Format, bool ShowUnit)
{
    if ( ! TVoidValueWork::HasValue (Value) ) return " - ";

    QString text;
    double  value     = ValueWithFormat     (Value, CurrUnitName, Format);
    QString unit_text = UnitNameWithFormat  (       CurrUnitName, Format);
    int     precision = PrecisionWithFormat (       CurrUnitName, Format);

//  text = QString :: number (value, 'f', precision).replace (".", ",") + " " + unit_text;
    text = QString :: number (value, 'f', precision).replace (".", ",");
    if (ShowUnit) text = text + " " + unit_text;

    return text;
}
/*------------------------------------------------------------------*/
QString ValueTextWithoutFormat (double Value, QString CurrUnitName)
{
    if ( ! TVoidValueWork::HasValue (Value) ) return " - ";
    return QString :: number (Value).replace (".", ",") + " " + CurrUnitName;
}
/*------------------------------------------------------------------*/
QString UnitNameWithFormat (QString CurrUnitName, TReportValueFormat Format)
{
    QString unit_text = CurrUnitName;

    // обработка значения давления
    if ((CurrUnitName == "MPa") || (CurrUnitName == "МПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            unit_text = "МПа";
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            unit_text = "кПа";
        }
    }
    else if ((CurrUnitName == "kPa") || (CurrUnitName == "кПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            unit_text = "МПа";
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            unit_text = "кПа";
        }
    }
    else if ((CurrUnitName == "degree") || (CurrUnitName == "град"))
    {
        if ((Format.UnitName == "degree") || (Format.UnitName == "град"))
        {
            unit_text = "град";
        }
    }
    else if ((CurrUnitName == "u.f." ) || (CurrUnitName == "д.е.") || (CurrUnitName == "д.ед."))
    {
        if ((Format.UnitName == "u.f.") || (Format.UnitName == "д.е.") || (Format.UnitName == "д.ед."))
        {
            unit_text = "д.e.";
        }
        else if ((Format.UnitName == "perc.") || (Format.UnitName == "perc") || (Format.UnitName == "проц.") || (Format.UnitName == "проц") || (Format.UnitName == "%"))
        {
            unit_text = "%";
        }
    }
    else if ((CurrUnitName == "perc.") || (CurrUnitName == "perc") || (CurrUnitName == "проц.") || (CurrUnitName == "проц") || (CurrUnitName == "%") )
    {
        if ((Format.UnitName == "u.f.") || (Format.UnitName == "д.е.") || (Format.UnitName == "д.ед."))
        {
            unit_text = "д.e.";
        }
        else if ((Format.UnitName == "perc.") || (Format.UnitName == "perc") || (Format.UnitName == "проц.") || (Format.UnitName == "проц") || (Format.UnitName == "%"))
        {
            unit_text = "%";
        }
    }
    else if ((CurrUnitName == "mm") || (CurrUnitName == "мм") || (CurrUnitName == "мм."))
    {
        if ((Format.UnitName == "mm") || (Format.UnitName == "мм") || (Format.UnitName == "мм."))
        {
            unit_text = "мм";
        }
        else if ((Format.UnitName == "m") || (Format.UnitName == "м") || (Format.UnitName == "м."))
        {
            unit_text = "м";
        }
        else if ((Format.UnitName == "cm") || (Format.UnitName == "см") || (Format.UnitName == "см."))
        {
            unit_text = "см";
        }
    }
    else if ((CurrUnitName == "kPa-1") || (CurrUnitName == "кПа-1") ||
             (CurrUnitName == "MPa-1") || (CurrUnitName == "МПа-1") ||
             (CurrUnitName == "kPa-1") || (CurrUnitName == "кПа-1") ||
             (Format.UnitName == "cm2/kgs") || (Format.UnitName == "cm2 / kgs") ||
             (Format.UnitName == "см2/кгс") || (Format.UnitName == "см2 / кгс")  )
    {
        if ((Format.UnitName == "MPa-1") || (Format.UnitName == "МПа-1"))
        {
//          unit_text = "МПа<sup>-1</sup>";
            unit_text = "МПа¯¹";
        }
        else if ((Format.UnitName == "kPa-1") || (Format.UnitName == "кПа-1"))
        {
            unit_text = "кПа¯¹";
//          unit_text = "кПа<sup>-1</sup>";
        }
        else if ((Format.UnitName == "cm2/kgs") || (Format.UnitName == "cm2 / kgs") ||
                 (Format.UnitName == "см2/кгс") || (Format.UnitName == "см2 / кгс")  )
        {
            unit_text = "см²/кгс";
        }
    }



    return unit_text;
}
/*------------------------------------------------------------------*/
double ValueWithFormat (double Value, QString CurrUnitName, TReportValueFormat Format)
{
    double value = Value;
    double  coef = 1.0;

    // обработка значения давления
    if ((CurrUnitName == "MPa") || (CurrUnitName == "МПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            coef = 1.0;
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            coef = 1000.0;
        }
    }
    else if ((CurrUnitName == "kPa") || (CurrUnitName == "кПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            coef = 0.001;
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            coef = 1.0;
        }
    }
    else if ((CurrUnitName == "u.f." ) || (CurrUnitName == "д.е.") || (CurrUnitName == "д.ед."))
    {
        if ((Format.UnitName == "u.f.") || (Format.UnitName == "д.е.") || (Format.UnitName == "д.ед."))
        {
            coef = 1.0;
        }
        else if ((Format.UnitName == "perc.") || (Format.UnitName == "perc") || (Format.UnitName == "проц.") || (Format.UnitName == "проц") || (Format.UnitName == "%"))
        {
            coef = 100.0;
        }
    }
    else if ((CurrUnitName == "perc.") || (CurrUnitName == "perc") || (CurrUnitName == "проц.") || (CurrUnitName == "проц") || (CurrUnitName == "%") )
    {
        if ((Format.UnitName == "u.f.") || (Format.UnitName == "д.е.") || (Format.UnitName == "д.ед."))
        {
            coef = 0.01;
        }
        else if ((Format.UnitName == "perc.") || (Format.UnitName == "perc") || (Format.UnitName == "проц.") || (Format.UnitName == "проц") || (Format.UnitName == "%"))
        {
            coef = 1.0;
        }
    }
    else if ((CurrUnitName == "mm") || (CurrUnitName == "мм") || (CurrUnitName == "мм."))
    {
        if ((Format.UnitName == "mm") || (Format.UnitName == "мм") || (Format.UnitName == "мм."))
        {
            coef = 1.0;
        }
        else if ((Format.UnitName == "m") || (Format.UnitName == "м") || (Format.UnitName == "м."))
        {
            coef = 0.001;
        }
        else if ((Format.UnitName == "cm") || (Format.UnitName == "см") || (Format.UnitName == "см."))
        {
            coef = 0.01 ;
        }
    }
    else if ((CurrUnitName == "MPa-1") || (CurrUnitName == "МПа-1"))
    {
        if ((Format.UnitName == "MPa-1") || (Format.UnitName == "МПа-1"))
        {
            coef = 1.0;
        }
        else if ((Format.UnitName == "kPa-1") || (Format.UnitName == "кПа-1"))
        {
            coef = 0.001;
        }
        else if ((Format.UnitName == "cm2/kgs") || (Format.UnitName == "cm2 / kgs") ||
                 (Format.UnitName == "см2/кгс") || (Format.UnitName == "см2 / кгс")  )
        {
            coef = 1.0 / 10.19716; //0.001;
        }
    }
    else if ((CurrUnitName == "kPa-1") || (CurrUnitName == "кПа-1"))
    {
        if ((Format.UnitName == "MPa-1") || (Format.UnitName == "МПа-1"))
        {
            coef = 1000.0;
        }
        else if ((Format.UnitName == "kPa-1") || (Format.UnitName == "кПа-1"))
        {
            coef = 1.0;
        }
        else if ((Format.UnitName == "cm2/kgs") || (Format.UnitName == "cm2 / kgs") ||
                 (Format.UnitName == "см2/кгс") || (Format.UnitName == "см2 / кгс")  )
        {
            coef = 1.0 / 0.0102; // 0.001;
        }
    }

    value = value * coef;

    return value;
}
/*------------------------------------------------------------------*/
int PrecisionWithFormat (QString CurrUnitName, TReportValueFormat Format)
{
    int precision = Format.Precision;
    int precision_max = 6;

    // обработка значения давления
    if ((CurrUnitName == "MPa") || (CurrUnitName == "МПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            precision_max = 5;
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            precision_max = 1;
        }
    }
    else if ((CurrUnitName == "kPa") || (CurrUnitName == "кПа"))
    {
        if ((Format.UnitName == "MPa") || (Format.UnitName == "МПа"))
        {
            precision_max = 5;
        }
        else if ((Format.UnitName == "kPa") || (Format.UnitName == "кПа"))
        {
            precision_max = 1;
        }
    }

    else if ((CurrUnitName == "MPa-1") || (CurrUnitName == "МПа-1"))
    {
        if ((Format.UnitName == "MPa-1") || (Format.UnitName == "МПа-1"))
        {
            precision_max = 4;
        }
        else if ((Format.UnitName == "kPa-1") || (Format.UnitName == "кПа-1"))
        {
            precision_max = 8;
        }
    }
    else if ((CurrUnitName == "kPa-1") || (CurrUnitName == "кПа-1"))
    {
        if ((Format.UnitName == "MPa-1") || (Format.UnitName == "МПа-1"))
        {
            precision_max = 4;
        }
        else if ((Format.UnitName == "kPa-1") || (Format.UnitName == "кПа-1"))
        {
            precision_max = 8;
        }
    }


    if (precision < 0) precision = 0;
    if (precision > precision_max) precision = precision_max;

    return precision;
}
/*------------------------------------------------------------------*/
/* Копирование объекта типа QMimeData                               */
/* Текст функции найден по адресу :                                 */
/* https://stackoverrun.com/ru/q/3714488                            */
/*------------------------------------------------------------------*/
QMimeData * copyMimeData(const QMimeData * mimeReference)
{
    if (!mimeReference                        ) return 0;
    if ( mimeReference->formats().count() <= 0) return 0;

    QMimeData * mimeCopy = new QMimeData();

    foreach (QString format, mimeReference->formats())
    {
        // Retrieving data
        QByteArray data = mimeReference->data(format);
        // Checking for custom MIME types
        if (format.startsWith("application/x-qt"))
        {
            // Retrieving true format name
            int indexBegin = format.indexOf('"') + 1;
            int indexEnd = format.indexOf('"', indexBegin);
            format = format.mid(indexBegin, indexEnd - indexBegin);
        }
        mimeCopy->setData(format, data);
    }

    return mimeCopy;
}
/*------------------------------------------------------------------*/

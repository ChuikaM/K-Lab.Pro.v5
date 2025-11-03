/**
  ******************************************************************
  * @file    dlg_processprs3dilatan.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: ??.??.2021
  * @date    last update : 21.07.2021
  * @brief   K-Lab.Pro, plugin DataManager: диалог расчёта
  *          угла дилатансии при трёхосном сжатии
  * @details Объявление класса диалога
  *          DialogProcessPrs3DILATAN
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef DLG_PROCESSPRS3DILATAN_H
#define DLG_PROCESSPRS3DILATAN_H

#include <QDialog>

#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>

namespace Ui {
class DialogProcessPrs3DILATAN;
}

/*------------------------------------------------------------------*/
/** @brief DialogProcessPrs3DILATAN - класс диалога
 *      расчёта угла дилатансии при трёхосном сжатии
<!----------------------------------------------------------------->*/
class DialogProcessPrs3DILATAN : public QDialog
{
    Q_OBJECT

public:

    /// \brief Конструктор класса
    explicit DialogProcessPrs3DILATAN (QWidget *parent = 0);
    /// \brief деструктор класса
    ~DialogProcessPrs3DILATAN();

    /// \brief Передача классу ссылки на экземпляр основного класса
    /// \details Через ссылку на основной объект (экземпляр класса
    ///     plugin DataManager), данный диалог получает доступ ко
    ///     всем данным и сервисам плагина. В первую очередь это
    ///     используется для считывания данных экспериментов
    ///     (см. @ref GetExperimentDataForObrazec).
    ///     Вызов метода SetMainObject необходим для использования
    ///     диалога.
    /// \param pMainObject - ссылка на экземпляр основного класса
    void SetMainObject (TDataManager *pMainObject);

    /// \brief Привязка класса к модели данных выбранной пробы
    ///     (монолита).
    /// \details При вызове метода производится считывание данных
    ///     по выбраннм объекту/скважине/пробе (монолиту), по
    ///     образцам, относящимся к пробе и считывание данных
    ///     экспериментов по ним. Считанные данные, в том числе,
    ///     отображаюися в соответствующих элементах диалога.
    ///     Вызов метода SetProbaDataModel необходим для
    ///     использования диалога.
    /// \param pModel - указатель на модель данных пробы.
    ///     Реальный тип модели @ref TProbaDataModel
    void SetProbaDataModel (QAbstractItemModel *pModel);

    /// \brief Считывание модели данных выбранной пробы,
    ///     к которой привязан диалог
    /// \return Возвращает ссылку на модель.
    ///     Реальный тип модели @ref TProbaDataModel
    ///     Если модель данных не задавалась с помощью
    ///     функции @ref SetProbaDataModel, будет
    ///     возвращён 0
    QAbstractItemModel * GetProbaDataModel ();

    /// \brief Передача классу данных обработки (расчёта)
    /// \details При вызове метода производится считывание
    ///     обработки и, при наличии соответствующих данных,
    ///     их отображение.
    ///     Проверка на принадлежность расчёта к выбранной
    ///     пробе (монолиту), заданной через @ref SetProbaDataModel,
    ///     не производится.
    /// \param argProcessData - обработка данных экспериментов
    ///     трёхосного сжатия.
    void SetData (TDBTableProcess_Prs3 &argProcessData);

    /// \brief Считывание обработки (расчёта)
    /// \param argProcessData - текущая обработка (расчёт)
    void GetData (TDBTableProcess_Prs3 &argProcessData);

    /// \brief Установка текста титульной надписи в верхней части диалога
    /// \param s Текст надписи
    void SetMainTitle (QString s);

    /// \brief Открытие диалога и автоматический запуск окна
    ///     создания отчёта по экспериментам трёхосного сжатия
    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    /// п\brief одготовка данных для отчёта по расчёту угла дилатансии
    ///     (в т. ч. и графиков) для случая, когда расчёт уже произведён
    void MakeDataForReport (TReportParamsPrs3 &argReportPrs3);

    /// \brief временный способ указать какой тип обработки PRS3
    ///     используется, чтобы знать, с какой таблицей в БД иметь
    ///     дело. Может быть "PRS3_FCE", "PRS3_FC", "PRS3_E",
    ///     "PRS3_CU" и "PRS3"
    /// \todo параметр ProcessType, по всей видимости, следует вообще
    ///     удалить. В целом, следует отказаться от деления расчётов
    ///     трёхосного сжатия на варианты "PRS3_FCE", "PRS3_FC" и т.д.
    QString ProcessType;

    /// \brief Определение признака того, что по текущей обработке
    ///     (расчёту) есть сформированный отчёт.
    /// \param argReportFileName - в этот параметр запишется имя
    ///     файла отчёта, если он был сформирован или пустая
    ///     строка если не был.
    /// \return Возвращает признак наличия сформированного отчёта
    bool WasReportMade (QString &argReportFileName);

public slots:

    /// \brief Устанавливает диалог в режим "Создание обработки" (новый расчёт)
    void SetModeNew  ();
    /// \brief Устанавливает диалог в режим "Просмотр текущей обработки"
    void SetModeView ();
    /// \brief Устанавливает диалог в режим "Правка текущей обработки"
    void SetModeEdit ();

private:
    Ui::DialogProcessPrs3DILATAN *ui;

    /// Структура данных текущей обработки
    /// трёхосного сжатия
    TDBTableProcess_Prs3 ProcessData;

    /// \brief вспомогательная настройка видимости отдельных элементов диалога
    void SomePrepare ();

    /// \brief структура, содержащая по одному образцу даннын эксперимента,
    ///     подготовленные к проведению расчёта
    ///     (в нашем случан - расчёта угла дилатансии)
    typedef struct /*TProcessDataForOneObrazec*/
    {
//      bool UsedFlagFIC;
//      bool UsedFlagE  ;
        bool UsedInProcFlag;    ///< Признак того, что данный образец использован в расчёте

        /// @defgroup TExperimentDataOfOneObrazecForUseInProcessing_COMMON
        /// @brief    общин параметры эксперимента
        /// @{
        QString   GruntState;
        QString   Equipment ;
        TNN_KN_KD ExperimentSchema;
        QString   ExperimentMode  ;
        double    ObrazecDiameter ;
        double    ObrazecHeight   ;
        QDateTime DATE            ; ///< дата проведения эксперимента над данным образцом
        /// @}

        double Sigma3;    ///< величина всестороннего давления, при котором проводился эксперимент

        /// @defgroup TExperimentDataOfOneObrazecForUseInProcessing_POINTS
        /// @brief    массивы значений параметров по всем точкам данных эксперимента
        /// @{
        QVector <double> Sigma1  ;    ///< массив значений Sigma1
        QVector <double> Epsylon1;    ///< массив значений Epsylon1
        QVector <double> Deviator;    ///< массив значений Deviator
        QVector <double> EpsylonV;    ///< массив значений EpsylonV
        /// @}

        /// @defgroup TExperimentDataOfOneObrazecForUseInProcessing_MAX
        /// @warning  !!!ATT!!! Здесь определяются максимальные значения
        /// для каждого параметра, а не значений, соответствующие
        /// максимальному Sigma1 иои девиатору. Найденные максимальные
        /// значения нужны не для расчёта в точке разрушения, а, в основном,
        /// для нахождения границ графиков и отчётов
        /// @{
        double Sigma1Max  ;    ///< максимальное значение Sigma1   (используется для границ определения графика)
        double Epsylon1Max;    ///< максимальное значение Epsylon1 (используется для границ определения графика)
        double DeviatorMax;    ///< максимальное значение Deviator (используется для границ определения графика)
        double EpsylonVMax;    ///< максимальное значение EpsylonV (используется для границ определения графика)
        double EpsylonVMin;    ///< минимальное  значение EpsylonV (используется для границ определения графика)

        double PorePressMax;   ///< максимальное значение PPore (только на участке CTC). используется для отчётов
        double PorePressMin;   ///< минимальноe  значение PPore (только на участке CTC). пока не используется
        /// @}

        /// @defgroup TExperimentDataOfOneObrazecForUseInProcessing_CTC
        /// @brief    значения данных эксперимента на момент начала
        ///           девиаторного нагружения
        /// @{
        int    FirstCTCPoint;  ///< индекс (в массивах данных) точки начала девиаторного нагружения

        double Sigma1CTC  ;    ///< значение Sigma1   на момент начала девиаторного нагружения
        double Epsylon1CTC;    ///< значение Epsylon1 на момент начала девиаторного нагружения
        double DeviatorCTC;    ///< значение Deviator на момент начала девиаторного нагружения
        double EpsylonVCTC;    ///< значение EpsylonV на момент начала девиаторного нагружения
        /// @}
        /*
        !!!ATT!!! данные параметры могут потребовться в других
                  диалогах расчёта, например, при расчёте E50

        /// @defgroup TExperimentDataOfOneObrazecForUseInProcessing_50
        /// @brief    значения данных эксперимента на середине
        ///           девиаторного нагружения
        /// @{
        double Sigma1_50  ;
        double Epsylon1_50;
        double Deviator_50;
        double EpsylonV_50;
        /// @}
        */
    }
    TExperimentDataOfOneObrazecForUseInProcessing;

    void   ClearProcessDataForOneObrazec (TExperimentDataOfOneObrazecForUseInProcessing *pObrazec)
    {
//      pObrazec->UsedFlagFIC = false;
//      pObrazec->UsedFlagE   = false;
        pObrazec->UsedInProcFlag = false;

        pObrazec->GruntState = "";
        pObrazec->Equipment  = "";
        pObrazec->ExperimentSchema.SetValue (TNN_KN_KD::Stub);
        pObrazec->ExperimentMode   = "";
        pObrazec->ObrazecDiameter = 0.0;
        pObrazec->ObrazecHeight   = 0.0;
        pObrazec->DATE = QDateTime :: currentDateTime ();

        pObrazec->Sigma3      = 0.0;

        pObrazec->Sigma1  .clear ();
        pObrazec->Epsylon1.clear ();
        pObrazec->Deviator.clear ();
        pObrazec->EpsylonV.clear ();

        pObrazec->Sigma1Max   = 0.0;
        pObrazec->Epsylon1Max = 0.0;
        pObrazec->DeviatorMax = 0.0;
        pObrazec->EpsylonVMax = 0.0;
        pObrazec->EpsylonVMin = 1.797e308;    // значение заведомо большее, чем в любой из точек данных эксперимента

        pObrazec->Sigma1CTC   = 0.0;
        pObrazec->Epsylon1CTC = 0.0;
        pObrazec->DeviatorCTC = 0.0;
        pObrazec->EpsylonVCTC = 0.0;
/*
        !!!ATT!!! данные параметры могут потребовться в других
                  диалогах расчёта, например, при расчёте E50
        pObrazec->Sigma1_50   = 0.0;
        pObrazec->Epsylon1_50 = 0.0;
        pObrazec->Deviator_50 = 0.0;
        pObrazec->EpsylonV_50 = 0.0;
*/
    }
    /// \brief Хранилище данных экспериментов по всем образцам, которые могут
    ///     быть задействованы в данном расчёте, то есть по всем элементам
    ///     массива Obrazcy. Сейчас в массив Obrazcy заносятся все образцы,
    ///     относящиеся к выбранному монолиту)
    QVector <TExperimentDataOfOneObrazecForUseInProcessing> ExperimentDataOfObrazcyForUseInProcessing;

    /// \brief Чтение данных эксперимента по образцу, выбранному из списка тех,
    ///     которые могут быть задействованы в данном расчёте, то есть, из
    ///     массива Obrazcy.
    ///  \param obrazcy_list_idx - индекс образца в массиве Obrazcy
    ///  \param pObrazec - указатель на даееые эксперимента образца
    ///  \returns true если чтение прошло успешно, иначе - false
    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TExperimentDataOfOneObrazecForUseInProcessing *pObrazec);

/*
    double NewCalcVal_Fi ;
    double NewCalcVal_C  ;
    double NewCalcVal_E50;
    double NewCalcVal_Etangent;
    double NewCalcVal_FiCApproxA;
    double NewCalcVal_FiCApproxB;
    double NewCalcVal_Puasson; */
    double NewCalcVal_Dilatan;
/*  double NewCalcVal_Eur; */

    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Prs3 *pExperimentData;

//  QList <bool> UsingForFiC;
    QList <bool> UsingForProcess;

    typedef enum TMainMode
    {
        mainmodeNew  = 1,
        mainmodeEdit = 2,
        mainmodeView = 3,

        mainmodeStub = 0
    }
    TMainMode;
    TMainMode MainMode;

    void MainButtonsShow ();
    void MainButtonsHide ();

    /// \brief Возможные варианты режимов расчёта в данном диалоге
    /// \details В данном случае используются только два режима -
    ///     "режим расчёта" и "не режим расчёта', поэтому можно
    ///     было бы обойтись типом bool. Но в других диалогах,
    ///     подобных этому, режимов расчёта может быть больше,
    ///     наприер, "расчёт FiC", "расчёт E". Поэтому, в целях
    ///     унификации и оптимизации кода в будущем, здесь решено
    ///     применить enum
    typedef enum /*TCalcMode*/
    {
/*
        calcmodeNone = 0,
        calcmodeE    = 1,
        calcmodeFIC  = 2,

        calcmodeMAIN = 1,
        calcmodeALL  = 1,
        calcmodeActive = 1,
*/
        calcmodeActive   = 1,
        calcmodeNoActive = 0,

        calcmodeStub = 0
    }
    TCalcMode;

    TCalcMode CalcMode;

    /// \brief Включение/Отключение отображения режима проведения расчёта
    /// \details Здесь можно было обойтись аргументом типа bool (просто
    ///     включить/отключить режим расчёта), но в других случаях, например
    ///     в диалоге свомещённого расчёта FiC и E, режимов расчёта может
    ///     быть несколько. Поэтому, для упрощения будущей унификации, здесь
    ///     применён аргумент типа TCalcMode
    /// \arg aCalcMode - режим расчёта, который нужно уставновить. Если
    ///     значение равно calcmodeNoActive, то отображение режима расчёта
    ///     отключается.
    void SetActiveCalcMode (TCalcMode aCalcMode);
    /// \brief Вспомогательная функция, скрывающая/показывающая кнопки,
    ///     которые должны быть видны в режимах расчёта. Вызывается из
    ///     функции @ref SetActiveCalcMode
    void CalcButtonsSetVisible ();

    int ColorSelectCounter;
    QColor AutoColorForTrend ();
    QColor ContrastTextColor (const QColor &BackgroundColor);
/*
    bool CalcFiAndC ();
    bool CalcFiAndC_GOST ();
    bool CalcE50    ();
    bool CalcEtangent (); */
    bool CalcEur ();
    bool CalcDILATAN ();

    typedef struct TGraphForCalcParam
    {
        int ObrazecIdxInList;
        QCPGraph *pGraph;
        QCPCurve *pGraphCurve;
    }
    TGraphForCalcParam;

    QVector <TGraphForCalcParam> GparhsForCalc;
//  void SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1);
    int               SelectedGraphForCalc;
    double            ESecLine_X1;
    double            ESecLine_Y1;
    double            ESecLine_X2;
    double            ESecLine_Y2;
/*
    QCPGraph *GraphCalcEMaxSigma1;
    QCPGraph *GraphCalcESigma1_50;
    QCPGraph *GraphCalcEMinSigma1;
    QCPGraph *GraphCalcEEpsylon1_50;
//  QCPGraph *GraphCalcESecant   ;
//  QCPGraph *GraphCalcETangent  ;
    QCPGraph *GraphCalcE        ;
    QCPGraph *GraphCalcEurPoint1;
    QCPGraph *GraphCalcEurPoint2;
*/
    QCPGraph *GraphCalcTangentLine;
    QCPGraph *GraphCalcBasePoint_EpsylonV;
    QCPGraph *GraphCalcBasePoint_Deviator [2]; // здесь будет 2 вспомогательных графика - вертикальная и горизонтальная линии
/*
    QCPGraph *GraphEMaxSigma1;
    QCPGraph *GraphESigma1_50;
    QCPGraph *GraphEMinSigma1;
    QCPGraph *GraphEEpsylon1_50;
//  QCPGraph *GraphESecant   ;
//  QCPGraph *GraphETangent  ;
    QCPGraph *GraphE         ;
*/
    QCPGraph *GraphViewTangentLine;
    QCPGraph *GraphViewBasePoint_EpsylonV;
    QCPGraph *GraphViewBasePoint_Deviator [2]; // здесь будет 2 вспомогательных графика - вертикальная и горизонтальная линии

    QCPGraph *GraphReportTangentLine;
    QCPGraph *GraphReportBasePoint_EpsylonV;
    QCPGraph *GraphReportBasePoint_Deviator [2]; // здесь будет 2 вспомогательных графика - вертикальная и горизонтальная линии

//  QString ReportFileName;

    void ShowReportPanel ();

    void ShowCalcParams ();
    void HideCalcParams ();
    bool CalcParamsIsVisible;

    // Режим расчёта Ручной/Автоматический
    enum TCalcManAutoMode
    {
        macalcmodeAUTO   = 1,
        macalcmodeMANUAL = 2,

        macalcmodeStub = 0

    } CalcManAutoMode;

    int MouseClickOnGraphMode;  ///< 0 - обычный режим (выделение графика)
                                ///  1 - указание точки 1 для ручного расчёта E
                                ///  2 - указание точки 2 для ручного расчёта E
    QCPItemTracer *pGraphTracer;
    double CalcManual_Point1_Sigma1  ;
    double CalcManual_Point2_Sigma1  ;
    double CalcManual_Point1_Deviator;
    double CalcManual_Point2_Deviator;
    double CalcManual_Point1_Epsylon1;
    double CalcManual_Point2_Epsylon1;
    double CalcManual_Point1_EpsylonV;
    double CalcManual_Point2_EpsylonV;
    void CalcPointsP1P2Clear ();

    bool flagIn_on_rbtCalcParams_Auto_clicked  ;
    bool flagIn_on_rbtCalcParams_Manual_clicked;

//!!!ATT!!!    double CalcECoefB;
//  double TandentLineParam_CoefA; // параметр для отображения касательной на графике просмотра существующего расчёта
//  double TandentLineParam_CoefB; // параметр для отображения касательной на графике просмотра существующего расчёта
//!!!ATT!!!    bool   FlagCalcECoefB_IsUnknown;
    bool FlagTangentLineParams_IsUnknown           ; // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения касательной к графику
    bool FlagBasePointLineParams_EpsylonV_IsUnknown; // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения базовой точки на графике EpsylonV от Epsylon1
    bool FlagBasePointLineParams_Deviator_IsUnknown; // признак того, имеется ли существующий расчёт и достаточно ли в нем данных для отображения базовой точки на графике Deviator от Epsylon1

    class TExperimentDataPart
    {
      public:
        TExperimentDataPart () : TExperimentDataPart (QString()) {}
        TExperimentDataPart (QString argName)
        {
            Name = argName;
            BeginPoint = -1;
            EndPoint   = -1;
            CrossPoint = -1;
        }

        QString Name  ;
        int BeginPoint;
        int EndPoint  ;
        int CrossPoint;
    };

    QList <TExperimentDataPart> UnloadParts;
    void FillUnloadParts (int obrazec_idx);
    bool FindUnloadAndReloadCross (int obrazec_idx, int &cross_point_iidx);
    bool FindReloadPointsBySigma (int obrazec_idx, double sigma, int &point_under_idx, int &point_over_idx);
    double CFG_FillUnloadParts_HiRatio;
    double CFG_FillUnloadParts_LoRatio;
    double CFG_UnReloadCross_FindStartRatio;

    // настройка вывода графиков для отчёта
    struct
    {
        int  Pressure_Precision;
        bool Pressure_Unit_MPa ;
        bool EpsylonDirection_Down;
    }
    Report_Plot_Format;

private slots:

    /// \brief метод для показа текущего состояния расчёта.
    /// \details метод включает:
    /// - текущие значения параметров Fi, c и E, если они рассчитаны
    /// - галочки в столбцах 1 и 2 таблицы напротив образцов,
    ///   используемых в расчётах
    /// - линии на странице показа графиков и построений, текущих
    ///   расчётов
    void SlotShowProcessedData ();

    void SlotSelectionChanged ();
    void SlotOnTableClicked (int Row, int Column);
    void SlotRepaintAndRecalc ();

    /// \brief Слот реакции на нажатие мышкой в области расчётного графика
    /// \details Данный слот используется для
    ///     В события, по которым вызывается данный слот, не входит
    ///     клик по одной из неактивных еривых графика, так как это будет
    ///     уже другим событием - смены выбранного графика (см. слот
    ///     @ref SlotPlotCalcGraphSelectChanged)
    void SlotPlotCalcMouseClick (QMouseEvent *);
//  void SlotPlotCalcGraphSelectChanged ();

    void SlotApply ();

    void on_btnDiagramm2_clicked();
    void on_btnDiagramm1_clicked();
    void on_btnDiagramm3_clicked();
    void on_btnDiagramm4_clicked();
    void on_btnDiagramm0_clicked();
//  void on_btnCalcFicOk_clicked();
//  void on_btnCalcFicCancel_clicked();
    void on_btnCalcOk_clicked();
    void on_btnCalcCancel_clicked();
//  void on_btnCalcFicClose_clicked();
    void on_btnCalcClose_clicked();
    void on_btnTest1_clicked();
    void on_btnReportCreate_clicked();
    void on_btnReportView_clicked();
    void on_btnReportDelete_clicked();
    void on_btnReportNew_clicked();
    void on_btnCalcParam_clicked();
    void on_btnCalcParams_Point1_clicked();
//  void on_btnCalcParams_Point2_clicked();
    void on_rbtCalcParams_Auto_clicked();
    void on_rbtCalcParams_Manual_clicked();
//  void on_chkShowCalcLines_E50_clicked();
//  void on_chkShowCalcLines_Etangent_clicked();
//  void on_chkShowCalcLines_E_clicked();
    void on_chkShowCalcLines_clicked();

    void SlotAdjustSize () {this->adjustSize ();}
};

#endif // DLG_PROCESSPRS3DILATAN_H

#ifndef PROBADATAMODEL_H
#define PROBADATAMODEL_H

#include <QtCore>
#include <QObject>
#include <QAbstractTableModel>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>

#include "datatablestruct.h"

/*------------------------------------------------------------------*/
/*            перечисление возможных типов записей в модели         */
/*------------------------------------------------------------------*/
typedef enum TProbaDataNodeType
{
    pdrectypeColNoString  = 10,
    pdrectypeObrazecTitle = 11,

    pdrectypePROBA        = 1,
    pdrectypeOBRAZEC      = 2,

    pdrectypeStub = 0
}
TProbaDataNodeType;
/*------------------------------------------------------------------*/
/* перечисление возможных ролей для получения данных из совмещённой */
/*                модели данных по пробе и её образцам              */
/*------------------------------------------------------------------*/
typedef enum TProbaDataRoleType
{
    pdrltypeID      = Qt::UserRole + 1,
    pdrltypeTYPE    = Qt::UserRole + 2,
    pdrltypePDATA   = Qt::UserRole + 3,

    pdrltypeIS_CHANGED = Qt::UserRole + 4,

    pdrltypeGRUNT = GRUNT_ROLE, // Qt::UserRole + 5,

    pdrltypeFIRST_EXPERIMENT_DATA_COLUMN = Qt::UserRole + 6,

    pdrltypeGET_PROCESS_DATA_OF_PROBA = Qt::UserRole + 8,
    pdrltypeGET_PROBA_DATA    = Qt::UserRole + 9 ,
    pdrltypeGET_OBRAZEC_DATA  = Qt::UserRole + 10,
    pdrltypeGET_OBRAZCY_COUNT = Qt::UserRole + 11,

    pdrltypeIS_PRS3_FCE  = Qt::UserRole + 12,
    pdrltypeIS_PRS3_FC   = Qt::UserRole + 13,
    pdrltypeIS_PRS3_E    = Qt::UserRole + 14,
    pdrltypeIS_PRS3_CU   = Qt::UserRole + 15,
    pdrltypeIS_PRS3_RZGR = Qt::UserRole + 16,

    pdrltypeIS_PRS3_COMMON = Qt::UserRole + 17,

    pdrltypeIS_PRS3_COMBINED         = Qt::UserRole + 20,
    pdrltypeIS_PRS3_COMBINED_FC      = Qt::UserRole + 21,
    pdrltypeIS_PRS3_COMBINED_E       = Qt::UserRole + 22,
    pdrltypeIS_PRS3_COMBINED_E50     = Qt::UserRole + 23,
    pdrltypeIS_PRS3_COMBINED_EUR     = Qt::UserRole + 24,
    pdrltypeIS_PRS3_COMBINED_CU      = Qt::UserRole + 25,
    pdrltypeIS_PRS3_COMBINED_PUASSON = Qt::UserRole + 26,
    pdrltypeIS_PRS3_COMBINED_DILATAN = Qt::UserRole + 27,

    pdrltypeIS_DATA_OF_EXPERIMENT_PRS3        = Qt::UserRole + 51,
    pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS       = Qt::UserRole + 52,
    pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR       = Qt::UserRole + 53,
    pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS = Qt::UserRole + 54,
    pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP       = Qt::UserRole + 55,

    pdrltypePARAM_SHORT_NAME = Qt::UserRole + 70,    ///< возвращает краткое имя параметра, на который указывает index

    pdrltypeWARNED_FLAG_GET   = Qt::UserRole + 101,
    pdrltypeWARNED_FLAG_SET   = Qt::UserRole + 102,
    pdrltypeWARNED_FLAG_RESET = Qt::UserRole + 103,

    pdrltypeEXPERIMENT_FIELD_GROUPS = Qt::UserRole + 111,

    pdrltypeStub = Qt::UserRole

}
TProbaDataRoleType;
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/


/*==================================================================*/
/*        собственно модель совмещённых данных монолита             */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*      структура модели, представляющей данные монолита            */
/*------------------------------------------------------------------*/
class TProbaDataModel : public QAbstractTableModel
{
    Q_OBJECT

  public:

    TProbaDataModel (QObject *parent = 0);
   ~TProbaDataModel ();

//  virtual QModelIndex index (int row, int column,
//                     const QModelIndex &parent = QModelIndex()) const;
//  virtual QModelIndex parent (const QModelIndex &index) const;

    virtual int rowCount    (const QModelIndex &parent = QModelIndex()) const;
    virtual int columnCount (const QModelIndex &parent = QModelIndex()) const;

    virtual QVariant      data       (const QModelIndex &index, int role) const;
    virtual QVariant      headerData (int section, Qt::Orientation orientation,
                                      int role = Qt::DisplayRole) const;
    virtual bool setData (const QModelIndex &Index, const QVariant &Value, int Role);
    virtual Qt::ItemFlags flags (const QModelIndex &Index) const;

//  static QStandardItemModel * MakeProbaDataHeaderModel (QObject *parent);


    bool SetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy, TDBAllProcessOfProba &argProcessOfProba);
    bool GetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy, TDBAllProcessOfProba &argProcessOfProba);
/*
    void EmitSignal_AllChanged ()
    {
        beginResetModel ();
        emit dataChanged (QModelIndex(), QModelIndex());
        endResetModel ();
    }
*/

    enum ParamColumns
    {
        colGRAN_P10     =  0,
        colGRAN_10_5    =  1,
        colGRAN_5_2     =  2,
        colGRAN_2_1     =  3,
        colGRAN_1_05    =  4,
        colGRAN_05_025  =  5,
        colGRAN_025_01  =  6,
        colGRAN_01_005  =  7,
        colGRAN_005_001 =  8,
        colGRAN_001_000 =  9,
        colGRAN_m0005   = 10,

        colRO_S         = 11,
        colRO           = 12,
        colRO_D         = 13,

        colPORIST_N     = 14,
        colPORIST_E     = 15,
        colWLAZHN_W     = 16,
        colWLAZHN_G     = 17,

        colPLAST_GR_TEK = 18,
        colPLAST_GR_RAS = 19,
        colPLAST_IP     = 20,
        colPLAST_IL     = 21,

        colORG_CONT     = 22,
        colSTRAT_IDX    = 23,
        colIGE_NO       = 24,
        colGRWATER_DEEP = 25,
        colBUILD_PRESS  = 26,
        colCOTL_DEEP    = 27,

        colSKALN_SIGMA_SZH  = 28,
        colSKALN_SIGMA_RAST = 29,

        colNATURAL_PRESSURE = 30,

//  colPRS3_FIRST                = colSKALN_SIGMA_RAST+1,
    colPRS3_FIRST                = colNATURAL_PRESSURE+1,
        colPRS3_FCE_C            = colPRS3_FIRST,
        colPRS3_FCE_FI           = colPRS3_FIRST+1,
        colPRS3_FCE_E            = colPRS3_FIRST+2,
        colPRS3_FC_C             = colPRS3_FIRST+3,
        colPRS3_FC_FI            = colPRS3_FIRST+4,
        colPRS3_FC_E             = colPRS3_FIRST+5,
        colPRS3_E_C              = colPRS3_FIRST+6,
        colPRS3_E_FI             = colPRS3_FIRST+7,
        colPRS3_E_E              = colPRS3_FIRST+8,
        colPRS3_CU_Old           = colPRS3_FIRST+9,

        colPRS3_C                = colPRS3_FIRST+10,
        colPRS3_FI               = colPRS3_FIRST+11,
        colPRS3_E                = colPRS3_FIRST+12,
        colPRS3_E50              = colPRS3_FIRST+13,
        colPRS3_EUR              = colPRS3_FIRST+14,
        colPRS3_CU               = colPRS3_FIRST+15,
        colPRS3_PUASSON          = colPRS3_FIRST+16,
        colPRS3_DILATAN          = colPRS3_FIRST+17,

        colPRS3_COMBINED_C       = colPRS3_FIRST+18,
        colPRS3_COMBINED_FI      = colPRS3_FIRST+19,
        colPRS3_COMBINED_E       = colPRS3_FIRST+20,
        colPRS3_COMBINED_E50     = colPRS3_FIRST+21,
        colPRS3_COMBINED_EUR     = colPRS3_FIRST+22,
        colPRS3_COMBINED_CU      = colPRS3_FIRST+23,
        colPRS3_COMBINED_PUASSON = colPRS3_FIRST+24,
        colPRS3_COMBINED_DILATAN = colPRS3_FIRST+25,

//  colPRS3_LAST             =  colPRS3_CU_Old,
    colPRS3_LAST             =  colPRS3_COMBINED_DILATAN,

    colCMPRS_FIRST           =  colPRS3_LAST+1,
        colCMPRS_EOED        =  colCMPRS_FIRST,
        colCMPRS_EK          =  colCMPRS_FIRST+1,
        colCMPRS_M0          =  colCMPRS_FIRST+2,
        colCMPRS_PREF        =  colCMPRS_FIRST+3,
        colCMPRS_EOEDREF     =  colCMPRS_FIRST+4,
        colCMPRS_M           =  colCMPRS_FIRST+5,
        colCMPRS_EOEDK       =  colCMPRS_FIRST+6,
        colCMPRS_EUR         =  colCMPRS_FIRST+7,
        colCMPRS_KA          =  colCMPRS_FIRST+8,
//  colCMPRS_LAST            =  colCMPRS_M,
    colCMPRS_LAST            =  colCMPRS_KA,

    colSHEAR_FIRST           =  colCMPRS_LAST+1,
        colSHEAR_C           =  colSHEAR_FIRST,
        colSHEAR_FI          =  colSHEAR_FIRST+1,
    colSHEAR_LAST            =  colSHEAR_FI,

    colFROZENCMPRS_FIRST       =  colSHEAR_LAST+1,
        colFROZENCMPRS_EF      =  colFROZENCMPRS_FIRST,
        colFROZENCMPRS_MF      =  colFROZENCMPRS_FIRST+1,
//      colFROZENCMPRS_KPORIST =  colFROZENCMPRS_FIRST+2,
        colFROZENCMPRS_ATH     =  colFROZENCMPRS_FIRST+2,
        colFROZENCMPRS_MTH     =  colFROZENCMPRS_FIRST+3,
/*
        colFROZENCMPRS_ATH     =  colFROZENCMPRS_FIRST,
        colFROZENCMPRS_MTH     =  colFROZENCMPRS_FIRST+1,
*/
    colFROZENCMPRS_LAST        =  colFROZENCMPRS_MTH,

    colSLUMP_FIRST           =  colFROZENCMPRS_LAST+1,
//      colSLUMP_EF          =  colSLUMP_FIRST,
//      colSLUMP_MF          =  colSLUMP_FIRST+1,
//      colSLUMP_ATH         =  colSLUMP_FIRST+2,
//      colSLUMP_MTH         =  colSLUMP_FIRST+3,
        colSLUMP_EPSYLON_SL  =  colSLUMP_FIRST,
        colSLUMP_P_SL        =  colSLUMP_FIRST+1,
        colSLUMP_W_SL        =  colSLUMP_FIRST+2,
//  colSLUMP_LAST            =  colSLUMP_MTH,
    colSLUMP_LAST            =  colSLUMP_W_SL,

    colPRS3_RZGR_FIRST       =  137,
/*
        colPRS3_RZGR_C       =  37,
        colPRS3_RZGR_FI      =  38,
        colPRS3_RZGR_E       =  39,
*/
    colPRS3_RZGR_LAST        =  139,

        colStub = -1

    };

    static void BuildIerarchialHeader (QStandardItemModel& headerModel);

  private:

    void ClearData ();

    TDBTableRecordProba ProbaData;
    QVector <TDBTableRecordObrazec> Obrazcy;

    TDBTableRecordProba Original_ProbaData;
    QVector <TDBTableRecordObrazec> Original_Obrazcy;

    TDBAllProcessOfProba ProcessData;

    QVariant GetProbaDataValueByColumn (int Column) const;
    QVariant GetObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column) const;
    bool     SetProbaDataValueByColumn (int Column, QVariant Value);
    bool     SetObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column, QVariant Value);
    bool     IsChangedProbaDataValueByColumn (int Column) const;
    bool     IsChangedObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column) const;

    bool     IsChangedData () const;

    int CalcRowCount (const TDBTableRecordProba &argProbaData, const QVector <TDBTableRecordObrazec> &argObrazcy) const;

    bool AlreadyWarnedBeforeEdit;

    TProbaDataExperimentFieldGroups ExperimentFieldGroups;
};
/*------------------------------------------------------------------*/



#endif // PROBADATAMODEL_H

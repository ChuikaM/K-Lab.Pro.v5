#ifndef PROBAOFOBJECTMODEL_H
#define PROBAOFOBJECTMODEL_H

#include <QtCore>
#include <QObject>
#include <QAbstractTableModel>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>

#include "datatablestruct.h"

/*------------------------------------------------------------------*/
/*            перечисление возможных типов записей в модели         */
/*------------------------------------------------------------------*/
typedef enum TProbaOfObjectNodeType
{
    porectypeColNoString  = 10,

    porectypePROBA        = 1,

    porectypeStub = 0
}
TProbaOfObjectNodeType;
/*------------------------------------------------------------------*/
/*       перечисление возможных ролей для получения данных из       */
/*            модели данных по пробам выбранного объекта            */
/*------------------------------------------------------------------*/
typedef enum TProbaOfObjectRoleType
{
    porltypeID      = Qt::UserRole + 1,
    porltypeTYPE    = Qt::UserRole + 2,
    porltypePDATA   = Qt::UserRole + 3,

    porltypeIS_CHANGED = Qt::UserRole + 4,

    porltypeGRUNT = GRUNT_ROLE, // Qt::UserRole + 5,

    porltypeGET_PROCESS_DATA_OF_PROBA = Qt::UserRole + 8,

    porltypePARAM_SHORT_NAME = Qt::UserRole + 70,    ///< возвращает краткое имя параметра, на который указывает index

    porltypeStub = Qt::UserRole
}
TProbaOfObjectRoleType;
/*------------------------------------------------------------------*/


/*==================================================================*/
/*        собственно модель данных проб выбранного объекта          */
/*==================================================================*/


/*------------------------------------------------------------------*/
/*  структура модели, представляющей данные проб выбранного объекта */
/*------------------------------------------------------------------*/
class TProbaOfObjectModel : public QAbstractTableModel
{
    Q_OBJECT

  public:

    TProbaOfObjectModel (QObject *parent = 0);
   ~TProbaOfObjectModel ();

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


//  bool SetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy);
    bool SetData (QVector <TDBTableRecordProba> &argProba, QVector <TDBAllProcessOfProba> &argProcessOfProba);
    bool GetData (QVector <TDBTableRecordProba> &argProba, QVector <TDBAllProcessOfProba> &argProcessOfProba);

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

//  colPRS3_FIRST            =  colSKALN_SIGMA_RAST+1,
    colPRS3_FIRST            = colNATURAL_PRESSURE+1,
        colPRS3_FCE_C        =  colPRS3_FIRST,
        colPRS3_FCE_FI       =  colPRS3_FIRST+1,
        colPRS3_FCE_E        =  colPRS3_FIRST+2,
        colPRS3_FC_C         =  colPRS3_FIRST+3,
        colPRS3_FC_FI        =  colPRS3_FIRST+4,
        colPRS3_FC_E         =  colPRS3_FIRST+5,
        colPRS3_E_C          =  colPRS3_FIRST+6,
        colPRS3_E_FI         =  colPRS3_FIRST+7,
        colPRS3_E_E          =  colPRS3_FIRST+8,
        colPRS3_CU_Old       =  colPRS3_FIRST+9,

        colPRS3_C            =  colPRS3_FIRST+10,
        colPRS3_FI           =  colPRS3_FIRST+11,
        colPRS3_E            =  colPRS3_FIRST+12,
        colPRS3_E50          =  colPRS3_FIRST+13,
        colPRS3_EUR          =  colPRS3_FIRST+14,
        colPRS3_CU           =  colPRS3_FIRST+15,
        colPRS3_PUASSON      =  colPRS3_FIRST+16,
        colPRS3_DILATAN      =  colPRS3_FIRST+17,

        colPRS3_COMBINED_C       = colPRS3_FIRST+18,
        colPRS3_COMBINED_FI      = colPRS3_FIRST+19,
        colPRS3_COMBINED_E       = colPRS3_FIRST+20,
        colPRS3_COMBINED_E50     = colPRS3_FIRST+21,
        colPRS3_COMBINED_EUR     = colPRS3_FIRST+22,
        colPRS3_COMBINED_CU      = colPRS3_FIRST+23,
        colPRS3_COMBINED_PUASSON = colPRS3_FIRST+24,
        colPRS3_COMBINED_DILATAN = colPRS3_FIRST+25,

//  colPRS3_LAST             =  colPRS3_CU,
//  colPRS3_LAST             =  colPRS3_CU_Old,
//  colPRS3_LAST             =  colPRS3_DILATAN,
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
        colFROZENCMPRS_M       =  colFROZENCMPRS_FIRST+1,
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

        colLAST = 113,

        colStub = -1
    };

    static void BuildIerarchialHeader (QStandardItemModel& headerModel);

  private:

    void ClearData ();

    QVector <TDBTableRecordProba> ProbaOfObjects;
    QVector <TDBTableRecordProba> Original_ProbaOfObjects;

    QVector <TDBAllProcessOfProba> ProcessData;

    QVariant GetProbaDataValueByIdxAndColumn (int ProbaIdx, int Column) const;
    bool     SetProbaDataValueByIdxAndColumn (int ProbaIdx, int Column, QVariant Value);
    bool     IsChangedProbaDataValueByIdxAndColumn (int ProbaIdx, int Column) const;

    bool     IsChangedData () const;

};
/*------------------------------------------------------------------*/

#endif // PROBAOFOBJECTMODEL_H

#include <QFont>
#include <QColor>
#include <QStandardItem>
#include <math.h>

#include "probadatamodel.h"
#include "datatablestruct.h"
#include "experiment_type_names.h"

#define PROBA_ROW           1  // индекс строки с данными пробы
#define OBRAZCY_TITLE_ROW   2  // индекс строки с заголовком для образцов
#define FIRST_OBRAZEC_ROW   3  // индекс строки, с которой начинаются данные образцов

#define COLUMN_COUNT_COMMON 3   // столбец (столбцы) с обобщёнными данными
                                // для пробы используется
                                // 1 - краткое название пробы
                                // 2 - глубина
                                // 3 - название типа грунта
                                // для образцов используется
                                // 1 - пояснение
                                // 2 - номер образца
                                // 3 - название типа грунта

#define COLUMN_COUNT_OBRAZCY 3  // столбцы с данными, специфичными для образцов
                                // 1 - высота образца
                                // 2 - диаметр образца
                                // 3 - дополнительный параметр на будущее (вес, сигма3 и т.д.)

#define COLUMN_COUNT_PARAMS 75 // Количество столбцов со значениями измеряемых (рассчитываемых)
                                // параметров пробы/образца. Это одинаковые поля в таблицах проб
                                // и таблицах образцов, начиная с поля GRAN_P10 (гранулометрический
                                // состав, фрация +10 мм)
                                // сейчас число столбцов со значениями параметров - 114 (APP Не видел больше 75)
/*
#define FIRST_PARAM_WITH_EXPERIMENT_DATA  (TProbaDataModel::colCOTL_DEEP + 1)    // Номер (начиная с 0) 1-го из параметров, к которму могут
                                                                                 // быть привязаны данные эксперимета
*/
#define FIRST_PARAM_WITH_EXPERIMENT_DATA colPRS3_FIRST

#define VOID_VALUE_SHOW QString("")

/*------------------------------------------------------------------*/
/* конструктор                                                      */
/*------------------------------------------------------------------*/
TProbaDataModel :: TProbaDataModel (QObject *parent) : QAbstractTableModel (parent)
{
    ClearData ();

    int col_offset = COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY;
    ExperimentFieldGroups.AddExpGroup ("PRS3_FCE"   , (col_offset + colPRS3_FCE_C       ), (col_offset + colPRS3_FCE_E           ));
    ExperimentFieldGroups.AddExpGroup ("PRS3_FC"    , (col_offset + colPRS3_FC_C        ), (col_offset + colPRS3_FC_E            ));
    ExperimentFieldGroups.AddExpGroup ("PRS3_FCE"   , (col_offset + colPRS3_E_C         ), (col_offset + colPRS3_E_E             ));
    ExperimentFieldGroups.AddExpGroup ("PRS3_CU"    , (col_offset + colPRS3_CU_Old      ), (col_offset + colPRS3_CU_Old          ));
    ExperimentFieldGroups.AddExpGroup ("PRS3"       , (col_offset + colPRS3_C           ), (col_offset + colPRS3_DILATAN         ));
    ExperimentFieldGroups.AddExpGroup ("PRS3_COMB"  , (col_offset + colPRS3_COMBINED_C  ), (col_offset + colPRS3_COMBINED_DILATAN));
    ExperimentFieldGroups.AddExpGroup ("CMPRS"      , (col_offset + colCMPRS_FIRST      ), (col_offset + colCMPRS_LAST           ));
    ExperimentFieldGroups.AddExpGroup ("SHEAR"      , (col_offset + colSHEAR_FIRST      ), (col_offset + colSHEAR_LAST           ));
    ExperimentFieldGroups.AddExpGroup ("FROZENCMPRS", (col_offset + colFROZENCMPRS_FIRST), (col_offset + colFROZENCMPRS_LAST     ));
    ExperimentFieldGroups.AddExpGroup ("SLUMP"      , (col_offset + colSLUMP_FIRST      ), (col_offset + colSLUMP_LAST           ));
}

/*------------------------------------------------------------------*/
/* деструктор                                                       */
/*------------------------------------------------------------------*/
TProbaDataModel :: ~TProbaDataModel ()
{
    for (int i=0; i<Obrazcy.count(); i++)
    {
        Obrazcy[i].ClearExperimentDataElements ();
    }
}

/*------------------------------------------------------------------*/
/*                             index                                */
/*------------------------------------------------------------------*/
/*
virtual QModelIndex TProbaDataModel :: index (int row, int column,
                                              const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0)
        return QModelIndex();

    if ((!pRootNode) || (row < 0) || (column < 0))
        return QModelIndex();

    if (parent == QModelIndex())
    {
        // если индекс Родительского элемента QModelIndex(), то
        // значит это дочерний элемент для корневого (то есть,
        // это запись типа "объект").
        TDataBaseTreeNode *childItem = pRootNode->GetChildNode (row);
        if (childItem)
            return createIndex (row, column, childItem);
        else
            return QModelIndex();
    }

    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TDataBaseTreeNode *parentItem = nodeFromIndex (parent);
*/
/*  TreeNode *parentItem;
    if (!parent.isValid())
        parentItem = pRootNode;
    else
        parentItem = static_cast <TreeNode*> (parent.internalPointer());
*/
/*
    TDataBaseTreeNode *childItem = parentItem->GetChildNode (row);
//  TreeNode *childNode = parentNode->children.value(row);
    if (childItem)
        return createIndex (row, column, childItem);
    else
        return QModelIndex();
}
*/
/*------------------------------------------------------------------*/
/* parent                                                           */
/*------------------------------------------------------------------*/
/*
virtual QModelIndex TProbaDataModel :: parent (const QModelIndex &index) const
{
}
*/
/*------------------------------------------------------------------*/
/* rowCount                                                         */
/*------------------------------------------------------------------*/
int TProbaDataModel :: rowCount    (const QModelIndex &parent) const
{
    Q_UNUSED (parent)

    return CalcRowCount (ProbaData, Obrazcy);
}
/*------------------------------------------------------------------*/
/* columnCount                                                      */
/*------------------------------------------------------------------*/
int TProbaDataModel :: columnCount (const QModelIndex &parent) const
{
    Q_UNUSED (parent)

    int col_count = 0;

    // столбец (столбцы) с обобщёнными данными
    int common_count = COLUMN_COUNT_COMMON;
    // столбцы с данными, специфичными для образцов
    int obrazcy_count = COLUMN_COUNT_OBRAZCY;

    // Количество столбцов со значениями измеряемых (рассчитываемых)
    // параметров пробы/образца. Это одинаковые поля в таблицах проб
    // и таблицах образцов, начиная с поля GRAN_P10 (гранулометрический
    // состав, фрация +10 мм)
    int params_count = COLUMN_COUNT_PARAMS;



    // добавляем столбец (столбцы) с обобщёнными данными.
    col_count += common_count;
    // столбцы с данными, специфичными для образцов
    col_count += obrazcy_count;
    // добавляем столбцы со значениями измеряемых (рассчитываемых)
    // параметров пробы/образца.
    col_count += params_count;

    // возвращаем полученное количество столбцов
    return col_count;
}

/*------------------------------------------------------------------*/
/* data                                                             */
/*------------------------------------------------------------------*/
QVariant      TProbaDataModel :: data       (const QModelIndex &index, int role) const
{
    int row = index.row    ();
    int col = index.column ();

    if (role == pdrltypeIS_CHANGED) // получение признака наличия несохранённых изменений
    {
        return IsChangedData ();
    }

    if (role == pdrltypeFIRST_EXPERIMENT_DATA_COLUMN) // получение номера 1-го столбца, к которому могут привязываться данные эксперимента
    {
        return COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + FIRST_PARAM_WITH_EXPERIMENT_DATA;
    }
/*
    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_PRS3) //
    {
    }
*/
    else if (role == pdrltypeGET_PROBA_DATA)
    {
        QVariant v;
        v.setValue (ProbaData);
        return v;
    }
    else if (role == pdrltypeGET_OBRAZCY_COUNT)
    {
        QVariant v;
        v.setValue (Obrazcy.count());
        return v;
    }
    else if (role == pdrltypeGET_OBRAZEC_DATA)
    {
        int obrazec_index = index.row ();
        if (obrazec_index < 0               ) return QVariant ();
        if (obrazec_index >= Obrazcy.count()) return QVariant ();
        QVariant v;
        v.setValue (Obrazcy.at(obrazec_index));
        return v;
    }
    else if (role == pdrltypeWARNED_FLAG_GET)
    {
        QVariant v;
        v.setValue (AlreadyWarnedBeforeEdit);
        return v;
    }

    else if (role == pdrltypeEXPERIMENT_FIELD_GROUPS)
    {
        QVariant v;
        v.setValue (ExperimentFieldGroups);
        return v;
//      return &ExperimentFieldGroups;
    }

    else if (role == pdrltypeGET_PROCESS_DATA_OF_PROBA)
    {
        // возвращение данных обработок для пробы (монолита)
//      if (index.row() == proba_row)
        {
            QVariant v;
            v.setValue (ProcessData);
            return v;
        }
    }


    if (!index.isValid())
        return QVariant();

    if (role == pdrltypeGRUNT) return ProbaData.GRUNT_TYPE;

    int proba_row         = PROBA_ROW        ; // индекс строки с данными пробы
    int obrazcy_title_row = OBRAZCY_TITLE_ROW; // индекс строки с заголовком для образцов
    int first_obrazec_row = FIRST_OBRAZEC_ROW; // индекс строки, с которой начинаются данные образцов
    int obrazec_idx = -1;

    if ((row  >= first_obrazec_row) && (row < (Obrazcy.count()+first_obrazec_row)))
        obrazec_idx = row - first_obrazec_row;

    bool is_col_of_experiment_prs3        = false;     // эксперимент трёхосного      сжатию
    bool is_col_of_experiment_prs3_rzgr   = false;     // эксперимент трёхосного      сжатию с разгрузкою
    bool is_col_of_experiment_cmprs       = false;     // эксперимент компрессионного сжатию
    bool is_col_of_experiment_shear       = false;     // эксперимент одноплоскостного среза
    bool is_col_of_experiment_frozencmprs = false;     // эксперимент компрессионного сжатию мерзл. грунтов
    bool is_col_of_experiment_slump       = false;     // эксперимент определения свойств просадочности
    Q_UNUSED (is_col_of_experiment_prs3_rzgr)

    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_LAST )  )
    {
        is_col_of_experiment_prs3 = true;
    }
    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_RZGR_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_RZGR_LAST )  )
    {
        is_col_of_experiment_prs3_rzgr = true;
    }
    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_LAST )  )
    {
        is_col_of_experiment_cmprs = true;
    }
    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_LAST )  )
    {
        is_col_of_experiment_shear = true;
    }
    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_LAST )  )
    {
        is_col_of_experiment_frozencmprs = true;
    }
    if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_FIRST) &&
        (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_LAST )  )
    {
        is_col_of_experiment_slump = true;
    }

    // признаки того, что индекс указывает на ячейку с данными, относящимися к эксперименту определённого типа
    bool is_data_of_experiment_prs3        = false;     // эксперимент трёхосного      сжатию
    bool is_data_of_experiment_prs3_rzgr   = false;     // эксперимент трёхосного      сжатию с разгрузкою
    bool is_data_of_experiment_cmprs       = false;     // эксперимент компрессионного сжатию
    bool is_data_of_experiment_shear       = false;     // эксперимент одноплоскостного среза
    bool is_data_of_experiment_frozencmprs = false;     // эксперимент компрессионного сжатию мерзл. грунтов
    bool is_data_of_experiment_slump       = false;     // эксперимент определения свойств просадочности
    Q_UNUSED (is_data_of_experiment_prs3_rzgr)
                                                      // и так далее ...
    bool is_parameter_prs3_fi            = false;
    bool is_parameter_prs3_c             = false;
    bool is_parameter_prs3_e_e50         = false;
    bool is_parameter_prs3_e             = false;
    bool is_parameter_prs3_e50           = false;
    bool is_parameter_prs3_eur           = false;
    bool is_parameter_prs3_cu_old        = false;
    bool is_parameter_prs3_cu            = false;
    bool is_parameter_prs3_puasson       = false;
    bool is_parameter_prs3_dilatan       = false;

    // признак того, что index указывает на участок общих данных по трёхосному сжатию
    // (не разделённым на fce, fc, e как было раньше)
    bool is_prs3_common                  = false;
    bool is_prs3_combined                = false;

    if ((row == proba_row) || (obrazec_idx >= 0))
    {
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_LAST )  )
        {
            is_data_of_experiment_prs3 = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_RZGR_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_RZGR_LAST )  )
        {
            is_data_of_experiment_prs3_rzgr = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_LAST )  )
        {
            is_data_of_experiment_cmprs = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_LAST )  )
        {
            is_data_of_experiment_shear = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_LAST )  )
        {
            is_data_of_experiment_frozencmprs = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_LAST )  )
        {
            is_data_of_experiment_slump = true;
        }

        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_FI) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_FI ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI  ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FI    ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_FI) ||
           0)
        {
            is_parameter_prs3_fi = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_C ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_C  ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C   ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_C     ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_C) ||
           0)
        {
            is_parameter_prs3_c = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_E ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E  ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E   ) ||
           0)
        {
            is_parameter_prs3_e_e50 = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E     ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E) ||
           0)
        {
            is_parameter_prs3_e    = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E50   ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E50) ||
           0)
        {
            is_parameter_prs3_e50    = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_EUR   ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_EUR) ||
           0)
        {
            is_parameter_prs3_eur    = true;
        }
        if (0 ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_E ) ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E  ) ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E   ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU_Old) ||
           0)
        {
            is_parameter_prs3_cu_old = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU    ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_CU) ||
           0)
        {
            is_parameter_prs3_cu   = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_PUASSON) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_PUASSON) ||
           0)
        {
            is_parameter_prs3_puasson = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_DILATAN) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_DILATAN) ||
           0)
        {
            is_parameter_prs3_dilatan = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_C      ) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_DILATAN)  )
        {
            is_prs3_common = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_C      ) &&
            (col <= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_DILATAN)  )
        {
            is_prs3_combined = true;
        }
    }


    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_PRS3)
    {
        return is_data_of_experiment_prs3;
    }
    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_CMPRS)
    {
        return is_data_of_experiment_cmprs;
    }
    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_SHEAR)
    {
        return is_data_of_experiment_shear;
    }
    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_FROZENCMPRS)
    {
        return is_data_of_experiment_frozencmprs;
    }
    if (role == pdrltypeIS_DATA_OF_EXPERIMENT_SLUMP)
    {
        return is_data_of_experiment_slump;
    }

    if (role == pdrltypeIS_PRS3_FCE)
    {
        if (!is_data_of_experiment_prs3) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_FI) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_C ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_E ) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_FC )
    {
        if (!is_data_of_experiment_prs3) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_FI) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_C ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E ) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_E  )
    {
        if (!is_data_of_experiment_prs3) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E ) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_CU )
    {
        if (!is_data_of_experiment_prs3) return false;
        if (0 ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI  ) ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C   ) ||
//            (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E   ) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU_Old) ||
           0)
        {
            return true;
        }
        return false;
    }

    if (role == pdrltypeIS_PRS3_COMMON)
    {
        return is_prs3_common;
    }

    if (role == pdrltypeIS_PRS3_COMBINED)
    {
        return is_prs3_combined;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_FC)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_FI) ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_C ) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_E)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_E50)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E50) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_E)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_EUR)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_EUR) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_CU)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_CU) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_PUASSON)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_PUASSON) ||
           0)
        {
            return true;
        }
        return false;
    }
    if (role == pdrltypeIS_PRS3_COMBINED_DILATAN)
    {
        if (!is_prs3_combined) return false;
        if (0 ||
              (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_DILATAN) ||
           0)
        {
            return true;
        }
        return false;
    }

    // краткое имя параметра, на который указывает index
    QString param_short_name = "";

    switch (col - (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY))
    {
      case colPRS3_FCE_C            : param_short_name = PARAM_SHORT_NAME_PRS3_FCE_C            ;    break;
      case colPRS3_FCE_FI           : param_short_name = PARAM_SHORT_NAME_PRS3_FCE_FI           ;    break;
      case colPRS3_FCE_E            : param_short_name = PARAM_SHORT_NAME_PRS3_FCE_E_E50        ;    break;
      case colPRS3_FC_C             : param_short_name = PARAM_SHORT_NAME_PRS3_FC_C             ;    break;
      case colPRS3_FC_FI            : param_short_name = PARAM_SHORT_NAME_PRS3_FC_FI            ;    break;
      case colPRS3_FC_E             : param_short_name = PARAM_SHORT_NAME_PRS3_FC_E_E50         ;    break;
      case colPRS3_E_C              : param_short_name = PARAM_SHORT_NAME_PRS3_E_C              ;    break;
      case colPRS3_E_FI             : param_short_name = PARAM_SHORT_NAME_PRS3_E_FI             ;    break;
      case colPRS3_E_E              : param_short_name = PARAM_SHORT_NAME_PRS3_E_E_E50          ;    break;
      case colPRS3_CU_Old           : param_short_name = PARAM_SHORT_NAME_PRS3_CU_Old           ;    break;

      case colPRS3_C                : param_short_name = PARAM_SHORT_NAME_PRS3_C                ;    break;
      case colPRS3_FI               : param_short_name = PARAM_SHORT_NAME_PRS3_FI               ;    break;
      case colPRS3_E                : param_short_name = PARAM_SHORT_NAME_PRS3_E                ;    break;
      case colPRS3_E50              : param_short_name = PARAM_SHORT_NAME_PRS3_E50              ;    break;
      case colPRS3_EUR              : param_short_name = PARAM_SHORT_NAME_PRS3_EUR              ;    break;
      case colPRS3_CU               : param_short_name = PARAM_SHORT_NAME_PRS3_CU               ;    break;
      case colPRS3_PUASSON          : param_short_name = PARAM_SHORT_NAME_PRS3_PUASSON          ;    break;
      case colPRS3_DILATAN          : param_short_name = PARAM_SHORT_NAME_PRS3_DILATAN          ;    break;

      case colPRS3_COMBINED_C       : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_C       ;    break;
      case colPRS3_COMBINED_FI      : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_FI      ;    break;
      case colPRS3_COMBINED_E       : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_E       ;    break;
      case colPRS3_COMBINED_E50     : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_E50     ;    break;
      case colPRS3_COMBINED_EUR     : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_EUR     ;    break;
      case colPRS3_COMBINED_CU      : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_CU      ;    break;
      case colPRS3_COMBINED_PUASSON : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON ;    break;
      case colPRS3_COMBINED_DILATAN : param_short_name = PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN ;    break;

      case colCMPRS_EOED            : param_short_name = PARAM_SHORT_NAME_CMPRS_EOED            ;    break;
      case colCMPRS_EK              : param_short_name = PARAM_SHORT_NAME_CMPRS_EK              ;    break;
      case colCMPRS_M0              : param_short_name = PARAM_SHORT_NAME_CMPRS_M0              ;    break;
      case colCMPRS_PREF            : param_short_name = PARAM_SHORT_NAME_CMPRS_PREF            ;    break;
      case colCMPRS_EOEDREF         : param_short_name = PARAM_SHORT_NAME_CMPRS_EOEDREF         ;    break;
      case colCMPRS_M               : param_short_name = PARAM_SHORT_NAME_CMPRS_M               ;    break;
      case colCMPRS_EOEDK           : param_short_name = PARAM_SHORT_NAME_CMPRS_EOEDK           ;    break;
      case colCMPRS_EUR             : param_short_name = PARAM_SHORT_NAME_CMPRS_EUR             ;    break;
      case colCMPRS_KA              : param_short_name = PARAM_SHORT_NAME_CMPRS_KA              ;    break;

      case colSHEAR_C               : param_short_name = PARAM_SHORT_NAME_SHEAR_C               ;    break;
      case colSHEAR_FI              : param_short_name = PARAM_SHORT_NAME_SHEAR_FI              ;    break;

      case colFROZENCMPRS_EF        : param_short_name = PARAM_SHORT_NAME_FROZENCMPRS_EF        ;    break;
      case colFROZENCMPRS_MF        : param_short_name = PARAM_SHORT_NAME_FROZENCMPRS_MF        ;    break;
//    case colFROZENCMPRS_KPORIST   : param_short_name = PARAM_SHORT_NAME_FROZENCMPRS_KPORIST   ;    break;
      case colFROZENCMPRS_ATH       : param_short_name = PARAM_SHORT_NAME_FROZENCMPRS_ATH       ;    break;
      case colFROZENCMPRS_MTH       : param_short_name = PARAM_SHORT_NAME_FROZENCMPRS_MTH       ;    break;

      case colSLUMP_EPSYLON_SL      : param_short_name = PARAM_SHORT_NAME_SLUMP_EPSYLON_SL      ;    break;
      case colSLUMP_P_SL            : param_short_name = PARAM_SHORT_NAME_SLUMP_P_SL            ;    break;
      case colSLUMP_W_SL            : param_short_name = PARAM_SHORT_NAME_SLUMP_W_SL            ;    break;

      default                       : param_short_name = ""                                     ;    break;
    }

    if (role == pdrltypePARAM_SHORT_NAME)
    {
        // возвращает краткое имя параметра, на который указывает index
        if (param_short_name != "") return param_short_name;
        else                        return QVariant ()     ;
    }


    if ((role == Qt::DisplayRole) || (role == Qt::EditRole))
    {
        // возвращение данных для 0-й строки - там будут номера столбцов
        if      (row == 0)
        {
//          return (col + 1);

            int     first_num_data_of_experiment = COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FIRST;
            int     col_order_num = col + 1;
            QString num_str = QString :: number (col_order_num);
//          QString num_str = QString :: number (col + 1);
            QString spc_str1 = QString ("    "        );
            QString spc_str2 = QString ("        "    );
            QString spc_str3 = QString ("            ");

            // ----- значения для столбцов, находящихся до данных экспериментов

            // некоторые столбцы необходимо искуственно расширить, чтобы вместился надзаголовок
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPLAST_GR_TEK    ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPLAST_GR_RAS    ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSKALN_SIGMA_SZH ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSKALN_SIGMA_RAST) return spc_str2 + num_str + spc_str2;
            // прочие, не требующие искуственного расширения
            if (col < first_num_data_of_experiment) return num_str;

            // ----- значения для столбцов, относящихся к данным экспериментов

            // формирование номера столбца для данных экспериментов с учётом того, что некоторые столбцы
            // скрыты и их номера будут пропущены, а все видимые столбцы должны иметь последовательно
            // растущие номера, как будто скрытых столбцов не существует
            col_order_num = first_num_data_of_experiment;
            for (int j=(first_num_data_of_experiment); j<=(col); j++)
            {
                if (j == (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E    )) continue;    // этот столбец не будет отображаться, его номер пропускается
                if (j == (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI    )) continue;    // этот столбец не будет отображаться, его номер пропускается
                if (j == (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C     )) continue;    // этот столбец не будет отображаться, его номер пропускается

                if ((true                                                               ) &&
                    (j >= (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FIRST  )) &&
                    (j <= (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_DILATAN))  ) continue;    // этот столбец не будет отображаться, его номер пропускается

                col_order_num ++ ;    // увеличение номера столбца
            }
            // некоторые столбцы необходимо искуственно расширить, чтобы вместился надзаголовок
//          int offset = col - (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY) - colPRS3_FIRST + 1;
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_FI  ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_C   ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_E   ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_FI   ) {return spc_str2 + QString :: number (col_order_num) + spc_str2;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_C    ) {return spc_str2 + QString :: number (col_order_num) + spc_str2;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E    ) {return QVariant ();                                           ;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI    ) {return QVariant ();                                           ;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C     ) {return QVariant ();                                           ;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E     ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU_Old  ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FI      ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_C       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E50     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_EUR     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU      ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_PUASSON ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_DILATAN ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_FI      ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_C       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E50     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_EUR     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_CU      ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_PUASSON ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_DILATAN ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

//          if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_M0           ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EOED         ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EOEDREF      ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EK           ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_M            ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_FI           ) {return spc_str2 + QString :: number (col_order_num) + spc_str2;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_C            ) {return spc_str2 + QString :: number (col_order_num) + spc_str2;}

            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_EF     ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_MF     ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
//          if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_KPORIST) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_ATH    ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colFROZENCMPRS_MTH    ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_EPSYLON_SL   ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_P_SL         ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSLUMP_W_SL         ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

            // для остальных столбцов просто возвращается пустое пространство
//          return QVariant ();
            return QString ("");
        }
        // возвращение данных для строки пробы
        else if (row == proba_row)
        {
            return GetProbaDataValueByColumn (col);
        }
        // возвращение данных для строки с заголовком над данными образцов
        else if (row == obrazcy_title_row)
        {
            if      (col == 0) return QString ("Образцы"     );
            else if (col == 1) return QString ("№"           );
            else if (col == 2) return QString (" "           );
            else if (col == 3) return QString ("Высота (мм)" );
            else if (col == 4) return QString ("Диаметр (мм)");
            else if (col == 5) return QString (" "           );

            else if (is_col_of_experiment_prs3       ) return QString ("Трёхосное сжатие"         );
            else if (is_col_of_experiment_cmprs      ) return QString ("Компрессионное сжатие"    );
            else if (is_col_of_experiment_shear      ) return QString ("Одноплоскостной срез"     );
            else if (is_col_of_experiment_frozencmprs) return QString ("Компр. сж. мерзл. грунтов");
            else if (is_col_of_experiment_slump      ) return QString ("Эксперимент просадочности");

            else               return QVariant ();
        }
        // возвращение данных для строк с данными образцов
        else if (obrazec_idx >= 0)
        {
            return GetObrazecDataValueByIdxAndColumn (obrazec_idx, col);
        }
        else
        {
            return QVariant ();
        }
    }

    else if (role == Qt::BackgroundRole)
    {
        if      (row == 0        ) return QColor (Qt::lightGray);
        else if (row == proba_row)
        {
//          return (IsChangedProbaDataValueByColumn (col)) ? QColor (Qt::yellow) : QVariant ();
            return (IsChangedProbaDataValueByColumn (col)) ? QColor (Qt::yellow) : QColor (Qt::white);
        }
        else if (row == obrazcy_title_row) return QColor (0, 128, 64); // return QColor (Qt::darkGray);
        else if (obrazec_idx >= 0)
        {
            if (is_data_of_experiment_prs3)
            {
                if (obrazec_idx >= 0)
                {
                    TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                    bool is_experiment_data = obr.PRS3_IS_EXPERIMENT_DATA ();

                    return (is_experiment_data) ? QColor (0, 255, 128, 64) : QColor (Qt::white);
                }
                else return QVariant ();

            } // endif is_data_of_experiment_prs3

            else if (is_data_of_experiment_cmprs)
            {
                if (obrazec_idx >= 0)
                {
                    TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                    bool is_experiment_data = obr.CMPRS_IS_EXPERIMENT_DATA ();

                    return (is_experiment_data) ? QColor (0, 255, 128, 64) : QColor (Qt::white);
                }
                else return QVariant ();

            } // endif is_data_of_experiment_cmprs

            else if (is_data_of_experiment_shear)
            {
                if (obrazec_idx >= 0)
                {
                    TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                    bool is_experiment_data = obr.SHEAR_IS_EXPERIMENT_DATA ();

                    return (is_experiment_data) ? QColor (0, 255, 128, 64) : QColor (Qt::white);
                }
                else return QVariant ();

            } // endif is_data_of_experiment_shear

            else if (is_data_of_experiment_frozencmprs)
            {
                if (obrazec_idx >= 0)
                {
                    TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                    bool is_experiment_data = obr.FROZENCMPRS_IS_EXPERIMENT_DATA ();

                    return (is_experiment_data) ? QColor (0, 255, 128, 64) : QColor (Qt::white);
                }
                else return QVariant ();

            } // endif is_data_of_experiment_frozencmprs

            else if (is_data_of_experiment_slump)
            {
                if (obrazec_idx >= 0)
                {
                    TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                    bool is_experiment_data = obr.IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP);

                    return (is_experiment_data) ? QColor (0, 255, 128, 64) : QColor (Qt::white);
                }
                else return QVariant ();

            } // endif is_data_of_experiment_slump

//          return (IsChangedObrazecDataValueByIdxAndColumn (obrazec_idx, col)) ? QColor (Qt::yellow) : QVariant ();
            else return (IsChangedObrazecDataValueByIdxAndColumn (obrazec_idx, col)) ? QColor (Qt::yellow) : QColor (Qt::white);
        }
        else                                       return QVariant ();
    }
    else if (role == Qt::ForegroundRole)
    {
        if      (row == 0                ) return QColor (Qt::darkGray);
        else if (row == obrazcy_title_row) return QColor (Qt::white   );
        else                               return QVariant ();
    }
    else if (role == Qt::FontRole)
    {
        if (row == obrazcy_title_row)
        {
            if (col == 0) return QFont ("Arial", 16, 2);
            else          return QVariant ();
        }
        else              return QVariant ();
    }
    else if (role == Qt::TextAlignmentRole)
    {
        if   (row == 0) return (Qt::AlignCenter);
/*
        else if ((obrazec_idx >= 0) && is_data_of_experiment_prs3)
        {
            return (Qt::AlignCenter);
        }
*/
        else if ((obrazec_idx >= 0) && (col >= COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FIRST))
        {
            return (Qt::AlignCenter);
        }
        else if (row == obrazcy_title_row)
        {
            if (0);
            else if (is_col_of_experiment_prs3       ) return (Qt::AlignCenter);
            else if (is_col_of_experiment_cmprs      ) return (Qt::AlignCenter);
            else if (is_col_of_experiment_shear      ) return (Qt::AlignCenter);
            else if (is_col_of_experiment_frozencmprs) return (Qt::AlignCenter);
            else if (is_col_of_experiment_slump      ) return (Qt::AlignCenter);
            else return QVariant ();
        }
        else            return QVariant ();
    }
    else if (role == Qt::DecorationRole)
    {
        if (is_data_of_experiment_prs3)
        {
            if (obrazec_idx >= 0)
            {
                TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                bool is_experiment_data = obr.PRS3_IS_EXPERIMENT_DATA ();

//              if      (Obrazcy[obrazec_idx].PRS3_IS_CALCULATED_E      ) return QPixmap(":/PICS/process_02_m.png"        ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                if      (Obrazcy[obrazec_idx].PRS3_IS_CALCULATED_E      ) return QPixmap(":/PICS/process_04_m.png"        ).scaled(QSize(65,35), Qt::KeepAspectRatio);
//              else if (Obrazcy[obrazec_idx].PRS3_IS_EXPERIMENT_DATA   ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
//              else if (Obrazcy[obrazec_idx].PRS3_IS_EXPERIMENT_DATA ()) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else if (is_experiment_data                             ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else                                                      return QVariant ();
            }
            else if (row == proba_row)
            {
                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = ProcessData.IsProcess_ByParamName (param_short_name);
                flag_reported  = ProcessData.IsReport_ByParamName  (param_short_name);

                if      (is_parameter_prs3_fi)
                {
//                  if      (ProbaData.PRS3_IS_CALCULATED_FI       ) return QIcon  (":/PICS/Ok_2.png");
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_FI)
                    {
//                      if (ProbaData.IsReported_Prs3_FCE    ()    ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FCE_Fi()    ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FCE_FI ()    ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_FI )
                    {
//                      if (ProbaData.IsReported_Prs3_FC    ()     ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FC_Fi()     ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FC_FI ()     ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_FI  )
                    {
//                      if (ProbaData.IsReported_Prs3_E    ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E_Fi()      ) flag_processed = true ;
//                      if (ProcessData.HasValue_PRS3_E_FI ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FI    )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_FI   ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_FI    )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_Fi  ()      ) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_FI()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;
                }
                else if (is_parameter_prs3_c)
                {
//                  if      (ProbaData.PRS3_IS_CALCULATED_C        ) return QIcon  (":/PICS/Ok_2.png");
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_C )
                    {
//                      if (ProbaData.IsReported_Prs3_FCE    ()    ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FCE_C ()    ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FCE_C  ()    ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_C  )
                    {
//                      if (ProbaData.IsReported_Prs3_FC    ()     ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FC_C ()     ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FC_C  ()     ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_C   )
                    {
//                      if (ProbaData.IsReported_Prs3_E    ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E_C ()      ) flag_processed = true ;
//                      if (ProcessData.HasValue_PRS3_E_C  ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_C     )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_C    ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_C     )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_C   ()      ) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_C ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e_e50)
                {
//                  if      (ProbaData.PRS3_IS_CALCULATED_E        ) return QIcon  (":/PICS/Ok_2.png");
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FCE_E )
                    {
//                      if (ProbaData.IsReported_Prs3_FCE    ()    ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FCE_E ()    ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FCE_E     () ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_FC_E  )
                    {
//                      if (ProbaData.IsReported_Prs3_FC    ()     ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_FC_E ()     ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_FC_E      () ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E_E   )
                    {
//                      if (ProbaData.IsReported_Prs3_E    ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E_E ()      ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_E_E       () ) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E     )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_E_TANGENT () ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E     )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E_TANGENT ()) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_E_TANGENT ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e50)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_E50   )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_E50  ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_E50   )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E50 ()      ) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_E50 ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_eur)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_EUR   )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_E_UR ()      ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_EUR   )
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_E_UR ()     ) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_E_UR ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_cu_old)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU_Old)
                    {
//                      if (ProbaData.IsReported_Prs3_CU  ()       ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_CU ()       ) flag_processed = true ;
                        if (ProcessData.HasValue_PRS3_CU_Old ()    ) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_cu)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_CU    )
                    {
//                      if (ProbaData.IsReported_Prs3     ()       ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_CU  ()       ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_CU    )
                    {
//                      if (ProbaData.IsReported_Prs3     ()       ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_CU ()       ) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_CU()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_puasson)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_PUASSON)
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_PUASSON ()   ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_PUASSON)
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_PUASSON   ()) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_PUASSON ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_dilatan)
                {
                    if (false);
/*
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_DILATAN)
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
                        if (ProcessData.HasValue_PRS3_DILATAN ()   ) flag_processed = true ;
                    }
                    else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colPRS3_COMBINED_DILATAN)
                    {
//                      if (ProbaData.IsReported_Prs3      ()      ) flag_reported  = true ;
//                      if (ProbaData.IsProcessed_Prs3_DILATAN   ()) flag_processed = true ;
                        if (ProcessData.HasValue_COMBINED_PRS3_DILATAN ()) flag_processed = true ;
                    }
*/
                    if (ProbaData.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }

                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_prs3

        else if (is_data_of_experiment_cmprs)
        {
            if (obrazec_idx >= 0)
            {
                TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                bool is_experiment_data = obr.CMPRS_IS_EXPERIMENT_DATA ();

//              if      (Obrazcy[obrazec_idx].CMPRS_IS_EXPERIMENT_DATA  ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
//              if      (Obrazcy[obrazec_idx].CMPRS_IS_EXPERIMENT_DATA()) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                if      (is_experiment_data                             ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else                                                      return QVariant ();
            }
            else if (row == proba_row)
            {
                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

//              if (ProbaData.IsReported_Cmprs()) flag_reported  = true ;

                flag_processed = ProcessData.IsProcess_ByParamName (param_short_name);
                flag_reported  = ProcessData.IsReport_ByParamName  (param_short_name);
/*
                if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EOED        )
                {
//                  if (ProbaData.IsProcessed_Cmprs_EOED   ()) flag_processed = true ;
                    if (ProcessData.HasValue_CMPRS_EOED ()   ) flag_processed = true ;
                }
                else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EOEDREF)
                {
//                  if (ProbaData.IsProcessed_Cmprs_EOEDREF()) flag_processed = true ;
                    if (ProcessData.HasValue_CMPRS_EOEDREF ()) flag_processed = true ;
                }
                else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_EK     )
                {
//                  if (ProbaData.IsProcessed_Cmprs_EK     ()) flag_processed = true ;
                    if (ProcessData.HasValue_CMPRS_EK      ()) flag_processed = true ;
                }
                else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colCMPRS_M      )
                {
//                  if (ProbaData.IsProcessed_Cmprs_M      ()) flag_processed = true ;
                    if (ProcessData.HasValue_CMPRS_M       ()) flag_processed = true ;
                }
*/
                if (ProbaData.CMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_cmprs

        else if (is_data_of_experiment_shear)
        {
            if (obrazec_idx >= 0)
            {
                TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                bool is_experiment_data = obr.SHEAR_IS_EXPERIMENT_DATA ();

//              if      (Obrazcy[obrazec_idx].SHEAR_IS_EXPERIMENT_DATA  ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
//              if      (Obrazcy[obrazec_idx].SREZ_IS_EXPERIMENT_DATA   ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
//              if      (Obrazcy[obrazec_idx].SHEAR_IS_EXPERIMENT_DATA()) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                if      (is_experiment_data                             ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else                                                      return QVariant ();
            }
            else if (row == proba_row)
            {
                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

//              if (ProbaData.IsReported_Shear ()) flag_reported  = true ;

                flag_processed = ProcessData.IsProcess_ByParamName (param_short_name);
                flag_reported  = ProcessData.IsReport_ByParamName  (param_short_name);
/*
                if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_FI)
                {
//                  if (ProbaData.IsProcessed_Shear_Fi()) flag_processed = true ;
                    if (ProcessData.HasValue_SHEAR_FI ()) flag_processed = true ;
                }
                else if (col == COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + colSHEAR_C)
                {
//                  if (ProbaData.IsProcessed_Shear_C ()) flag_processed = true ;
                    if (ProcessData.HasValue_SHEAR_C  ()) flag_processed = true ;
                }
*/
                if (ProbaData.SHEAR_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_shear

        else if (is_data_of_experiment_frozencmprs)
        {
            if (obrazec_idx >= 0)
            {
                TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                bool is_experiment_data = obr.FROZENCMPRS_IS_EXPERIMENT_DATA ();

                if      (is_experiment_data                             ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else                                                      return QVariant ();
            }
            else if (row == proba_row)
            {
                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = ProcessData.IsProcess_ByParamName (param_short_name);
                flag_reported  = ProcessData.IsReport_ByParamName  (param_short_name);

                if (ProbaData.FROZENCMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_frozencmprs

        else if (is_data_of_experiment_slump)
        {
            if (obrazec_idx >= 0)
            {
                TDBTableRecordObrazec obr = Obrazcy[obrazec_idx];
                bool is_experiment_data = obr.IS_EXPERIMENT_DATA_ByType (EXPERIMENT_TYPE_SHORTNAME_SLUMP);

                if      (is_experiment_data                             ) return QPixmap(":/PICS/experiment_data_5_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);
                else                                                      return QVariant ();
            }
            else if (row == proba_row)
            {
                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = ProcessData.IsProcess_ByParamName (param_short_name);
                flag_reported  = ProcessData.IsReport_ByParamName  (param_short_name);

//              if (ProbaData.SLUMP_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                if (ProbaData.EXPERIMENT_DATA_CNT.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP) > 0) flag_exp_data = true;

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_slump

        else if ((col == 5) && ((obrazec_idx >= 0) || (row == proba_row))) return QPixmap(":/PICS/void_03_m.png" ).scaled(QSize(32,32), Qt::KeepAspectRatio);

        else return QVariant ();
    }


    else if (role == pdrltypeID) // получение значения ID происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        // возвращение индекса (ID) для строки пробы
        if (index.row() == proba_row)
        {
            return ProbaData.ID;
        }
        // возвращение данных для строк с данными образцов
        else if (obrazec_idx >= 0)
        {
            return Obrazcy[obrazec_idx].ID;
        }
        else return QVariant ();
    }

    else if (role == pdrltypeTYPE) // получение типа элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        // возвращение типа для 0-й строки - там будут номера столбцов
        if      (index.row() == 0)
        {
            return pdrectypeColNoString;
        }
        // возвращение типа для строки пробы
        else if (index.row() == proba_row)
        {
            return pdrectypePROBA;
        }
        // возвращение типа для строки с заголовком над данными образцов
        else if (index.row() == obrazcy_title_row)
        {
            return pdrectypeObrazecTitle;
        }
        // возвращение типа для строк с данными образцов
        else if ((index.row()  >= first_obrazec_row) && (index.row() < (Obrazcy.count()+first_obrazec_row)))
        {
            return pdrectypeOBRAZEC;
        }
        else
        {
            return QVariant ();
        }
    }

    else if (role == pdrltypePDATA) // получение данных элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        // возвращение индекса (ID) для строки пробы
        // возвращение данных для строки пробы (монолита)
        if (index.row() == proba_row)
        {
            QVariant v;
            v.setValue (ProbaData);
            return v;
        }
        // возвращение данных для строк с данными образцов
        else if (obrazec_idx >= 0)
        {
            QVariant v;
            v.setValue (Obrazcy[obrazec_idx]);
            return v;
        }
        else return QVariant ();
    }
/*
    else if (role == pdrltypeGET_PROCESS_DATA_OF_PROBA)
    {
        // возвращение данных обработок для пробы (монолита)
        if (index.row() == proba_row)
        {
            QVariant v;
            v.setValue (ProcessData);
            return v;
        }
    }
*/

    return QVariant ();
}
/*------------------------------------------------------------------*/
/* headerData                                                       */
/*------------------------------------------------------------------*/
QVariant      TProbaDataModel :: headerData (int section, Qt::Orientation orientation,
                                             int role) const
{
    Q_UNUSED (section    )
    Q_UNUSED (role       )
    Q_UNUSED (orientation)
    return QVariant ();
}


/*------------------------------------------------------------------*/
/* setData                                                          */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: setData (const QModelIndex &Index, const QVariant &Value, int Role)
{
    if (!Index.isValid())
        return false;

    int proba_row         = PROBA_ROW        ; // индекс строки с данными монолита
    int obrazcy_title_row = OBRAZCY_TITLE_ROW; // индекс строки с заголовком для образцов
    int first_obrazec_row = FIRST_OBRAZEC_ROW; // индекс строки, с которой начинаются данные образцов

    if (Role == pdrltypeGRUNT)
    {
        int grunt_type = Value.toInt ();
        ProbaData.GRUNT_TYPE = grunt_type;
//      ProbaData.GRUNT_NAME = TGrunts::Name (grunt_type);
        ProbaData.GRUNT_NAME = Soil::nameByTypeID (grunt_type);
        return true;
    }

    else if (Role == pdrltypeWARNED_FLAG_SET)
    {
        AlreadyWarnedBeforeEdit = true ;
        return true;
    }
    else if (Role == pdrltypeWARNED_FLAG_RESET)
    {
        AlreadyWarnedBeforeEdit = false;
        return true;
    }


    if (Role == Qt::EditRole)
    {
        // невозможность редактирования данных для 0-й строки - там будут номера столбцов
        if      (Index.row() == 0)
        {
            return false;
        }
        // редактирование данных для строки монолита
        else if (Index.row() == proba_row)
        {
            bool result;
            result = SetProbaDataValueByColumn (Index.column(), Value);
            if (!result) return false;
            // если данные монолита изменились, то обновляем ссылки на эти данные, содержащиеся в стркутурах обрацов
            if (result)
            {
                for (int i=0; i<Obrazcy.count(); i++) Obrazcy[i].PROBA_DATA = ProbaData;
            }
//          emit dataChanged (Index, Index);
            QModelIndex start_idx  = index (0, 0);
            QModelIndex finish_idx = index (rowCount()-1, columnCount()-1);
            emit dataChanged (start_idx, finish_idx);
            return true;
        }
        // невозможность редактирования данных для строки с заголовком над данными образцов
        else if (Index.row() == obrazcy_title_row)
        {
            return false;
        }
        // редактирование данных для строк с данными образцов
        else if ((Index.row()  >= first_obrazec_row) && (Index.row() < (Obrazcy.count()+first_obrazec_row)))
        {
            int obrazec_idx = Index.row() - first_obrazec_row;
            int column      = Index.column ();
            bool result;
            result = SetObrazecDataValueByIdxAndColumn (obrazec_idx, column, Value);
            if (!result) return false;
            emit dataChanged (Index, Index);
            return true;
        }
        else
        {
            return false;
        }
    }

    return false;
}
/*------------------------------------------------------------------*/
/* flags                                                            */
/*------------------------------------------------------------------*/
Qt::ItemFlags TProbaDataModel :: flags (const QModelIndex &Index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags (Index);

    int proba_row         = PROBA_ROW        ; // индекс строки с данными пробы
    int obrazcy_title_row = OBRAZCY_TITLE_ROW; // индекс строки с заголовком для образцов
    int first_obrazec_row = FIRST_OBRAZEC_ROW; // индекс строки, с которой начинаются данные образцов

    // невозможность редактирования данных для 0-й строки - там будут номера столбцов
    if      (Index.row() == 0)
    {
//      flags = flags & (~Qt::ItemIsSelectable);
        flags = Qt::NoItemFlags;
    }
    // редактирование данных для строки пробы
    else if (Index.row() == proba_row)
    {
        if (Index.column() >= (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + FIRST_PARAM_WITH_EXPERIMENT_DATA))
            flags = flags & (~Qt::ItemIsEditable);
        else if ((Index.column() == 3) || (Index.column() == 4) || (Index.column() == 5))
            flags = flags & (~Qt::ItemIsEditable);
        else
            flags = flags |   Qt::ItemIsEditable ;
    }
    // невозможность редактирования данных для строки с заголовком над данными образцов
    else if (Index.row() == obrazcy_title_row)
    {
//      flags = flags & (~Qt::ItemIsSelectable);
        flags = Qt::NoItemFlags;
    }
    // редактирование данных для строк с данными образцов
    else if ((Index.row()  >= first_obrazec_row) && (Index.row() < (Obrazcy.count()+first_obrazec_row)))
    {
        if (Index.column() >= (COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY + FIRST_PARAM_WITH_EXPERIMENT_DATA))
            flags = flags & (~Qt::ItemIsEditable);
        else
            flags = flags |   Qt::ItemIsEditable ;
    }
    else
    {
        flags = flags & (~Qt::ItemIsSelectable);
    }

    return flags;
}
/*------------------------------------------------------------------*/
/* SetData                                                          */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: SetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy, TDBAllProcessOfProba &argProcessOfProba)
{
    ClearData ();

    int new_row_count;
    new_row_count = CalcRowCount (argProbaData, argObrazcy);
    if (new_row_count <= 0) return false;

    beginInsertRows (QModelIndex(), 0, new_row_count-1);

    ProbaData = argProbaData;
    Obrazcy   = argObrazcy  ;
    ProcessData = argProcessOfProba;

    endInsertRows ();

    int row_count = rowCount    ();
    int col_count = columnCount ();
    if (row_count < 1) return false;

    QModelIndex i0 = index (0, 0);
    QModelIndex ik = index (row_count-1, col_count-1);

    emit dataChanged (i0, ik);

    Original_ProbaData = argProbaData;
    Original_Obrazcy   = argObrazcy  ;

    return true;
}

/*------------------------------------------------------------------*/
/* GetData                                                          */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: GetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy, TDBAllProcessOfProba &argProcessOfProba)
{
    argObrazcy.clear ();

    argProbaData = ProbaData;
    argObrazcy   = Obrazcy  ;
    argProcessOfProba = ProcessData;

    return true;
}

/*------------------------------------------------------------------*/
/* ClearData                                                        */
/*------------------------------------------------------------------*/
void TProbaDataModel :: ClearData ()
{
    int row_count = rowCount    ();
    int col_count = columnCount ();
    if (row_count < 1) return;

    QModelIndex i0 = index (0, 0);
    QModelIndex ik = index (row_count-1, col_count-1);

    Q_UNUSED (i0)
    Q_UNUSED (ik)
//  beginRemoveRows (QModelIndex(), i0, ik);
    beginRemoveRows (QModelIndex(), 0, row_count-1);
    ProbaData.ID = -1;
    Obrazcy.clear ();
    endRemoveRows ();

    Original_ProbaData.ID = -1;
    Original_Obrazcy.clear ();

    AlreadyWarnedBeforeEdit = false;

    ProcessData.Clear ();
}
/*------------------------------------------------------------------*/
/* GetProbaDataValueByColumn                                        */
/*------------------------------------------------------------------*/
QVariant TProbaDataModel :: GetProbaDataValueByColumn (int Column) const
{
    int first_params_column = COLUMN_COUNT_COMMON + COLUMN_COUNT_OBRAZCY; // 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - краткое название пробы
    {
        return ProbaData.PROBA_NAME;
    }
    else if (Column == 1) // 1-й столбец: 2 - глубина
    {
        return ProbaData.DEEP      ;
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        return ProbaData.GRUNT_NAME;
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        return QString ("");
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        switch (param_idx)
        {
/*
            case colGRAN_P10    : return ProbaData.GRAN_P10     ; ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return ProbaData.GRAN_10_5    ; ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return ProbaData.GRAN_5_2     ; ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return ProbaData.GRAN_2_1     ; ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return ProbaData.GRAN_1_05    ; ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return ProbaData.GRAN_05_025  ; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return ProbaData.GRAN_025_01  ; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return ProbaData.GRAN_01_005  ; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return ProbaData.GRAN_005_001 ; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return ProbaData.GRAN_001_0005; ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return ProbaData.GRAN_m0005   ; ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return ProbaData.RO_S; ///< Плотность частиц грунта, г/см3
            case colRO          : return ProbaData.RO  ; ///< Плотность грунта, г/см3
            case colRO_D        : return ProbaData.RO_D; ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return ProbaData.PORIST_N; ///< Пористость (%)
            case colPORIST_E    : return ProbaData.PORIST_E; ///< Коэф. пористости
            case colWLAZHN_W    : return ProbaData.WLAZHN_W; ///< Влажность, %
            case colWLAZHN_G    : return ProbaData.WLAZHN_G; ///< Степень влажности

            case colPLAST_GR_TEK: return ProbaData.PLAST_GR_TEK; ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return ProbaData.PLAST_GR_RAS; ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return ProbaData.PLAST_IP    ; ///< число пластичности Ip
            case colPLAST_IL    : return ProbaData.PLAST_IL    ; ///< показатель текучести IL

            case colORG_CONT    : return ProbaData.ORG_CONT    ; ///< содержание органического вещества
            case colSTRAT_IDX   : return ProbaData.STRAT_IDX   ; ///< стратиграфический индекс
            case colIGE_NO      : return ProbaData.IGE_NO      ; ///< номер ИГЭ
            case colGRWATER_DEEP: return ProbaData.GRWATER_DEEP; ///< глубина грунтовых вод
            case colBUILD_PRESS : return ProbaData.BUILD_PRESS ; ///< давление от здания
            case colCOTL_DEEP   : return ProbaData.COTL_DEEP   ; ///< глубина котлована
*/

            case colGRAN_P10    : if (TVoidValueWork::HasValue (ProbaData.GRAN_P10     )) return ProbaData.GRAN_P10     ; else return VOID_VALUE_SHOW;
            case colGRAN_10_5   : if (TVoidValueWork::HasValue (ProbaData.GRAN_10_5    )) return ProbaData.GRAN_10_5    ; else return VOID_VALUE_SHOW;
            case colGRAN_5_2    : if (TVoidValueWork::HasValue (ProbaData.GRAN_5_2     )) return ProbaData.GRAN_5_2     ; else return VOID_VALUE_SHOW;
            case colGRAN_2_1    : if (TVoidValueWork::HasValue (ProbaData.GRAN_2_1     )) return ProbaData.GRAN_2_1     ; else return VOID_VALUE_SHOW;
            case colGRAN_1_05   : if (TVoidValueWork::HasValue (ProbaData.GRAN_1_05    )) return ProbaData.GRAN_1_05    ; else return VOID_VALUE_SHOW;
            case colGRAN_05_025 : if (TVoidValueWork::HasValue (ProbaData.GRAN_05_025  )) return ProbaData.GRAN_05_025  ; else return VOID_VALUE_SHOW;
            case colGRAN_025_01 : if (TVoidValueWork::HasValue (ProbaData.GRAN_025_01  )) return ProbaData.GRAN_025_01  ; else return VOID_VALUE_SHOW;
            case colGRAN_01_005 : if (TVoidValueWork::HasValue (ProbaData.GRAN_01_005  )) return ProbaData.GRAN_01_005  ; else return VOID_VALUE_SHOW;
            case colGRAN_005_001: if (TVoidValueWork::HasValue (ProbaData.GRAN_005_001 )) return ProbaData.GRAN_005_001 ; else return VOID_VALUE_SHOW;
            case colGRAN_001_000: if (TVoidValueWork::HasValue (ProbaData.GRAN_001_0005)) return ProbaData.GRAN_001_0005; else return VOID_VALUE_SHOW;
            case colGRAN_m0005  : if (TVoidValueWork::HasValue (ProbaData.GRAN_m0005   )) return ProbaData.GRAN_m0005   ; else return VOID_VALUE_SHOW;

            case colRO_S        : if (TVoidValueWork::HasValue (ProbaData.RO_S         )) return ProbaData.RO_S         ; else return VOID_VALUE_SHOW;
            case colRO          : if (TVoidValueWork::HasValue (ProbaData.RO           )) return ProbaData.RO           ; else return VOID_VALUE_SHOW;
            case colRO_D        : if (TVoidValueWork::HasValue (ProbaData.RO_D         )) return ProbaData.RO_D         ; else return VOID_VALUE_SHOW;

            case colPORIST_N    : if (TVoidValueWork::HasValue (ProbaData.PORIST_N     )) return ProbaData.PORIST_N     ; else return VOID_VALUE_SHOW;
            case colPORIST_E    : if (TVoidValueWork::HasValue (ProbaData.PORIST_E     )) return ProbaData.PORIST_E     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_W    : if (TVoidValueWork::HasValue (ProbaData.WLAZHN_W     )) return ProbaData.WLAZHN_W     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_G    : if (TVoidValueWork::HasValue (ProbaData.WLAZHN_G     )) return ProbaData.WLAZHN_G     ; else return VOID_VALUE_SHOW;

            case colPLAST_GR_TEK: if (TVoidValueWork::HasValue (ProbaData.PLAST_GR_TEK )) return ProbaData.PLAST_GR_TEK ; else return VOID_VALUE_SHOW;
            case colPLAST_GR_RAS: if (TVoidValueWork::HasValue (ProbaData.PLAST_GR_RAS )) return ProbaData.PLAST_GR_RAS ; else return VOID_VALUE_SHOW;
            case colPLAST_IP    : if (TVoidValueWork::HasValue (ProbaData.PLAST_IP     )) return ProbaData.PLAST_IP     ; else return VOID_VALUE_SHOW;
            case colPLAST_IL    : if (TVoidValueWork::HasValue (ProbaData.PLAST_IL     )) return ProbaData.PLAST_IL     ; else return VOID_VALUE_SHOW;

            case colORG_CONT    : if (TVoidValueWork::HasValue (ProbaData.ORG_CONT     )) return ProbaData.ORG_CONT     ; else return VOID_VALUE_SHOW;
            case colSTRAT_IDX   : if (TVoidValueWork::HasValue (ProbaData.STRAT_IDX    )) return ProbaData.STRAT_IDX    ; else return VOID_VALUE_SHOW;
            case colIGE_NO      : if (TVoidValueWork::HasValue (ProbaData.IGE_NO       )) return ProbaData.IGE_NO       ; else return VOID_VALUE_SHOW;
            case colGRWATER_DEEP: if (TVoidValueWork::HasValue (ProbaData.GRWATER_DEEP )) return ProbaData.GRWATER_DEEP ; else return VOID_VALUE_SHOW;
            case colBUILD_PRESS : if (TVoidValueWork::HasValue (ProbaData.BUILD_PRESS  )) return ProbaData.BUILD_PRESS  ; else return VOID_VALUE_SHOW;
            case colCOTL_DEEP   : if (TVoidValueWork::HasValue (ProbaData.COTL_DEEP    )) return ProbaData.COTL_DEEP    ; else return VOID_VALUE_SHOW;

            case colSKALN_SIGMA_SZH : if (TVoidValueWork::HasValue (ProbaData.SKALN_SIGMA_SZH )) return ProbaData.SKALN_SIGMA_SZH ; else return VOID_VALUE_SHOW;
            case colSKALN_SIGMA_RAST: if (TVoidValueWork::HasValue (ProbaData.SKALN_SIGMA_RAST)) return ProbaData.SKALN_SIGMA_RAST; else return VOID_VALUE_SHOW;

            case colNATURAL_PRESSURE: if (TVoidValueWork::HasValue (ProbaData.NATURAL_PRESSURE)) return ProbaData.NATURAL_PRESSURE; else return VOID_VALUE_SHOW;


            case colPRS3_FCE_FI   : return ((ProcessData.HasValue_PRS3_FCE_FI    ()) ? ProcessData.Get_PRS3_FCE_FI    (): QVariant());
            case colPRS3_FCE_C    : return ((ProcessData.HasValue_PRS3_FCE_C     ()) ? ProcessData.Get_PRS3_FCE_C     (): QVariant());
            case colPRS3_FCE_E    : return ((ProcessData.HasValue_PRS3_FCE_E_E50 ()) ? ProcessData.Get_PRS3_FCE_E_E50 (): QVariant());
            case colPRS3_FC_FI    : return ((ProcessData.HasValue_PRS3_FC_FI     ()) ? ProcessData.Get_PRS3_FC_FI     (): QVariant());
            case colPRS3_FC_C     : return ((ProcessData.HasValue_PRS3_FC_C      ()) ? ProcessData.Get_PRS3_FC_C      (): QVariant());
            case colPRS3_FC_E     : return ((ProcessData.HasValue_PRS3_FC_E_E50  ()) ? ProcessData.Get_PRS3_FC_E_E50  (): QVariant());
            case colPRS3_E_FI     : return ((ProcessData.HasValue_PRS3_E_FI      ()) ? ProcessData.Get_PRS3_E_FI      (): QVariant());
            case colPRS3_E_C      : return ((ProcessData.HasValue_PRS3_E_C       ()) ? ProcessData.Get_PRS3_E_C       (): QVariant());
            case colPRS3_E_E      : return ((ProcessData.HasValue_PRS3_E_E_E50   ()) ? ProcessData.Get_PRS3_E_E_E50   (): QVariant());
            case colPRS3_CU_Old   : return ((ProcessData.HasValue_PRS3_CU_Old    ()) ? ProcessData.Get_PRS3_Cu_Old    (): QVariant());

            case colPRS3_FI       : return ((ProcessData.HasValue_PRS3_FI        ()) ? ProcessData.Get_PRS3_FI        (): QVariant());
            case colPRS3_C        : return ((ProcessData.HasValue_PRS3_C         ()) ? ProcessData.Get_PRS3_C         (): QVariant());
            case colPRS3_E        : return ((ProcessData.HasValue_PRS3_E_TANGENT ()) ? ProcessData.Get_PRS3_E_TANGENT (): QVariant());
            case colPRS3_E50      : return ((ProcessData.HasValue_PRS3_E50       ()) ? ProcessData.Get_PRS3_E50       (): QVariant());
            case colPRS3_EUR      : return ((ProcessData.HasValue_PRS3_E_UR      ()) ? ProcessData.Get_PRS3_E_UR      (): QVariant());
            case colPRS3_CU       : return ((ProcessData.HasValue_PRS3_CU        ()) ? ProcessData.Get_PRS3_CU        (): QVariant());
            case colPRS3_PUASSON  : return ((ProcessData.HasValue_PRS3_PUASSON   ()) ? ProcessData.Get_PRS3_PUASSON   (): QVariant());
            case colPRS3_DILATAN  : return ((ProcessData.HasValue_PRS3_DILATAN   ()) ? ProcessData.Get_PRS3_DILATAN   (): QVariant());

            case colPRS3_COMBINED_FI       : return ((ProcessData.HasValue_COMBINED_PRS3_FI        ()) ? ProcessData.Get_COMBINED_PRS3_FI        (): QVariant());
            case colPRS3_COMBINED_C        : return ((ProcessData.HasValue_COMBINED_PRS3_C         ()) ? ProcessData.Get_COMBINED_PRS3_C         (): QVariant());
            case colPRS3_COMBINED_E        : return ((ProcessData.HasValue_COMBINED_PRS3_E_TANGENT ()) ? ProcessData.Get_COMBINED_PRS3_E_TANGENT (): QVariant());
            case colPRS3_COMBINED_E50      : return ((ProcessData.HasValue_COMBINED_PRS3_E50       ()) ? ProcessData.Get_COMBINED_PRS3_E50       (): QVariant());
            case colPRS3_COMBINED_EUR      : return ((ProcessData.HasValue_COMBINED_PRS3_E_UR      ()) ? ProcessData.Get_COMBINED_PRS3_E_UR      (): QVariant());
            case colPRS3_COMBINED_CU       : return ((ProcessData.HasValue_COMBINED_PRS3_CU        ()) ? ProcessData.Get_COMBINED_PRS3_CU        (): QVariant());
            case colPRS3_COMBINED_PUASSON  : return ((ProcessData.HasValue_COMBINED_PRS3_PUASSON   ()) ? ProcessData.Get_COMBINED_PRS3_PUASSON   (): QVariant());
            case colPRS3_COMBINED_DILATAN  : return ((ProcessData.HasValue_COMBINED_PRS3_DILATAN   ()) ? ProcessData.Get_COMBINED_PRS3_DILATAN   (): QVariant());

            case colCMPRS_EOED    : return ((ProcessData.HasValue_CMPRS_EOED     ()) ? ProcessData.Get_CMPRS_EOED     (): QVariant());
            case colCMPRS_EK      : return ((ProcessData.HasValue_CMPRS_EK       ()) ? ProcessData.Get_CMPRS_EK       (): QVariant());
            case colCMPRS_M0      : return ((ProcessData.HasValue_CMPRS_M0       ()) ? ProcessData.Get_CMPRS_M0       (): QVariant());
            case colCMPRS_PREF    : return ((ProcessData.HasValue_CMPRS_PREF     ()) ? ProcessData.Get_CMPRS_PREF     (): QVariant());
            case colCMPRS_EOEDREF : return ((ProcessData.HasValue_CMPRS_EOEDREF  ()) ? ProcessData.Get_CMPRS_EOEDREF  (): QVariant());
            case colCMPRS_M       : return ((ProcessData.HasValue_CMPRS_M        ()) ? ProcessData.Get_CMPRS_M        (): QVariant());
//          case colCMPRS_EOEDK   : return ((ProcessData.HasValue_CMPRS_EOEDK    ()) ? ProcessData.Get_CMPRS_EOEDK    (): QVariant());
//          case colCMPRS_EUR     : return ((ProcessData.HasValue_CMPRS_EUR      ()) ? ProcessData.Get_CMPRS_EUR      (): QVariant());
//          case colCMPRS_KA      : return ((ProcessData.HasValue_CMPRS_KA       ()) ? ProcessData.Get_CMPRS_KA       (): QVariant());
            case colCMPRS_EOEDK   : return ((ProcessData.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EOEDK)) ? ProcessData.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EOEDK) : QVariant());
            case colCMPRS_EUR     : return ((ProcessData.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EUR  )) ? ProcessData.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EUR  ) : QVariant());
            case colCMPRS_KA      : return ((ProcessData.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_KA   )) ? ProcessData.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_KA   ) : QVariant());


            case colSHEAR_FI      : return ((ProcessData.HasValue_SHEAR_FI       ()) ? ProcessData.Get_SHEAR_FI       (): QVariant());
            case colSHEAR_C       : return ((ProcessData.HasValue_SHEAR_C        ()) ? ProcessData.Get_SHEAR_C        (): QVariant());

            case colFROZENCMPRS_EF      : return ((ProcessData.HasValue_FROZENCMPRS_EF       ()) ? ProcessData.Get_FROZENCMPRS_EF       (): QVariant());
            case colFROZENCMPRS_MF      : return ((ProcessData.HasValue_FROZENCMPRS_MF       ()) ? ProcessData.Get_FROZENCMPRS_MF       (): QVariant());
//          case colFROZENCMPRS_KPORIST : return ((ProcessData.HasValue_FROZENCMPRS_KPORIST  ()) ? ProcessData.Get_FROZENCMPRS_KPORIST  (): QVariant());
            case colFROZENCMPRS_MTH     : return ((ProcessData.HasValue_FROZENCMPRS_MTH      ()) ? ProcessData.Get_FROZENCMPRS_MTH      (): QVariant());
            case colFROZENCMPRS_ATH     : return ((ProcessData.HasValue_FROZENCMPRS_ATH      ()) ? ProcessData.Get_FROZENCMPRS_ATH      (): QVariant());

            case colSLUMP_EPSYLON_SL: return ((ProcessData.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed)) ? ProcessData.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed): QVariant());
            case colSLUMP_P_SL      : return ((ProcessData.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_Psl_kPa       )) ? ProcessData.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_Psl_kPa       ): QVariant());
            case colSLUMP_W_SL      : return ((ProcessData.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_Wsl_d_ed      )) ? ProcessData.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_Wsl_d_ed      ): QVariant());


            default : return QVariant ();
        }
    }
    else
    {
        return QVariant ();
    }
}
/*------------------------------------------------------------------*/
/* GetObrazecDataValueByIdxAndColumn                                */
/*------------------------------------------------------------------*/
QVariant TProbaDataModel :: GetObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column) const
{
    if (ObrazecIdx <  0              ) return QVariant ();
    if (ObrazecIdx >= Obrazcy.count()) return QVariant ();
    if (Obrazcy.count() < 1          ) return QVariant ();

    TDBTableRecordObrazec obrazec = Obrazcy[ObrazecIdx];

    int first_params_column = 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - пояснение
    {
        return obrazec.DESCRIPTION;
    }
    else if (Column == 1) // 1-й столбец: 2 - номер образца
    {
        return obrazec.OBRAZEC_NO;
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        return obrazec.PROBA_DATA.GRUNT_NAME;
    }
    else if (Column == 3) // 3-й столбец: 4 - высота образца
    {
        return obrazec.BEGIN_SIZE_H    * 1000.0; // размер образца отображается в мм
    }
    else if (Column == 4) // 4-й столбец: 5 - диаметр образца
    {
        return obrazec.BEGIN_SIZE_DIAM * 1000.0; // размер образца отображается в мм
    }
    else if (Column == 5) // 5-й столбец: 6 - дополнительный параметр на будущее (вес, сигма3 и т.д.)
    {
        return QString ("");
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        return QString ("");
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

/* удалено 11.12.2019 г.
        // !!!ATT!!! Внимание! В текущей временной версии данные, касающиеся
        //           одноплоскостного среза хранится в тех же таблицах БД, что и
        //           расчёт Fi и C для экспериментов трёхосного сжатия.
        //           Признаком того, что образец относится именно к срезу,
        //           является число 2, записанное в поле EXPERIMENT_TYPE
        bool is_shear_experiment = false;
        if ( //((param_idx == colPRS3_FC_FI) || (param_idx == colPRS3_FC_C) || (param_idx == colPRS3_FC_E)) &&
             (obrazec.EXPERIMENT_TYPE == 2))
        {
            is_shear_experiment = true;
        }
*/

        switch (param_idx)
        {
/*
            case colGRAN_P10    : return obrazec.GRAN_P10     ; ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return obrazec.GRAN_10_5    ; ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return obrazec.GRAN_5_2     ; ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return obrazec.GRAN_2_1     ; ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return obrazec.GRAN_1_05    ; ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return obrazec.GRAN_05_025  ; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return obrazec.GRAN_025_01  ; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return obrazec.GRAN_01_005  ; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return obrazec.GRAN_005_001 ; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return obrazec.GRAN_001_0005; ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return obrazec.GRAN_m0005   ; ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return obrazec.RO_S; ///< Плотность частиц грунта, г/см3
            case colRO          : return obrazec.RO  ; ///< Плотность грунта, г/см3
            case colRO_D        : return obrazec.RO_D; ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return obrazec.PORIST_N; ///< Пористость (%)
            case colPORIST_E    : return obrazec.PORIST_E; ///< Коэф. пористости
            case colWLAZHN_W    : return obrazec.WLAZHN_W; ///< Влажность, %
            case colWLAZHN_G    : return obrazec.WLAZHN_G; ///< Степень влажности

            case colPLAST_GR_TEK: return obrazec.PLAST_GR_TEK; ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return obrazec.PLAST_GR_RAS; ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return obrazec.PLAST_IP    ; ///< число пластичности Ip
            case colPLAST_IL    : return obrazec.PLAST_IL    ; ///< показатель текучести IL

            case colORG_CONT    : return obrazec.ORG_CONT    ; ///< содержание органического вещества
            case colSTRAT_IDX   : return obrazec.STRAT_IDX   ; ///< стратиграфический индекс
            case colIGE_NO      : return obrazec.IGE_NO      ; ///< номер ИГЭ
            case colGRWATER_DEEP: return obrazec.GRWATER_DEEP; ///< глубина грунтовых вод
            case colBUILD_PRESS : return obrazec.BUILD_PRESS ; ///< давление от здания
            case colCOTL_DEEP   : return obrazec.COTL_DEEP   ; ///< глубина котлована
*/

            case colGRAN_P10    : if (TVoidValueWork::HasValue (obrazec.GRAN_P10     )) return obrazec.GRAN_P10     ; else return VOID_VALUE_SHOW;
            case colGRAN_10_5   : if (TVoidValueWork::HasValue (obrazec.GRAN_10_5    )) return obrazec.GRAN_10_5    ; else return VOID_VALUE_SHOW;
            case colGRAN_5_2    : if (TVoidValueWork::HasValue (obrazec.GRAN_5_2     )) return obrazec.GRAN_5_2     ; else return VOID_VALUE_SHOW;
            case colGRAN_2_1    : if (TVoidValueWork::HasValue (obrazec.GRAN_2_1     )) return obrazec.GRAN_2_1     ; else return VOID_VALUE_SHOW;
            case colGRAN_1_05   : if (TVoidValueWork::HasValue (obrazec.GRAN_1_05    )) return obrazec.GRAN_1_05    ; else return VOID_VALUE_SHOW;
            case colGRAN_05_025 : if (TVoidValueWork::HasValue (obrazec.GRAN_05_025  )) return obrazec.GRAN_05_025  ; else return VOID_VALUE_SHOW;
            case colGRAN_025_01 : if (TVoidValueWork::HasValue (obrazec.GRAN_025_01  )) return obrazec.GRAN_025_01  ; else return VOID_VALUE_SHOW;
            case colGRAN_01_005 : if (TVoidValueWork::HasValue (obrazec.GRAN_01_005  )) return obrazec.GRAN_01_005  ; else return VOID_VALUE_SHOW;
            case colGRAN_005_001: if (TVoidValueWork::HasValue (obrazec.GRAN_005_001 )) return obrazec.GRAN_005_001 ; else return VOID_VALUE_SHOW;
            case colGRAN_001_000: if (TVoidValueWork::HasValue (obrazec.GRAN_001_0005)) return obrazec.GRAN_001_0005; else return VOID_VALUE_SHOW;
            case colGRAN_m0005  : if (TVoidValueWork::HasValue (obrazec.GRAN_m0005   )) return obrazec.GRAN_m0005   ; else return VOID_VALUE_SHOW;

            case colRO_S        : if (TVoidValueWork::HasValue (obrazec.RO_S         )) return obrazec.RO_S         ; else return VOID_VALUE_SHOW;
            case colRO          : if (TVoidValueWork::HasValue (obrazec.RO           )) return obrazec.RO           ; else return VOID_VALUE_SHOW;
            case colRO_D        : if (TVoidValueWork::HasValue (obrazec.RO_D         )) return obrazec.RO_D         ; else return VOID_VALUE_SHOW;

            case colPORIST_N    : if (TVoidValueWork::HasValue (obrazec.PORIST_N     )) return obrazec.PORIST_N     ; else return VOID_VALUE_SHOW;
            case colPORIST_E    : if (TVoidValueWork::HasValue (obrazec.PORIST_E     )) return obrazec.PORIST_E     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_W    : if (TVoidValueWork::HasValue (obrazec.WLAZHN_W     )) return obrazec.WLAZHN_W     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_G    : if (TVoidValueWork::HasValue (obrazec.WLAZHN_G     )) return obrazec.WLAZHN_G     ; else return VOID_VALUE_SHOW;

            case colPLAST_GR_TEK: if (TVoidValueWork::HasValue (obrazec.PLAST_GR_TEK )) return obrazec.PLAST_GR_TEK ; else return VOID_VALUE_SHOW;
            case colPLAST_GR_RAS: if (TVoidValueWork::HasValue (obrazec.PLAST_GR_RAS )) return obrazec.PLAST_GR_RAS ; else return VOID_VALUE_SHOW;
            case colPLAST_IP    : if (TVoidValueWork::HasValue (obrazec.PLAST_IP     )) return obrazec.PLAST_IP     ; else return VOID_VALUE_SHOW;
            case colPLAST_IL    : if (TVoidValueWork::HasValue (obrazec.PLAST_IL     )) return obrazec.PLAST_IL     ; else return VOID_VALUE_SHOW;

            case colORG_CONT    : if (TVoidValueWork::HasValue (obrazec.ORG_CONT     )) return obrazec.ORG_CONT     ; else return VOID_VALUE_SHOW;
            case colSTRAT_IDX   : if (TVoidValueWork::HasValue (obrazec.STRAT_IDX    )) return obrazec.STRAT_IDX    ; else return VOID_VALUE_SHOW;
            case colIGE_NO      : if (TVoidValueWork::HasValue (obrazec.IGE_NO       )) return obrazec.IGE_NO       ; else return VOID_VALUE_SHOW;
            case colGRWATER_DEEP: if (TVoidValueWork::HasValue (obrazec.GRWATER_DEEP )) return obrazec.GRWATER_DEEP ; else return VOID_VALUE_SHOW;
            case colBUILD_PRESS : if (TVoidValueWork::HasValue (obrazec.BUILD_PRESS  )) return obrazec.BUILD_PRESS  ; else return VOID_VALUE_SHOW;
            case colCOTL_DEEP   : if (TVoidValueWork::HasValue (obrazec.COTL_DEEP    )) return obrazec.COTL_DEEP    ; else return VOID_VALUE_SHOW;

            case colSKALN_SIGMA_SZH : if (TVoidValueWork::HasValue (obrazec.SKALN_SIGMA_SZH )) return obrazec.SKALN_SIGMA_SZH ; else return VOID_VALUE_SHOW;
            case colSKALN_SIGMA_RAST: if (TVoidValueWork::HasValue (obrazec.SKALN_SIGMA_RAST)) return obrazec.SKALN_SIGMA_RAST; else return VOID_VALUE_SHOW;

            case colNATURAL_PRESSURE: if (TVoidValueWork::HasValue (obrazec.NATURAL_PRESSURE)) return obrazec.NATURAL_PRESSURE; else return VOID_VALUE_SHOW;


            case colPRS3_FCE_FI :
            case colPRS3_FCE_C  :
            case colPRS3_FCE_E  :

            case colPRS3_FC_FI  :
            case colPRS3_FC_C   :
            case colPRS3_FC_E   :

            case colPRS3_E_FI   :
            case colPRS3_E_C    :
            case colPRS3_E_E    :

            case colPRS3_CU_Old :

            case colPRS3_C      :
            case colPRS3_FI     :
            case colPRS3_E      :
            case colPRS3_E50    :
            case colPRS3_EUR    :
            case colPRS3_CU     :
            case colPRS3_PUASSON:
            case colPRS3_DILATAN:

            case colPRS3_COMBINED_C      :
            case colPRS3_COMBINED_FI     :
            case colPRS3_COMBINED_E      :
            case colPRS3_COMBINED_E50    :
            case colPRS3_COMBINED_EUR    :
            case colPRS3_COMBINED_CU     :
            case colPRS3_COMBINED_PUASSON:
            case colPRS3_COMBINED_DILATAN:
                                  return ((obrazec.PRS3_IS_EXPERIMENT_DATA()) ? QString("Ϭ3 = ") + QString::number (obrazec.pEXPERIMENT_DATA_PRS3->SIGMA3): QVariant());

            case colSHEAR_FI    :
            case colSHEAR_C     :
//                                return ((obrazec.SHEAR_IS_EXPERIMENT_DATA) ? QString("верт. Ϭ = ") + QString::number (obrazec.SHEAR_SIGMA): QVariant());
                                  return ((obrazec.SHEAR_IS_EXPERIMENT_DATA()) ? QString("верт. Ϭ = ") + QString::number (obrazec.pEXPERIMENT_DATA_SHEAR->SIGMA): QVariant());

            default : return QVariant ();
        }
    }
    else
    {
        return QVariant ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool TProbaDataModel :: SetProbaDataValueByColumn (int Column, QVariant Value)
{
    bool result = false;

    int first_params_column = 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - краткое название пробы
    {
        ProbaData.PROBA_NAME = Value.toString ();
        result = true;
    }
    else if (Column == 1) // 1-й столбец: 2 - глубина
    {
        ProbaData.DEEP = Value.toDouble ();
        result = true;
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        ProbaData.GRUNT_NAME = Value.toString ();
        result = true;
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        result = false;
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        double cur_val, void_val;
        cur_val = Value.toDouble ();
        TVoidValueWork::SetNoValue (void_val);

        switch (param_idx)
        {
            case colGRAN_P10    : ProbaData.GRAN_P10      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : ProbaData.GRAN_10_5     = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : ProbaData.GRAN_5_2      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : ProbaData.GRAN_2_1      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : ProbaData.GRAN_1_05     = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : ProbaData.GRAN_05_025   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : ProbaData.GRAN_025_01   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : ProbaData.GRAN_01_005   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: ProbaData.GRAN_005_001  = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: ProbaData.GRAN_001_0005 = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : ProbaData.GRAN_m0005    = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : ProbaData.RO_S          = Value.toDouble (); result = true; break; ///< Плотность частиц грунта, г/см3
            case colRO          : ProbaData.RO            = Value.toDouble (); result = true; break; ///< Плотность грунта, г/см3
            case colRO_D        : ProbaData.RO_D          = Value.toDouble (); result = true; break; ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : ProbaData.PORIST_N      = Value.toDouble (); result = true; break; ///< Пористость (%)
            case colPORIST_E    : ProbaData.PORIST_E      = Value.toDouble (); result = true; break; ///< Коэф. пористости
            case colWLAZHN_W    : ProbaData.WLAZHN_W      = Value.toDouble (); result = true; break; ///< Влажность, %
            case colWLAZHN_G    : ProbaData.WLAZHN_G      = Value.toDouble (); result = true; break; ///< Степень влажности

            case colPLAST_GR_TEK: ProbaData.PLAST_GR_TEK  = Value.toDouble (); result = true; break; ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: ProbaData.PLAST_GR_RAS  = Value.toDouble (); result = true; break; ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : ProbaData.PLAST_IP      = Value.toDouble (); result = true; break; ///< число пластичности Ip
            case colPLAST_IL    : ProbaData.PLAST_IL      = Value.toDouble (); result = true; break; ///< показатель текучести IL

            case colORG_CONT    : ProbaData.ORG_CONT      = Value.toDouble (); result = true; break; ///< содержание органического вещества
            case colSTRAT_IDX   : ProbaData.STRAT_IDX     = Value.toDouble (); result = true; break; ///< стратиграфический индекс
            case colIGE_NO      : ProbaData.IGE_NO        = Value.toDouble (); result = true; break; ///< номер ИГЭ
            case colGRWATER_DEEP: ProbaData.GRWATER_DEEP  = Value.toDouble (); result = true; break; ///< глубина грунтовых вод
            case colBUILD_PRESS : ProbaData.BUILD_PRESS   = Value.toDouble (); result = true; break; ///< давление от здания
            case colCOTL_DEEP   : ProbaData.COTL_DEEP     = Value.toDouble (); result = true; break; ///< глубина котлована

            case colSKALN_SIGMA_SZH : ProbaData.SKALN_SIGMA_SZH  = Value.toDouble (); result = true; break; ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: ProbaData.SKALN_SIGMA_RAST = Value.toDouble (); result = true; break; ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: ProbaData.NATURAL_PRESSURE = Value.toDouble (); result = true; break; ///< Давление от собственного веса грунта (бытовое давление) (кПа)


            default : result = false;
        }
    }
    else
    {
        result = false;
    }

    return result;
}
/*------------------------------------------------------------------*/
/* SetObrazecdataValueByIdxAndColumn                                */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: SetObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column, QVariant Value)
{
    if (ObrazecIdx <  0              ) return false;
    if (ObrazecIdx >= Obrazcy.count()) return false;
    if (Obrazcy.count() < 1          ) return false;

    int first_params_column = 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - пояснение
    {
        Obrazcy[ObrazecIdx].DESCRIPTION = Value.toString ();
        return true;
    }
    else if (Column == 1) // 1-й столбец: 2 - номер образца
    {
        Obrazcy[ObrazecIdx].OBRAZEC_NO = Value.toInt ();
        return true;
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        Obrazcy[ObrazecIdx].PROBA_DATA.GRUNT_NAME = Value.toString ();
        return true;
    }
    else if (Column == 3) // 3-й столбец: 4 - высота образца
    {
        Obrazcy[ObrazecIdx].BEGIN_SIZE_H = Value.toDouble () / 1000.0; // размер образца отображается в мм
        return true;
    }
    else if (Column == 4) // 4-й столбец: 5 - диаметр образца
    {
        Obrazcy[ObrazecIdx].BEGIN_SIZE_DIAM = Value.toDouble () / 1000.0; // размер образца отображается в мм
        return true;
    }
    else if (Column == 5) // 5-й столбец: 6 - дополнительный параметр на будущее (вес, сигма3 и т.д.)
    {
        return false;
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        return false;
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        switch (param_idx)
        {
            case colGRAN_P10    : Obrazcy[ObrazecIdx].GRAN_P10      = Value.toDouble (); return true; ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : Obrazcy[ObrazecIdx].GRAN_10_5     = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : Obrazcy[ObrazecIdx].GRAN_5_2      = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : Obrazcy[ObrazecIdx].GRAN_2_1      = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : Obrazcy[ObrazecIdx].GRAN_1_05     = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : Obrazcy[ObrazecIdx].GRAN_05_025   = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : Obrazcy[ObrazecIdx].GRAN_025_01   = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : Obrazcy[ObrazecIdx].GRAN_01_005   = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: Obrazcy[ObrazecIdx].GRAN_005_001  = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: Obrazcy[ObrazecIdx].GRAN_001_0005 = Value.toDouble (); return true; ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : Obrazcy[ObrazecIdx].GRAN_m0005    = Value.toDouble (); return true; ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : Obrazcy[ObrazecIdx].RO_S = Value.toDouble (); return true; ///< Плотность частиц грунта, г/см3
            case colRO          : Obrazcy[ObrazecIdx].RO   = Value.toDouble (); return true; ///< Плотность грунта, г/см3
            case colRO_D        : Obrazcy[ObrazecIdx].RO_D = Value.toDouble (); return true; ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : Obrazcy[ObrazecIdx].PORIST_N = Value.toDouble (); return true; ///< Пористость (%)
            case colPORIST_E    : Obrazcy[ObrazecIdx].PORIST_E = Value.toDouble (); return true; ///< Коэф. пористости
            case colWLAZHN_W    : Obrazcy[ObrazecIdx].WLAZHN_W = Value.toDouble (); return true; ///< Влажность, %
            case colWLAZHN_G    : Obrazcy[ObrazecIdx].WLAZHN_G = Value.toDouble (); return true; ///< Степень влажности

            case colPLAST_GR_TEK: Obrazcy[ObrazecIdx].PLAST_GR_TEK = Value.toDouble (); return true; ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: Obrazcy[ObrazecIdx].PLAST_GR_RAS = Value.toDouble (); return true; ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : Obrazcy[ObrazecIdx].PLAST_IP     = Value.toDouble (); return true; ///< число пластичности Ip
            case colPLAST_IL    : Obrazcy[ObrazecIdx].PLAST_IL     = Value.toDouble (); return true; ///< показатель текучести IL

            case colORG_CONT    : Obrazcy[ObrazecIdx].ORG_CONT     = Value.toDouble (); return true; ///< содержание органического вещества
            case colSTRAT_IDX   : Obrazcy[ObrazecIdx].STRAT_IDX    = Value.toDouble (); return true; ///< стратиграфический индекс
            case colIGE_NO      : Obrazcy[ObrazecIdx].IGE_NO       = Value.toDouble (); return true; ///< номер ИГЭ
            case colGRWATER_DEEP: Obrazcy[ObrazecIdx].GRWATER_DEEP = Value.toDouble (); return true; ///< глубина грунтовых вод
            case colBUILD_PRESS : Obrazcy[ObrazecIdx].BUILD_PRESS  = Value.toDouble (); return true; ///< давление от здания
            case colCOTL_DEEP   : Obrazcy[ObrazecIdx].COTL_DEEP    = Value.toDouble (); return true; ///< глубина котлована

            case colSKALN_SIGMA_SZH : Obrazcy[ObrazecIdx].SKALN_SIGMA_SZH  = Value.toDouble (); return true; ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: Obrazcy[ObrazecIdx].SKALN_SIGMA_RAST = Value.toDouble (); return true; ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: Obrazcy[ObrazecIdx].NATURAL_PRESSURE = Value.toDouble (); return true; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

            default : return false;
        }
    }
    else
    {
        return false;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* IsChangedProbaDataValueByColumn                                  */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: IsChangedProbaDataValueByColumn (int Column) const
{
    int first_params_column = 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - краткое название пробы
    {
        return (ProbaData.PROBA_NAME != Original_ProbaData.PROBA_NAME);
    }
    else if (Column == 1) // 1-й столбец: 2 - глубина
    {
        return (ProbaData.DEEP != Original_ProbaData.DEEP);
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        return (ProbaData.GRUNT_NAME != Original_ProbaData.GRUNT_NAME);
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        return false;
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        switch (param_idx)
        {
/*
            case colGRAN_P10    : return (ProbaData.GRAN_P10      != Original_ProbaData.GRAN_P10     ); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return (ProbaData.GRAN_10_5     != Original_ProbaData.GRAN_10_5    ); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return (ProbaData.GRAN_5_2      != Original_ProbaData.GRAN_5_2     ); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return (ProbaData.GRAN_2_1      != Original_ProbaData.GRAN_2_1     ); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return (ProbaData.GRAN_1_05     != Original_ProbaData.GRAN_1_05    ); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return (ProbaData.GRAN_05_025   != Original_ProbaData.GRAN_05_025  ); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return (ProbaData.GRAN_025_01   != Original_ProbaData.GRAN_025_01  ); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return (ProbaData.GRAN_01_005   != Original_ProbaData.GRAN_01_005  ); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return (ProbaData.GRAN_005_001  != Original_ProbaData.GRAN_005_001 ); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return (ProbaData.GRAN_001_0005 != Original_ProbaData.GRAN_001_0005); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return (ProbaData.GRAN_m0005    != Original_ProbaData.GRAN_m0005   ); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return (ProbaData.RO_S != Original_ProbaData.RO_S); ///< Плотность частиц грунта, г/см3
            case colRO          : return (ProbaData.RO   != Original_ProbaData.RO  ); ///< Плотность грунта, г/см3
            case colRO_D        : return (ProbaData.RO_D != Original_ProbaData.RO_D); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return (ProbaData.PORIST_N != Original_ProbaData.PORIST_N); ///< Пористость (%)
            case colPORIST_E    : return (ProbaData.PORIST_E != Original_ProbaData.PORIST_E); ///< Коэф. пористости
            case colWLAZHN_W    : return (ProbaData.WLAZHN_W != Original_ProbaData.WLAZHN_W); ///< Влажность, %
            case colWLAZHN_G    : return (ProbaData.WLAZHN_G != Original_ProbaData.WLAZHN_G); ///< Степень влажности

            case colPLAST_GR_TEK: return (ProbaData.PLAST_GR_TEK != Original_ProbaData.PLAST_GR_TEK); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return (ProbaData.PLAST_GR_RAS != Original_ProbaData.PLAST_GR_RAS); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return (ProbaData.PLAST_IP     != Original_ProbaData.PLAST_IP    ); ///< число пластичности Ip
            case colPLAST_IL    : return (ProbaData.PLAST_IL     != Original_ProbaData.PLAST_IL    ); ///< показатель текучести IL

            case colORG_CONT    : return (ProbaData.ORG_CONT     != Original_ProbaData.ORG_CONT    ); ///< содержание органического вещества
            case colSTRAT_IDX   : return (ProbaData.STRAT_IDX    != Original_ProbaData.STRAT_IDX   ); ///< стратиграфический индекс
            case colIGE_NO      : return (ProbaData.IGE_NO       != Original_ProbaData.IGE_NO      ); ///< номер ИГЭ
            case colGRWATER_DEEP: return (ProbaData.GRWATER_DEEP != Original_ProbaData.GRWATER_DEEP); ///< глубина грунтовых вод
            case colBUILD_PRESS : return (ProbaData.BUILD_PRESS  != Original_ProbaData.BUILD_PRESS ); ///< давление от здания
            case colCOTL_DEEP   : return (ProbaData.COTL_DEEP    != Original_ProbaData.COTL_DEEP   ); ///< глубина котлована
*/
            case colGRAN_P10    : return ((TVoidValueWork::HasValue (ProbaData.GRAN_P10     )) && (ProbaData.GRAN_P10      != Original_ProbaData.GRAN_P10     )); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return ((TVoidValueWork::HasValue (ProbaData.GRAN_10_5    )) && (ProbaData.GRAN_10_5     != Original_ProbaData.GRAN_10_5    )); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return ((TVoidValueWork::HasValue (ProbaData.GRAN_5_2     )) && (ProbaData.GRAN_5_2      != Original_ProbaData.GRAN_5_2     )); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return ((TVoidValueWork::HasValue (ProbaData.GRAN_2_1     )) && (ProbaData.GRAN_2_1      != Original_ProbaData.GRAN_2_1     )); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return ((TVoidValueWork::HasValue (ProbaData.GRAN_1_05    )) && (ProbaData.GRAN_1_05     != Original_ProbaData.GRAN_1_05    )); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return ((TVoidValueWork::HasValue (ProbaData.GRAN_05_025  )) && (ProbaData.GRAN_05_025   != Original_ProbaData.GRAN_05_025  )); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return ((TVoidValueWork::HasValue (ProbaData.GRAN_025_01  )) && (ProbaData.GRAN_025_01   != Original_ProbaData.GRAN_025_01  )); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return ((TVoidValueWork::HasValue (ProbaData.GRAN_01_005  )) && (ProbaData.GRAN_01_005   != Original_ProbaData.GRAN_01_005  )); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return ((TVoidValueWork::HasValue (ProbaData.GRAN_005_001 )) && (ProbaData.GRAN_005_001  != Original_ProbaData.GRAN_005_001 )); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return ((TVoidValueWork::HasValue (ProbaData.GRAN_001_0005)) && (ProbaData.GRAN_001_0005 != Original_ProbaData.GRAN_001_0005)); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return ((TVoidValueWork::HasValue (ProbaData.GRAN_m0005   )) && (ProbaData.GRAN_m0005    != Original_ProbaData.GRAN_m0005   )); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return ((TVoidValueWork::HasValue (ProbaData.RO_S         )) && (ProbaData.RO_S          != Original_ProbaData.RO_S         )); ///< Плотность частиц грунта, г/см3
            case colRO          : return ((TVoidValueWork::HasValue (ProbaData.RO           )) && (ProbaData.RO            != Original_ProbaData.RO           )); ///< Плотность грунта, г/см3
            case colRO_D        : return ((TVoidValueWork::HasValue (ProbaData.RO_D         )) && (ProbaData.RO_D          != Original_ProbaData.RO_D         )); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return ((TVoidValueWork::HasValue (ProbaData.PORIST_N     )) && (ProbaData.PORIST_N      != Original_ProbaData.PORIST_N     )); ///< Пористость (%)
            case colPORIST_E    : return ((TVoidValueWork::HasValue (ProbaData.PORIST_E     )) && (ProbaData.PORIST_E      != Original_ProbaData.PORIST_E     )); ///< Коэф. пористости
            case colWLAZHN_W    : return ((TVoidValueWork::HasValue (ProbaData.WLAZHN_W     )) && (ProbaData.WLAZHN_W      != Original_ProbaData.WLAZHN_W     )); ///< Влажность, %
            case colWLAZHN_G    : return ((TVoidValueWork::HasValue (ProbaData.WLAZHN_G     )) && (ProbaData.WLAZHN_G      != Original_ProbaData.WLAZHN_G     )); ///< Степень влажности

            case colPLAST_GR_TEK: return ((TVoidValueWork::HasValue (ProbaData.PLAST_GR_TEK )) && (ProbaData.PLAST_GR_TEK  != Original_ProbaData.PLAST_GR_TEK )); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return ((TVoidValueWork::HasValue (ProbaData.PLAST_GR_RAS )) && (ProbaData.PLAST_GR_RAS  != Original_ProbaData.PLAST_GR_RAS )); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return ((TVoidValueWork::HasValue (ProbaData.PLAST_IP     )) && (ProbaData.PLAST_IP      != Original_ProbaData.PLAST_IP     )); ///< число пластичности Ip
            case colPLAST_IL    : return ((TVoidValueWork::HasValue (ProbaData.PLAST_IL     )) && (ProbaData.PLAST_IL      != Original_ProbaData.PLAST_IL     )); ///< показатель текучести IL

            case colORG_CONT    : return ((TVoidValueWork::HasValue (ProbaData.ORG_CONT     )) && (ProbaData.ORG_CONT      != Original_ProbaData.ORG_CONT     )); ///< содержание органического вещества
            case colSTRAT_IDX   : return ((TVoidValueWork::HasValue (ProbaData.STRAT_IDX    )) && (ProbaData.STRAT_IDX     != Original_ProbaData.STRAT_IDX    )); ///< стратиграфический индекс
            case colIGE_NO      : return ((TVoidValueWork::HasValue (ProbaData.IGE_NO       )) && (ProbaData.IGE_NO        != Original_ProbaData.IGE_NO       )); ///< номер ИГЭ
            case colGRWATER_DEEP: return ((TVoidValueWork::HasValue (ProbaData.GRWATER_DEEP )) && (ProbaData.GRWATER_DEEP  != Original_ProbaData.GRWATER_DEEP )); ///< глубина грунтовых вод
            case colBUILD_PRESS : return ((TVoidValueWork::HasValue (ProbaData.BUILD_PRESS  )) && (ProbaData.BUILD_PRESS   != Original_ProbaData.BUILD_PRESS  )); ///< давление от здания
            case colCOTL_DEEP   : return ((TVoidValueWork::HasValue (ProbaData.COTL_DEEP    )) && (ProbaData.COTL_DEEP     != Original_ProbaData.COTL_DEEP    )); ///< глубина котлована

            case colSKALN_SIGMA_SZH : return ((TVoidValueWork::HasValue (ProbaData.SKALN_SIGMA_SZH )) && (ProbaData.SKALN_SIGMA_SZH  != Original_ProbaData.SKALN_SIGMA_SZH )); ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: return ((TVoidValueWork::HasValue (ProbaData.SKALN_SIGMA_RAST)) && (ProbaData.SKALN_SIGMA_RAST != Original_ProbaData.SKALN_SIGMA_RAST)); ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: return ((TVoidValueWork::HasValue (ProbaData.NATURAL_PRESSURE)) && (ProbaData.NATURAL_PRESSURE != Original_ProbaData.NATURAL_PRESSURE)); ///< Давление от собственного веса грунта (бытовое давление) (кПа)

            default : return false;
        }
    }
    else
    {
        return false;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* IsChangedObrazecDataValueByIdxAndColumn                          */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: IsChangedObrazecDataValueByIdxAndColumn (int ObrazecIdx, int Column) const
{
    if (ObrazecIdx <  0                       ) return false;
    if (ObrazecIdx >= Obrazcy.count()         ) return false;
    if (ObrazecIdx >= Original_Obrazcy.count()) return false;
    if (Obrazcy.count() < 1                   ) return false;

    int first_params_column = 6; // 0-5 - столбцы используются для общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - пояснение
    {
        return (Obrazcy[ObrazecIdx].DESCRIPTION != Original_Obrazcy[ObrazecIdx].DESCRIPTION);
    }
    else if (Column == 1) // 1-й столбец: 2 - номер образца
    {
        return (Obrazcy[ObrazecIdx].OBRAZEC_NO != Original_Obrazcy[ObrazecIdx].OBRAZEC_NO);
    }
    else if (Column == 2) // 2-й столбец: 3 - название типа грунта
    {
        return (Obrazcy[ObrazecIdx].PROBA_DATA.GRUNT_NAME != Original_Obrazcy[ObrazecIdx].PROBA_DATA.GRUNT_NAME);
    }
    else if (Column == 3) // 3-й столбец: 4 - высота образца
    {
        return (Obrazcy[ObrazecIdx].BEGIN_SIZE_H != Original_Obrazcy[ObrazecIdx].BEGIN_SIZE_H);
    }
    else if (Column == 4) // 4-й столбец: 5 - диаметр образца
    {
        return (Obrazcy[ObrazecIdx].BEGIN_SIZE_DIAM != Original_Obrazcy[ObrazecIdx].BEGIN_SIZE_DIAM);
    }
    else if (Column == 5) // 5-й столбец: 6 - дополнительный параметр на будущее (вес, сигма3 и т.д.)
    {
        return false;
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        return false;
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        switch (param_idx)
        {
/*
            case colGRAN_P10    : return (Obrazcy[ObrazecIdx].GRAN_P10      != Original_Obrazcy[ObrazecIdx].GRAN_P10     ); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return (Obrazcy[ObrazecIdx].GRAN_10_5     != Original_Obrazcy[ObrazecIdx].GRAN_10_5    ); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return (Obrazcy[ObrazecIdx].GRAN_5_2      != Original_Obrazcy[ObrazecIdx].GRAN_5_2     ); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return (Obrazcy[ObrazecIdx].GRAN_2_1      != Original_Obrazcy[ObrazecIdx].GRAN_2_1     ); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return (Obrazcy[ObrazecIdx].GRAN_1_05     != Original_Obrazcy[ObrazecIdx].GRAN_1_05    ); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return (Obrazcy[ObrazecIdx].GRAN_05_025   != Original_Obrazcy[ObrazecIdx].GRAN_05_025  ); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return (Obrazcy[ObrazecIdx].GRAN_025_01   != Original_Obrazcy[ObrazecIdx].GRAN_025_01  ); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return (Obrazcy[ObrazecIdx].GRAN_01_005   != Original_Obrazcy[ObrazecIdx].GRAN_01_005  ); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return (Obrazcy[ObrazecIdx].GRAN_005_001  != Original_Obrazcy[ObrazecIdx].GRAN_005_001 ); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return (Obrazcy[ObrazecIdx].GRAN_001_0005 != Original_Obrazcy[ObrazecIdx].GRAN_001_0005); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return (Obrazcy[ObrazecIdx].GRAN_m0005    != Original_Obrazcy[ObrazecIdx].GRAN_m0005   ); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return (Obrazcy[ObrazecIdx].RO_S != Original_Obrazcy[ObrazecIdx].RO_S); ///< Плотность частиц грунта, г/см3
            case colRO          : return (Obrazcy[ObrazecIdx].RO   != Original_Obrazcy[ObrazecIdx].RO  ); ///< Плотность грунта, г/см3
            case colRO_D        : return (Obrazcy[ObrazecIdx].RO_D != Original_Obrazcy[ObrazecIdx].RO_D); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return (Obrazcy[ObrazecIdx].PORIST_N != Original_Obrazcy[ObrazecIdx].PORIST_N); ///< Пористость (%)
            case colPORIST_E    : return (Obrazcy[ObrazecIdx].PORIST_E != Original_Obrazcy[ObrazecIdx].PORIST_E); ///< Коэф. пористости
            case colWLAZHN_W    : return (Obrazcy[ObrazecIdx].WLAZHN_W != Original_Obrazcy[ObrazecIdx].WLAZHN_W); ///< Влажность, %
            case colWLAZHN_G    : return (Obrazcy[ObrazecIdx].WLAZHN_G != Original_Obrazcy[ObrazecIdx].WLAZHN_G); ///< Степень влажности

            case colPLAST_GR_TEK: return (Obrazcy[ObrazecIdx].PLAST_GR_TEK != Original_Obrazcy[ObrazecIdx].PLAST_GR_TEK); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return (Obrazcy[ObrazecIdx].PLAST_GR_RAS != Original_Obrazcy[ObrazecIdx].PLAST_GR_RAS); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return (Obrazcy[ObrazecIdx].PLAST_IP     != Original_Obrazcy[ObrazecIdx].PLAST_IP    ); ///< число пластичности Ip
            case colPLAST_IL    : return (Obrazcy[ObrazecIdx].PLAST_IL     != Original_Obrazcy[ObrazecIdx].PLAST_IL    ); ///< показатель текучести IL

            case colORG_CONT    : return (Obrazcy[ObrazecIdx].ORG_CONT     != Original_Obrazcy[ObrazecIdx].ORG_CONT    ); ///< содержание органического вещества
            case colSTRAT_IDX   : return (Obrazcy[ObrazecIdx].STRAT_IDX    != Original_Obrazcy[ObrazecIdx].STRAT_IDX   ); ///< стратиграфический индекс
            case colIGE_NO      : return (Obrazcy[ObrazecIdx].IGE_NO       != Original_Obrazcy[ObrazecIdx].IGE_NO      ); ///< номер ИГЭ
            case colGRWATER_DEEP: return (Obrazcy[ObrazecIdx].GRWATER_DEEP != Original_Obrazcy[ObrazecIdx].GRWATER_DEEP); ///< глубина грунтовых вод
            case colBUILD_PRESS : return (Obrazcy[ObrazecIdx].BUILD_PRESS  != Original_Obrazcy[ObrazecIdx].BUILD_PRESS ); ///< давление от здания
            case colCOTL_DEEP   : return (Obrazcy[ObrazecIdx].COTL_DEEP    != Original_Obrazcy[ObrazecIdx].COTL_DEEP   ); ///< глубина котлована
*/
            case colGRAN_P10    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_P10     )) && (Obrazcy[ObrazecIdx].GRAN_P10      != Original_Obrazcy[ObrazecIdx].GRAN_P10     )); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_10_5    )) && (Obrazcy[ObrazecIdx].GRAN_10_5     != Original_Obrazcy[ObrazecIdx].GRAN_10_5    )); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_5_2     )) && (Obrazcy[ObrazecIdx].GRAN_5_2      != Original_Obrazcy[ObrazecIdx].GRAN_5_2     )); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_2_1     )) && (Obrazcy[ObrazecIdx].GRAN_2_1      != Original_Obrazcy[ObrazecIdx].GRAN_2_1     )); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_1_05    )) && (Obrazcy[ObrazecIdx].GRAN_1_05     != Original_Obrazcy[ObrazecIdx].GRAN_1_05    )); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_05_025  )) && (Obrazcy[ObrazecIdx].GRAN_05_025   != Original_Obrazcy[ObrazecIdx].GRAN_05_025  )); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_025_01  )) && (Obrazcy[ObrazecIdx].GRAN_025_01   != Original_Obrazcy[ObrazecIdx].GRAN_025_01  )); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_01_005  )) && (Obrazcy[ObrazecIdx].GRAN_01_005   != Original_Obrazcy[ObrazecIdx].GRAN_01_005  )); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_005_001 )) && (Obrazcy[ObrazecIdx].GRAN_005_001  != Original_Obrazcy[ObrazecIdx].GRAN_005_001 )); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_001_0005)) && (Obrazcy[ObrazecIdx].GRAN_001_0005 != Original_Obrazcy[ObrazecIdx].GRAN_001_0005)); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRAN_m0005   )) && (Obrazcy[ObrazecIdx].GRAN_m0005    != Original_Obrazcy[ObrazecIdx].GRAN_m0005   )); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].RO_S         )) && (Obrazcy[ObrazecIdx].RO_S          != Original_Obrazcy[ObrazecIdx].RO_S         )); ///< Плотность частиц грунта, г/см3
            case colRO          : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].RO           )) && (Obrazcy[ObrazecIdx].RO            != Original_Obrazcy[ObrazecIdx].RO           )); ///< Плотность грунта, г/см3
            case colRO_D        : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].RO_D         )) && (Obrazcy[ObrazecIdx].RO_D          != Original_Obrazcy[ObrazecIdx].RO_D         )); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PORIST_N     )) && (Obrazcy[ObrazecIdx].PORIST_N      != Original_Obrazcy[ObrazecIdx].PORIST_N     )); ///< Пористость (%)
            case colPORIST_E    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PORIST_E     )) && (Obrazcy[ObrazecIdx].PORIST_E      != Original_Obrazcy[ObrazecIdx].PORIST_E     )); ///< Коэф. пористости
            case colWLAZHN_W    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].WLAZHN_W     )) && (Obrazcy[ObrazecIdx].WLAZHN_W      != Original_Obrazcy[ObrazecIdx].WLAZHN_W     )); ///< Влажность, %
            case colWLAZHN_G    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].WLAZHN_G     )) && (Obrazcy[ObrazecIdx].WLAZHN_G      != Original_Obrazcy[ObrazecIdx].WLAZHN_G     )); ///< Степень влажности

            case colPLAST_GR_TEK: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PLAST_GR_TEK )) && (Obrazcy[ObrazecIdx].PLAST_GR_TEK  != Original_Obrazcy[ObrazecIdx].PLAST_GR_TEK )); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PLAST_GR_RAS )) && (Obrazcy[ObrazecIdx].PLAST_GR_RAS  != Original_Obrazcy[ObrazecIdx].PLAST_GR_RAS )); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PLAST_IP     )) && (Obrazcy[ObrazecIdx].PLAST_IP      != Original_Obrazcy[ObrazecIdx].PLAST_IP     )); ///< число пластичности Ip
            case colPLAST_IL    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].PLAST_IL     )) && (Obrazcy[ObrazecIdx].PLAST_IL      != Original_Obrazcy[ObrazecIdx].PLAST_IL     )); ///< показатель текучести IL

            case colORG_CONT    : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].ORG_CONT     )) && (Obrazcy[ObrazecIdx].ORG_CONT      != Original_Obrazcy[ObrazecIdx].ORG_CONT     )); ///< содержание органического вещества
            case colSTRAT_IDX   : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].STRAT_IDX    )) && (Obrazcy[ObrazecIdx].STRAT_IDX     != Original_Obrazcy[ObrazecIdx].STRAT_IDX    )); ///< стратиграфический индекс
            case colIGE_NO      : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].IGE_NO       )) && (Obrazcy[ObrazecIdx].IGE_NO        != Original_Obrazcy[ObrazecIdx].IGE_NO       )); ///< номер ИГЭ
            case colGRWATER_DEEP: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].GRWATER_DEEP )) && (Obrazcy[ObrazecIdx].GRWATER_DEEP  != Original_Obrazcy[ObrazecIdx].GRWATER_DEEP )); ///< глубина грунтовых вод
            case colBUILD_PRESS : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].BUILD_PRESS  )) && (Obrazcy[ObrazecIdx].BUILD_PRESS   != Original_Obrazcy[ObrazecIdx].BUILD_PRESS  )); ///< давление от здания
            case colCOTL_DEEP   : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].COTL_DEEP    )) && (Obrazcy[ObrazecIdx].COTL_DEEP     != Original_Obrazcy[ObrazecIdx].COTL_DEEP    )); ///< глубина котлована

            case colSKALN_SIGMA_SZH : return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].SKALN_SIGMA_SZH )) && (Obrazcy[ObrazecIdx].SKALN_SIGMA_SZH  != Original_Obrazcy[ObrazecIdx].SKALN_SIGMA_SZH )); ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].SKALN_SIGMA_RAST)) && (Obrazcy[ObrazecIdx].SKALN_SIGMA_RAST != Original_Obrazcy[ObrazecIdx].SKALN_SIGMA_RAST)); ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: return ((TVoidValueWork::HasValue (Obrazcy[ObrazecIdx].NATURAL_PRESSURE)) && (Obrazcy[ObrazecIdx].NATURAL_PRESSURE != Original_Obrazcy[ObrazecIdx].NATURAL_PRESSURE)); ///< Давление от собственного веса грунта (бытовое давление) (кПа)

            default : return false;
        }
    }
    else
    {
        return false;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* IsChangedProbaDataValueByColumn                                  */
/*------------------------------------------------------------------*/
bool TProbaDataModel :: IsChangedData () const
{
/*
    if (ProbaData == Original_ProbaData)
    {
        for (int i=0; i<Obrazcy.count(); i++)
        {
            if (Obrazcy[i] != Original_Obrazcy[i]) return false;
        }
        return true;
    }
    return false;
*/
    for (int flld_idx=0; flld_idx<columnCount(); flld_idx++)
    {
        if (IsChangedProbaDataValueByColumn (flld_idx)) return true ;
    }
    for (int i=0; (i<Obrazcy.count() && i<Original_Obrazcy.count()); i++)
    {
        for (int flld_idx=0; flld_idx<columnCount(); flld_idx++)
        {
            if (IsChangedObrazecDataValueByIdxAndColumn (i, flld_idx)) return true ;
        }
    }
    return false;
}
/*------------------------------------------------------------------*/
/* CalcRowCount                                                     */
/*------------------------------------------------------------------*/
int TProbaDataModel :: CalcRowCount (const TDBTableRecordProba &argProbaData, const QVector <TDBTableRecordObrazec> &argObrazcy) const
{
    int row_count = 0;

    // если индекс пробы не задан, то число строк - 0
    if (argProbaData.ID < 0) return 0;

    // добавляем строчку с номерами столбцов
    row_count += 1;

    // добавляем строчку с данными выбранной пробы
    row_count += 1;

    // добавляем строчку с заголовком над данными образцов, относящихся к выбранной пробе
    row_count += 1;

    // добавляем строчки с данными образцов, относящихся к выбранной пробе
    row_count += argObrazcy.count ();

    // возвращаем полученное количество строк
    return row_count;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* Подготовка модели иерархического заголовка для таблицы совмещён- */
/* ных данных одной пробы и относящихся к ней образцов              */
/*------------------------------------------------------------------*/
void TProbaDataModel :: BuildIerarchialHeader (QStandardItemModel& headerModel)
{
//  QStandardItemModel *p_model;
//  p_model = new QStandardItemModel (parent);

    QStandardItem* top_item [100];
    int i, j;//, k;

    QList <QStandardItem *> l;
    QStandardItem *cell;

    QString text;

    int role_vertical = Qt::UserRole;

    // i - текущий индекс добавляемого заголовка верхнего уровню
    // j - вспомогательный индекс
    // k - текущий индекс

    // Заголовки не прокручиваемых колонок. В них не должно быть иерархии, т.е. они всегда на уровне 1.
    i = 0;
    for (j=1; j<20; j++)
    {
        bool vertical = false;
        switch (j)
        {
            case  1: text = "Монолит"            ; vertical = false; break;
            case  2: text = "Глубина (м)"        ; vertical = true ; break;
            case  3: text = "Наименование грунта"; vertical = false; break;
            case  4: text = " "                  ; vertical = false; break;
            case  5: text = " "                  ; vertical = false; break;
            case  6: text = " "                  ; vertical = false; break;
//          case  6: text = "Шурф"               ; vertical = false; break;
//          case  7: text = "Глубина"            ; vertical = true ; break;
//          case  8: text = "Наименование грунта"; vertical = false; break;
            default: continue; // если заголовок не задан, то он
                               // не добавляется (шаг цикла будет пропущен
                               // и значения k и i не будут увеличены)
        }
        i++;
        // основной текст
        top_item [i] = new QStandardItem (text);
        if (vertical) top_item [i]->setData (1, role_vertical);
/*
        // снизу под текстом номер столбца
        cell = new QStandardItem (QString::number(k));
        l.push_back (cell);
        top_item [i]->appendColumn(l);
        l.clear();
*/
    }

    // группа Грансостав
    i++;
    top_item [i] = new QStandardItem ("Грансостав (%)");

    for (j=1; j<20; j++)
    {
        bool vertical = false;
        switch (j)
        {
            case  1: text = ">10"       ; vertical = true ; break;
            case  2: text = "10-5"      ; vertical = true ; break;
            case  3: text = "5-2"       ; vertical = true ; break;
            case  4: text = "2-1"       ; vertical = true ; break;
            case  5: text = "1-0.5"     ; vertical = true ; break;
            case  6: text = "0.5-0.25"  ; vertical = true ; break;
            case  7: text = "0.25-0.1"  ; vertical = true ; break;
            case  8: text = "0.1-0.05"  ; vertical = true ; break;
            case  9: text = "0.05-0.01" ; vertical = true ; break;
//          case 10: text = "0.01-0.005"; vertical = true ; break;
//          case 11: text = "<0.005"    ; vertical = true ; break;
            case 10: text = "0.01-0.002"; vertical = true ; break;
            case 11: text = "<0.002"    ; vertical = true ; break;
            default: continue; // если заголовок не задан, то он
                               // не добавляется (шаг цикла будет пропущен
                               // и значения k и i не будут увеличены)
        }
//      i++;
        // основной текст
        cell = new QStandardItem (text);
        if (vertical) cell->setData (1, role_vertical);
        l.push_back (cell);
        top_item [i]->appendColumn(l);
        l.clear();
/*
        // снизу под текстом номер столбца
        l.push_back (new QStandardItem (QString::number(k)));
        cell->appendColumn(l);
        l.clear();
*/
    }


    // группа Плотность
    i++;
    top_item [i] = new QStandardItem ("Плотность\n(г/см3)");

    for (j=1; j<20; j++)
    {
        bool vertical = false;
        switch (j)
        {
            case  1: text = "частиц грунта Ro S"; vertical = true ; break;
            case  2: text = "грунта Ro         "; vertical = true ; break;
            case  3: text = "сухого грунта Ro D"; vertical = true ; break;
            default: continue; // если заголовок не задан, то он
                               // не добавляется (шаг цикла будет пропущен
                               // и значения k и i не будут увеличены)
        }
//      i++;
        // основной текст
        cell = new QStandardItem (text);
        if (vertical) cell->setData (1, role_vertical);
        l.push_back (cell);
        top_item [i]->appendColumn(l);
        l.clear();
/*
        // снизу под текстом номер столбца
        l.push_back (new QStandardItem (QString::number(k)));
        cell->appendColumn(l);
        l.clear();
*/
    }

    // Параметры n, e, W, G
    i++;
    top_item [i] = new QStandardItem ("n - Пористость (%)");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("e - Коэф. пористости");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("W - Влажность (%)");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("G - Степень влажности");
    top_item [i]->setData (1, role_vertical);

    // группа Пределы пластичности
    i++;
    top_item [i] = new QStandardItem ("Пределы\nпластичности (%)");

    cell = new QStandardItem ("Граница\nтекучести\n");
    cell->setData (1, role_vertical);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Граница\nраскатывания\n");
    cell->setData (1, role_vertical);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // Параметры lp, lL
    i++;
    top_item [i] = new QStandardItem ("lp - Число\nпластичности");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("lL - Показатель\nтекучести");
    top_item [i]->setData (1, role_vertical);

    // Прочие геологические параметры
    i++;
    top_item [i] = new QStandardItem ("Сод. органич.");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("Стратиграф. инд.");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("ИГЭ");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("Глуб. грунт. вод (м)");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("Давл. от здания");
    top_item [i]->setData (1, role_vertical);
    i++;
    top_item [i] = new QStandardItem ("Глуб. котлована (м)");
    top_item [i]->setData (1, role_vertical);

    // группа пределы прочности скальных грунтов
    i++;
    top_item [i] = new QStandardItem ("Пределы\nпрочности\nскальн. гр.(МПа)");

    cell = new QStandardItem ("Ϭ сж");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Ϭ р");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // Параметр Бытовое давление
    i++;
    top_item [i] = new QStandardItem ("σ'zg - Бытовое давл. (кПа)");
    top_item [i]->setData (1, role_vertical);

    // группа 3-осное сжатие fi, c, e
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n(fi, c, E)");

    cell = new QStandardItem ("c");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа 3-осное сжатие fi, c
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n(fi, c)");

    cell = new QStandardItem ("c");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа 3-осное сжатие E
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n(E)");

    cell = new QStandardItem ("c - eee");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ - eee");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа 3-осное сжатие, недренированная прочность Cu
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n(Cu)");

    cell = new QStandardItem ("Cu");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа 3-осное сжатие (общая)
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие (PRS3)\n");

    cell = new QStandardItem ("c");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E50");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E ur");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Cu");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("ν");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("ψ");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа 3-осное сжатие (комбинированная)
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n");

    cell = new QStandardItem ("c");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E50");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("E ur");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Cu");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("ν");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("ψ");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа компрессионное сжатие
    i++;
    top_item [i] = new QStandardItem ("компрессионное сжатие");

    cell = new QStandardItem ("Eoed");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Ek");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("m0");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Pref");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Eoed ref");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("m");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Eoed k");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Eur");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Ka");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа срез (сдвиг) fi, c
    i++;
    top_item [i] = new QStandardItem ("одноплоскостной срез\n(fi, c)");

    cell = new QStandardItem ("c");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("φ");
//  cell = new QStandardItem ("fi");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа компрессионное сжатие мерзл. грунтов
    i++;
    top_item [i] = new QStandardItem ("компр. сж. мерзл. грунтов");

    cell = new QStandardItem ("Ef");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("mf");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
/*
    cell = new QStandardItem ("e порист.");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
*/
    cell = new QStandardItem ("Ath");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("m");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // группа определения свойств просадочности
    i++;
    top_item [i] = new QStandardItem ("опр. свойств просадочности");

    cell = new QStandardItem ("εsl");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Psl");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Wsl");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // Устанавливаем элементы уровня 1 в модель заголовка
    for (int j=1; j<=i; j++)
    {
        headerModel.setItem (0, (j-1), top_item [j]);
    }

    return;
}
/*------------------------------------------------------------------*/

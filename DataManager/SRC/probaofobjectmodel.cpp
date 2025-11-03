#include "probaofobjectmodel.h"
#include <QFont>
#include <QColor>
#include <QStandardItem>
#include "experiment_type_names.h"

#define COLUMN_COUNT_COMMON 4   // столбец (столбцы) с обобщёнными данными
                                // 1 - краткое название скважины
                                // 2 - краткое название пробы
                                // 3 - глубина
                                // 4 - название типа грунта

#define VOID_VALUE_SHOW QString("")

/*------------------------------------------------------------------*/
/* конструктор                                                      */
/*------------------------------------------------------------------*/
TProbaOfObjectModel :: TProbaOfObjectModel (QObject *parent) : QAbstractTableModel (parent)
{
    ClearData ();
}
/*------------------------------------------------------------------*/
/* деструктор                                                       */
/*------------------------------------------------------------------*/
TProbaOfObjectModel :: ~TProbaOfObjectModel ()
{
}

/*------------------------------------------------------------------*/
/*                             index                                */
/*------------------------------------------------------------------*/
/*
virtual QModelIndex TProbaOfObjectModel :: index (int row, int column,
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
virtual QModelIndex TProbaOfObjectModel :: parent (const QModelIndex &index) const
{
}
*/
/*------------------------------------------------------------------*/
/* rowCount                                                         */
/*------------------------------------------------------------------*/
int TProbaOfObjectModel :: rowCount    (const QModelIndex &parent) const
{
    Q_UNUSED (parent)

    return (1 + ProbaOfObjects.count ()); // 1 - строка с номерами столбцов
}
/*------------------------------------------------------------------*/
/* columnCount                                                      */
/*------------------------------------------------------------------*/
int TProbaOfObjectModel :: columnCount (const QModelIndex &parent) const
{
    Q_UNUSED (parent)

    int col_count = 0;

    // столбец (столбцы) с обобщёнными данными
    int common_count = 4; // для пробы используется
                          // 1 - название скважины
                          // 2 - краткое название пробы
                          // 3 - глубина
                          // 4 - наименование грунта

    // Количество столбцов со значениями измеряемых (рассчитываемых)
    // параметров пробы. Это поля в таблицах проб, начиная с поля
    // GRAN_P10 (гранулометрический состав, фрация +10 мм)
    int params_count = 114; // сейчас число столбцов со значениями параметров - 114



    // добавляем столбец (столбцы) с обобщёнными данными.
    col_count += common_count;
    // добавляем столбцы со значениями измеряемых (рассчитываемых)
    // параметров проб.
    col_count += params_count;

    // возвращаем полученное количество столбцов
    return col_count;
}

/*------------------------------------------------------------------*/
/* data                                                             */
/*------------------------------------------------------------------*/
QVariant      TProbaOfObjectModel :: data       (const QModelIndex &index, int role) const
{
    int row = index.row    ();
    int col = index.column ();

    // нахождение номера пробы в массиве ProbaOfObjects, на которую
    // указывает QModelIndex &index. Если index указывает не на строку
    // с пробой (например, на строку с номерами столбцов), то вместо
    // номера будет значение -1
    int proba_idx = -1;
    int tmp = index.row() - 1;  // номер строки за вычетом строки 0, содержащей номера столбцов
    if ((tmp >= 0) && (tmp < ProbaOfObjects.count()) && (tmp < ProcessData.count())) proba_idx = tmp;

    // отработка роли IS_CHANGED - получение признака наличия несохранённых изменений
    if (role == porltypeIS_CHANGED)
    {
        return IsChangedData ();
    }

    if (!index.isValid())
        return QVariant();

    // роль GRUNT - получение номера типа грунта для указанной пробы
    if (role == porltypeGRUNT)
    {
        if (proba_idx < 0) return QVariant ();
        return ProbaOfObjects[proba_idx].GRUNT_TYPE;
    }

    // признаки того, что индекс указывает на ячейку с данными, относящимися к эксперименту определённого типа
    bool is_data_of_experiment_prs3        = false;     // эксперимент трёхосного сжатию
    bool is_data_of_experiment_prs3_rzgr   = false;     // эксперимент трёхосного сжатию с разгрузкою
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

    if (proba_idx >= 0)
    {
        if ((col >= COLUMN_COUNT_COMMON + colPRS3_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colPRS3_LAST )  )
        {
            is_data_of_experiment_prs3 = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colPRS3_RZGR_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colPRS3_RZGR_LAST )  )
        {
            is_data_of_experiment_prs3_rzgr = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colCMPRS_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colCMPRS_LAST )  )
        {
            is_data_of_experiment_cmprs = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colSHEAR_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colSHEAR_LAST )  )
        {
            is_data_of_experiment_shear = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colFROZENCMPRS_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colFROZENCMPRS_LAST )  )
        {
            is_data_of_experiment_frozencmprs = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colSLUMP_FIRST) &&
            (col <= COLUMN_COUNT_COMMON + colSLUMP_LAST )  )
        {
            is_data_of_experiment_slump = true;
        }

        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FCE_FI) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FC_FI ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_E_FI  ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FI    ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_FI) ||
           0)
        {
            is_parameter_prs3_fi = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FCE_C ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FC_C  ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_E_C   ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_C     ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_C) ||
           0)
        {
            is_parameter_prs3_c = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FCE_E ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_FC_E  ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_E_E   ) ||
           0)
        {
            is_parameter_prs3_e_e50 = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_E     ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_E) ||
           0)
        {
            is_parameter_prs3_e    = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_E50   ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_E50) ||
           0)
        {
            is_parameter_prs3_e50    = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_EUR   ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_EUR) ||
           0)
        {
            is_parameter_prs3_eur    = true;
        }

        if (0 ||
//            (col == COLUMN_COUNT_COMMON + colPRS3_FCE_E ) ||
//            (col == COLUMN_COUNT_COMMON + colPRS3_FC_E  ) ||
//            (col == COLUMN_COUNT_COMMON + colPRS3_E_E   ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_CU_Old) ||
           0)
        {
            is_parameter_prs3_cu_old = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_CU    ) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_CU) ||
           0)
        {
            is_parameter_prs3_cu   = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_PUASSON) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_PUASSON) ||
           0)
        {
            is_parameter_prs3_puasson = true;
        }
        if (0 ||
              (col == COLUMN_COUNT_COMMON + colPRS3_DILATAN) ||
              (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_DILATAN) ||
           0)
        {
            is_parameter_prs3_dilatan = true;
        }

        if ((col >= COLUMN_COUNT_COMMON + colPRS3_FI     ) &&
            (col <= COLUMN_COUNT_COMMON + colPRS3_DILATAN)  )
        {
            is_prs3_common = true;
        }
        if ((col >= COLUMN_COUNT_COMMON + colPRS3_COMBINED_FI     ) &&
            (col <= COLUMN_COUNT_COMMON + colPRS3_COMBINED_DILATAN)  )
        {
            is_prs3_combined = true;
        }
    }

    // краткое имя параметра, на который указывает index
    QString param_short_name = "";

    switch (col - (COLUMN_COUNT_COMMON))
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

    if (role == porltypePARAM_SHORT_NAME)
    {
        // возвращает краткое имя параметра, на который указывает index
        if (param_short_name != "") return param_short_name;
        else                        return QVariant ()     ;
    }

    // основные роли
    if ((role == Qt::DisplayRole) || (role == Qt::EditRole))
    {
        // возвращение данных для 0-й строки - там будут номера столбцов
        if      (row == 0)
        {
            int     first_num_data_of_experiment = COLUMN_COUNT_COMMON + colPRS3_FCE_C ;
            int     col_order_num = (index.column() + 1);
            QString num_str = QString :: number (col_order_num);
            QString spc_str1 = QString ("    "        );
            QString spc_str2 = QString ("        "    );
            QString spc_str3 = QString ("            ");

            // ----- значения для столбцов, находящихся до данных экспериментов

            // некоторые столбцы необходимо искуственно расширить, чтобы вместился надзаголовок
            if (col == COLUMN_COUNT_COMMON + colPLAST_GR_TEK    ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colPLAST_GR_RAS    ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colSKALN_SIGMA_SZH ) return spc_str2 + num_str + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colSKALN_SIGMA_RAST) return spc_str2 + num_str + spc_str2;
            // прочие, не требующие искуственного расширения
            if (col < first_num_data_of_experiment) return num_str;

            // ----- значения для столбцов, относящихся к данным экспериментов

            // формирование номера столбца для данных экспериментов с учётом того, что некоторые столбцы
            // скрыты и их номера будут пропущены, а все видимые столбцы должны иметь последовательно
            // растущие номера, как будто скрытых столбцов не существует
            col_order_num = first_num_data_of_experiment;
            for (int j=(first_num_data_of_experiment); j<=(col); j++)
            {
                if (j == (COLUMN_COUNT_COMMON + colPRS3_FC_E    )) continue;    // этот столбец не будет отображаться, его номер пропускается
                if (j == (COLUMN_COUNT_COMMON + colPRS3_E_FI    )) continue;    // этот столбец не будет отображаться, его номер пропускается
                if (j == (COLUMN_COUNT_COMMON + colPRS3_E_C     )) continue;    // этот столбец не будет отображаться, его номер пропускается

                if ((true                                        ) &&
                    (j >= (COLUMN_COUNT_COMMON + colPRS3_FIRST  )) &&
                    (j <= (COLUMN_COUNT_COMMON + colPRS3_DILATAN))  ) continue;    // этот столбец не будет отображаться, его номер пропускается

                col_order_num ++ ;    // увеличение номера столбца
            }
            // некоторые столбцы необходимо искуственно расширить, чтобы вместился надзаголовок
            if (col == COLUMN_COUNT_COMMON + colPRS3_FCE_FI  ) return spc_str1 + QString :: number (col_order_num) + spc_str1;
            if (col == COLUMN_COUNT_COMMON + colPRS3_FCE_C   ) return spc_str1 + QString :: number (col_order_num) + spc_str1;
            if (col == COLUMN_COUNT_COMMON + colPRS3_FCE_E   ) return spc_str1 + QString :: number (col_order_num) + spc_str1;
            if (col == COLUMN_COUNT_COMMON + colPRS3_FC_FI   ) return spc_str2 + QString :: number (col_order_num) + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colPRS3_FC_C    ) return spc_str2 + QString :: number (col_order_num) + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colPRS3_FC_E    ) return QVariant ();
            if (col == COLUMN_COUNT_COMMON + colPRS3_E_FI    ) return QVariant ();
            if (col == COLUMN_COUNT_COMMON + colPRS3_E_C     ) return QVariant ();
            if (col == COLUMN_COUNT_COMMON + colPRS3_E_E     ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colPRS3_CU_Old  ) return spc_str3 + QString :: number (col_order_num) + spc_str3;

            if (col == COLUMN_COUNT_COMMON + colPRS3_FI      ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_C       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_E       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_E50     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_EUR     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_CU      ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_PUASSON ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_DILATAN ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_FI      ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_C       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_E       ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_E50     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_EUR     ) {return spc_str1 + QString :: number (col_order_num) + spc_str1;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_CU      ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_PUASSON ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}
            if (col == COLUMN_COUNT_COMMON + colPRS3_COMBINED_DILATAN ) {return spc_str3 + QString :: number (col_order_num) + spc_str3;}

//          if (col == COLUMN_COUNT_COMMON + colCMPRS_M0           ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colCMPRS_EOED         ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colCMPRS_EOEDREF      ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colCMPRS_EK           ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colCMPRS_M            ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colSHEAR_FI           ) return spc_str2 + QString :: number (col_order_num) + spc_str2;
            if (col == COLUMN_COUNT_COMMON + colSHEAR_C            ) return spc_str2 + QString :: number (col_order_num) + spc_str2;

            if (col == COLUMN_COUNT_COMMON + colFROZENCMPRS_EF     ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colFROZENCMPRS_MF     ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
//          if (col == COLUMN_COUNT_COMMON + colFROZENCMPRS_KPORIST) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colFROZENCMPRS_ATH    ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colFROZENCMPRS_MTH    ) return spc_str3 + QString :: number (col_order_num) + spc_str3;

            if (col == COLUMN_COUNT_COMMON + colSLUMP_EPSYLON_SL   ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colSLUMP_P_SL         ) return spc_str3 + QString :: number (col_order_num) + spc_str3;
            if (col == COLUMN_COUNT_COMMON + colSLUMP_W_SL         ) return spc_str3 + QString :: number (col_order_num) + spc_str3;

            // для остальных столбцов просто возвращается пустое пространство
//          return QVariant ();
            return QString ("");
        }

        // возвращение данных для строк пробы
        else if (proba_idx >= 0)
        {
            return GetProbaDataValueByIdxAndColumn (proba_idx, index.column());
        }
        else
        {
            return QVariant ();
        }
    }

    // Оформление (цвет фона, цвет текста, шрифт и т.д.), задаваемое моделью
    // В представлениях оформление для отдельных ячеек может быть перекрыто
    // установкой делегатов и заданием стилей
    else if (role == Qt::BackgroundRole)
    {
        // цвет для 0-ой строки, содержащей номера столбцов
        if (index.row() == 0) return QColor (Qt::lightGray);

        else if (proba_idx >= 0)
        {
            int column = index.column ();
//          return (IsChangedProbaDataValueByIdxAndColumn (proba_idx, column)) ? QColor (Qt::yellow) : QVariant ();
            return (IsChangedProbaDataValueByIdxAndColumn (proba_idx, column)) ? QColor (Qt::yellow) : QColor (Qt::white);
        }
        else    return QVariant ();
    }
    else if (role == Qt::ForegroundRole)
    {
        if   (index.row() == 0) return QColor (Qt::darkGray);
        else                    return QVariant ();
    }
    else if (role == Qt::FontRole)
    {
        return QVariant ();
    }
    else if (role == Qt::TextAlignmentRole)
    {
        if   (index.row() == 0) return (Qt::AlignCenter);
        else                    return QVariant ();
    }
    else if (role == Qt::DecorationRole)
    {
        if (is_data_of_experiment_prs3)
        {
            if (proba_idx >= 0)
            {
                TDBTableRecordProba  proba = ProbaOfObjects [proba_idx];
                TDBAllProcessOfProba proba_proc = ProcessData [proba_idx];

                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = proba_proc.IsProcess_ByParamName (param_short_name);
                flag_reported  = proba_proc.IsReport_ByParamName  (param_short_name);

                if      (is_parameter_prs3_fi)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;
                }
                else if (is_parameter_prs3_c)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e_e50)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_e50)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_eur)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_cu_old)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_cu)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_puasson)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }
                else if (is_parameter_prs3_dilatan)
                {
                    if (proba.PRS3_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                }

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();
            }
            else return QVariant ();

        } // endif is_data_of_experiment_prs3

        else if (is_data_of_experiment_cmprs)
        {
            if (proba_idx >= 0)
            {
                TDBTableRecordProba  proba = ProbaOfObjects [proba_idx];
                TDBAllProcessOfProba proba_proc = ProcessData [proba_idx];

                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = proba_proc.IsProcess_ByParamName (param_short_name);
                flag_reported  = proba_proc.IsReport_ByParamName  (param_short_name);

                if (proba.CMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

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
            if (proba_idx >= 0)
            {
                TDBTableRecordProba  proba = ProbaOfObjects [proba_idx];
                TDBAllProcessOfProba proba_proc = ProcessData [proba_idx];

                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = proba_proc.IsProcess_ByParamName (param_short_name);
                flag_reported  = proba_proc.IsReport_ByParamName  (param_short_name);

                if (proba.SHEAR_EXPERIMENT_DATA_CNT > 2) flag_exp_data = true;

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
            if (proba_idx >= 0)
            {
                TDBTableRecordProba  proba = ProbaOfObjects [proba_idx];
                TDBAllProcessOfProba proba_proc = ProcessData [proba_idx];

                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = proba_proc.IsProcess_ByParamName (param_short_name);
                flag_reported  = proba_proc.IsReport_ByParamName  (param_short_name);

                if (proba.FROZENCMPRS_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;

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
            if (proba_idx >= 0)
            {
                TDBTableRecordProba  proba = ProbaOfObjects [proba_idx];
                TDBAllProcessOfProba proba_proc = ProcessData [proba_idx];

                bool flag_reported ;
                bool flag_processed;
                bool flag_exp_data ;

                flag_reported  = false;
                flag_processed = false;
                flag_exp_data  = false;

                flag_processed = proba_proc.IsProcess_ByParamName (param_short_name);
                flag_reported  = proba_proc.IsReport_ByParamName  (param_short_name);

//              if (proba.SLUMP_EXPERIMENT_DATA_CNT > 0) flag_exp_data = true;
                if (proba.EXPERIMENT_DATA_CNT.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP) > 0) flag_exp_data = true;

//              if      (flag_reported ) return QPixmap(":/PICS/report_01_m.png"        ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                if      (flag_reported ) return QPixmap(":/PICS/report_02_m2.png"       ).scaled (QSize(102,34), Qt::KeepAspectRatio);
//              else if (flag_processed) return QPixmap(":/PICS/process_02_m.png"       ).scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else if (flag_processed) return QPixmap(":/PICS/process_04_m2.png"      ).scaled (QSize(65 ,35), Qt::KeepAspectRatio);
                else if (flag_exp_data ) return QPixmap(":/PICS/experiment_data_5_m.png").scaled (QSize(32 ,32), Qt::KeepAspectRatio);
                else                     return QVariant ();

            }
            else return QVariant ();

        } // endif is_data_of_experiment_slump

        if (col == COLUMN_COUNT_COMMON + colLAST) return QPixmap(":/PICS/void_03_m.png").scaled(QSize(32,32), Qt::KeepAspectRatio);

        else return QVariant ();
    }

    // специализированные роли - считывание типа элемента,
    // если элемент - проба, то считывание её ID и данных
    else if (role == porltypeTYPE) // получение типа элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        if      (index.row() == 0) return porectypeColNoString;    // возвращение типа для 0-й строки - там будут номера столбцов
        else if (proba_idx >= 0  ) return porectypePROBA      ;    // возвращение типа для строк проб
        else                       return QVariant ();
    }
    else if (role == porltypeID) // получение значения ID происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        // возвращение индекса (ID) для проб
        if (proba_idx >= 0)
        {
            QVariant v;
            v.setValue (ProbaOfObjects[proba_idx].ID);
            return v;
        }
        else return QVariant ();
    }
    else if (role == porltypePDATA) // получение данных элемента происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    {
        // возвращение индекса (ID) для строки пробы
        if (proba_idx >= 0)
        {
            QVariant v;
            v.setValue (ProbaOfObjects[proba_idx]);
            return v;
        }
        else return QVariant ();
    }

    else if (role == porltypeGET_PROCESS_DATA_OF_PROBA)
    {
        // возвращение данных обработок для пробы (монолита)
//      if (index.row() == proba_row)
        if (proba_idx >= 0)
        {
            QVariant v;
            v.setValue (ProcessData);
            return v;
        }
    }


    return QVariant ();
}
/*------------------------------------------------------------------*/
/* headerData                                                       */
/*------------------------------------------------------------------*/
QVariant      TProbaOfObjectModel :: headerData (int section, Qt::Orientation orientation,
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
bool TProbaOfObjectModel :: setData (const QModelIndex &Index, const QVariant &Value, int Role)
{
    if (!Index.isValid())
        return false;

    if (Role == porltypeGRUNT)
    {
        int idx = Index.row () - 1;
        if (idx <  0                     ) return false;
        if (idx >= ProbaOfObjects.count()) return false;

        int grunt_type = Value.toInt ();
        ProbaOfObjects[idx].GRUNT_TYPE = grunt_type;
//      ProbaOfObjects[idx].GRUNT_NAME = TGrunts::Name (grunt_type);
        ProbaOfObjects[idx].GRUNT_NAME = Soil::nameByTypeID (grunt_type);
        return true;
    }

    if (Role == Qt::EditRole)
    {
        // невозможность редактирования данных для 0-й строки - там будут номера столбцов
        if      (Index.row() == 0)
        {
            return false;
        }
        // редактирование данных для строк пробы
        else if ((Index.row() >= 1) && (Index.row() <= ProbaOfObjects.count()))
        {
            int idx = Index.row () - 1;
            if (idx <  0                     ) return false;
            if (idx >= ProbaOfObjects.count()) return false;
            int column      = Index.column ();
            bool result;
            result = SetProbaDataValueByIdxAndColumn (idx, column, Value);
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
Qt::ItemFlags TProbaOfObjectModel :: flags (const QModelIndex &Index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags (Index);

    // невозможность редактирования данных для 0-й строки - там будут номера столбцов
    if      (Index.row() == 0)
    {
//      flags = flags & (~Qt::ItemIsSelectable);
        flags = Qt::NoItemFlags;
    }
    // редактирование данных для строк пробы
    else if ((Index.row() >= 1) && (Index.row() <= ProbaOfObjects.count()))
    {
        flags = flags | Qt::ItemIsEditable;
    }
    else
    {
        flags = flags & (~Qt::ItemIsSelectable);
    }

    // !!!ATT!!! записи в таблице "Пробы объекта" сделаны нередактируемыми
    flags = flags & (~Qt::ItemIsEditable);

    return flags;
}
/*------------------------------------------------------------------*/
/* SetData                                                          */
/*------------------------------------------------------------------*/
//bool TProbaOfObjectModel :: SetData (TDBTableRecordProba &argProbaData, QVector <TDBTableRecordObrazec> &argObrazcy)
bool TProbaOfObjectModel :: SetData (QVector <TDBTableRecordProba> &argProba, QVector <TDBAllProcessOfProba> &argProcessOfProba)
{
    ClearData ();

    int new_row_count;
    new_row_count = argProba.count ();
    if (new_row_count <= 0) return false;

    beginInsertRows (QModelIndex(), 1, new_row_count); // 0-ая строка - не содержит данных проб, в ней находятся номера столбцов

    ProbaOfObjects = argProba;
    ProcessData    = argProcessOfProba;

    endInsertRows ();

    int row_count = rowCount    ();
    int col_count = columnCount ();
    if (row_count < 1) return false;

    QModelIndex i0 = index (0, 0);
    QModelIndex ik = index (row_count-1, col_count-1);

    emit dataChanged (i0, ik);

    Original_ProbaOfObjects = ProbaOfObjects;

    return true;
}

/*------------------------------------------------------------------*/
/* GetData                                                          */
/*------------------------------------------------------------------*/
bool TProbaOfObjectModel :: GetData (QVector <TDBTableRecordProba> &argProba, QVector <TDBAllProcessOfProba> &argProcessOfProba)
{
    argProba.clear ();

    argProba = ProbaOfObjects;
    argProcessOfProba = ProcessData;

    return true;
}

/*------------------------------------------------------------------*/
/* ClearData                                                        */
/*------------------------------------------------------------------*/
void TProbaOfObjectModel :: ClearData ()
{
    int row_count = rowCount    ();
    int col_count = columnCount ();
    if (row_count <= 1) return;

    QModelIndex i0 = index (1, 0);
    QModelIndex ik = index (row_count-1, col_count-1);

    Q_UNUSED (i0)
    Q_UNUSED (ik)
//  beginRemoveRows (QModelIndex(), i0, ik);
    beginRemoveRows (QModelIndex(), 1, row_count-1);
    ProbaOfObjects.clear ();
    endRemoveRows ();

    ProcessData.clear ();
}
/*------------------------------------------------------------------*/
/* GetProbaDataValueByIdxAndColumn                                  */
/*------------------------------------------------------------------*/
QVariant TProbaOfObjectModel :: GetProbaDataValueByIdxAndColumn (int ProbaIdx, int Column) const
{
    int idx = ProbaIdx; // Row - 1;
    if (idx < 0                      ) return QVariant ();
    if (idx >= ProbaOfObjects.count()) return QVariant ();
    if (idx >= ProcessData   .count()) return QVariant ();

    TDBTableRecordProba  proba = ProbaOfObjects [idx];
    TDBAllProcessOfProba proba_proc = ProcessData [idx];

    int first_params_column = 4; // 0, 1, 2 и 3 - столбцы общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - название скважины
    {
        return proba.SKVAZHINA_DATA.NAME;
    }
    else if (Column == 1) // 1-й столбец: 2 - краткое название пробы
    {
        return proba.PROBA_NAME;
    }
    else if (Column == 2) // 2-й столбец: 3 - глубина
    {
        return proba.DEEP;
    }
    else if (Column == 3) // 3-й столбец: 4 - наименование грунта
    {
//      QString grunt_name = "название грунта";
//      return grunt_name;
        return proba.GRUNT_NAME;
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
            case colGRAN_P10    : if (TVoidValueWork::HasValue (proba.GRAN_P10     )) return proba.GRAN_P10     ; else return VOID_VALUE_SHOW;
            case colGRAN_10_5   : if (TVoidValueWork::HasValue (proba.GRAN_10_5    )) return proba.GRAN_10_5    ; else return VOID_VALUE_SHOW;
            case colGRAN_5_2    : if (TVoidValueWork::HasValue (proba.GRAN_5_2     )) return proba.GRAN_5_2     ; else return VOID_VALUE_SHOW;
            case colGRAN_2_1    : if (TVoidValueWork::HasValue (proba.GRAN_2_1     )) return proba.GRAN_2_1     ; else return VOID_VALUE_SHOW;
            case colGRAN_1_05   : if (TVoidValueWork::HasValue (proba.GRAN_1_05    )) return proba.GRAN_1_05    ; else return VOID_VALUE_SHOW;
            case colGRAN_05_025 : if (TVoidValueWork::HasValue (proba.GRAN_05_025  )) return proba.GRAN_05_025  ; else return VOID_VALUE_SHOW;
            case colGRAN_025_01 : if (TVoidValueWork::HasValue (proba.GRAN_025_01  )) return proba.GRAN_025_01  ; else return VOID_VALUE_SHOW;
            case colGRAN_01_005 : if (TVoidValueWork::HasValue (proba.GRAN_01_005  )) return proba.GRAN_01_005  ; else return VOID_VALUE_SHOW;
            case colGRAN_005_001: if (TVoidValueWork::HasValue (proba.GRAN_005_001 )) return proba.GRAN_005_001 ; else return VOID_VALUE_SHOW;
            case colGRAN_001_000: if (TVoidValueWork::HasValue (proba.GRAN_001_0005)) return proba.GRAN_001_0005; else return VOID_VALUE_SHOW;
            case colGRAN_m0005  : if (TVoidValueWork::HasValue (proba.GRAN_m0005   )) return proba.GRAN_m0005   ; else return VOID_VALUE_SHOW;

            case colRO_S        : if (TVoidValueWork::HasValue (proba.RO_S         )) return proba.RO_S         ; else return VOID_VALUE_SHOW;
            case colRO          : if (TVoidValueWork::HasValue (proba.RO           )) return proba.RO           ; else return VOID_VALUE_SHOW;
            case colRO_D        : if (TVoidValueWork::HasValue (proba.RO_D         )) return proba.RO_D         ; else return VOID_VALUE_SHOW;

            case colPORIST_N    : if (TVoidValueWork::HasValue (proba.PORIST_N     )) return proba.PORIST_N     ; else return VOID_VALUE_SHOW;
            case colPORIST_E    : if (TVoidValueWork::HasValue (proba.PORIST_E     )) return proba.PORIST_E     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_W    : if (TVoidValueWork::HasValue (proba.WLAZHN_W     )) return proba.WLAZHN_W     ; else return VOID_VALUE_SHOW;
            case colWLAZHN_G    : if (TVoidValueWork::HasValue (proba.WLAZHN_G     )) return proba.WLAZHN_G     ; else return VOID_VALUE_SHOW;

            case colPLAST_GR_TEK: if (TVoidValueWork::HasValue (proba.PLAST_GR_TEK )) return proba.PLAST_GR_TEK ; else return VOID_VALUE_SHOW;
            case colPLAST_GR_RAS: if (TVoidValueWork::HasValue (proba.PLAST_GR_RAS )) return proba.PLAST_GR_RAS ; else return VOID_VALUE_SHOW;
            case colPLAST_IP    : if (TVoidValueWork::HasValue (proba.PLAST_IP     )) return proba.PLAST_IP     ; else return VOID_VALUE_SHOW;
            case colPLAST_IL    : if (TVoidValueWork::HasValue (proba.PLAST_IL     )) return proba.PLAST_IL     ; else return VOID_VALUE_SHOW;

            case colORG_CONT    : if (TVoidValueWork::HasValue (proba.ORG_CONT     )) return proba.ORG_CONT     ; else return VOID_VALUE_SHOW;
            case colSTRAT_IDX   : if (TVoidValueWork::HasValue (proba.STRAT_IDX    )) return proba.STRAT_IDX    ; else return VOID_VALUE_SHOW;
            case colIGE_NO      : if (TVoidValueWork::HasValue (proba.IGE_NO       )) return proba.IGE_NO       ; else return VOID_VALUE_SHOW;
            case colGRWATER_DEEP: if (TVoidValueWork::HasValue (proba.GRWATER_DEEP )) return proba.GRWATER_DEEP ; else return VOID_VALUE_SHOW;
            case colBUILD_PRESS : if (TVoidValueWork::HasValue (proba.BUILD_PRESS  )) return proba.BUILD_PRESS  ; else return VOID_VALUE_SHOW;
            case colCOTL_DEEP   : if (TVoidValueWork::HasValue (proba.COTL_DEEP    )) return proba.COTL_DEEP    ; else return VOID_VALUE_SHOW;

            case colSKALN_SIGMA_SZH : if (TVoidValueWork::HasValue (proba.SKALN_SIGMA_SZH )) return proba.SKALN_SIGMA_SZH ; else return VOID_VALUE_SHOW;
            case colSKALN_SIGMA_RAST: if (TVoidValueWork::HasValue (proba.SKALN_SIGMA_RAST)) return proba.SKALN_SIGMA_RAST; else return VOID_VALUE_SHOW;

            case colNATURAL_PRESSURE: if (TVoidValueWork::HasValue (proba.NATURAL_PRESSURE)) return proba.NATURAL_PRESSURE; else return VOID_VALUE_SHOW;

            case colPRS3_FCE_FI   : return ((proba_proc.HasValue_PRS3_FCE_FI    ()) ? proba_proc.Get_PRS3_FCE_FI    (): QVariant());
            case colPRS3_FCE_C    : return ((proba_proc.HasValue_PRS3_FCE_C     ()) ? proba_proc.Get_PRS3_FCE_C     (): QVariant());
            case colPRS3_FCE_E    : return ((proba_proc.HasValue_PRS3_FCE_E_E50 ()) ? proba_proc.Get_PRS3_FCE_E_E50 (): QVariant());
            case colPRS3_FC_FI    : return ((proba_proc.HasValue_PRS3_FC_FI     ()) ? proba_proc.Get_PRS3_FC_FI     (): QVariant());
            case colPRS3_FC_C     : return ((proba_proc.HasValue_PRS3_FC_C      ()) ? proba_proc.Get_PRS3_FC_C      (): QVariant());
            case colPRS3_FC_E     : return ((proba_proc.HasValue_PRS3_FC_E_E50  ()) ? proba_proc.Get_PRS3_FC_E_E50  (): QVariant());
            case colPRS3_E_FI     : return ((proba_proc.HasValue_PRS3_E_FI      ()) ? proba_proc.Get_PRS3_E_FI      (): QVariant());
            case colPRS3_E_C      : return ((proba_proc.HasValue_PRS3_E_C       ()) ? proba_proc.Get_PRS3_E_C       (): QVariant());
            case colPRS3_E_E      : return ((proba_proc.HasValue_PRS3_E_E_E50   ()) ? proba_proc.Get_PRS3_E_E_E50   (): QVariant());
            case colPRS3_CU_Old   : return ((proba_proc.HasValue_PRS3_CU_Old    ()) ? proba_proc.Get_PRS3_Cu_Old    (): QVariant());

            case colPRS3_FI       : return ((proba_proc.HasValue_PRS3_FI        ()) ? proba_proc.Get_PRS3_FI        (): QVariant());
            case colPRS3_C        : return ((proba_proc.HasValue_PRS3_C         ()) ? proba_proc.Get_PRS3_C         (): QVariant());
            case colPRS3_E        : return ((proba_proc.HasValue_PRS3_E_TANGENT ()) ? proba_proc.Get_PRS3_E_TANGENT (): QVariant());
            case colPRS3_E50      : return ((proba_proc.HasValue_PRS3_E50       ()) ? proba_proc.Get_PRS3_E50       (): QVariant());
            case colPRS3_EUR      : return ((proba_proc.HasValue_PRS3_E_UR      ()) ? proba_proc.Get_PRS3_E_UR      (): QVariant());
            case colPRS3_CU       : return ((proba_proc.HasValue_PRS3_CU        ()) ? proba_proc.Get_PRS3_CU        (): QVariant());
            case colPRS3_PUASSON  : return ((proba_proc.HasValue_PRS3_PUASSON   ()) ? proba_proc.Get_PRS3_PUASSON   (): QVariant());
            case colPRS3_DILATAN  : return ((proba_proc.HasValue_PRS3_DILATAN   ()) ? proba_proc.Get_PRS3_DILATAN   (): QVariant());

            case colPRS3_COMBINED_FI       : return ((proba_proc.HasValue_COMBINED_PRS3_FI        ()) ? proba_proc.Get_COMBINED_PRS3_FI        (): QVariant());
            case colPRS3_COMBINED_C        : return ((proba_proc.HasValue_COMBINED_PRS3_C         ()) ? proba_proc.Get_COMBINED_PRS3_C         (): QVariant());
            case colPRS3_COMBINED_E        : return ((proba_proc.HasValue_COMBINED_PRS3_E_TANGENT ()) ? proba_proc.Get_COMBINED_PRS3_E_TANGENT (): QVariant());
            case colPRS3_COMBINED_E50      : return ((proba_proc.HasValue_COMBINED_PRS3_E50       ()) ? proba_proc.Get_COMBINED_PRS3_E50       (): QVariant());
            case colPRS3_COMBINED_EUR      : return ((proba_proc.HasValue_COMBINED_PRS3_E_UR      ()) ? proba_proc.Get_COMBINED_PRS3_E_UR      (): QVariant());
            case colPRS3_COMBINED_CU       : return ((proba_proc.HasValue_COMBINED_PRS3_CU        ()) ? proba_proc.Get_COMBINED_PRS3_CU        (): QVariant());
            case colPRS3_COMBINED_PUASSON  : return ((proba_proc.HasValue_COMBINED_PRS3_PUASSON   ()) ? proba_proc.Get_COMBINED_PRS3_PUASSON   (): QVariant());
            case colPRS3_COMBINED_DILATAN  : return ((proba_proc.HasValue_COMBINED_PRS3_DILATAN   ()) ? proba_proc.Get_COMBINED_PRS3_DILATAN   (): QVariant());

            case colCMPRS_EOED    : return ((proba_proc.HasValue_CMPRS_EOED     ()) ? proba_proc.Get_CMPRS_EOED     (): QVariant());
            case colCMPRS_EK      : return ((proba_proc.HasValue_CMPRS_EK       ()) ? proba_proc.Get_CMPRS_EK       (): QVariant());
            case colCMPRS_M0      : return ((proba_proc.HasValue_CMPRS_M0       ()) ? proba_proc.Get_CMPRS_M0       (): QVariant());
            case colCMPRS_PREF    : return ((proba_proc.HasValue_CMPRS_PREF     ()) ? proba_proc.Get_CMPRS_PREF     (): QVariant());
            case colCMPRS_EOEDREF : return ((proba_proc.HasValue_CMPRS_EOEDREF  ()) ? proba_proc.Get_CMPRS_EOEDREF  (): QVariant());
            case colCMPRS_M       : return ((proba_proc.HasValue_CMPRS_M        ()) ? proba_proc.Get_CMPRS_M        (): QVariant());
//          case colCMPRS_EOEDK   : return ((proba_proc.HasValue_CMPRS_EOEDK    ()) ? proba_proc.Get_CMPRS_EOEDK    (): QVariant());
//          case colCMPRS_EUR     : return ((proba_proc.HasValue_CMPRS_EUR      ()) ? proba_proc.Get_CMPRS_EUR      (): QVariant());
//          case colCMPRS_KA      : return ((proba_proc.HasValue_CMPRS_KA       ()) ? proba_proc.Get_CMPRS_KA       (): QVariant());
            case colCMPRS_EOEDK   : return ((proba_proc.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EOEDK)) ? proba_proc.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EOEDK) : QVariant());
            case colCMPRS_EUR     : return ((proba_proc.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EUR  )) ? proba_proc.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_EUR  ) : QVariant());
            case colCMPRS_KA      : return ((proba_proc.HasValue_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_KA   )) ? proba_proc.Get_CMPRS_ExtraDouble (PARAM_SHORT_NAME_CMPRS_KA   ) : QVariant());

            case colSHEAR_FI      : return ((proba_proc.HasValue_SHEAR_FI       ()) ? proba_proc.Get_SHEAR_FI       (): QVariant());
            case colSHEAR_C       : return ((proba_proc.HasValue_SHEAR_C        ()) ? proba_proc.Get_SHEAR_C        (): QVariant());

            case colFROZENCMPRS_EF      : return ((proba_proc.HasValue_FROZENCMPRS_EF       ()) ? proba_proc.Get_FROZENCMPRS_EF       (): QVariant());
            case colFROZENCMPRS_MF      : return ((proba_proc.HasValue_FROZENCMPRS_MF       ()) ? proba_proc.Get_FROZENCMPRS_MF       (): QVariant());
//          case colFROZENCMPRS_KPORIST : return ((proba_proc.HasValue_FROZENCMPRS_KPORIST  ()) ? proba_proc.Get_FROZENCMPRS_KPORIST  (): QVariant());
            case colFROZENCMPRS_ATH     : return ((proba_proc.HasValue_FROZENCMPRS_ATH      ()) ? proba_proc.Get_FROZENCMPRS_ATH      (): QVariant());
            case colFROZENCMPRS_MTH     : return ((proba_proc.HasValue_FROZENCMPRS_MTH      ()) ? proba_proc.Get_FROZENCMPRS_MTH      (): QVariant());

            case colSLUMP_EPSYLON_SL: return ((proba_proc.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed)) ? proba_proc.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_EpsylonSl_d_ed): QVariant());
            case colSLUMP_P_SL      : return ((proba_proc.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_Psl_kPa       )) ? proba_proc.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_Psl_kPa       ): QVariant());
            case colSLUMP_W_SL      : return ((proba_proc.HasValue_SLUMP_ParamByName (PROCESS_VALUES_SLUMP_Wsl_d_ed      )) ? proba_proc.Get_SLUMP_ParamByName  (PROCESS_VALUES_SLUMP_Wsl_d_ed      ): QVariant());

            default : return QVariant ();
        }
    }
    else
    {
        return QVariant ();
    }
}

/*------------------------------------------------------------------*/
/* SetProbaDataValueByIdxAndColumn                                  */
/*------------------------------------------------------------------*/
bool TProbaOfObjectModel :: SetProbaDataValueByIdxAndColumn (int ProbaIdx, int Column, QVariant Value)
{
    int idx = ProbaIdx; // Row - 1;
    if (idx < 0                      ) return false;
    if (idx >= ProbaOfObjects.count()) return false;

    bool result;
//  TDBTableRecordProba proba = ProbaOfObjects[idx];

    int first_params_column = 4; // 0, 1, 2 и 3 - столбцы общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - название скважины (не редактируемый)
    {
        result = false;
    }
    else if (Column == 1) // 1-й столбец: 2 - краткое название пробы
    {
        ProbaOfObjects[idx].PROBA_NAME = Value.toString ();
        result = true;
    }
    else if (Column == 2) // 2-й столбец: 3 - глубина
    {
        ProbaOfObjects[idx].DEEP = Value.toDouble ();
        result = true;
    }
    else if (Column == 3) // 3-й столбец: 4 - наименование грунта
    {
        ProbaOfObjects[idx].GRUNT_NAME = Value.toString ();
        result = true;
    }
    else if (Column <  first_params_column) // на всякий случай
    {
        result = false;
    }
    else if (Column < columnCount())
    {
        int param_idx = Column - first_params_column;

        switch (param_idx)
        {
            case colGRAN_P10    : ProbaOfObjects[idx].GRAN_P10      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : ProbaOfObjects[idx].GRAN_10_5     = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : ProbaOfObjects[idx].GRAN_5_2      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : ProbaOfObjects[idx].GRAN_2_1      = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : ProbaOfObjects[idx].GRAN_1_05     = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : ProbaOfObjects[idx].GRAN_05_025   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : ProbaOfObjects[idx].GRAN_025_01   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : ProbaOfObjects[idx].GRAN_01_005   = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: ProbaOfObjects[idx].GRAN_005_001  = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: ProbaOfObjects[idx].GRAN_001_0005 = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : ProbaOfObjects[idx].GRAN_m0005    = Value.toDouble (); result = true; break; ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : ProbaOfObjects[idx].RO_S          = Value.toDouble (); result = true; break; ///< Плотность частиц грунта, г/см3
            case colRO          : ProbaOfObjects[idx].RO            = Value.toDouble (); result = true; break; ///< Плотность грунта, г/см3
            case colRO_D        : ProbaOfObjects[idx].RO_D          = Value.toDouble (); result = true; break; ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : ProbaOfObjects[idx].PORIST_N      = Value.toDouble (); result = true; break; ///< Пористость (%)
            case colPORIST_E    : ProbaOfObjects[idx].PORIST_E      = Value.toDouble (); result = true; break; ///< Коэф. пористости
            case colWLAZHN_W    : ProbaOfObjects[idx].WLAZHN_W      = Value.toDouble (); result = true; break; ///< Влажность, %
            case colWLAZHN_G    : ProbaOfObjects[idx].WLAZHN_G      = Value.toDouble (); result = true; break; ///< Степень влажности

            case colPLAST_GR_TEK: ProbaOfObjects[idx].PLAST_GR_TEK  = Value.toDouble (); result = true; break; ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: ProbaOfObjects[idx].PLAST_GR_RAS  = Value.toDouble (); result = true; break; ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : ProbaOfObjects[idx].PLAST_IP      = Value.toDouble (); result = true; break; ///< число пластичности Ip
            case colPLAST_IL    : ProbaOfObjects[idx].PLAST_IL      = Value.toDouble (); result = true; break; ///< показатель текучести IL

            case colORG_CONT    : ProbaOfObjects[idx].ORG_CONT      = Value.toDouble (); result = true; break; ///< содержание органического вещества
            case colSTRAT_IDX   : ProbaOfObjects[idx].STRAT_IDX     = Value.toDouble (); result = true; break; ///< стратиграфический индекс
            case colIGE_NO      : ProbaOfObjects[idx].IGE_NO        = Value.toDouble (); result = true; break; ///< номер ИГЭ
            case colGRWATER_DEEP: ProbaOfObjects[idx].GRWATER_DEEP  = Value.toDouble (); result = true; break; ///< глубина грунтовых вод
            case colBUILD_PRESS : ProbaOfObjects[idx].BUILD_PRESS   = Value.toDouble (); result = true; break; ///< давление от здания
            case colCOTL_DEEP   : ProbaOfObjects[idx].COTL_DEEP     = Value.toDouble (); result = true; break; ///< глубина котлована

            case colSKALN_SIGMA_SZH : ProbaOfObjects[idx].SKALN_SIGMA_SZH  = Value.toDouble (); result = true; break; ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: ProbaOfObjects[idx].SKALN_SIGMA_RAST = Value.toDouble (); result = true; break; ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: ProbaOfObjects[idx].NATURAL_PRESSURE = Value.toDouble (); result = true; break; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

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
/* IsChangedProbaDataValueByIdxAndColumn                            */
/*------------------------------------------------------------------*/
bool TProbaOfObjectModel :: IsChangedProbaDataValueByIdxAndColumn (int ProbaIdx, int Column) const
{
    int idx = ProbaIdx; // Row - 1;
    if (idx < 0                      ) return false;
    if (idx >= ProbaOfObjects.count()) return false;

    TDBTableRecordProba proba          = ProbaOfObjects[idx];
    TDBTableRecordProba original_proba = Original_ProbaOfObjects[idx];

    int first_params_column = 4; // 0, 1, 2 и 3 - столбцы общих данных, далее - параметры

    if      (Column == 0) // 0-й столбец: 1 - название скважины
    {
        return false;
    }
    else if (Column == 1) // 1-й столбец: 2 - краткое название пробы
    {
        return (proba.PROBA_NAME != original_proba.PROBA_NAME);
    }
    else if (Column == 2) // 2-й столбец: 3 - глубина
    {
        return (proba.DEEP != original_proba.DEEP);
    }
    else if (Column == 3) // 3-й столбец: 4 - наименование грунта
    {
//      QString grunt_name = "название грунта";
//      return grunt_name;
        return (proba.GRUNT_NAME != original_proba.GRUNT_NAME);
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
            case colGRAN_P10    : return (proba.GRAN_P10      != original_proba.GRAN_P10     ); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return (proba.GRAN_10_5     != original_proba.GRAN_10_5    ); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return (proba.GRAN_5_2      != original_proba.GRAN_5_2     ); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return (proba.GRAN_2_1      != original_proba.GRAN_2_1     ); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return (proba.GRAN_1_05     != original_proba.GRAN_1_05    ); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return (proba.GRAN_05_025   != original_proba.GRAN_05_025  ); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return (proba.GRAN_025_01   != original_proba.GRAN_025_01  ); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return (proba.GRAN_01_005   != original_proba.GRAN_01_005  ); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return (proba.GRAN_005_001  != original_proba.GRAN_005_001 ); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return (proba.GRAN_001_0005 != original_proba.GRAN_001_0005); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return (proba.GRAN_m0005    != original_proba.GRAN_m0005   ); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return (proba.RO_S          != original_proba.RO_S         ); ///< Плотность частиц грунта, г/см3
            case colRO          : return (proba.RO            != original_proba.RO           ); ///< Плотность грунта, г/см3
            case colRO_D        : return (proba.RO_D          != original_proba.RO_D         ); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return (proba.PORIST_N      != original_proba.PORIST_N     ); ///< Пористость (%)
            case colPORIST_E    : return (proba.PORIST_E      != original_proba.PORIST_E     ); ///< Коэф. пористости
            case colWLAZHN_W    : return (proba.WLAZHN_W      != original_proba.WLAZHN_W     ); ///< Влажность, %
            case colWLAZHN_G    : return (proba.WLAZHN_G      != original_proba.WLAZHN_G     ); ///< Степень влажности

            case colPLAST_GR_TEK: return (proba.PLAST_GR_TEK  != original_proba.PLAST_GR_TEK ); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return (proba.PLAST_GR_RAS  != original_proba.PLAST_GR_RAS ); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return (proba.PLAST_IP      != original_proba.PLAST_IP     ); ///< число пластичности Ip
            case colPLAST_IL    : return (proba.PLAST_IL      != original_proba.PLAST_IL     ); ///< показатель текучести IL

            case colORG_CONT    : return (proba.ORG_CONT      != original_proba.ORG_CONT     ); ///< содержание органического вещества
            case colSTRAT_IDX   : return (proba.STRAT_IDX     != original_proba.STRAT_IDX    ); ///< стратиграфический индекс
            case colIGE_NO      : return (proba.IGE_NO        != original_proba.IGE_NO       ); ///< номер ИГЭ
            case colGRWATER_DEEP: return (proba.GRWATER_DEEP  != original_proba.GRWATER_DEEP ); ///< глубина грунтовых вод
            case colBUILD_PRESS : return (proba.BUILD_PRESS   != original_proba.BUILD_PRESS  ); ///< давление от здания
            case colCOTL_DEEP   : return (proba.COTL_DEEP     != original_proba.COTL_DEEP    ); ///< глубина котлована
*/
            case colGRAN_P10    : return ((TVoidValueWork::HasValue (proba.GRAN_P10     )) && (proba.GRAN_P10      != original_proba.GRAN_P10     )); ///< Гранулометрический состав (в %): > 10 мм
            case colGRAN_10_5   : return ((TVoidValueWork::HasValue (proba.GRAN_10_5    )) && (proba.GRAN_10_5     != original_proba.GRAN_10_5    )); ///< Гранулометрический состав (в %): 10 - 5 мм
            case colGRAN_5_2    : return ((TVoidValueWork::HasValue (proba.GRAN_5_2     )) && (proba.GRAN_5_2      != original_proba.GRAN_5_2     )); ///< Гранулометрический состав (в %): 5 - 2 мм
            case colGRAN_2_1    : return ((TVoidValueWork::HasValue (proba.GRAN_2_1     )) && (proba.GRAN_2_1      != original_proba.GRAN_2_1     )); ///< Гранулометрический состав (в %): 2 - 1 мм
            case colGRAN_1_05   : return ((TVoidValueWork::HasValue (proba.GRAN_1_05    )) && (proba.GRAN_1_05     != original_proba.GRAN_1_05    )); ///< Гранулометрический состав (в %): 1 - 0,5 мм
            case colGRAN_05_025 : return ((TVoidValueWork::HasValue (proba.GRAN_05_025  )) && (proba.GRAN_05_025   != original_proba.GRAN_05_025  )); ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
            case colGRAN_025_01 : return ((TVoidValueWork::HasValue (proba.GRAN_025_01  )) && (proba.GRAN_025_01   != original_proba.GRAN_025_01  )); ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
            case colGRAN_01_005 : return ((TVoidValueWork::HasValue (proba.GRAN_01_005  )) && (proba.GRAN_01_005   != original_proba.GRAN_01_005  )); ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
            case colGRAN_005_001: return ((TVoidValueWork::HasValue (proba.GRAN_005_001 )) && (proba.GRAN_005_001  != original_proba.GRAN_005_001 )); ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
            case colGRAN_001_000: return ((TVoidValueWork::HasValue (proba.GRAN_001_0005)) && (proba.GRAN_001_0005 != original_proba.GRAN_001_0005)); ///< Гранулометрический состав (в %): 0,01-0,005 мм
            case colGRAN_m0005  : return ((TVoidValueWork::HasValue (proba.GRAN_m0005   )) && (proba.GRAN_m0005    != original_proba.GRAN_m0005   )); ///< Гранулометрический состав (в %): < 0,005 мм

            case colRO_S        : return ((TVoidValueWork::HasValue (proba.RO_S         )) && (proba.RO_S          != original_proba.RO_S         )); ///< Плотность частиц грунта, г/см3
            case colRO          : return ((TVoidValueWork::HasValue (proba.RO           )) && (proba.RO            != original_proba.RO           )); ///< Плотность грунта, г/см3
            case colRO_D        : return ((TVoidValueWork::HasValue (proba.RO_D         )) && (proba.RO_D          != original_proba.RO_D         )); ///< Плотность сухого грунта, г/см3

            case colPORIST_N    : return ((TVoidValueWork::HasValue (proba.PORIST_N     )) && (proba.PORIST_N      != original_proba.PORIST_N     )); ///< Пористость (%)
            case colPORIST_E    : return ((TVoidValueWork::HasValue (proba.PORIST_E     )) && (proba.PORIST_E      != original_proba.PORIST_E     )); ///< Коэф. пористости
            case colWLAZHN_W    : return ((TVoidValueWork::HasValue (proba.WLAZHN_W     )) && (proba.WLAZHN_W      != original_proba.WLAZHN_W     )); ///< Влажность, %
            case colWLAZHN_G    : return ((TVoidValueWork::HasValue (proba.WLAZHN_G     )) && (proba.WLAZHN_G      != original_proba.WLAZHN_G     )); ///< Степень влажности

            case colPLAST_GR_TEK: return ((TVoidValueWork::HasValue (proba.PLAST_GR_TEK )) && (proba.PLAST_GR_TEK  != original_proba.PLAST_GR_TEK )); ///< пределы пластичности (%): граница текучести
            case colPLAST_GR_RAS: return ((TVoidValueWork::HasValue (proba.PLAST_GR_RAS )) && (proba.PLAST_GR_RAS  != original_proba.PLAST_GR_RAS )); ///< пределы пластичности (%): граница раскатывания
            case colPLAST_IP    : return ((TVoidValueWork::HasValue (proba.PLAST_IP     )) && (proba.PLAST_IP      != original_proba.PLAST_IP     )); ///< число пластичности Ip
            case colPLAST_IL    : return ((TVoidValueWork::HasValue (proba.PLAST_IL     )) && (proba.PLAST_IL      != original_proba.PLAST_IL     )); ///< показатель текучести IL

            case colORG_CONT    : return ((TVoidValueWork::HasValue (proba.ORG_CONT     )) && (proba.ORG_CONT      != original_proba.ORG_CONT     )); ///< содержание органического вещества
            case colSTRAT_IDX   : return ((TVoidValueWork::HasValue (proba.STRAT_IDX    )) && (proba.STRAT_IDX     != original_proba.STRAT_IDX    )); ///< стратиграфический индекс
            case colIGE_NO      : return ((TVoidValueWork::HasValue (proba.IGE_NO       )) && (proba.IGE_NO        != original_proba.IGE_NO       )); ///< номер ИГЭ
            case colGRWATER_DEEP: return ((TVoidValueWork::HasValue (proba.GRWATER_DEEP )) && (proba.GRWATER_DEEP  != original_proba.GRWATER_DEEP )); ///< глубина грунтовых вод
            case colBUILD_PRESS : return ((TVoidValueWork::HasValue (proba.BUILD_PRESS  )) && (proba.BUILD_PRESS   != original_proba.BUILD_PRESS  )); ///< давление от здания
            case colCOTL_DEEP   : return ((TVoidValueWork::HasValue (proba.COTL_DEEP    )) && (proba.COTL_DEEP     != original_proba.COTL_DEEP    )); ///< глубина котлована

            case colSKALN_SIGMA_SZH : return ((TVoidValueWork::HasValue (proba.SKALN_SIGMA_SZH )) && (proba.SKALN_SIGMA_SZH  != original_proba.SKALN_SIGMA_SZH )); ///< предел прочности скального грунта, сжатие
            case colSKALN_SIGMA_RAST: return ((TVoidValueWork::HasValue (proba.SKALN_SIGMA_RAST)) && (proba.SKALN_SIGMA_RAST != original_proba.SKALN_SIGMA_RAST)); ///< предел прочности скального грунта, растяжение

            case colNATURAL_PRESSURE: return ((TVoidValueWork::HasValue (proba.NATURAL_PRESSURE)) && (proba.NATURAL_PRESSURE != original_proba.NATURAL_PRESSURE)); ///< Давление от собственного веса грунта (бытовое давление) (кПа)

            default : return false;
        }
    }
    else
    {
        return false;
    }
}

/*------------------------------------------------------------------*/
/* IsChangedData                                                    */
/*------------------------------------------------------------------*/
bool TProbaOfObjectModel :: IsChangedData () const
{
    for (int i=0; (i<ProbaOfObjects.count() && i<Original_ProbaOfObjects.count()); i++)
    {
        for (int flld_idx=0; flld_idx<columnCount(); flld_idx++)
        {
            if (IsChangedProbaDataValueByIdxAndColumn (i, flld_idx)) return true ;
        }
    }
    return false;
}

/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
/* Подготовка модели иерархического заголовка для таблицы проб, от- */
/* носящихся к объекту                                              */
/*------------------------------------------------------------------*/
void TProbaOfObjectModel :: BuildIerarchialHeader (QStandardItemModel& headerModel)
{
    QStandardItem* top_item [100];
    int i, j, k;

    QList<QStandardItem*> l;
    QStandardItem* cell;

    QString text;
    int i_main_group;

    Q_UNUSED (i_main_group)

    // Заголовки не прокручиваемых колонок. В них не должно быть иерархии, т.е. они всегда на уровне 1.
    i = 0;
    k = 0;
    for (j=1; j<20; j++)
    {
        bool vertical = false;
        switch (j)
        {
/*
            case  1: text = "Объект"             ; vertical = false; break;
            case  2: text = "Скважина"           ; vertical = false; break;
            case  3: text = "Индекс пробы"       ; vertical = false; break;
            case  4: text = "Индекс скважины"    ; vertical = false; break;
            case  5: text = "Название пробы"     ; vertical = false; break;
            case  6: text = "Шурф"               ; vertical = false; break;
            case  7: text = "Глубина"            ; vertical = true ; break;
            case  8: text = "Наименование грунта"; vertical = false; break;
            default: continue; // если заголовок не
*/
            case  1: text = "Скважина"           ; vertical = false; break;
            case  2: text = "Монолит"            ; vertical = false; break;
            case  3: text = "Глубина отбора"     ; vertical = true ; break;
            case  4: text = "Наименование грунта"; vertical = false; break;
            default: continue; // если заголовок не
        }
        i++;
        k++;
        // основной текст
        top_item [i] = new QStandardItem (text);
        if (vertical) top_item [i]->setData (1, Qt::UserRole);
    }
    i_main_group = i;

    // группа Грансостав
    i++;
//  k++;
    top_item [i] = new QStandardItem ("Грансостав");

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
            default: continue; // если заголовок не
        }
//      i++;
        k++;
        // основной текст
        cell = new QStandardItem (text);
        if (vertical) cell->setData (1, Qt::UserRole);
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
/*
    i++;
    top_item [i] = new QStandardItem ("Плотность");

    cell = new QStandardItem ("Ro S");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Ro");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Ro D");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
*/
    i++;
//  k++;
    top_item [i] = new QStandardItem ("Плотность\n(г/см3)");

    for (j=1; j<20; j++)
    {
        bool vertical = false;
        switch (j)
        {
            case  1: text = "Ro S"       ; vertical = true ; break;
            case  2: text = "Ro"         ; vertical = true ; break;
            case  3: text = "Ro D"       ; vertical = true ; break;
            default: continue; // если заголовок не
        }
//      i++;
        k++;
        // основной текст
        cell = new QStandardItem (text);
        if (vertical) cell->setData (1, Qt::UserRole);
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
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("e - Коэф. пористости");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("W - Влажность (%)");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("G - Степень влажности");
    top_item [i]->setData (1, Qt::UserRole);

    // группа Пределы пластичности
    i++;
    top_item [i] = new QStandardItem ("Пределы\nпластичности (%)");

    cell = new QStandardItem ("Граница\nтекучести\n");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
    cell = new QStandardItem ("Граница\nраскатывания\n");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();

    // Параметры lp, lL
    i++;
    top_item [i] = new QStandardItem ("lp - Число\nпластичности");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("lL - Показатель\nтекучести");
    top_item [i]->setData (1, Qt::UserRole);

    // Прочие геологические параметры
    i++;
    top_item [i] = new QStandardItem ("Сод. органич.");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("Стратиграф. инд.");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("Номер ИГЭ");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("Глуб. грунт. вод");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("Давл. от здания");
    top_item [i]->setData (1, Qt::UserRole);
    i++;
    top_item [i] = new QStandardItem ("Глуб. котлована");
    top_item [i]->setData (1, Qt::UserRole);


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
    top_item [i]->setData (1, Qt::UserRole);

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

    // группа 3-осное сжатие, недренированная прочность Cu
    i++;
    top_item [i] = new QStandardItem ("3-осное сжатие\n(Cu)");

    cell = new QStandardItem ("Cu");
    cell->setData (1, Qt::UserRole);
    l.push_back (cell);
    top_item [i]->appendColumn(l);
    l.clear();
/*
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
*/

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
}

#include "dm.h"
#include <QSqlQuery>
#include <QSqlDatabase>

TDataManager::TDataManager()
{
    // первоначальное обнуление элементов-указателей
    pTreeRootNode   = NULL;
    pTreeModel      = NULL;
    pTreeProxyModel = NULL;

    // формирование сигналов элемента Signals по появлению сигналов базы данных
    QObject :: connect (&DB, SIGNAL(SignalDBOpened ()), this, SIGNAL(SignalDBOpened ()));
    QObject :: connect (&DB, SIGNAL(SignalDBClosed ()), this, SIGNAL(SignalDBClosed ()));

    QObject :: connect (&DB, SIGNAL(SignalAddedRecObject      ()), this, SIGNAL(SignalAddedRecObject      ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecSkvazhina   ()), this, SIGNAL(SignalAddedRecSkvazhina   ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecProba       ()), this, SIGNAL(SignalAddedRecProba       ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecObrazec     ()), this, SIGNAL(SignalAddedRecObrazec     ()));

    QObject :: connect (&DB, SIGNAL(SignalDeletedRecObject    ()), this, SIGNAL(SignalDeletedRecObject    ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecSkvazhini ()), this, SIGNAL(SignalDeletedRecSkvazhini ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecProba     ()), this, SIGNAL(SignalDeletedRecProba     ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecObrazec   ()), this, SIGNAL(SignalDeletedRecObrazec   ()));

    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecObject    ()), this, SIGNAL(SignalUpdatedRecObject    ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecSkvazhini ()), this, SIGNAL(SignalUpdatedRecSkvazhini ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecProba     ()), this, SIGNAL(SignalUpdatedRecProba     ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecObrazec   ()), this, SIGNAL(SignalUpdatedRecObrazec   ()));

    QObject :: connect (&DB, SIGNAL(SignalReadedRecObject     ()), this, SIGNAL(SignalReadedRecObject     ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecSkvazhini  ()), this, SIGNAL(SignalReadedRecSkvazhini  ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecProba      ()), this, SIGNAL(SignalReadedRecProba      ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecObrazec    ()), this, SIGNAL(SignalReadedRecObrazec    ()));
}

TDataManager::~TDataManager()
{
    // уничтожаем элементы для работы с древовидною моделью
    if (pTreeRootNode   != NULL) delete (pTreeRootNode   );    pTreeRootNode   = NULL;
    if (pTreeProxyModel != NULL) delete (pTreeProxyModel );    pTreeProxyModel = NULL;
    if (pTreeModel      != NULL) delete (pTreeModel      );    pTreeModel      = NULL;
}

/*==================================================================*/
/*                 методы для работы с базою данных                 */
/*==================================================================*/


/*------------------------------------------------------------------*/
/* @brief SetDBFileName - Задание имени файла базы данных           */
/* @param s - имя файла базы данных                                 */
/*------------------------------------------------------------------*/
void TDataManager :: SetDBFileName (QString s)
{
    DB.SetFileName (s);
}
/*------------------------------------------------------------------*/
/* @brief GetDBFileName - Считывание имени файла базы данных        */
/* @return имя файла базы данных                                    */
/*------------------------------------------------------------------*/
QString TDataManager :: GetDBFileName ()
{
    return DB.GetFileName ();
}
/*------------------------------------------------------------------*/
/* @brief ConnectDB - Соединение с базою данных c использованием    */
/*                    ранее                                         */
/*                    введённого имени файла (см. SetDBFileName).   */
/* @return true если подключение произошло, false в противоположном */
/*                    случае                                        */
/*------------------------------------------------------------------*/
bool TDataManager :: ConnectDB     ()
{
    bool result = false;

    // предварительно отключаемся от базы данных если ранее уже
    // было произведено подключение
    DisconnectDB ();

    // устанавливаем соединение с базою данных
    result = DB.Connect ();

    if (!result) return false;

    // создаём элементы для работы с древовидною моделью
    pTreeRootNode   = new TDataBaseTreeNode  (0, trndtypeROOT);
    pTreeModel      = new TDataBaseTreeModel (0);

    // считывание данных из БД в корневой элемент
    // древовидной модели и её инициализация
    result = TreeReadAllObjects (pTreeRootNode);
    if (!result) return false;
    pTreeModel->SetRootNode (pTreeRootNode);
    pTreeModel->SetDataBase (&DB);

    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObject    ()), this, SIGNAL(SignalDataChangedObject    ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedSkvazhini ()), this, SIGNAL(SignalDataChangedSkvazhini ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedProba     ()), this, SIGNAL(SignalDataChangedProba     ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObrazec   ()), this, SIGNAL(SignalDataChangedObrazec   ()));

    // инициализация Proxy-модели для древовидной модели
    pTreeProxyModel = new TTreeSortFiltrModel  (/*this*/);
    pTreeProxyModel->setSourceModel (pTreeModel);
//  pTreeProxyModel->setDynamicSortFilter (true);

    // формирование сигнала подключении моделей
    emit SignalTreeModelOpened ();
    pTreeModel->EmitDataChanged ();
    // формирование сигнала о том, что произошло полное открытие
    // данных (открытие базы данных и подключение моделей)
    emit SignalDataOpened ();

    return true;
}
/*------------------------------------------------------------------*/
/* @brief ConnectDBWithDialog - Соединение с базою данных. Будет    */
/*                    открыт диалог выбора имени файла базы данных. */
/*                    Если ранее уже была открыта другая база дан-  */
/*                    ных, то будет сделан запрос, нужно ли её за-  */
/*                    крыть и открыть новую, либо же оставить всё   */
/*                    как есть.                                     */
/* @return true если произошло подключение к новой базе данных.     */
/*              если подключение не состоялось или было выбрано     */
/*              решение оставить уже существовавшее соединение,     */
/*              то будет возвращено false                           */
/*------------------------------------------------------------------*/
bool TDataManager :: ConnectDBWithDialog ()
{
    bool result = false;

    // предварительно отключаемся от базы данных если ранее уже
    // было произведено подключение
    DisconnectDB ();

    // устанавливаем соединение с базою данных
    result = DB.ConnectWithDialog ();

    if (!result) return false;

    // создаём элементы для работы с древовидною моделью
    pTreeRootNode   = new TDataBaseTreeNode  (0, trndtypeROOT);
    pTreeModel      = new TDataBaseTreeModel (0);

    // считывание данных из БД в корневой элемент
    // древовидной модели и её инициализация
    result = TreeReadAllObjects (pTreeRootNode);
    if (!result) return false;
    pTreeModel->SetRootNode (pTreeRootNode);
    pTreeModel->SetDataBase (&DB);

    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObject    ()), this, SIGNAL(SignalDataChangedObject    ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedSkvazhini ()), this, SIGNAL(SignalDataChangedSkvazhini ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedProba     ()), this, SIGNAL(SignalDataChangedProba     ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObrazec   ()), this, SIGNAL(SignalDataChangedObrazec   ()));

    // инициализация Proxy-модели для древовидной модели
    pTreeProxyModel = new TTreeSortFiltrModel  (/*this*/);
    pTreeProxyModel->setSourceModel (pTreeModel);
//  pTreeProxyModel->setDynamicSortFilter (true);

    // формирование сигнала подключении моделей
    emit SignalTreeModelOpened ();
    pTreeModel->EmitDataChanged ();
    // формирование сигнала о том, что произошло полное открытие
    // данных (открытие базы данных и подключение моделей)
    emit SignalDataOpened ();

    return true;
}
/*------------------------------------------------------------------*/
/* @brief DisconnectDB - Отcоединение от базы данных                */
/*------------------------------------------------------------------*/
void TDataManager :: DisconnectDB  ()
{
    // отсоединение от сигналов древовидной модели
    if (pTreeModel != NULL)
    {
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedObject    ()), this, SIGNAL(SignalDataChangedObject    ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedSkvazhini ()), this, SIGNAL(SignalDataChangedSkvazhini ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedProba     ()), this, SIGNAL(SignalDataChangedProba     ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedObrazec   ()), this, SIGNAL(SignalDataChangedObrazec   ()));
    }

    // закрываем открытые таблицы и модели
    // уничтожаем элементы для работы с древовидною моделью, если они
    // были созданы ранее
    if (pTreeProxyModel != NULL) delete (pTreeProxyModel );    pTreeProxyModel = NULL;
    if (pTreeModel      != NULL) delete (pTreeModel      );    pTreeModel      = NULL;
    if (pTreeRootNode   != NULL) delete (pTreeRootNode   );    pTreeRootNode   = NULL;

    // отключаемся от базы данных
    DB.Disconnect ();

    // формирование сигнала о том, что произошло полное закрытие
    // данных (отключение моделей и закрытие базы данных)
    emit SignalDataClosed ();

}
/*------------------------------------------------------------------*/
/* @brief IsConnectedDB - Проверка наличия соединения с базою       */
/*                        данных                                    */
/* @return true если в данный момент есть подключение к базе        */
/*                        данных, false в противоположном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: IsConnectedDB ()
{
    return DB.IsConnected ();
}
/*------------------------------------------------------------------*/


/*==================================================================*/
/*     методы работы с древовидною моделью представления данных     */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* @brief ResetFiltrForTreeModel - сброс фильтра над древовидной   */
/*        моделью (работает через proxy-модель)                    */
/*------------------------------------------------------------------*/
void TDataManager :: ResetFiltrForTreeModel  ()
{
    if (pTreeProxyModel != NULL)
    {
//      pTreeProxyModel->SetObjectFilter   (TProbaSortFiltrModel::fltrtypeNONE, "");
        pTreeProxyModel->SetObjectFilter   (0                                 , "");
        pTreeProxyModel->invalidate ();
    }
    return;
}
/*------------------------------------------------------------------*/
/* @brief SetFiltrForTreeModel - установка фильтра над древовидною */
/*        моделью (работает через proxy-модель)                    */
/* @param Type - тип фильтрации                                    */
/*        -  0 - фильтрация не используется                        */
/*        -  1 - показываются только узлы (объекты, скважины,      */
/*               пробы, образцы), объект которых имеет ID (в       */
/*               текстовом представлении), совпадающий со          */
/*               значением аргумента Text                          */
/*        -  2 - показываются только узлы, у которых объект имеет  */
/*               в названии подстроку - значение аргумента Text    */
/* @param Text - строка, используемая в фильтре                    */
/*------------------------------------------------------------------*/
void TDataManager :: SetFiltrForTreeModel    (int Type, QString Text)
{
    if (pTreeProxyModel != NULL)
    {
        pTreeProxyModel->SetObjectFilter    (Type, Text);
        pTreeProxyModel->invalidate ();
    }
    return;
}
/*------------------------------------------------------------------*/
/* @brief метод GetObjectFilterType считывает код типа фильтрации   */
/*       по объекту (работает через proxy-модель)                   */
/* @return значение типа int (TTreeSortFiltrModel::TFilterType),    */
/*      определяющее способ использования фильтра по объекту        */
/* <br> TTreeSortFiltrModel::fltrtypeNONE                           */
/*      (0) - отсутствие фильтрации                                 */
/* <br> TTreeSortFiltrModel::fltrtypeID_EQ                          */
/*      (1) - жёсткое равенство ИДЕНТИФИКАТОРА                      */
/*      объекта в текстовом представлении значению, переданному     */
/*      через параметр Text                                         */
/* <br> TTreeSortFiltrModel::fltrtypeNAME_EXP                       */
/*      (2) - наличие вхождения                                     */
/*      подстроки, переданной через параметр Text, в поле ИМЯ       */
/*      объекта                                                     */
/*------------------------------------------------------------------*/
int TDataManager :: GetObjectFilterType ()
{
    if (pTreeProxyModel == NULL) return 0;
    return pTreeProxyModel->GetObjectFilterType ();
}
/*------------------------------------------------------------------*/
/* @brief метод GetObjectFilterText считывает текст, используемый   */
/*        для фильтрации по объекту                                 */
/* @return значение типа QString. В зависимости от типа фильтра     */
/*       (см. GetObjectFilterType),                                 */
/*       текст фильтра используется либо как идентификатор объекта, */
/*       либо как часть имени                                       */
/*------------------------------------------------------------------*/
QString TDataManager :: GetObjectFilterText ()
{
    if (pTreeProxyModel == NULL) return "";
    return pTreeProxyModel->GetObjectFilterText ();
}

/*==================================================================*/
/*                  Внутренние (служебные) методы                   */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* считывание данных из БД в древовидную модель (начиная с          */
/* корневого элемента)                                              */
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllObjects (TDataBaseTreeNode *pParent)
{
    // проверка наличия связи с базою данных
    if (DB.IsConnected () != true) return false;

    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    // считывание данных из таблицы "objects"
    QSqlQuery *p_query = new QSqlQuery (DB.GetDB());
    QString query_string = "SELECT * FROM objects";
    bool result = p_query->exec (query_string);
    if (result == false) {return false;}

    // подсчитываем количество записей в таблице
    int query_size = 0;
    if (p_query->last ())
    {
        query_size = p_query->at() + 1;
    }
    if (query_size <= 0) {return false;}

    // становимся на первую запись
    p_query->first ();

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<query_size; i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordObject rec;
        rec.ID          = p_query->value(TDataBase::fldidxOBJECT_ID         ).toInt ();
        rec.NAME        = p_query->value(TDataBase::fldidxOBJECT_NAME       ).toString ();
        rec.DESCRIPTION = p_query->value(TDataBase::fldidxOBJECT_DESCRIPTION).toString ();
        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeOBJECT);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // считывание данных из таблицы "skvazhina" для данного объекта
        TreeReadAllSkvazhina (pTreeNode);

        // переходим на следующую запись
        p_query->next ();
    }
END:
    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllSkvazhina (TDataBaseTreeNode *pParent)
{
    // проверка наличия связи с базою данных
    if (DB.IsConnected () != true) return false;

    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    // получаем ID Родительского объекта
    int ParentID = pParent->GetID ();

    // считывание данных из таблицы "skvazhina" для данного объекта
    QSqlQuery *p_query = new QSqlQuery (DB.GetDB());
    QString query_string = "SELECT * FROM skvazhini WHERE OBJECT_ID=" + QString::number (ParentID);
    bool result = p_query->exec (query_string);
    if (result == false) {return false;}

    // подсчитываем количество записей в таблице
    int query_size = 0;
    if (p_query->last ())
    {
        query_size = p_query->at() + 1;
    }
    if (query_size <= 0) {return false;}

    // становимся на первую запись
    p_query->first ();

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<query_size; i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordSkvazhina rec;
        rec.ID             = p_query->value(TDataBase::fldidxSKVAZHINA_ID         ).toInt    ();
//      rec.OBJECT_ID      = p_query->value(TDataBase::fldidxSKVAZHINA_OBJECT_ID  ).toInt    ();
        rec.NAME           = p_query->value(TDataBase::fldidxSKVAZHINA_NAME       ).toString ();
        rec.DESCRIPTION    = p_query->value(TDataBase::fldidxSKVAZHINA_DESCRIPTION).toString ();
        rec.OBJECT_DATA.ID = p_query->value(TDataBase::fldidxSKVAZHINA_OBJECT_ID  ).toInt    ();
        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeSKVAZHINA);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // считывание данных из таблицы "proba" для данной скважины
        TreeReadAllProba (pTreeNode);

        // переходим на следующую запись
        p_query->next ();
    }
END:
    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllProba     (TDataBaseTreeNode *pParent)
{
    // проверка наличия связи с базою данных
    if (DB.IsConnected () != true) return false;

    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    // получаем ID Родительского объекта
    int ParentID = pParent->GetID ();

    // считывание данных из таблицы "proba" для данной скважины
    QSqlQuery *p_query = new QSqlQuery (DB.GetDB());
    QString query_string = "SELECT * FROM proba WHERE SKVAZHINA_ID=" + QString::number (ParentID);
    bool result = p_query->exec (query_string);
    if (result == false) {return false;}

    // подсчитываем количество записей в таблице
    int query_size = 0;
    if (p_query->last ())
    {
        query_size = p_query->at() + 1;
    }
    if (query_size <= 0) {return false;}

    // становимся на первую запись
    p_query->first ();

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<query_size; i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordProba rec;

        // Общие данные
        rec.ID            = p_query->value(TDataBase::fldidxPROBA_ID            ).toInt ();
//      rec.VEDOMOST_ID   = p_query->value(TDataBase::fldidxPROBA_VEDOMOST_ID   ).toInt ();
//      rec.VEDOMOST_NAME = p_query->value(TDataBase::fldidxPROBA_VEDOMOSTI_NAME).toString ();
//      rec.SKVAZHINA_ID  = p_query->value(TDataBase::fldidxPROBA_SKVAZHINA_ID  ).toInt ();
//      rec.SKVAZHINA_NAME= p_query->value(TDataBase::fldidxPROBA_SKVAZHINI_NAME).toString ();
        rec.PROBA_NAME    = p_query->value(TDataBase::fldidxPROBA_PROBA_NAME    ).toString ();
        rec.GRUNT_NAME    = p_query->value(TDataBase::fldidxPROBA_GRUNT_NAME    ).toString ();
        rec.SHURF_NAME    = p_query->value(TDataBase::fldidxPROBA_SHURF_NAME    ).toString ();
        rec.DEEP          = p_query->value(TDataBase::fldidxPROBA_DEEP          ).toDouble ();

        // Гранулометрический состав
        rec.GRAN_P10      = p_query->value(TDataBase::fldidxPROBA_GRAN_P10     ).toDouble ();
        rec.GRAN_10_5     = p_query->value(TDataBase::fldidxPROBA_GRAN_10_5    ).toDouble ();
        rec.GRAN_5_2      = p_query->value(TDataBase::fldidxPROBA_GRAN_5_2     ).toDouble ();
        rec.GRAN_2_1      = p_query->value(TDataBase::fldidxPROBA_GRAN_2_1     ).toDouble ();
        rec.GRAN_1_05     = p_query->value(TDataBase::fldidxPROBA_GRAN_1_05    ).toDouble ();
        rec.GRAN_05_025   = p_query->value(TDataBase::fldidxPROBA_GRAN_05_025  ).toDouble ();
        rec.GRAN_025_01   = p_query->value(TDataBase::fldidxPROBA_GRAN_025_01  ).toDouble ();
        rec.GRAN_01_005   = p_query->value(TDataBase::fldidxPROBA_GRAN_01_005  ).toDouble ();
        rec.GRAN_005_001  = p_query->value(TDataBase::fldidxPROBA_GRAN_005_001 ).toDouble ();
        rec.GRAN_001_0005 = p_query->value(TDataBase::fldidxPROBA_GRAN_001_0005).toDouble ();
        rec.GRAN_m0005    = p_query->value(TDataBase::fldidxPROBA_GRAN_M0005   ).toDouble ();

        // Плотность (г/см3)
        rec.RO_S = p_query->value(TDataBase::fldidxPROBA_RO_S).toDouble ();
        rec.RO   = p_query->value(TDataBase::fldidxPROBA_RO  ).toDouble ();
        rec.RO_D = p_query->value(TDataBase::fldidxPROBA_RO_D).toDouble ();

        // Прочие физ. параметры
        rec.PORIST_N = p_query->value(TDataBase::fldidxPROBA_PORIST_N).toDouble ();
        rec.PORIST_E = p_query->value(TDataBase::fldidxPROBA_PORIST_E).toDouble ();
        rec.WLAZHN_W = p_query->value(TDataBase::fldidxPROBA_WLAZHN_W).toDouble ();
        rec.WLAZHN_G = p_query->value(TDataBase::fldidxPROBA_WLAZHN_G).toDouble ();

        // Пластичность/Текучесть
        rec.PLAST_GR_TEK = p_query->value(TDataBase::fldidxPROBA_PLAST_GR_TEK).toDouble ();
        rec.PLAST_GR_RAS = p_query->value(TDataBase::fldidxPROBA_PLAST_GR_RAS).toDouble ();
        rec.PLAST_IP     = p_query->value(TDataBase::fldidxPROBA_PLAST_IP    ).toDouble ();
        rec.PLAST_IL     = p_query->value(TDataBase::fldidxPROBA_PLAST_IL    ).toDouble ();

        // доп. геологические параметры
        rec.ORG_CONT     = p_query->value(TDataBase::fldidxPROBA_ORG_CONT    ).toDouble ();
        rec.STRAT_IDX    = p_query->value(TDataBase::fldidxPROBA_STRAT_IDX   ).toDouble ();
        rec.IGE_NO       = p_query->value(TDataBase::fldidxPROBA_IGE_NO      ).toDouble ();
        rec.GRWATER_DEEP = p_query->value(TDataBase::fldidxPROBA_GRWATER_DEEP).toDouble ();
        rec.BUILD_PRESS  = p_query->value(TDataBase::fldidxPROBA_BUILD_PRESS ).toDouble ();
        rec.COTL_DEEP    = p_query->value(TDataBase::fldidxPROBA_COTL_DEEP   ).toDouble ();
/*
        // Результаты обработки
        rec.PRS3_FCE_C  = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_C ).toDouble ();
        rec.PRS3_FCE_FI = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_FI).toDouble ();
        rec.PRS3_FCE_E  = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_E ).toDouble ();
*/
        rec.SKVAZHINA_DATA.ID  = p_query->value(TDataBase::fldidxPROBA_SKVAZHINA_ID  ).toInt ();

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypePROBA);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // считывание данных из таблицы "proba" для данной скважины
        TreeReadAllObrazec (pTreeNode);

        // переходим на следующую запись
        p_query->next ();
    }
END:
    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllObrazec   (TDataBaseTreeNode *pParent)
{
    // проверка наличия связи с базою данных
    if (DB.IsConnected () != true) return false;

    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    // получаем ID Родительского объекта
    int ParentID = pParent->GetID ();

    // считывание данных из таблицы "exp_obrazcy" для данной пробы
    QSqlQuery *p_query = new QSqlQuery (DB.GetDB());
    QString query_string = "SELECT * FROM exp_obrazcy WHERE PROBA_ID=" + QString::number (ParentID);
    bool result = p_query->exec (query_string);
    if (result == false) {return false;}

    // подсчитываем количество записей в таблице
    int query_size = 0;
    if (p_query->last ())
    {
        query_size = p_query->at() + 1;
    }
    if (query_size <= 0) {return false;}

    // становимся на первую запись
    p_query->first ();

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<query_size; i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordObrazec rec;

        rec.ID              = p_query->value(TDataBase::fldidxOBRAZCY_ID             ).toInt      ();
//      rec.PROBA_ID        = p_query->value(TDataBase::fldidxOBRAZCY_PROBA_ID       ).toInt      ();
        rec.OBRAZEC_NO      = p_query->value(TDataBase::fldidxOBRAZCY_OBRAZEC_NO     ).toInt      ();
        rec.BEGIN_SIZE_H    = p_query->value(TDataBase::fldidxOBRAZCY_BEGIN_SIZE_H   ).toDouble   ();
        rec.BEGIN_SIZE_DIAM = p_query->value(TDataBase::fldidxOBRAZCY_BEGIN_SIZE_DIAM).toDouble   ();
        rec.DESCRIPTION     = p_query->value(TDataBase::fldidxOBRAZCY_DESCRIPTION    ).toString   ();
        rec.SIGMA3          = p_query->value(TDataBase::fldidxOBRAZCY_SIGMA3         ).toDouble   ();
        rec.EXPERIMENT_TYPE = p_query->value(TDataBase::fldidxOBRAZCY_EXPERIMENT_TYPE).toInt      ();
        rec.DATE            = p_query->value(TDataBase::fldidxOBRAZCY_DATE           ).toDateTime ();

        rec.PROBA_DATA.ID   = p_query->value(TDataBase::fldidxOBRAZCY_PROBA_ID       ).toInt ();

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeOBRAZEC);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // переходим на следующую запись
        p_query->next ();
    }
END:
    return true;
}
/*------------------------------------------------------------------*/



/*==================================================================*/
/* методы формирования новых записей для добавления в базу данных и */
/*                       древовидную модель                         */
/*==================================================================*/


/*------------------------------------------------------------------*/
/* @brief NewVoidRecordObject, NewVoidRecordSkvazhina,              */
/*        NewVoidRecordProba, NewVoidRecordObrazec                  */
/*        Готовит данные для нового пустого элемента, являющегося   */
/*        дочерним для элемента с указанным модельным индексом      */
/* @param ParentNodeIndex - модельный индекс Родительского объекта  */
/*        в основной (не Proxy) древовидной модели.                 */
/*        Если параметр равен 0 или некорректен или указывает на    */
/*        элемент несоответствующего типа, возвращается false       */
/* @param Data - данные элемента                                    */
/* @return true если нет ошибок, false в противном случае           */
/*------------------------------------------------------------------*/
//  bool NewVoidRecord          (QModelIndex ParentNodeIndex, QVariant &Data);
bool TDataManager :: NewVoidRecordObject    (                             TDBTableRecordObject    &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewObject ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.ID          = new_rec_idx;
    Data.NAME        = "Новый объект";
    Data.DESCRIPTION = "";

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data)
{
    if (pTreeModel == 0   ) return false;
    if (!DB.IsConnected ()) return false;

    // проверяем, что Родительский элемент нужного типа
    TDataBaseTreeNodeType parent_type = (TDataBaseTreeNodeType) pTreeModel->data (ParentNodeIndex, trrltypeTYPE).toInt ();
    if (parent_type != trndtypeOBJECT) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewSkvazhina ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.ID          = new_rec_idx;
    Data.NAME        = "Новая скважина";
    Data.DESCRIPTION = "";

    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordObject object_data = parent_data.value <TDBTableRecordObject> ();

    // записываем данные Родительского элемента в новую запись
    Data.OBJECT_DATA = object_data;

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data)
{
    if (pTreeModel == 0   ) return false;
    if (!DB.IsConnected ()) return false;

    // проверяем, что Родительский элемент нужного типа
    TDataBaseTreeNodeType parent_type = (TDataBaseTreeNodeType) pTreeModel->data (ParentNodeIndex, trrltypeTYPE).toInt ();
    if (parent_type != trndtypeSKVAZHINA) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProba ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.ID         = new_rec_idx;
    Data.PROBA_NAME = "Новый монолит"; ///< Лаб. № пробы
//  Data.SHURF_NAME = ""           ; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
    Data.DEEP       = 0.0; ///< Глубина отбора образца, м
    Data.GRUNT_NAME = "неопределён"; ///< Наименование грунта

    Data.GRAN_P10      = 0.0; ///< Гранулометрический состав (в %): > 10 мм
    Data.GRAN_10_5     = 0.0; ///< Гранулометрический состав (в %): 10 - 5 мм
    Data.GRAN_5_2      = 0.0; ///< Гранулометрический состав (в %): 5 - 2 мм
    Data.GRAN_2_1      = 0.0; ///< Гранулометрический состав (в %): 2 - 1 мм
    Data.GRAN_1_05     = 0.0; ///< Гранулометрический состав (в %): 1 - 0,5 мм
    Data.GRAN_05_025   = 0.0; ///< Гранулометрический состав (в %): 0,5 - 0,25 мм
    Data.GRAN_025_01   = 0.0; ///< Гранулометрический состав (в %): 0,25 - 0,10 мм
    Data.GRAN_01_005   = 0.0; ///< Гранулометрический состав (в %): 0,10 - 0,05 мм
    Data.GRAN_005_001  = 0.0; ///< Гранулометрический состав (в %): 0,05 - 0,01 мм
    Data.GRAN_001_0005 = 0.0; ///< Гранулометрический состав (в %): 0,01-0,005 мм
    Data.GRAN_m0005    = 0.0; ///< Гранулометрический состав (в %): < 0,005 мм

    Data.RO_S = 0.0; ///< Плотность частиц грунта, г/см3
    Data.RO   = 0.0; ///< Плотность грунта, г/см3
    Data.RO_D = 0.0; ///< Плотность сухого грунта, г/см3

    Data.PORIST_N = 0.0; ///< Пористость (%)
    Data.PORIST_E = 0.0; ///< Коэф. пористости
    Data.WLAZHN_W = 0.0; ///< Влажность, %
    Data.WLAZHN_G = 0.0; ///< Степень влажности

    Data.PLAST_GR_TEK = 0.0; ///< пределы пластичности (%): граница текучести
    Data.PLAST_GR_RAS = 0.0; ///< пределы пластичности (%): граница раскатывания
    Data.PLAST_IP     = 0.0; ///< число пластичности Ip
    Data.PLAST_IL     = 0.0; ///< показатель текучести IL

    Data.ORG_CONT     = 0.0; ///< содержание органического вещества
    Data.STRAT_IDX    = 0.0; ///< стратиграфический индекс
    Data.IGE_NO       = 0.0; ///< номер ИГЭ
    Data.GRWATER_DEEP = 0.0; ///< глубина грунтовых вод
    Data.BUILD_PRESS  = 0.0; ///< давление от здания
    Data.COTL_DEEP    = 0.0; ///< глубина котлована

    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordSkvazhina skvazhina_data = parent_data.value <TDBTableRecordSkvazhina> ();

    // записываем данные Родительского элемента в новую запись
    Data.SKVAZHINA_DATA = skvazhina_data;
    Data.SHURF_NAME     = skvazhina_data.NAME; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data)
{
    if (pTreeModel == 0   ) return false;
    if (!DB.IsConnected ()) return false;

    // проверяем, что Родительский элемент нужного типа
    TDataBaseTreeNodeType parent_type = (TDataBaseTreeNodeType) pTreeModel->data (ParentNodeIndex, trrltypeTYPE).toInt ();
    if (parent_type != trndtypePROBA) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewObrazec ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.ID              = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.OBRAZEC_NO      = 0          ; ///< номер образца
    Data.BEGIN_SIZE_H    = 0.0        ; ///< размер образца (высота ) до проведения эксперимента
    Data.BEGIN_SIZE_DIAM = 0.0        ; ///< размер образца (диаметр) до проведения эксперимента
    Data.DESCRIPTION     = ""         ; ///< пояснение
    Data.SIGMA3          = 0.0        ; ///< sigma 3
    Data.EXPERIMENT_TYPE = 0          ; ///< тип эксперимента (код типа)
    Data.DATE            = QDateTime::currentDateTime (); ///< дата проведения эксперимента над данным образцом

    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Data.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец

    return true;
}
/*------------------------------------------------------------------*/


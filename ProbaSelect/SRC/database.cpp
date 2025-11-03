#include <QtCore>
#include <QSqlQuery>
#include <QString>
#include <QtWidgets>
#include <QDialog>
#include <QMessageBox>
#include <QFileDialog>
#include "database.h"



/*==================================================================*/
/*                   Конструкторы и в деструкторы                   */
/*==================================================================*/


/*------------------------------------------------------------------*/
/* конструктор                                                      */
/*------------------------------------------------------------------*/
TDataBase :: TDataBase ()
{
    DBconstructor ();
}
/*------------------------------------------------------------------*/
/* деструктор                                                       */
/*------------------------------------------------------------------*/
TDataBase :: ~TDataBase ()
{
    DBdestructor ();
}

/*------------------------------------------------------------------*/
/* функция для использования в конструкторе -                       */
/* инициализация всех элементов для работы с базою данных           */
/*------------------------------------------------------------------*/
void TDataBase :: DBconstructor ()
{
    DB = QSqlDatabase :: addDatabase ("QSQLITE", "LigaDBProbaSelect");

    // отключаемся от базы данных
    DB.close ();

    // сбрасываем флаг наличия соединения
    DBIsConnected = false;
}
/*------------------------------------------------------------------*/
/* функция для использования в деструкторе -                        */
/* деинициализация всех элементов для работы с базою данных         */
/*------------------------------------------------------------------*/
void TDataBase :: DBdestructor  ()
{
    // отключаемся от базы данных
    Disconnect ();
}
/*------------------------------------------------------------------*/



/*==================================================================*/
/*     Методы для установки соединения с БД и отключения от неё     */
/*==================================================================*/



/*------------------------------------------------------------------*/
/* @brief SetFileName - Задание имени файла базы данных             */
/* @param s - имя файла базы данных                                 */
/*------------------------------------------------------------------*/
void    TDataBase :: SetFileName (QString s)
{
    DBFileName = s;
}
/*------------------------------------------------------------------*/
/* @brief GetFileName - Считывание имени файла базы данных          */
/* @return имя файла базы данных                                    */
/*------------------------------------------------------------------*/
QString TDataBase :: GetFileName ()
{
    return DBFileName;
}
/*------------------------------------------------------------------*/
/* @brief Connect   - Соединение с базою данных c использованием    */
/*                    ранее введённого имени файла (см.             */
/*                    SetDBFileName).                               */
/* @return true если подключение произошло, false в противоположном */
/*         случае                                                   */
/*------------------------------------------------------------------*/
bool TDataBase :: Connect     ()
{
    bool result;

    // предварительно закрываем БД, если она была открыта
    Disconnect  ();

    // открытие базы данных
    DB.setDatabaseName (DBFileName);
    result = DB.open ();

    // устанавливаем значение флага наличия подключения
    DBIsConnected = result;

    // формируем сигнал о том, что база данных открыта (произведено подсоединение от БД)
    if (DBIsConnected) emit SignalDBOpened ();

    return result;
}

/*------------------------------------------------------------------*/
/* @brief ConnectWithDialog   - Соединение с базою данных. Будет    */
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
bool TDataBase :: ConnectWithDialog ()
{   /*
VAR: */
    bool result;
    int  result_dlg;
    QString filename;
    QMessageBox msgBox;
    QString     wrn;
BEGIN:

    result = false;

    // проверяем, если соединение с БД уже установлено, то сообщение об
    // этом и запрос пользователю, нужно ли закрыть текущую базу данных
    // и открыть новую, либо же оставить всё как есть
    if (IsConnected ())
    {
        /* запрос пользователю: закрыть текущую БД и продолжить открытие новой или оставить всё как есть */
        wrn = "Внимание!\nСейчас открыта БД";
        wrn = wrn + "\n\"" + GetFileName () + "\"";
        msgBox.setText (wrn);
        msgBox.setInformativeText ("Ок - Закрыть её и открыть другую БД\nCancel - оставить открытой текущую БД");
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Question);
        msgBox.setDefaultButton   (QMessageBox::Ok);
        result_dlg = msgBox.exec(); // собственно выполнение запроса пользователю
        if (result_dlg != QMessageBox::Ok) goto END;
        Disconnect ();
    }

    /* выбор файла открываемой базы данных */
    filename = QFileDialog :: getOpenFileName (Q_NULLPTR, QString ("Открыть базу данных"),
                                               QDir::currentPath(),
                                               QString ("sqlite Files (*.sqlite2 *.sqlite3)"));
    if (filename.isEmpty()) goto END;

    /* открытие файла с БД */
    SetFileName (filename);
    result = Connect ();
END:
    return result;
}

/*------------------------------------------------------------------*/
/* @brief Disconnect - Отcоединение от базы данных                  */
/*------------------------------------------------------------------*/
void TDataBase :: Disconnect  ()
{
    // отключаемся от базы данных
    DB.close ();

    // сбрасываем флаг наличия соединения
    DBIsConnected = false;

    // формируем сигнал о том, что база данных закрыта (произведено отсоединение от БД)
    emit SignalDBClosed ();
}
/*------------------------------------------------------------------*/
/* @brief IsConnected - Проверка наличия соединения с базою         */
/*        данных                                                    */
/* @return true если в данный момент есть подключение к базе        */
/*        данных, false в противоположном случае                    */
/*------------------------------------------------------------------*/
bool TDataBase :: IsConnected ()
{
    return DBIsConnected;
}
/*------------------------------------------------------------------*/
/* @brief GetDB - Получение элемента, позволяющего использовать     */
/*        базу данных                                               */
/* @warning                                                         */
/* !!!ATT!!! данная функция скорее всего не потребуется             */
/*------------------------------------------------------------------*/
QSqlDatabase TDataBase :: GetDB ()
{
    return DB;
}
/*------------------------------------------------------------------*/



/*==================================================================*/
/*    методы для добавления/удаления/правки записей в базе данных   */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* Формирование нового уникального индекса для добавления           */
/* записей в таблицу                                                */
/*------------------------------------------------------------------*/
int TDataBase :: GetIdxForInsertRecord (
                                        QString TableName  ,  // имя таблицы, в которую планируется добавить новую запись
                                        QString IDFieldName   // имя поля, содержащего числовой индекс (primaty key)
                                       )
{
    if (!IsConnected ()) return -1;

    QSqlQuery *pQueryInsert = new QSqlQuery (DB);
    int new_idx;
    bool res;
    QString query;

    /* запрос для вычисления нового уникального ID */
//  if (this->QueryObjectsSize == 0) new_idx = 1;
//  else
    {
        query = "SELECT MAX(" + IDFieldName + ") FROM " + TableName;
        res = pQueryInsert->exec (query);
        if (!res) new_idx = 1;
        pQueryInsert->first ();
        new_idx = pQueryInsert->value (0).toInt () + 1;
    }

    return new_idx;
}

/*------------------------------------------------------------------*/
/* @brief AddRecObject   - добавление нового объекта в базу данных  */
/* @param pData          - указатель на структуру данных объекта    */
/*                         (должна существовать в памяти)           */
/*                         В поле ID структуры в случае успешного   */
/*                         добавления будет находиться ID добавлен- */
/*                         ного объекта.                            */
/* @return               - true если запись добавлена в базу        */
/*                         данных,  false в противоположном случае. */
/*------------------------------------------------------------------*/
bool TDataBase :: AddRecObject (TDBTableRecordObject *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}

    /* формирование нового уникального индекса для нового объекта */
//  pData->ID = GetIdxForInsertRecord ("objects", "ID");
    if (pData->ID <= 0   ) {result = false; goto END;}

    /* добавление нового объекта в базу данных */
    p_query = new QSqlQuery (DB);

    query_string = "INSERT INTO objects (ID, NAME, DESCRIPTION) VALUES (";
    query_string = query_string + QString::number (pData->ID) + ", ";
    query_string = query_string + "\"" + pData->NAME        + "\"" + ", ";
    query_string = query_string + "\"" + pData->DESCRIPTION + "\"" + ")" ;

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalAddedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief AddRecSkvazhina   - добавление новой скважины в базу дан- */
/*                         ных                                      */
/* @param pData          - указатель на структуру данных скважины   */
/*                         (должна существовать в памяти).          */
/*                         В структуре присутствует подструктура    */
/*                         OBJECT_DATA, где                         */
/*                         находится описание объекта, к которому   */
/*                         принадлежит новая скважина. Как минимум  */
/*                         поле ID должно быть заполнено - там      */
/*                         должен быть записан ID объекта.          */
/*                         В поле ID основной структуры в случае    */
/*                         успешного добавления будет находиться ID */
/*                         добавленной скважины.                    */
/* @return               - true если запись добавлена в базу        */
/*                         данных false в противоположном случае.   */
/*------------------------------------------------------------------*/
bool TDataBase :: AddRecSkvazhina (TDBTableRecordSkvazhina *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}

    /* формирование нового уникального индекса для нового объекта */
//  pData->ID = GetIdxForInsertRecord ("skvazhini", "ID");
    if (pData->ID <= 0   ) {result = false; goto END;}

    /* добавление нового объекта в базу данных */
    p_query = new QSqlQuery (DB);

    query_string = "INSERT INTO skvazhini (ID, OBJECT_ID, NAME, DESCRIPTION) VALUES (";
    query_string = query_string + QString::number (pData->ID            ) + ", ";
    query_string = query_string + QString::number (pData->OBJECT_DATA.ID) + ", ";
    query_string = query_string + "\"" + (pData->NAME       ) + "\""  + ", ";
    query_string = query_string + "\"" + (pData->DESCRIPTION) + "\""  ;
    query_string = query_string + ")";

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalAddedRecSkvazhina ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief AddRecProba    - добавление новой пробы в базу данных     */
/* @param pData          - указатель на структуру данных пробы      */
/*                         (должна существовать в памяти).          */
/*                         В структуре присутствует подструктура    */
/*                         SKVAZHINA_DATA, где                      */
/*                         находится описание скважины, к которой   */
/*                         относится новая проба. Как минимум поле  */
/*                         ID должно быть заполнено - там           */
/*                         должен быть записан ID скважины.         */
/*                         В поле ID основной структуры в случае    */
/*                         успешного добавления будет находиться ID */
/*                         добавленной пробы.                       */
/* @return               - true если запись добавлена в базу        */
/*                         данных, false в противоположном случае.  */
/*------------------------------------------------------------------*/
bool TDataBase :: AddRecProba (TDBTableRecordProba *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}

    /* формирование нового уникального индекса для нового объекта */
//  pData->ID = GetIdxForInsertRecord ("proba", "ID");
    if (pData->ID <= 0   ) {result = false; goto END;}

    /* добавление нового объекта в базу данных */
    p_query = new QSqlQuery (DB);

    query_string = "INSERT INTO proba (";
//  query_string = query_string + "ID         , VEDOMOST_ID , PROBA_NAME  , SHURF_NAME   , DEEP      , GRUNT_NAME , ";
    query_string = query_string + "ID         , SKVAZHINA_ID, PROBA_NAME  , SHURF_NAME   , DEEP      , GRUNT_NAME , ";
    query_string = query_string + "GRAN_P10   , GRAN_10_5   , GRAN_5_2    , GRAN_2_1     , GRAN_1_05 , GRAN_05_025, ";
    query_string = query_string + "GRAN_025_01, GRAN_01_005 , GRAN_005_001, GRAN_001_0005, GRAN_m0005, ";
    query_string = query_string + "RO_S, RO, RO_D, PORIST_N , PORIST_E, WLAZHN_W, WLAZHN_G, ";
    query_string = query_string + "PLAST_GR_TEK, PLAST_GR_RAS, PLAST_IP, PLAST_IL, ";
    query_string = query_string + "ORG_CONT, STRAT_IDX, IGE_NO, GRWATER_DEEP, BUILD_PRESS, COTL_DEEP  ";
//	query_string = query_string + "ORG_CONT, STRAT_IDX, IGE_NO, GRWATER_DEEP, BUILD_PRESS, COTL_DEEP, ";
//	query_string = query_string + "PRS3_FCE_C, PRS3_FCE_FI, PRS3_FCE_E";
    query_string = query_string + ") VALUES (";
    query_string = query_string + QString::number (pData->ID           ) + ", ";
//  query_string = query_string + QString::number (pData->VEDOMOST_ID  ) + ", ";
//  query_string = query_string + QString::number (pData->SKVAZHINA_ID ) + ", ";
    query_string = query_string + QString::number (pData->SKVAZHINA_DATA.ID) + ", ";
    query_string = query_string + "\"" + (pData->PROBA_NAME)     + "\""  + ", ";
    query_string = query_string + "\"" + (pData->SHURF_NAME)     + "\""  + ", ";
    query_string = query_string + QString::number (pData->DEEP         ) + ", ";
    query_string = query_string + "\"" + (pData->GRUNT_NAME)     + "\""  + ", ";
    query_string = query_string + QString::number (pData->GRAN_P10     ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_10_5    ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_5_2     ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_2_1     ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_1_05    ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_05_025  ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_025_01  ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_01_005  ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_005_001 ) + ", ";
    query_string = query_string + QString::number (pData->GRAN_001_0005) + ", ";
    query_string = query_string + QString::number (pData->GRAN_m0005   ) + ", ";
    query_string = query_string + QString::number (pData->RO_S         ) + ", ";
    query_string = query_string + QString::number (pData->RO           ) + ", ";
    query_string = query_string + QString::number (pData->RO_D         ) + ", ";
    query_string = query_string + QString::number (pData->PORIST_N     ) + ", ";
    query_string = query_string + QString::number (pData->PORIST_E     ) + ", ";
    query_string = query_string + QString::number (pData->WLAZHN_W     ) + ", ";
    query_string = query_string + QString::number (pData->WLAZHN_G     ) + ", ";

    query_string = query_string + QString::number (pData->PLAST_GR_TEK ) + ", ";
    query_string = query_string + QString::number (pData->PLAST_GR_RAS ) + ", ";
    query_string = query_string + QString::number (pData->PLAST_IP     ) + ", ";
    query_string = query_string + QString::number (pData->PLAST_IL     ) + ", ";
    query_string = query_string + QString::number (pData->ORG_CONT     ) + ", ";
    query_string = query_string + QString::number (pData->STRAT_IDX    ) + ", ";
    query_string = query_string + QString::number (pData->IGE_NO       ) + ", ";
    query_string = query_string + QString::number (pData->GRWATER_DEEP ) + ", ";
    query_string = query_string + QString::number (pData->BUILD_PRESS  ) + ", ";
    query_string = query_string + QString::number (pData->COTL_DEEP    ) + "  "; // ", ";
/*
    query_string = query_string + QString::number (pData->PRS3_FCE_C   ) + ", ";
    query_string = query_string + QString::number (pData->PRS3_FCE_FI  ) + ", ";
    query_string = query_string + QString::number (pData->PRS3_FCE_E   ) + "  ";
*/
    query_string = query_string + ")";

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalAddedRecProba ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief AddRecObrazec  - добавление нового образца (описателя    */
/*                         данных эксперимента) в базу данных       */
/* @param pData          - указатель на структуру данных образца    */
/*                         (должна существовать в памяти).          */
/*                         В структуре присутствует подструктура    */
/*                         PROBA_DATA, где                          */
/*                         находится описание скважины, к которой   */
/*                         относится новая проба. Как минимум поле  */
/*                         ID должно быть заполнено - там           */
/*                         должен быть записан ID пробы.            */
/*                         В поле ID основной структуры в случае    */
/*                         успешного добавления будет находиться ID */
/*                         добавленного образца.                    */
/* @return               - true если запись добавлена в базу        */
/*                         данных, false в противоположном случае.  */
/*------------------------------------------------------------------*/
bool TDataBase :: AddRecObrazec (TDBTableRecordObrazec *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}

    /* формирование нового уникального индекса для нового объекта */
//  pData->ID = GetIdxForInsertRecord ("exp_obrazcy", "ID");
    if (pData->ID <= 0   ) {result = false; goto END;}

    /* добавление нового объекта в базу данных */
    p_query = new QSqlQuery (DB);

    /* запрос для добавления записи */
    query_string = "INSERT INTO exp_obrazcy (ID, PROBA_ID, OBRAZEC_NO, BEGIN_SIZE_H, BEGIN_SIZE_DIAM, ";
    query_string = query_string + "DESCRIPTION, SIGMA3, EXPERIMENT_TYPE, DATE) VALUES (";
    query_string = query_string + QString::number (pData->ID             ) + ", ";
    query_string = query_string + QString::number (pData->PROBA_DATA.ID  ) + ", ";
    query_string = query_string + QString::number (pData->OBRAZEC_NO     ) + ", ";
    query_string = query_string + QString::number (pData->BEGIN_SIZE_H   ) + ", ";
    query_string = query_string + QString::number (pData->BEGIN_SIZE_DIAM) + ", ";
    query_string = query_string + "\"" + (pData->DESCRIPTION) + "\""       + ", ";
    query_string = query_string + QString::number (pData->SIGMA3         ) + ", ";
    query_string = query_string + QString::number (pData->EXPERIMENT_TYPE) + ", ";
    query_string = query_string + "\"" + (pData->DATE.toString ()) + "\"";
    query_string = query_string + ")";

//  query_string = query_string + ")";

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalAddedRecObrazec ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}


/*------------------------------------------------------------------*/
/* @brief DelRecObject   - удаление объекта из базы данных          */
/* @param pData          - указатель на структуру данных объекта    */
/*                         (должна существовать в памяти).          */
/*                         Достаточно, чтобы было заполнено только  */
/*                         поле ID объекта.                         */
/* @return               - true если запись удалена из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: DelRecObject (TDBTableRecordObject *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* удаление существующего объекта из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "DELETE FROM objects WHERE ID=";
    query_string = query_string + QString::number (pData->ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если удаление из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если удаление из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalDeletedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief DelRecSkvazhina - удаление скважины из базы данных        */
/* @param pData          - указатель на структуру данных скважины   */
/*                         (должна существовать в памяти).          */
/*                         Достаточно, чтобы было заполнено только  */
/*                         поле ID скважины.                        */
/* @return               - true если запись удалена из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: DelRecSkvazhina (TDBTableRecordSkvazhina *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* удаление существующей скважины из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "DELETE FROM skvazhini WHERE ID=";
    query_string = query_string + QString::number (pData->ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если удаление из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если удаление из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalDeletedRecSkvazhini ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief DelRecProba    - удаление пробы из базы данных            */
/* @param pData          - указатель на структуру данных пробы      */
/*                         (должна существовать в памяти).          */
/*                         Достаточно, чтобы было заполнено только  */
/*                         поле ID пробы.                           */
/* @return               - true если запись удалена из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: DelRecProba (TDBTableRecordProba *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* удаление существующей пробы из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "DELETE FROM proba WHERE ID=";
    query_string = query_string + QString::number (pData->ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если удаление из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если удаление из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalDeletedRecProba ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief DelRecObrazec  - удаление образца (описателя данных       */
/*                         эксперимента) из базы данных             */
/* @param pData          - указатель на структуру данных образца    */
/*                         (должна существовать в памяти).          */
/*                         Достаточно, чтобы было заполнено только  */
/*                         поле ID образца.                         */
/* @return               - true если запись удалена из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: DelRecObrazec (TDBTableRecordObrazec *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* удаление существующего образца из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "DELETE FROM exp_obrazcy WHERE ID=";
    query_string = query_string + QString::number (pData->ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если удаление из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если удаление из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalDeletedRecObrazec ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}

/*------------------------------------------------------------------*/
/* @brief UpdRecObject   - изменение значений в данных существу-    */
/*                         ющего объекта в базе данных              */
/* @param pData          - указатель на структуру данных объекта    */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID объекта. Значения остальных полей,    */
/*                         относящихся к объекту, также попадут в   */
/*                         базу данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись в базе данных изменена, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: UpdRecObject (TDBTableRecordObject *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* изменение значений данных объекта в базе данных */
    p_query = new QSqlQuery (DB);

    query_string = "UPDATE objects SET ID=" + QString::number (pData->ID) + ", ";
//  query_string = query_string + "DATE=\"" + argDateTime.toString () + "\", ";
    query_string = query_string + "NAME=\"" + pData->NAME + "\", ";
    query_string = query_string + "DESCRIPTION=\"" + pData->DESCRIPTION + "\" " + "WHERE ID=" + QString::number (pData->ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalUpdatedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief UpdRecSkvazhina   - изменение значений в данных           */
/*                         существующей скважины в базе данных      */
/* @param pData          - указатель на структуру данных скважины   */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID скважины. Значения остальных полей,   */
/*                         относящихся к скважине, также попадут в  */
/*                         базу данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись в базе данных изменена, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: UpdRecSkvazhina (TDBTableRecordSkvazhina *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* изменение значений данных скважины в базе данных */
    p_query = new QSqlQuery (DB);

    query_string = "UPDATE skvazhini SET ";
    query_string = query_string + "ID="          + QString::number (pData->ID            )     + ", ";
    query_string = query_string + "OBJECT_ID="   + QString::number (pData->OBJECT_DATA.ID)     + ", ";
    query_string = query_string + "NAME="        + "\"" + (pData->NAME           ) + "\"" + ", ";
    query_string = query_string + "DESCRIPTION=" + "\"" + (pData->DESCRIPTION    ) + "\"" + " " ;
    query_string = query_string + "WHERE ";
    query_string = query_string + "ID="          + QString::number (pData->ID       );
    query_string = query_string + " AND ";
    query_string = query_string + "OBJECT_ID="   + QString::number (pData->OBJECT_DATA.ID);

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalUpdatedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief UpdRecProba    - изменение значений в данных              */
/*                         существующей пробы в базе данных         */
/* @param pData          - указатель на структуру данных пробы      */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID пробы. Значения остальных полей,      */
/*                         относящихся к пробе, также попадут в     */
/*                         базу данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись в базе данных изменена, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: UpdRecProba (TDBTableRecordProba *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* изменение значений данных пробы в базе данных */
    p_query = new QSqlQuery (DB);

    query_string = "UPDATE proba SET ";
    query_string = query_string + "ID="                + QString::number (pData->ID           ) + ", ";
//  query_string = query_string + "VEDOMOST_ID="       + QString::number (pData->VEDOMOST_ID  ) + ", ";
//  query_string = query_string + "SKVAZHINA_ID="      + QString::number (pData->SKVAZHINA_ID ) + ", ";
    query_string = query_string + "SKVAZHINA_ID="      + QString::number (pData->SKVAZHINA_DATA.ID) + ", ";
    query_string = query_string + "PROBA_NAME="        + "\"" + (pData->PROBA_NAME)     + "\""  + ", ";
    query_string = query_string + "SHURF_NAME="        + "\"" + (pData->SHURF_NAME)     + "\""  + ", ";
    query_string = query_string + "DEEP="              + QString::number (pData->DEEP         ) + ", ";
    query_string = query_string + "GRUNT_NAME="        + "\"" + (pData->GRUNT_NAME)     + "\""  + ", ";
    query_string = query_string + "GRAN_P10="          + QString::number (pData->GRAN_P10     ) + ", ";
    query_string = query_string + "GRAN_10_5="         + QString::number (pData->GRAN_10_5    ) + ", ";
    query_string = query_string + "GRAN_5_2="          + QString::number (pData->GRAN_5_2     ) + ", ";
    query_string = query_string + "GRAN_2_1="          + QString::number (pData->GRAN_2_1     ) + ", ";
    query_string = query_string + "GRAN_1_05="         + QString::number (pData->GRAN_1_05    ) + ", ";
    query_string = query_string + "GRAN_05_025="       + QString::number (pData->GRAN_05_025  ) + ", ";
    query_string = query_string + "GRAN_025_01="       + QString::number (pData->GRAN_025_01  ) + ", ";
    query_string = query_string + "GRAN_01_005="       + QString::number (pData->GRAN_01_005  ) + ", ";
    query_string = query_string + "GRAN_005_001="      + QString::number (pData->GRAN_005_001 ) + ", ";
    query_string = query_string + "GRAN_001_0005="     + QString::number (pData->GRAN_001_0005) + ", ";
    query_string = query_string + "GRAN_m0005="        + QString::number (pData->GRAN_m0005   ) + ", ";
    query_string = query_string + "RO_S="              + QString::number (pData->RO_S         ) + ", ";
    query_string = query_string + "RO="                + QString::number (pData->RO           ) + ", ";
    query_string = query_string + "RO_D="              + QString::number (pData->RO_D         ) + ", ";
    query_string = query_string + "PORIST_N="          + QString::number (pData->PORIST_N     ) + ", ";
    query_string = query_string + "PORIST_E="          + QString::number (pData->PORIST_E     ) + ", ";
    query_string = query_string + "WLAZHN_W="          + QString::number (pData->WLAZHN_W     ) + ", ";
    query_string = query_string + "WLAZHN_G="          + QString::number (pData->WLAZHN_G     ) + ", ";

    query_string = query_string + "PLAST_GR_TEK="      + QString::number (pData->PLAST_GR_TEK ) + ", ";
    query_string = query_string + "PLAST_GR_RAS="      + QString::number (pData->PLAST_GR_RAS ) + ", ";
    query_string = query_string + "PLAST_IP    ="      + QString::number (pData->PLAST_IP     ) + ", ";
    query_string = query_string + "PLAST_IL    ="      + QString::number (pData->PLAST_IL     ) + ", ";
    query_string = query_string + "ORG_CONT    ="      + QString::number (pData->ORG_CONT     ) + ", ";
    query_string = query_string + "STRAT_IDX   ="      + QString::number (pData->STRAT_IDX    ) + ", ";
    query_string = query_string + "IGE_NO      ="      + QString::number (pData->IGE_NO       ) + ", ";
    query_string = query_string + "GRWATER_DEEP="      + QString::number (pData->GRWATER_DEEP ) + ", ";
    query_string = query_string + "BUILD_PRESS ="      + QString::number (pData->BUILD_PRESS  ) + ", ";
    query_string = query_string + "COTL_DEEP   ="      + QString::number (pData->COTL_DEEP    ) + "  "; //", ";
/*
    query_string = query_string + "PRS3_FCE_C="        + QString::number (pData->PRS3_FCE_C   ) + ", ";
    query_string = query_string + "PRS3_FCE_FI="       + QString::number (pData->PRS3_FCE_FI  ) + ", ";
    query_string = query_string + "PRS3_FCE_E="        + QString::number (pData->PRS3_FCE_E   ) + "  ";
*/
    query_string = query_string + "WHERE ";
    query_string = query_string + "ID="           + QString::number (pData->ID          );
/*
    query_string = query_string + " AND ";
//  query_string = query_string + "VEDOMOST_ID="  + QString::number (pData->VEDOMOST_ID );
    query_string = query_string + "SKVAZHINA_ID=" + QString::number (pData->SKVAZHINA_DATA.ID);
*/
    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalUpdatedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief UpdRecObrazec   - изменение значений в данных существу-   */
/*                         ющего образца (описателя данных экспе-   */
/*                         римента) в базе данных                   */
/* @param pData          - указатель на структуру данных образца    */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID образца. Значения остальных полей,    */
/*                         относящихся к образцу, также попадут в   */
/*                         базу данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись в базе данных изменена, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: UpdRecObrazec (TDBTableRecordObrazec *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* изменение значений данных образца в базе данных */
    p_query = new QSqlQuery (DB);

    query_string = "UPDATE exp_obrazcy SET ";
    query_string = query_string + "ID="                + QString::number (pData->ID             ) + ", ";
//  query_string = query_string + "VEDOMOST_ID="       + QString::number (pData->VEDOMOST_ID    ) + ", ";
//  query_string = query_string + "SKVAZHINA_ID="      + QString::number (pData->SKVAZHINA_ID   ) + ", ";
    query_string = query_string + "PROBA_ID="          + QString::number (pData->PROBA_DATA.ID  ) + ", ";
    query_string = query_string + "OBRAZEC_NO="        + QString::number (pData->OBRAZEC_NO     ) + ", ";
    query_string = query_string + "BEGIN_SIZE_H="      + QString::number (pData->BEGIN_SIZE_H   ) + ", ";
    query_string = query_string + "BEGIN_SIZE_DIAM="   + QString::number (pData->BEGIN_SIZE_DIAM) + ", ";
    query_string = query_string + "DESCRIPTION="       + "\"" + (pData->DESCRIPTION)      + "\""  + ", ";
    query_string = query_string + "SIGMA3="            + QString::number (pData->SIGMA3         ) + ", ";
    query_string = query_string + "EXPERIMENT_TYPE="   + QString::number (pData->EXPERIMENT_TYPE) + ", ";
    query_string = query_string + "DATE="              + "\"" + (pData->DATE.toString())  + "\""  + "  ";

    query_string = query_string + "WHERE ";
    query_string = query_string + "ID="                + QString::number (pData->ID          );

    query_result = p_query->exec (query_string);
    delete p_query;

    /* если добавление в базу данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* если добавление в базу данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalUpdatedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief GetRecObject   - считывание значений данных существующего */
/*                         объекта в базе данных                    */
/* @param pData          - указатель на структуру данных объекта    */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID объекта. Значения остальных полей,    */
/*                         относящихся к объекту, будут считаны из  */
/*                         базы данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись считана из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: GetRecObject (TDBTableRecordObject *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;
    int        query_size  ;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* считывание значений данных объекта из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "SELECT * FROM objects WHERE ID=" + QString::number (pData->ID);
    query_result = p_query->exec (query_string);

    /* если считывание из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* подсчитываем количество записей в таблице */
    query_size = 0;
    if (p_query->last ()) query_size = p_query->at() + 1;
    if (query_size <= 0) {return false;}

    /* становимся на первую считанную запись (она, по-хорошему, должна быть единственною) */
    p_query->first ();

    /* запись считанных данных в структуру данных */
    pData->ID          = p_query->value(fldidxOBJECT_ID         ).toInt ();
    pData->NAME        = p_query->value(fldidxOBJECT_NAME       ).toString ();
    pData->DESCRIPTION = p_query->value(fldidxOBJECT_DESCRIPTION).toString ();

    /* удаление запроса */
    delete p_query;

    /* если чтение из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalReadedRecObject ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief GetRecSkvazhina   - считывание значений данных существу-  */
/*                         ющей скважины в базе данных              */
/* @param pData          - указатель на структуру данных скважины   */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID скважины. Значения остальных полей,   */
/*                         относящихся к скважине, будут считаны из */
/*                         базы данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись считана из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: GetRecSkvazhina (TDBTableRecordSkvazhina *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;
    int        query_size  ;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* считывание значений данных скважины из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "SELECT * FROM skvazhini WHERE ID=" + QString::number (pData->ID);
    query_result = p_query->exec (query_string);

    /* если считывание из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* подсчитываем количество записей в таблице */
    query_size = 0;
    if (p_query->last ()) query_size = p_query->at() + 1;
    if (query_size <= 0) {return false;}

    /* становимся на первую считанную запись (она, по-хорошему, должна быть единственною) */
    p_query->first ();

    /* запись считанных данных в структуру данных */
    pData->ID             = p_query->value(fldidxSKVAZHINA_ID         ).toInt ();
    pData->OBJECT_DATA.ID = p_query->value(fldidxSKVAZHINA_OBJECT_ID  ).toInt ();
    pData->NAME           = p_query->value(fldidxSKVAZHINA_NAME       ).toString ();
    pData->DESCRIPTION    = p_query->value(fldidxSKVAZHINA_DESCRIPTION).toString ();

    /* удаление запроса */
    delete p_query;

    /* если чтение из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalReadedRecSkvazhini ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief GetRecProba    - считывание значений данных существующей  */
/*                         пробы в базе данных                      */
/* @param pData          - указатель на структуру данных пробы      */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID пробы. Значения остальных полей,      */
/*                         относящихся к пробе, будут считаны из    */
/*                         базы данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись считана из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: GetRecProba (TDBTableRecordProba *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;
    int        query_size  ;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* считывание значений данных пробы из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "SELECT * FROM proba WHERE ID=" + QString::number (pData->ID);
    query_result = p_query->exec (query_string);

    /* если считывание из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* подсчитываем количество записей в таблице */
    query_size = 0;
    if (p_query->last ()) query_size = p_query->at() + 1;
    if (query_size <= 0) {return false;}

    /* становимся на первую считанную запись (она, по-хорошему, должна быть единственною) */
    p_query->first ();

    /* запись считанных данных в структуру данных */
    /* Общие данные */
    pData->ID            = p_query->value(fldidxPROBA_ID            ).toInt ();
//  pData->VEDOMOST_ID   = p_query->value(fldidxPROBA_VEDOMOST_ID   ).toInt ();
//  pData->VEDOMOST_NAME = p_query->value(fldidxPROBA_VEDOMOSTI_NAME).toString ();
//  pData->SKVAZHINA_ID  = p_query->value(fldidxPROBA_SKVAZHINA_ID  ).toInt ();
//  pData->SKVAZHINA_NAME= p_query->value(fldidxPROBA_SKVAZHINI_NAME).toString ();
    pData->SKVAZHINA_DATA.ID  = p_query->value(fldidxPROBA_SKVAZHINA_ID).toInt ();
    pData->PROBA_NAME    = p_query->value(fldidxPROBA_PROBA_NAME    ).toString ();
    pData->SHURF_NAME    = p_query->value(fldidxPROBA_SHURF_NAME    ).toString ();
    pData->DEEP          = p_query->value(fldidxPROBA_DEEP          ).toDouble ();
    pData->GRUNT_NAME    = p_query->value(fldidxPROBA_GRUNT_NAME    ).toString ();

    /* Гранулометрический состав */
    pData->GRAN_P10      = p_query->value(fldidxPROBA_GRAN_P10     ).toDouble ();
    pData->GRAN_10_5     = p_query->value(fldidxPROBA_GRAN_10_5    ).toDouble ();
    pData->GRAN_5_2      = p_query->value(fldidxPROBA_GRAN_5_2     ).toDouble ();
    pData->GRAN_2_1      = p_query->value(fldidxPROBA_GRAN_2_1     ).toDouble ();
    pData->GRAN_1_05     = p_query->value(fldidxPROBA_GRAN_1_05    ).toDouble ();
    pData->GRAN_05_025   = p_query->value(fldidxPROBA_GRAN_05_025  ).toDouble ();
    pData->GRAN_025_01   = p_query->value(fldidxPROBA_GRAN_025_01  ).toDouble ();
    pData->GRAN_01_005   = p_query->value(fldidxPROBA_GRAN_01_005  ).toDouble ();
    pData->GRAN_005_001  = p_query->value(fldidxPROBA_GRAN_005_001 ).toDouble ();
    pData->GRAN_001_0005 = p_query->value(fldidxPROBA_GRAN_001_0005).toDouble ();
    pData->GRAN_m0005    = p_query->value(fldidxPROBA_GRAN_M0005   ).toDouble ();

    /* Плотность (г/см3) */
    pData->RO_S = p_query->value(fldidxPROBA_RO_S).toDouble ();
    pData->RO   = p_query->value(fldidxPROBA_RO  ).toDouble ();
    pData->RO_D = p_query->value(fldidxPROBA_RO_D).toDouble ();

    /* Прочие физ. параметры */
    pData->PORIST_N = p_query->value(fldidxPROBA_PORIST_N).toDouble ();
    pData->PORIST_E = p_query->value(fldidxPROBA_PORIST_E).toDouble ();
    pData->WLAZHN_W = p_query->value(fldidxPROBA_WLAZHN_W).toDouble ();
    pData->WLAZHN_G = p_query->value(fldidxPROBA_WLAZHN_G).toDouble ();

    /* Пластичность/Текучесть */
    pData->PLAST_GR_TEK = p_query->value(fldidxPROBA_PLAST_GR_TEK).toDouble ();
    pData->PLAST_GR_RAS = p_query->value(fldidxPROBA_PLAST_GR_RAS).toDouble ();
    pData->PLAST_IP     = p_query->value(fldidxPROBA_PLAST_IP    ).toDouble ();
    pData->PLAST_IL     = p_query->value(fldidxPROBA_PLAST_IL    ).toDouble ();

    /* доп. геологические параметры */
    pData->ORG_CONT     = p_query->value(fldidxPROBA_ORG_CONT    ).toDouble ();
    pData->STRAT_IDX    = p_query->value(fldidxPROBA_STRAT_IDX   ).toDouble ();
    pData->IGE_NO       = p_query->value(fldidxPROBA_IGE_NO      ).toDouble ();
    pData->GRWATER_DEEP = p_query->value(fldidxPROBA_GRWATER_DEEP).toDouble ();
    pData->BUILD_PRESS  = p_query->value(fldidxPROBA_BUILD_PRESS ).toDouble ();
    pData->COTL_DEEP    = p_query->value(fldidxPROBA_COTL_DEEP   ).toDouble ();

    /* Результаты обработки */
/*
    pData->PRS3_FCE_C  = p_rec_query->value(fldidxPROBA_PRS3_FCE_C ).toDouble ();
    pData->PRS3_FCE_FI = p_rec_query->value(fldidxPROBA_PRS3_FCE_FI).toDouble ();
    pData->PRS3_FCE_E  = p_rec_query->value(fldidxPROBA_PRS3_FCE_E ).toDouble ();
*/
    /* удаление запроса */
    delete p_query;

    /* если чтение из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalReadedRecProba ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/* @brief GetRecObrazec   - считывание значений данных существу-    */
/*                         ющего образца (описателя данных экспери- */
/*                         мента) в базе данных                     */
/* @param pData          - указатель на структуру данных образца    */
/*                         (должна существовать в памяти).          */
/*                         Обязательно должно быть заполнено поле   */
/*                         ID образца. Значения остальных полей,    */
/*                         относящихся к образцу, будут считаны из  */
/*                         базы данных (перезаписав ранее имевшиеся */
/*                         значения).                               */
/* @return               - true если запись считана из базы данных, */
/*                         false в противоположном случае.          */
/*------------------------------------------------------------------*/
bool TDataBase :: GetRecObrazec (TDBTableRecordObrazec *pData)
{   /*
VAR: */

    bool result = false;

    QSqlQuery *p_query;
    bool       query_result;
    QString    query_string;
    int        query_size  ;
    QString    time_string ;

BEGIN:

    if (!IsConnected ()) {result = false; goto END;}
    if (pData->ID <= 0 ) {result = false; goto END;}

    /* считывание значений данных образца из базы данных */
    p_query = new QSqlQuery (DB);

    query_string = "SELECT * FROM exp_obrazcy WHERE ID=" + QString::number (pData->ID);
    query_result = p_query->exec (query_string);

    /* если считывание из базы данных не прошло, то возвращаем отрицательный результат */
    if (!query_result) {result = false; goto END;}

    /* подсчитываем количество записей в таблице */
    query_size = 0;
    if (p_query->last ()) query_size = p_query->at() + 1;
    if (query_size <= 0) {return false;}

    /* становимся на первую считанную запись (она, по-хорошему, должна быть единственною) */
    p_query->first ();

    /* запись считанных данных в структуру данных */
    pData->ID              = p_query->value(fldidxOBRAZCY_ID             ).toInt ();
    pData->PROBA_DATA.ID   = p_query->value(fldidxOBRAZCY_PROBA_ID       ).toInt ();
    pData->OBRAZEC_NO      = p_query->value(fldidxOBRAZCY_OBRAZEC_NO     ).toInt ();
    pData->DESCRIPTION     = p_query->value(fldidxOBRAZCY_DESCRIPTION    ).toString ();
    pData->EXPERIMENT_TYPE = p_query->value(fldidxOBRAZCY_EXPERIMENT_TYPE).toInt ();
    time_string            = p_query->value(fldidxOBRAZCY_DATE           ).toString ();
    pData->DATE            = QDateTime::fromString (time_string);
    pData->BEGIN_SIZE_DIAM = p_query->value(fldidxOBRAZCY_BEGIN_SIZE_DIAM).toDouble ();
    pData->BEGIN_SIZE_H    = p_query->value(fldidxOBRAZCY_BEGIN_SIZE_H   ).toDouble ();
    pData->SIGMA3          = p_query->value(fldidxOBRAZCY_SIGMA3         ).toDouble ();


    /* удаление запроса */
    delete p_query;

    /* если чтение из базы данных прошло успешно, то формируем соответствующий сигнал */
    emit SignalReadedRecObrazec ();

    /* результат выполнения - положительный */
    result = true;

END:

    return result;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/// @name методы формирования индексов для создаваемых новых записей в базе данных
/// @{

/// @brief GetIdxForNewObject возвращает индекс для новой записи в таблицу objects
/// @return значение индекса новой записи (число большее 0) или -1, если создать индекс невозможно
int TDataBase :: GetIdxForNewObject    ()
{
    return GetIdxForInsertRecord ("objects", "ID");
}
/// @brief GetIdxForNewSkvazhina возвращает индекс для новой записи в таблицу skvazhini
/// @return значение индекса новой записи (число большее 0) или -1, если создать индекс невозможно
int TDataBase :: GetIdxForNewSkvazhina ()
{
    return GetIdxForInsertRecord ("skvazhini", "ID");
}
/// @brief GetIdxForNewProba возвращает индекс для новой записи в таблицу proba
/// @return значение индекса новой записи (число большее 0) или -1, если создать индекс невозможно
int TDataBase :: GetIdxForNewProba     ()
{
    return GetIdxForInsertRecord ("proba", "ID");
}
/// @brief GetIdxForNewObrazec возвращает индекс для новой записи в таблицу exp_obrazcy
/// @return значение индекса новой записи (число большее 0) или -1, если создать индекс невозможно
int TDataBase :: GetIdxForNewObrazec   ()
{
    return GetIdxForInsertRecord ("exp_obrazcy", "ID");
}

/// @}

/*------------------------------------------------------------------*/


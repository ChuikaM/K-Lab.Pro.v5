/**
  ******************************************************************
  * @file    datamanaer_interface.h
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 06.03.2018
  * @date    last update : 02.02.2022
  * @brief   LigaProc
  * @details include-file for interface of plugin functionality
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef DATAMANAGER_INTERFACE_H
#define DATAMANAGER_INTERFACE_H

#include <QtCore>
#include <QString>
#include <QtPlugin>
#include <QWidget>
//#include <QSqlTableModel>
#include <QStandardItemModel>

//#include "datatablestruct.h"    // since 31.01.2022 changed to basestruct.h
//#include "datasignals.h"        // since 31.01.2022 changed to basesignals.h
//#include "reportparams.h"
#include "basestruct.h"
#include "basesignals.h"


/*==================================================================*/
/// \brief Библиотека (класс) DataManager - составная часть ПО Liga.
///        Библиотека предоставляет методы и Widget-ы для ведения
///        хранилища данных обрабатывающей программы.
class DataManagerPluginInterface
{
public:
    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    DataManagerPluginInterface () {}
    /// @brief - деструктор
    virtual ~DataManagerPluginInterface () {}

    /// @brief About - Get text message about this plugin
    virtual QString About () = 0;

    /// @brief SetPluginDocDirectory - установка пути к директории с
    /// документацией к Plugin.
    /// @details Директория с документацией
    /// содержит поддиректории GOST, USERS_MANUAL и, возможно другие.
    /// Сама директория может называться по-разному (например,
    /// DOC, PluginDoc и т.д.). Данный метод требуется чтобы
    /// указать имя используемой директории с документацией и
    /// её местонахождение.
    /// @param aDocDir - путь к директории, включая её имя
    virtual void SetPluginDocDirectory (QDir aDocDir) = 0;

    /// @brief GetPluginDocDirectory - узнать текущие используемые
    /// имя и путь директории с документацией Plugin.
    /// @see @ref SetPluginDocDirectory
    /// @return Путь и имя директории с документацией на Plugin
    virtual QDir GetPluginDocDirectory () = 0;


    /// \brief SetDebugLevel - установка уровня (глубины) отладочной печати
    /// \details По умолчанию установлен уровень 1 - печать только смаой
    ///          общей информации по основным интерфейсным функциям Plugin-а.
    ///          Если задать уровень 0, то отладочная печать производиться не будет
    /// \param a_Level - уровень отладочной печати
    virtual void SetDebugLevel (int a_Level) = 0;

    /// \brief GetDebugLevel - возвращает уровень отладочной печати
    /// \return текущий уровень отладочной печати
    virtual int  GetDebugLevel (           ) = 0;

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы для работы с базою данных
    /// @{

    /// @brief SetDBFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    virtual void    SetDBFileName (QString s) = 0;
    /// @brief GetDBFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    virtual QString GetDBFileName () = 0;
    /// \brief GetDBDirPath - возвращает полный абсолютный путь к месту
    ///        расположения хранилища данных (файла базы данных)
    /// \return если БД не выбрана (не вызывался метод SetDBFileName), то
    ///        возвращает пустую строку. Если БД выбрана, то возвращает
    ///        полный абсолютный путь к ней (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    virtual QString GetDBDirPath  () = 0;
    /// @brief SetFileArchieveDirPath - Задание пути к месту расположения
    ///        файлового хранилища (архивных файлов с данными экспериментов)
    /// @param Path - путь
    /// @return - true если путь успешно установлен, false в противном случае
    virtual bool    SetFileArchieveDirPath  (QString Path) = 0;
    /// \brief GetFileArchieveDirPath - возвращает полный абсолютный путь
    ///        к месту расположения файлового хранилища (архивных файлов
    ///        с данными экспериментов)
    /// \return если место хранения файлового архива не выбрано (не
    ///         вызывался метод SetFileArchieveDirPath), то
    ///        возвращает пустую строку. Иначе возвращает
    ///        полный абсолютный путь к архиву (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    virtual QString GetFileArchieveDirPath  () = 0;
    /// @brief SetReportsDirPath - Задание пути к месту расположения
    ///        хранилища отчётов (файлов с отчётами)
    /// @param Path - путь
    /// @return - true если путь успешно установлен, false в противном случае
    virtual bool    SetReportsDirPath  (QString Path) = 0;
    /// \brief GetReportsDirPath - возвращает полный абсолютный путь
    ///        к месту расположения хранилища отчётов (файлов
    ///        с отчётами)
    /// \return если место хранения отчётов не выбрано (не
    ///         вызывался метод SetReportsDirPath), то
    ///        возвращает пустую строку. Иначе возвращает
    ///        полный абсолютный путь к хранилищу отчётов (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    virtual QString GetReportsDirPath  () = 0;
    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    virtual bool ConnectDB     () = 0;
    /// @brief ConnectDBWithDialog - Соединение с базою данных. Будет
    ///                    открыт диалог выбора имени файла базы данных.
    ///                    Если ранее уже была открыта другая база дан-
    ///                    ных, то будет сделан запрос, нужно ли её за-
    ///                    крыть и открыть новую, либо же оставить всё
    ///                    как есть.
    /// @return true если произошло подключение к новой базе данных.
    ///              если подключение не состоялось или было выбрано
    ///              решение оставить уже существовавшее соединение,
    ///              то будет возвращено false
    virtual bool ConnectDBWithDialog () = 0;
    /// @brief DisconnectDB - Отcоединение от базы данных
    virtual void DisconnectDB  () = 0;
    /// @brief IsConnectedDB - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    virtual bool IsConnectedDB () = 0;
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    /// @warning
    /// !!!ATT!!! данная функция скорее всего не потребуется
//  QSqlDatabase GetDB ();
    /// @brief CreateDB - создание новой пустой базы данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если создание произошло, false в противоположном случае
    virtual bool CreateDB () = 0;
    /// @brief DBStructureUpdate - обновление структуры базы данных по
    ///        сценарию, заданному в специальном командном файле
    /// @param CommandFileName - полное имя командного файла со сценарием обновления
    /// @param ErrText         - сообщение об ошибке. Если в процессе обновления
    ///                          ошибок не возникло, то будет содержать пустую строку
    /// @return true если обновление прошло успешно, false в противоположном случае
//  virtual bool DBStructureUpdate (QString CommandFileName) = 0;
    virtual bool DBStructureUpdate (QString CommandFileName, QString &ErrText) = 0;
    /// \brief GetDBStructureVersion - считывание версии структуры текущей
    ///        открытой БД. Если БД не открыта, то argMajor и argMinor
    ///        будут установлены в 0
    virtual void GetDBStructureVersion  (int &argMajor, int &argMinor) = 0;
    /// @brief DBMakeBackup - создание резервной копии базы данных (файла БД).
    ///                       Будет выдан диалог выбора имени для резервной
    ///                       копии, после чего произведена попытка резервного
    ///                       копирования. В случае успешного копирования
    ///                       возвращается результат true. При ошибке снова
    ///                       выдаётся диалог выбора имени и все действия повторяются.
    ///                       Повтор производится пока либо не произойдёт успешное
    ///                       копирование либо пока пользователь в диалоге не
    ///                       нажмёт Отмену.
    /// @param BackupDBName - выбранное имя для резервной копии
    /// @param ErrText      - текст сообщения об ошибке
    /// @return true если резервное копирование прошло успешно, false в
    ///         противоположном случае (пользователь нажал Отмену)
    virtual bool DBMakeBackup (QString &BackupDBName, QString &ErrText) = 0;
    /// @brief DBCompare - сравнение данных текущей БД с данными из другой БД
    ///                       Будет выдан диалог выбора сравниваемой БД
    ///                       после чего произведена попытка сравнения.
    /// @param DBNameToCompare - имя базы, с которой будет сравниваться текущая
    /// @param DataCompareResult  - резултат сравнения данных:
    ///                  0 - данные совпадают
    ///                  1 - в текущей БД больше данных (в пределах
    ///                      совпадения структур)
    ///                 -1 - в текущей БД больше данных (в пределах
    ///                      совпадения структур)
    ///                  2 - не совпадают значения
    /// @param VersionCompareResult  - резултат сравнения версий структуры:
    ///                  0 - версии структуры обеих баз данных совпадают
    ///                  1 - в текущей БД версия выше
    ///                 -1 - в текущей БД версия ниже
    /// @param ResultText - текст результата сравнения или сообщения об ошибке
    /// @return true если удалось провести сравнение, false в
    ///         противоположном случае (пользователь нажал Отмену, другие
    ///         возможные ошибки)
    virtual bool DBCompare (QString &DBNameToCompare, int &VersionCompareResult, int &DataCompareResult, QString &ResultText) = 0;
    /// @brief DBRestoreFromBackup - восстановление базы данных из
    ///                       резервной копии.
    ///                       Будет выдан диалог выбора резервной копии,
    ///                       после чего произведена попытка
    ///                       восстановления. В случае успеха
    ///                       возвращается результат true. При ошибке снова
    ///                       выдаётся диалог выбора имени и все действия повторяются.
    ///                       Повтор производится пока либо не произойдёт успешное
    ///                       восстановление либо пока пользователь в диалоге не
    ///                       нажмёт Отмену.
    /// @param BackupDBName - выбранное имя для резервной копии
    /// @param ErrText      - текст сообщения об ошибке
    /// @return true если восстановление прошло успешно, false в
    ///         противоположном случае (пользователь нажал Отмену)
    virtual bool DBRestoreFromBackup (QString &BackupDBName, QString &ErrText) = 0;

    /// @brief GetDBSignals - доступ к объекту типа TDBSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях базы данных
//  virtual TDBSignals * GetDBSignals () = 0;

    /// @brief GetBaseSignals - доступ к объекту типа TBaseSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях
    virtual TBaseSignals * GetBaseSignals () = 0;


    virtual int     DBGetLastErrCode () = 0;
    virtual QString DBGetLastErrText () = 0;

    /*------------------------------------------------------------------*/
    /* @brief DBGetRecXXXX   - считывание значений данных существующей  */
    /*                         записи (объекта/скважины/пробы/образца)  */
    /*                         в базе данных                            */
    /* @param p_data         - указатель на структуру данных записи     */
    /*                         (должна существовать в памяти).          */
    /*                         Обязательно должно быть заполнено поле   */
    /*                         ID записи. Значения остальных полей,     */
    /*                         относящихся к записи, будут считаны из   */
    /*                         базы данных (перезаписав ранее имевшиеся */
    /*                         значения).                               */
    /* @return               - true если запись считана из базы данных, */
    /*                         false в противоположном случае.          */
    /*------------------------------------------------------------------*/
/*
    virtual bool DBGetRecObject             (TDBTableRecordObject             *p_data) = 0;
    virtual bool DBGetRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) = 0;
    virtual bool DBGetRecProba              (TDBTableRecordProba              *p_data) = 0;
    virtual bool DBGetRecObrazec            (TDBTableRecordObrazec            *p_data) = 0;
*/
#ifdef __DELETED_FRAGMENT__
    virtual bool DBGetRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) = 0;
#endif /*__DELETED_FRAGMENT__*/

    virtual bool DBGetRecObject             (TBaseRecordObject   *p_data) = 0;
    virtual bool DBGetRecBorehole           (TBaseRecordBorehole *p_data) = 0;
    virtual bool DBGetRecMonolith           (TBaseRecordMonolith *p_data) = 0;
    virtual bool DBGetRecSpecimen           (TBaseRecordSpecimen *p_data) = 0;


    /*------------------------------------------------------------------*/
    /* @brief UpdRecXXXX     - изменение значений в данных              */
    /*                         существующей записи (объекта/скважины/   */
    /*                         скважины/пробы/образца) в базе данных    */
    /* @param p_data         - указатель на структуру данных записи     */
    /*                         (должна существовать в памяти).          */
    /*                         Обязательно должно быть заполнено поле   */
    /*                         ID записи. Значения остальных полей,     */
    /*                         относящихся к записи, также попадут в    */
    /*                         базу данных (перезаписав ранее имевшиеся */
    /*                         значения).                               */
    /* @return               - true если запись в базе данных изменена, */
    /*                         false в противоположном случае.          */
    /*------------------------------------------------------------------*/
/*
    virtual bool DBUpdRecObject             (TDBTableRecordObject             *p_data) = 0;
    virtual bool DBUpdRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) = 0;
    virtual bool DBUpdRecProba              (TDBTableRecordProba              *p_data) = 0;
    virtual bool DBUpdRecObrazec            (TDBTableRecordObrazec            *p_data) = 0;
*/
#ifdef __DELETED_FRAGMENT__
    virtual bool DBUpdRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) = 0;
#endif /*__DELETED_FRAGMENT__*/

    virtual bool DBUpdRecObject             (TBaseRecordObject   *p_data) = 0;
    virtual bool DBUpdRecBorehole           (TBaseRecordBorehole *p_data) = 0;
    virtual bool DBUpdRecMonolith           (TBaseRecordMonolith *p_data) = 0;
    virtual bool DBUpdRecSpecimen           (TBaseRecordSpecimen *p_data) = 0;

    /*------------------------------------------------------------------*/
    /* @brief DelRecXXXX     - удаление записи (объекта/скважины/пробы/ */
    /*                         образца) из базы данных                  */
    /* @param pData          - указатель на структуру данных записи     */
    /*                         (должна существовать в памяти).          */
    /*                         Достаточно, чтобы было заполнено только  */
    /*                         поле ID записи.                          */
    /* @return               - true если запись удалена из базы данных, */
    /*                         false в противоположном случае.          */
    /*------------------------------------------------------------------*/
/*
    virtual bool DBDelRecObject             (TDBTableRecordObject             *p_data) = 0;
    virtual bool DBDelRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) = 0;
    virtual bool DBDelRecProba              (TDBTableRecordProba              *p_data) = 0;
    virtual bool DBDelRecObrazec            (TDBTableRecordObrazec            *p_data) = 0;
*/
#ifdef __DELETED_FRAGMENT__
    virtual bool DBDelRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) = 0;
#endif /*__DELETED_FRAGMENT__*/

    virtual bool DBDelRecObject             (TBaseRecordObject   *p_data) = 0;
    virtual bool DBDelRecBorehole           (TBaseRecordBorehole *p_data) = 0;
    virtual bool DBDelRecMonolith           (TBaseRecordMonolith *p_data) = 0;
    virtual bool DBDelRecSpecimen           (TBaseRecordSpecimen *p_data) = 0;

    /*------------------------------------------------------------------*/
    /* @brief AddRecXXXX     - добавление новой записи (объекта/скважи- */
    /*                         ны/пробы/образца) в базу данных          */
    /* @param pData          - указатель на структуру данных записи     */
    /*                         (должна существовать в памяти).          */
    /*                         В структуре записей 2-го уровня и ниже   */
    /*                         (скважины/пробы/образца, т. t., всех     */
    /*                         кроме объекто) присутствует подструктура */
    /*                         YYYY_DATA, где находится описание записи */
    /*                         родительского уровня, к которой          */
    /*                         относится данная создаваемая запись. Как */
    /*                         минимум поле ID должно быть заполнено -  */
    /*                         там должен быть записан ID записи Роди-  */
    /*                         тельского уровня.                        */
    /*                         В поле ID основной структуры в случае    */
    /*                         успешного добавления будет находиться ID */
    /*                         добавленной записи.                      */
    /* @return               - true если запись добавлена в базу        */
    /*                         данных, false в противоположном случае.  */
    /*------------------------------------------------------------------*/
/*
    virtual bool DBAddRecObject             (TDBTableRecordObject             *p_data) = 0;
    virtual bool DBAddRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) = 0;
    virtual bool DBAddRecProba              (TDBTableRecordProba              *p_data) = 0;
    virtual bool DBAddRecObrazec            (TDBTableRecordObrazec            *p_data) = 0;
*/
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    virtual bool DBAddRecObject             (TBaseRecordObject   *p_data) = 0;
    virtual bool DBAddRecBorehole           (TBaseRecordBorehole *p_data) = 0;
    virtual bool DBAddRecMonolith           (TBaseRecordMonolith *p_data) = 0;
    virtual bool DBAddRecSpecimen           (TBaseRecordSpecimen *p_data) = 0;

    /// @}
    
    /*------------------------------------------------------------------*/
    /// @name методы работы с древовидною моделью представления данных
    /// @{

    /// @brief GetpTreeModel - получение ссылки на древовидную модель данных
    /// @return ссылка на древовидную модель данных
    virtual QAbstractItemModel * GetpTreeModel      () = 0;
    /// @brief GetpTreeProxyModel - получение ссылки на proxy-модель - обёртку
    ///        над древовидной моделью данных, которая обеспечивает необходимую
    ///        фильтрацию и сортировку
    /// @return ссылка proxy-модель
    virtual QSortFilterProxyModel * GetpTreeProxyModel () = 0;

    /// @brief ResetFiltrForTreeModel - сброс фильтра над древовидной моделью
    ///        (работает через proxy-модель)
    virtual void ResetFiltrForTreeModel  () = 0;
    /// @brief SetFiltrForTreeModel - установка фильтра над древовидною моделью
    ///        (работает через proxy-модель)
    /// @param Type - тип фильтрации
    ///        -  0 - фильтрация не используется
    ///        -  1 - показываются только узлы (объекты, скважины, пробы, образцы),
    ///               объект которых имеет ID (в текстовом представлении), совпада-
    ///               ющий со значением аргумента Text
    ///        -  2 - показываются только узлы, у которых объект имеет в названии
    ///               подстроку - значение аргумента Text
    /// @param Text - строка, используемая в фильтре
    virtual void SetFiltrForTreeModel    (int Type, QString Text) = 0;
    /// @brief метод GetObjectFilterType считывает код типа фильтрации
    ///        по объекту (работает через proxy-модель)
    /// @return значение типа int (TTreeSortFiltrModel::TFilterType), определяющее способ использования фильтра по объекту
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    virtual int GetObjectFilterType () = 0;
    /// @brief метод GetObjectFilterText считывает текст, используемый для фильтрации по объекту
    /// @return значение типа QString. В зависимости от типа фильтра (см. GetObjectFilterType),
    ///         текст фильтра используется либо как идентификатор объекта, либо как часть имени
    virtual QString GetObjectFilterText () = 0;

    /// \brief AddWithDialogObject -
    ///        добавление нового объекта с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    virtual bool AddWithDialogObject (QModelIndex &Idx) = 0;
    /// \brief AddWithDialogSkvazhina -
    ///        добавление новой скважины с выдачей диалога
    ///        редактирования её записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели объекта, к
    ///        которому относится скважина
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    virtual bool AddWithDialogSkvazhina (QModelIndex ParentIdx, QModelIndex &Idx) = 0;
    /// \brief AddWithDialogProba -
    ///        добавление новой пробы с выдачей диалога
    ///        редактирования её записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели скважины, к
    ///        которой относится проба
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    virtual bool AddWithDialogProba (QModelIndex ParentIdx, QModelIndex &Idx) = 0;
    /// \brief AddWithDialogObrazec -
    ///        добавление нового образца с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели пробы, к
    ///        которой относится образец
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    virtual bool AddWithDialogObrazec (QModelIndex ParentIdx, QModelIndex &Idx) = 0;
#ifdef __DELETED_FRAGMENT__
    /// \brief AddWithDialogExperimentMetaData -
    ///        добавление нового описателя эксперимента с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели пробы, к
    ///        которой относится эксперимент
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    virtual bool AddWithDialogExperimentMetaData (QModelIndex ParentIdx, QModelIndex &Idx) = 0;
#endif /*__DELETED_FRAGMENT__*/

    /// \brief ImportDataOfExperiment_Prs3_Liga -
    ///        бездиалоговый импорт данных эксперимента трёхосного сжатия.
    ///        Импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к образцу с указанным ID.
    /// \param ObrazecID - ID образца, к которому относится эксперимент
    ///        !!!ATT!!! размеры образца должны быть уже заданы
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    virtual bool ImportDataOfExperiment_Prs3_Liga (TExperimentDataImportParam_Prs3_Liga &Params) = 0;


    /// \brief DelWithDialogObject -
    ///        удаление данных объекта с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    virtual bool DelWithDialogObject (QModelIndex Idx) = 0;
    /// \brief DelWithDialogSkvazhina -
    ///        удаление данных скважины с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    virtual bool DelWithDialogSkvazhina (QModelIndex Idx) = 0;
    /// \brief DelWithDialogProba -
    ///        удаление данных пробы с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    virtual bool DelWithDialogProba (QModelIndex Idx) = 0;
    /// \brief DelWithDialogObrazec -
    ///        удаление данных образца с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    virtual bool DelWithDialogObrazec (QModelIndex Idx) = 0;
#ifdef __DELETED_FRAGMENT__
    /// \brief DelWithDialogExperimentMetaData -
    ///        удаление описания эксперимента с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    virtual bool DelWithDialogExperimentMetaData (QModelIndex Idx) = 0;
#endif /*__DELETED_FRAGMENT__*/

    /// \brief EditWithDialogObject -
    ///        редактирование данных объекта с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    virtual bool EditWithDialogObject (QModelIndex Idx) = 0;
    /// \brief EditWithDialogSkvazhina -
    ///        редактирование данных скважины с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    virtual bool EditWithDialogSkvazhina (QModelIndex Idx) = 0;
    /// \brief EditWithDialogProba -
    ///        редактирование данных пробы с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    virtual bool EditWithDialogProba (QModelIndex Idx) = 0;
    /// \brief EditWithDialogObrazec -
    ///        редактирование данных образца с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    virtual bool EditWithDialogObrazec (QModelIndex Idx) = 0;
#ifdef __DELETED_FRAGMENT__
    /// \brief EditWithDialogExperimentMetaData -
    ///        редактирование описателя эксперимента с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    virtual bool EditWithDialogExperimentMetaData (QModelIndex Idx) = 0;
#endif /*__DELETED_FRAGMENT__*/

    /// \brief ViewWithDialogObject -
    ///        просмотр данных объекта в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    virtual bool ViewWithDialogObject (QModelIndex Idx) = 0;
    /// \brief ViewWithDialogSkvazhina -
    ///        просмотр данных скважины в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    virtual bool ViewWithDialogSkvazhina (QModelIndex Idx) = 0;
    /// \brief ViewWithDialogProba -
    ///        просмотр данных пробы в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    virtual bool ViewWithDialogProba (QModelIndex Idx) = 0;
    /// \brief ViewWithDialogObrazec -
    ///        просмотр данных образца в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    virtual bool ViewWithDialogObrazec (QModelIndex Idx) = 0;
#ifdef __DELETED_FRAGMENT__
    /// \brief ViewWithDialogExperimentMetaData -
    ///        просмотр описателя образца в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    virtual bool ViewWithDialogExperimentMetaData (QModelIndex Idx) = 0;
#endif /*__DELETED_FRAGMENT__*/

    /// @}

    /*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
    /// @name методы работы с отдельной моделью данных описателей экспериментов
    /// @{
    virtual QSqlTableModel *GetExperimentMetaDataModel () = 0;
    /// @}
#endif /*__DELETED_FRAGMENT__*/

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "пробы (монолиты)
    ///       объекта"
    /// @{
//  virtual QSqlQueryModel *MakeProbaOfObjectModel () = 0;
//  virtual bool            ProbaOfObjectModelSetObjectID (QSqlQueryModel *pModel, int ObjectID) = 0;
    virtual QAbstractItemModel *MakeProbaOfObjectModel () = 0;
    virtual bool                ProbaOfObjectModelSetObjectID (QAbstractItemModel *pModel, int ObjectID) = 0;
    virtual bool                ProbaOfObjectModelSaveData    (QAbstractItemModel *pModel) = 0;
    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "пробы (монолиты)
    ///       скважины"
    /// @{
//  virtual QSqlQueryModel *MakeProbaOfSkvazhinaModel () = 0;
//  virtual bool            ProbaOfSkvazhinaModelSetSkvazhinaID (QSqlQueryModel *pModel, int SkvazhinaID) = 0;
    virtual QAbstractItemModel *MakeProbaOfSkvazhinaModel () = 0;
    virtual bool                ProbaOfSkvazhinaModelSetSkvazhinaID (QAbstractItemModel *pModel, int SkvazhinaID) = 0;
    virtual bool                ProbaOfSkvazhinaModelSaveData       (QAbstractItemModel *pModel) = 0;
    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "данные пробы
    ///       (монолита)"
    /// @{
    virtual QAbstractItemModel *MakeProbaDataModel () = 0;
//  virtual QStandardItemModel *GetProbaDataHeader () = 0;
    virtual bool                ProbaDataModelSetProbaID (QAbstractItemModel *pModel, int ProbaID) = 0;
    virtual bool                ProbaDataModelSaveData   (QAbstractItemModel *pModel) = 0;
    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы формирования новых записей для добавления в базу
    ///       данных и древовидную модель.
    /// @{

    /// @brief NewVoidRecordObject, NewVoidRecordSkvazhina, NewVoidRecordProba, NewVoidRecordObrazec
    ///        Готовит данные для нового пустого
    ///        элемента, являющегося дочерним для элемента с указанным
    ///        модельным индексом
    /// @param ParentNodeIndex - модельный индекс Родительского объекта в
    ///        основной (не Proxy) древовидной модели.
    ///        Если параметр равен 0 или некорректен или указывает на
    ///        элемент несоответствующего типа, возвращается false
    /// @param Data - данные элемента
    /// @return true если нет ошибок, false в противном случае
/*
//  virtual bool NewVoidRecord          (QModelIndex ParentNodeIndex, QVariant &Data) = 0;
    virtual bool NewVoidRecordObject    (                             TDBTableRecordObject    &Data) = 0;
    virtual bool NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data) = 0;
    virtual bool NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data) = 0;
    virtual bool NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data) = 0;
*/
#ifdef __DELETED_FRAGMENT__
    virtual bool NewVoidRecordExperimentMetaData (QModelIndex ParentNodeIndex, TDBTableRecordExperimentMetaData &Data) = 0;
#endif /*__DELETED_FRAGMENT__*/

    virtual bool NewVoidRecordObject   (                             TBaseRecordObject   &Data) = 0;
    virtual bool NewVoidRecordBorehole (QModelIndex ParentNodeIndex, TBaseRecordBorehole &Data) = 0;
    virtual bool NewVoidRecordMonolith (QModelIndex ParentNodeIndex, TBaseRecordMonolith &Data) = 0;
    virtual bool NewVoidRecordSpecimen (QModelIndex ParentNodeIndex, TBaseRecordSpecimen &Data) = 0;

    /// @}

    /// \brief SendDataChangedSignal приводит к тому, что модель данных
    ///        формирует сигнал о том, что её данные изменились (может
    ///        потребоваться для перерисовки использующих эту модель
    ///        widget-ов)
    virtual void SendDataChangedSignal () = 0;

    /*------------------------------------------------------------------*/
    /// @name методы для работы с Widget-ами управления данными
    /// @{

    virtual QWidget * MakeWidgetTreeView    (QWidget *pParent)                     = 0;
    virtual QWidget * MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView) = 0;
    virtual QWidget * MakeWidgetTreeFilter  (QWidget *pParent)                     = 0;
    virtual QWidget * MakeWidgetTwoPanels   (QWidget *pParent)                     = 0;

    virtual void SetCommonParentWidget (QWidget *pParent) = 0;
    virtual QWidget * MakeWidgetTreeView    (                  ) = 0;
    virtual QWidget * MakeWidgetTreeButtons (QWidget *pTreeView) = 0;
    virtual QWidget * MakeWidgetTreeFilter  (                  ) = 0;
    virtual QWidget * MakeWidgetTwoPanels   (                  ) = 0;

    virtual void      WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetType01     (QWidget *pTreeButtons) = 0;
    virtual void      WidgetTreeButtonsSetType02     (QWidget *pTreeButtons) = 0;

    virtual void      WidgetsSendRepaintSignal () = 0;

#ifdef __DELETED_FRAGMENT__
    virtual QWidget * MakeWidgetDataEnter   (QWidget *pParent, QModelIndex SelectedElement) = 0;
#endif /*__DELETED_FRAGMENT__*/

    virtual QModelIndex TreeViewSelectedElementIndex (QWidget *pWidgetWithTreeView) = 0;
    virtual void        TreeViewSelectElementByIndex (QWidget *pWidgetWithTreeView, QModelIndex TreeModelIndex) = 0;

    virtual void ObrazecSelectButton_SetVisible (QWidget *pWidgetTwoPanels, bool VisibleFlag) = 0;
    virtual bool ObrazecSelectButton_IsVisible  (QWidget *pWidgetTwoPanels) = 0;

    /// @}

    /*------------------------------------------------------------------*/

    /// признак того, что включена возможность обработки результатов экспериментов
    virtual bool IsProcessingEnabled  ()         = 0;
    virtual void SetProcessingEnabled (bool Val) = 0;

    /// задание различных параметров библиотеки через специальную строку.
    /// Предназначено для использования при активации вызывающей программы
    virtual void SetInstallParams (QString ParamsString) = 0;

    /*------------------------------------------------------------------*/
    /// @name методы для работы с отчётами по результатам обработки
    /// @{
/*
    /// SetConsProcReportParams - задание различных данных,
    ///     используемых в отчётах, формируемых plugin-ом
    /// @param argData - Структура, содержашая данные, используемые в отчётах
    virtual void SetCurrReportParams (TReportParams &argData) = 0;

    /// GetConsProcReportParams - считывание различных данных,
    ///     используемых в отчётах, формируемых plugin-ом
    /// @param argData - Структура, содержашая данные, используемые в отчётах
    virtual void GetCurrReportParams (TReportParams &argData) = 0;

    /// ReportParamsDialog - Вызов диалога просмотра/редактирования параметров отчёта
    virtual void ReportParamsDialog
    (
    ) = 0;

    /// ReportDialog - Вызов диалога формирования отчёта по результатам
    ///     обработки данных консолидации. Из этого диалога также может быть
    ///     открыт диалог параметров отчёта
    virtual void ReportDialog
    (
    ) = 0;

    /// Report_Prs3_FCE - Автоматическое (без диалога) формирование отчёта по
    ///     результатам обработки данных эксперимента трёхосного сжатия (Fi, C, E).
    /// @param argReportFileName - имя файла (формат .pdf), в который будет
    ///     сохранён отчёт
    virtual void Report_Prs3_FCE
    (
        QString argReportFileName
    ) = 0;

    /// Report_Prs3_FC - Автоматическое (без диалога) формирование отчёта по
    ///     результатам обработки данных эксперимента трёхосного сжатия (Fi, C).
    /// @param argReportFileName - имя файла (формат .pdf), в который будет
    ///     сохранён отчёт
    virtual void Report_Prs3_FC
    (
        QString argReportFileName
    ) = 0;

    /// Report_Prs3_E - Автоматическое (без диалога) формирование отчёта по
    ///     результатам обработки данных эксперимента трёхосного сжатия (E).
    /// @param argReportFileName - имя файла (формат .pdf), в который будет
    ///     сохранён отчёт
    virtual void Report_Prs3_E
    (
        QString argReportFileName
    ) = 0;
*/
    /// \brief ReportTemplateFileSelectAndEdit - выбор и редактирование (разметка)
    ///     файла шаблона отчётов.
    /// \return true если файл был выбран и открыт для разметки
    virtual bool ReportTemplateFileSelectAndEdit () = 0;


    /// @}

    /*------------------------------------------------------------------*/
};
/*------------------------------------------------------------------*/

Q_DECLARE_INTERFACE(DataManagerPluginInterface,
                    "com.ProgressGeo.Plugin.DataManagerPluginInterface/0.1")

#endif // DATAMANAGER_INTERFACE_H

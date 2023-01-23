/**
  ******************************************************************
  * @file    datamanager.h
  * @author  ProgressGeo
  * @version 0.2
  * @date    first commit: 06.03.2018
  * @date    last update : 02.02.2022
  * @brief   LigaProc
  * @details include-file for implementation of plugin functionality
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef TDATAMANAGER_H
#define TDATAMANAGER_H

#include "datamanager_interface.h"

#include "database.h"
#include "datatreemodel.h"
#include "datasignals.h"
#include "reportparams.h"

#include "debug_cfg.h"

/*
#define PLUGIN_VERSION_NO       0
#define PLUGIN_SUBVERSION_NO    2
*/
/*==================================================================*/
/// \brief Библиотека (класс) DataManager - составная часть ПО Liga.
///        Библиотека предоставляет методы и Widget-ы для ведения
///        хранилища данных обрабатывающей программы.
class TDataManager : public QObject, public DataManagerPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "ProgressGeo.LigaSoft.DataManagerPluginInterface" FILE "datamanager_interface.json")
    Q_INTERFACES ( DataManagerPluginInterface )

public:
    /*------------------------------------------------------------------*/
    /// @name служебные и вспомогательные методы
    /// @{

    TDataManager ();
   ~TDataManager ();

    /// @brief About - Get text message about this plugin
    QString About ();

    /// @brief SetPluginDocDirectory - установка пути к директории с
    /// документацией к Plugin.
    /// @details Директория с документацией
    /// содержит поддиректории GOST, USERS_MANUAL и, возможно другие.
    /// Сама директория может называться по-разному (например,
    /// DOC, PluginDoc и т.д.). Данный метод требуется чтобы
    /// указать имя используемой директории с документацией и
    /// её местонахождение.
    /// @param aDocDir - путь к директории, включая её имя
    void SetPluginDocDirectory (QDir aDocDir)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetPluginDocDirectory: begin";
        PluginDocDir = aDocDir;
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetPluginDocDirectory: end";
    }

    /// @brief GetPluginDocDirectory - узнать текущие используемые
    /// имя и путь директории с документацией Plugin.
    /// @see @ref SetPluginDocDirectory
    /// @return Путь и имя директории с документацией на Plugin
    QDir GetPluginDocDirectory ()
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetPluginDocDirectory: begin";
        return PluginDocDir;
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetPluginDocDirectory: end";
    }

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы для работы с базою данных
    /// @{

    /// @brief SetDBFileName - Задание имени файла базы данных
    /// @param s - имя файла базы данных
    void    SetDBFileName (QString s);
    /// @brief GetDBFileName - Считывание имени файла базы данных
    /// @return имя файла базы данных
    QString GetDBFileName ();
    /// \brief GetDBDirPath - возвращает полный абсолютный путь к месту
    ///        расположения хранилища данных (файла базы данных)
    /// \return если БД не выбрана (не вызывался метод SetDBFileName), то
    ///        возвращает пустую строку. Если БД выбрана, то возвращает
    ///        полный абсолютный путь к ней (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    QString GetDBDirPath  ();
    /// @brief SetFileArchieveDirPath - Задание пути к месту расположения
    ///        файлового хранилища (архивных файлов с данными экспериментов)
    /// @param Path - путь
    /// @return - true если путь успешно установлен, false в противном случае
    bool    SetFileArchieveDirPath  (QString Path);
    /// \brief GetFileArchieveDirPath - возвращает полный абсолютный путь
    ///        к месту расположения файлового хранилища (архивных файлов
    ///        с данными экспериментов)
    /// \return если место хранения файлового архива не выбрано (не
    ///         вызывался метод SetFileArchieveDirPath), то
    ///        возвращает пустую строку. Иначе возвращает
    ///        полный абсолютный путь к архиву (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    QString GetFileArchieveDirPath  ();
    /// @brief SetReportsDirPath - Задание пути к месту расположения
    ///        хранилища отчётов (файлов с отчётами)
    /// @param Path - путь
    /// @return - true если путь успешно установлен, false в противном случае
    bool    SetReportsDirPath  (QString Path);
    /// \brief GetReportsDirPath - возвращает полный абсолютный путь
    ///        к месту расположения хранилища отчётов (файлов
    ///        с отчётами)
    /// \return если место хранения отчётов не выбрано (не
    ///         вызывался метод SetReportsDirPath), то
    ///        возвращает пустую строку. Иначе возвращает
    ///        полный абсолютный путь к хранилищу отчётов (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    QString GetReportsDirPath  ();
    QDir    GetReportsDir      ();
/*
    /// @brief SetLastReportDirPath - Задание пути к месту расположения
    ///        последнего созданного отчёта (пути по умолчанию для
    ///        сохранения отчётов)
    /// @param Path - путь
    /// @return - true если путь успешно установлен, false в противном случае
    bool    SetLastReportDirPath  (QString Path);
    /// \brief GetLastReportDirPath - возвращает полный абсолютный путь
    ///        к месту расположения последнего созданного отчёта (пути по
    ///        умолчанию для сохранения отчётов)
    /// \return если место хранения файлового архива не выбрано (не
    ///         вызывался метод SetFileArchieveDirPath), то
    ///        возвращает пустую строку. Иначе возвращает
    ///        полный абсолютный путь к архиву (модифицированный в соответ-
    ///        ствии с соглашениями Qt - с прямыми слэшами)
    QString GetLastReportDirPath  ();
*/

    /// \brief SetDebugLevel - установка уровня (глубины) отладочной печати
    /// \details По умолчанию установлен уровень 1 - печать только смаой
    ///          общей информации по основным интерфейсным функциям Plugin-а.
    ///          Если задать уровень 0, то отладочная печать производиться не будет
    /// \param a_Level - уровень отладочной печати
    void SetDebugLevel (int a_Level)
    {
        qDebug () << " -- DataManager -- : SetDebugLevel";
        DebugCfg::SetLevel (a_Level);
    }

    /// \brief GetDebugLevel - возвращает уровень отладочной печати
    /// \return текущий уровень отладочной печати
    int  GetDebugLevel (           )
    {
        qDebug () << " -- DataManager -- : GetDebugLevel";
        return DebugCfg::GetLevel ();
    }

    /// @brief ConnectDB - Соединение с базою данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если подключение произошло, false в противоположном случае
    bool ConnectDB     ();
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
    bool ConnectDBWithDialog ();
    /// \brief ConnectDBWithOrWithoutDialog открытие БД аналогично
    ///        методу ConnectDB (если параметр WithDialog равен false)
    ///        или аналогично методу ConnectDBWithDialog (если
    ///        параметр WithDialog равен true)
    /// \param WithDialog выбор с или без диалога
    /// @return true если произошло подключение к новой базе данных.
    ///              если подключение не состоялось или было выбрано
    ///              решение оставить уже существовавшее соединение,
    ///              то будет возвращено false
    bool ConnectDBWithOrWithoutDialog (bool WithDialog);
    /// @brief DisconnectDB - Отcоединение от базы данных
    void DisconnectDB  ();
    /// @brief IsConnectedDB - Проверка наличия соединения с базою данных
    /// @return true если в данный момент есть подключение к базе данных, false в противоположном случае
    bool IsConnectedDB ();
    /// @brief GetDB - Получение элемента, позволяющего использовать базу данных
    /// @warning
    /// !!!ATT!!! данная функция скорее всего не потребуется
//  QSqlDatabase GetDB ();
    /// @brief CreateDB - создание новой пустой базы данных c использованием ранее
    ///                    введённого имени файла (см. SetDBFileName).
    /// @return true если создание произошло, false в противоположном случае
    bool CreateDB ();
    /// @brief DBStructureUpdate - обновление структуры базы данных по
    ///        сценарию, заданному в специальном командном файле
    /// @param CommandFileName - полное имя командного файла со сценарием обновления
    /// @return true если обновление прошло успешно, false в противоположном случае
    bool DBStructureUpdate (QString CommandFileName, QString &ErrText);
    /// \brief GetDBStructureVersion - считывание версии структуры текущей
    ///        открытой БД. Если БД не открыта, то argMajor и argMinor
    ///        будут установлены в 0
    void GetDBStructureVersion  (int &argMajor, int &argMinor);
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
    bool DBMakeBackup (QString &BackupDBName, QString &ErrText);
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
    bool DBCompare (QString &DBNameToCompare, int &VersionCompareResult, int &DataCompareResult, QString &ResultText);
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
    bool DBRestoreFromBackup (QString &BackupDBName, QString &ErrText);

    /// @brief GetDBSignals - доступ к объекту типа TDBSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях базы данных
    TDBSignals * GetDBSignals ();


    /// @brief GetBaseSignals - доступ к объекту типа TBaseSignals, предназначенному
    ///        для передачи из Plugin сигналов о различных событиях
    TBaseSignals * GetBaseSignals ();

    int     DBGetLastErrCode ();
    QString DBGetLastErrText ();


#ifdef __DELETED_FRAGMENT__

!!!ATT!!! вариант без отладочной печати. Был заменён 25.01.2022 г.
          Если не потребуется, то в дальнейшем может быть удалён

    bool DBGetRecObject             (TDBTableRecordObject             *p_data) {return DB.GetRecObject             (p_data);}
    bool DBGetRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) {return DB.GetRecSkvazhina          (p_data);}
    bool DBGetRecProba              (TDBTableRecordProba              *p_data) {return DB.GetRecProba              (p_data);}
    bool DBGetRecObrazec            (TDBTableRecordObrazec            *p_data) {return DB.GetRecObrazec            (p_data);}
#ifdef __DELETED_FRAGMENT__
    bool DBGetRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) {return DB.GetRecExperimentMetaData (p_data);}
#endif /*__DELETED_FRAGMENT__*/

    bool DBUpdRecObject             (TDBTableRecordObject             *p_data) {return DB.UpdRecObject             (p_data);}
    bool DBUpdRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) {return DB.UpdRecSkvazhina          (p_data);}
    bool DBUpdRecProba              (TDBTableRecordProba              *p_data) {return DB.UpdRecProba              (p_data);}
    bool DBUpdRecObrazec            (TDBTableRecordObrazec            *p_data) {return DB.UpdRecObrazec            (p_data);}
#ifdef __DELETED_FRAGMENT__
    bool DBUpdRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) {return DB.UpdRecExperimentMetaData (p_data);}
#endif /*__DELETED_FRAGMENT__*/

    bool DBDelRecObject             (TDBTableRecordObject             *p_data) {return DB.DelRecObject             (p_data);}
    bool DBDelRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) {return DB.DelRecSkvazhina          (p_data);}
    bool DBDelRecProba              (TDBTableRecordProba              *p_data) {return DB.DelRecProba              (p_data);}
    bool DBDelRecObrazec            (TDBTableRecordObrazec            *p_data) {return DB.DelRecObrazec            (p_data);}
#ifdef __DELETED_FRAGMENT__
    bool DBDelRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) {return DB.DelRecExperimentMetaData (p_data);}
#endif /*__DELETED_FRAGMENT__*/

    bool DBAddRecObject             (TDBTableRecordObject             *p_data) {return DB.AddRecObject             (p_data);}
    bool DBAddRecSkvazhina          (TDBTableRecordSkvazhina          *p_data) {return DB.AddRecSkvazhina          (p_data);}
    bool DBAddRecProba              (TDBTableRecordProba              *p_data) {return DB.AddRecProba              (p_data);}
    bool DBAddRecObrazec            (TDBTableRecordObrazec            *p_data) {return DB.AddRecObrazec            (p_data);}
#ifdef __DELETED_FRAGMENT__
    bool DBAddRecExperimentMetaData (TDBTableRecordExperimentMetaData *p_data) {return DB.AddRecExperimentMetaData (p_data);}
#endif /*__DELETED_FRAGMENT__*/

#endif /*__DELETED_FRAGMENT__*/

    bool DBGetRecObject    (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecObject   "; return DB.GetRecObject    (p_data);}
    bool DBGetRecSkvazhina (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecSkvazhina"; return DB.GetRecSkvazhina (p_data);}
    bool DBGetRecProba     (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecProba    "; return DB.GetRecProba     (p_data);}
    bool DBGetRecObrazec   (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecObrazec  "; return DB.GetRecObrazec   (p_data);}

    bool DBUpdRecObject    (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecObject   "; return DB.UpdRecObject    (p_data);}
    bool DBUpdRecSkvazhina (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecSkvazhina"; return DB.UpdRecSkvazhina (p_data);}
    bool DBUpdRecProba     (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecProba    "; return DB.UpdRecProba     (p_data);}
    bool DBUpdRecObrazec   (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecObrazec  "; return DB.UpdRecObrazec   (p_data);}

    bool DBDelRecObject    (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBDelRecObject   "; return DB.DelRecObject    (p_data);}
    bool DBDelRecSkvazhina (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBDelRecSkvazhina"; return DB.DelRecSkvazhina (p_data);}
    bool DBDelRecProba     (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBDelRecProba    "; return DB.DelRecProba     (p_data);}
    bool DBDelRecObrazec   (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBDelRecObrazec  "; return DB.DelRecObrazec   (p_data);}

    bool DBAddRecObject    (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBAddRecObject   "; return DB.AddRecObject    (p_data);}
    bool DBAddRecSkvazhina (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBAddRecSkvazhina"; return DB.AddRecSkvazhina (p_data);}
    bool DBAddRecProba     (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBAddRecProba    "; return DB.AddRecProba     (p_data);}
    bool DBAddRecObrazec   (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBAddRecObrazec  "; return DB.AddRecObrazec   (p_data);}



    bool DBGetRecObject   (TBaseRecordObject *p_data) 
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecObject: begin";

        bool result = false;

        // для чтения данных класса TBaseRecordObject используется функция
        // DB.GetRecObject, работающая с дочерним классом TDBTableRecordObject,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов 

        TDBTableRecordObject *p_object = new TDBTableRecordObject ();
        *((TBaseRecordObject*)p_object) = *p_data;

        result = DB.GetRecObject (p_object);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecObject: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordObject*)p_object);
        delete p_object;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecObject: end  ";

        return result;
    }

    bool DBGetRecBorehole (TBaseRecordBorehole *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecBorehole: begin";

        bool result = false;

        // для чтения данных класса TBaseRecordBorehole используется функция
        // DB.GetRecSkvazhina, работающая с дочерним классом TDBTableRecordSkvazhina,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов 

        TDBTableRecordSkvazhina *p_skvazhina = new TDBTableRecordSkvazhina ();
        *((TBaseRecordBorehole*)p_skvazhina) = *p_data;

        result = DB.GetRecSkvazhina (p_skvazhina);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecBorehole: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordBorehole*)p_skvazhina);
        delete p_skvazhina;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecBorehole: end  ";

        return result;
    }

    bool DBGetRecMonolith (TBaseRecordMonolith *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecMonolith: begin";

        bool result = false;

        // для чтения данных класса TBaseRecordMonolith используется функция
        // DB.GetRecProba, работающая с дочерним классом TDBTableRecordProba,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов 

        TDBTableRecordProba *p_proba = new TDBTableRecordProba ();
        *((TBaseRecordMonolith*)p_proba) = *p_data;

        result = DB.GetRecProba (p_proba);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecMonolith: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordMonolith*)p_proba);
        delete p_proba;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecMonolith: end  ";

        return result;
    }
    bool DBGetRecSpecimen (TBaseRecordSpecimen *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecSpecimen: begin";

        bool result = false;

        // для чтения данных класса TBaseRecorSpecimen используется функция
        // DB.GetRecObrazec, работающая с дочерним классом TDBTableRecordObrazec,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов 

        TDBTableRecordObrazec *p_obrazec = new TDBTableRecordObrazec ();
        *((TBaseRecordSpecimen*)p_obrazec) = *p_data;

        result = DB.GetRecObrazec (p_obrazec);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBGetRecSpecimen: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordSpecimen*)p_obrazec);
        delete p_obrazec;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetRecSpecimen: end  ";

        return result;
    }



    bool DBUpdRecObject   (TBaseRecordObject *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: begin";

        bool result = false;

        // для правки данных класса TBaseRecordObject используется функция
        // DB.UpdRecObject, работающая с дочерним классом TDBTableRecordObject,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObject *p_object = new TDBTableRecordObject ();
        *((TBaseRecordObject*)p_object) = *p_data;

        result = DB.UpdRecObject (p_object);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecObject: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordObject*)p_object); при update возвраащать значения в структуру не нужно
        delete p_object;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: end  ";

        return result;
    }

    bool DBUpdRecBorehole (TBaseRecordBorehole *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: begin";

        bool result = false;

        // для правки данных класса TBaseRecordBorehole используется функция
        // DB.UpdRecSkvazhina, работающая с дочерним классом TDBTableRecordSkvazhina,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordSkvazhina *p_skvazhina = new TDBTableRecordSkvazhina ();
        *((TBaseRecordBorehole*)p_skvazhina) = *p_data;

        result = DB.UpdRecSkvazhina (p_skvazhina);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordBorehole*)p_skvazhina); при update возвраащать значения в структуру не нужно
        delete p_skvazhina;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: end  ";

        return result;
    }

    bool DBUpdRecMonolith (TBaseRecordMonolith *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: begin";

        bool result = false;

        // для правки данных класса TBaseRecordMonolith используется функция
        // DB.UpdRecProba, работающая с дочерним классом TDBTableRecordProba,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordProba *p_proba = new TDBTableRecordProba ();
        *((TBaseRecordMonolith*)p_proba) = *p_data;

        result = DB.UpdRecProba (p_proba);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordMonolith*)p_proba); при update возвраащать значения в структуру не нужно
        delete p_proba;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: end  ";

        return result;
    }
    bool DBUpdRecSpecimen (TBaseRecordSpecimen *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: begin";

        bool result = false;

        // для правки данных класса TBaseRecorSpecimen используется функция
        // DB.UpdRecObrazec, работающая с дочерним классом TDBTableRecordObrazec,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObrazec *p_obrazec = new TDBTableRecordObrazec ();
        *((TBaseRecordSpecimen*)p_obrazec) = *p_data;

        result = DB.UpdRecObrazec (p_obrazec);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordSpecimen*)p_obrazec);  при update возвраащать значения в структуру не нужно
        delete p_obrazec;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: end  ";

        return result;
    }




    bool DBDelRecObject   (TBaseRecordObject *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: begin";

        bool result = false;

        // для удаления данных класса TBaseRecordObject используется функция
        // DB.DelRecObject, работающая с дочерним классом TDBTableRecordObject,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObject *p_object = new TDBTableRecordObject ();
        *((TBaseRecordObject*)p_object) = *p_data;

        result = DB.DelRecObject (p_object);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecObject: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordObject*)p_object); при delete возвраащать значения в структуру не нужно
        delete p_object;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: end  ";

        return result;
    }

    bool DBDelRecBorehole (TBaseRecordBorehole *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: begin";

        bool result = false;

        // для удаления данных класса TBaseRecordBorehole используется функция
        // DB.DelRecSkvazhina, работающая с дочерним классом TDBTableRecordSkvazhina,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordSkvazhina *p_skvazhina = new TDBTableRecordSkvazhina ();
        *((TBaseRecordBorehole*)p_skvazhina) = *p_data;

        result = DB.DelRecSkvazhina (p_skvazhina);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordBorehole*)p_skvazhina); при delete возвраащать значения в структуру не нужно
        delete p_skvazhina;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: end  ";

        return result;
    }

    bool DBDelRecMonolith (TBaseRecordMonolith *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: begin";

        bool result = false;

        // для удаления данных класса TBaseRecordMonolith используется функция
        // DB.DelRecProba, работающая с дочерним классом TDBTableRecordProba,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordProba *p_proba = new TDBTableRecordProba ();
        *((TBaseRecordMonolith*)p_proba) = *p_data;

        result = DB.DelRecProba (p_proba);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordMonolith*)p_proba); при delete возвраащать значения в структуру не нужно
        delete p_proba;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: end  ";

        return result;
    }
    bool DBDelRecSpecimen (TBaseRecordSpecimen *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: begin";

        bool result = false;

        // для удаления данных класса TBaseRecorSpecimen используется функция
        // DB.DelRecObrazec, работающая с дочерним классом TDBTableRecordObrazec,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObrazec *p_obrazec = new TDBTableRecordObrazec ();
        *((TBaseRecordSpecimen*)p_obrazec) = *p_data;

        result = DB.DelRecObrazec (p_obrazec);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: result = " << (result ? "true " : "false");

//      if (result) *p_data = *((TBaseRecordSpecimen*)p_obrazec); при delete возвраащать значения в структуру не нужно
        delete p_obrazec;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: end  ";

        return result;
    }



    bool DBAddRecObject   (TBaseRecordObject *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: begin";

        bool result = false;

        // для добавления данных класса TBaseRecordObject используется функция
        // DB.AddRecObject, работающая с дочерним классом TDBTableRecordObject,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObject *p_object = new TDBTableRecordObject ();
        *((TBaseRecordObject*)p_object) = *p_data;

        result = DB.AddRecObject (p_object);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecObject: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordObject*)p_object);
        delete p_object;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject: end  ";

        return result;
    }

    bool DBAddRecBorehole (TBaseRecordBorehole *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: begin";

        bool result = false;

        // для добавления данных класса TBaseRecordBorehole используется функция
        // DB.AddRecSkvazhina, работающая с дочерним классом TDBTableRecordSkvazhina,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordSkvazhina *p_skvazhina = new TDBTableRecordSkvazhina ();
        *((TBaseRecordBorehole*)p_skvazhina) = *p_data;

        result = DB.AddRecSkvazhina (p_skvazhina);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordBorehole*)p_skvazhina);
        delete p_skvazhina;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecBorehole: end  ";

        return result;
    }

    bool DBAddRecMonolith (TBaseRecordMonolith *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: begin";

        bool result = false;

        // для добавления данных класса TBaseRecordMonolith используется функция
        // DB.AddRecProba, работающая с дочерним классом TDBTableRecordProba,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordProba *p_proba = new TDBTableRecordProba ();
        *((TBaseRecordMonolith*)p_proba) = *p_data;

        result = DB.AddRecProba (p_proba);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordMonolith*)p_proba);
        delete p_proba;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecMonolith: end  ";

        return result;
    }
    bool DBAddRecSpecimen (TBaseRecordSpecimen *p_data)
    {
        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: begin";

        bool result = false;

        // для добавления данных класса TBaseRecorSpecimen используется функция
        // DB.AddRecObrazec, работающая с дочерним классом TDBTableRecordObrazec,
        // поэтому здесь используется сначала прямое, потом обратное преобразование типов

        TDBTableRecordObrazec *p_obrazec = new TDBTableRecordObrazec ();
        *((TBaseRecordSpecimen*)p_obrazec) = *p_data;

        result = DB.AddRecObrazec (p_obrazec);
        if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: result = " << (result ? "true " : "false");

        if (result) *p_data = *((TBaseRecordSpecimen*)p_obrazec);
        delete p_obrazec;

        if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSpecimen: end  ";

        return result;
    }


/*
    bool DBUpdRecObject   (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObject   "; return DB.UpdRecObject    (p_data);}
    bool DBUpdRecBorehole (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecSkvazhina"; return DB.UpdRecSkvazhina (p_data);}
    bool DBUpdRecMonolith (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecProba    "; return DB.UpdRecProba     (p_data);}
    bool DBUpdRecSpecimen (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBUpdRecObrazec  "; return DB.UpdRecObrazec   (p_data);}

    bool DBDelRecObject   (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBDelRecObject   "; return DB.DelRecObject    (p_data);}
    bool DBDelRecBorehole (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBDelRecSkvazhina"; return DB.DelRecSkvazhina (p_data);}
    bool DBDelRecMonolith (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBDelRecProba    "; return DB.DelRecProba     (p_data);}
    bool DBDelRecSpecimen (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBDelRecObrazec  "; return DB.DelRecObrazec   (p_data);}

    bool DBAddRecObject   (TDBTableRecordObject    *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBAddRecObject   "; return DB.AddRecObject    (p_data);}
    bool DBAddRecBorehole (TDBTableRecordSkvazhina *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBAddRecSkvazhina"; return DB.AddRecSkvazhina (p_data);}
    bool DBAddRecMonolith (TDBTableRecordProba     *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBAddRecProba    "; return DB.AddRecProba     (p_data);}
    bool DBAddRecSpecimen (TDBTableRecordObrazec   *p_data) {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBAddRecObrazec  "; return DB.AddRecObrazec   (p_data);}
*/
    // методы для работы со всем, что относится к экспериментам трёхосного сжатия

    bool DBGetRecExperimentMetaDataByObrazec_Prs3 (TDBTableExperimentMetaData_Prs3 *p_data) {return DB.GetRecExperimentMetaDataByObrazec_Prs3 (p_data);}

    bool DBAddRecProcess_Prs3_FCE     (TDBTableProcess_Prs3 *pData) {return DB.AddRecProcess_Prs3_FCE     (pData);}
    bool DBDelRecProcess_Prs3_FCE     (TDBTableProcess_Prs3 *pData) {return DB.DelRecProcess_Prs3_FCE     (pData);}
    bool DBDelProcessByProba_Prs3_FCE (TDBTableRecordProba  &Proba) {return DB.DelProcessByProba_Prs3_FCE (Proba);}
    bool DBUpdRecProcess_Prs3_FCE     (TDBTableProcess_Prs3 *pData) {return DB.UpdRecProcess_Prs3_FCE     (pData);}
    bool DBGetRecProcess_Prs3_FCE     (TDBTableProcess_Prs3 *pData) {return DB.GetRecProcess_Prs3_FCE     (pData);}
    bool DBGetProcessByProba_Prs3_FCE (TDBTableRecordProba  &Proba,
                                       TDBTableProcess_Prs3 *pData) {return DB.GetProcessByProba_Prs3_FCE (Proba,
                                                                                                           pData);}

    bool DBAddRecProcess_Prs3_FC      (TDBTableProcess_Prs3 *pData) {return DB.AddRecProcess_Prs3_FC      (pData);}
    bool DBDelRecProcess_Prs3_FC      (TDBTableProcess_Prs3 *pData) {return DB.DelRecProcess_Prs3_FC      (pData);}
    bool DBDelProcessByProba_Prs3_FC  (TDBTableRecordProba  &Proba) {return DB.DelProcessByProba_Prs3_FC  (Proba);}
    bool DBUpdRecProcess_Prs3_FC      (TDBTableProcess_Prs3 *pData) {return DB.UpdRecProcess_Prs3_FC      (pData);}
    bool DBGetRecProcess_Prs3_FC      (TDBTableProcess_Prs3 *pData) {return DB.GetRecProcess_Prs3_FC      (pData);}
    bool DBGetProcessByProba_Prs3_FC  (TDBTableRecordProba  &Proba,
                                       TDBTableProcess_Prs3 *pData) {return DB.GetProcessByProba_Prs3_FC  (Proba,
                                                                                                           pData);}

    bool DBAddRecProcess_Prs3_E       (TDBTableProcess_Prs3 *pData) {return DB.AddRecProcess_Prs3_E       (pData);}
    bool DBDelRecProcess_Prs3_E       (TDBTableProcess_Prs3 *pData) {return DB.DelRecProcess_Prs3_E       (pData);}
    bool DBDelProcessByProba_Prs3_E   (TDBTableRecordProba  &Proba) {return DB.DelProcessByProba_Prs3_E   (Proba);}
    bool DBUpdRecProcess_Prs3_E       (TDBTableProcess_Prs3 *pData) {return DB.UpdRecProcess_Prs3_E       (pData);}
    bool DBGetRecProcess_Prs3_E       (TDBTableProcess_Prs3 *pData) {return DB.GetRecProcess_Prs3_E       (pData);}
    bool DBGetProcessByProba_Prs3_E   (TDBTableRecordProba  &Proba,
                                       TDBTableProcess_Prs3 *pData) {return DB.GetProcessByProba_Prs3_E   (Proba,
                                                                                                           pData);}
    bool DBAddRecProcess_Prs3_CU      (TDBTableProcess_Prs3 *pData) {return DB.AddRecProcess_Prs3_CU      (pData);}
    bool DBDelRecProcess_Prs3_CU      (TDBTableProcess_Prs3 *pData) {return DB.DelRecProcess_Prs3_CU      (pData);}
    bool DBDelProcessByProba_Prs3_CU  (TDBTableRecordProba  &Proba) {return DB.DelProcessByProba_Prs3_CU  (Proba);}
    bool DBUpdRecProcess_Prs3_CU      (TDBTableProcess_Prs3 *pData) {return DB.UpdRecProcess_Prs3_CU      (pData);}
    bool DBGetRecProcess_Prs3_CU      (TDBTableProcess_Prs3 *pData) {return DB.GetRecProcess_Prs3_CU      (pData);}
    bool DBGetProcessByProba_Prs3_CU  (TDBTableRecordProba  &Proba,
                                       TDBTableProcess_Prs3 *pData) {return DB.GetProcessByProba_Prs3_CU  (Proba,
                                                                                                           pData);}

    bool DBAddRecProcess_Prs3         (TDBTableProcess_Prs3 *pData) {return DB.AddRecProcess_Prs3         (pData);}
    bool DBDelRecProcess_Prs3         (TDBTableProcess_Prs3 *pData) {return DB.DelRecProcess_Prs3         (pData);}
    bool DBDelProcessByProba_Prs3     (TDBTableRecordProba  &Proba) {return DB.DelProcessByProba_Prs3     (Proba);}
    bool DBUpdRecProcess_Prs3         (TDBTableProcess_Prs3 *pData) {return DB.UpdRecProcess_Prs3         (pData);}
    bool DBGetRecProcess_Prs3         (TDBTableProcess_Prs3 *pData) {return DB.GetRecProcess_Prs3         (pData);}
    bool DBGetProcessByProba_Prs3     (TDBTableRecordProba  &Proba,
                                       TDBTableProcess_Prs3 *pData) {return DB.GetProcessByProba_Prs3     (Proba,
                                                                                                           pData);}

    bool DBDelReportFileName_Prs3_FCE (TDBTableProcess_Prs3 *pData) {return DB.DelReportFileName_Prs3_FCE (pData);}
    bool DBDelReportFileName_Prs3_FC  (TDBTableProcess_Prs3 *pData) {return DB.DelReportFileName_Prs3_FC  (pData);}
    bool DBDelReportFileName_Prs3_E   (TDBTableProcess_Prs3 *pData) {return DB.DelReportFileName_Prs3_E   (pData);}
    bool DBDelReportFileName_Prs3_CU  (TDBTableProcess_Prs3 *pData) {return DB.DelReportFileName_Prs3_CU  (pData);}

    bool DBUpdReportFileName_Prs3_FCE (TDBTableProcess_Prs3 *pData) {return DB.UpdReportFileName_Prs3_FCE (pData);}
    bool DBUpdReportFileName_Prs3_FC  (TDBTableProcess_Prs3 *pData) {return DB.UpdReportFileName_Prs3_FC  (pData);}
    bool DBUpdReportFileName_Prs3_E   (TDBTableProcess_Prs3 *pData) {return DB.UpdReportFileName_Prs3_E   (pData);}
    bool DBUpdReportFileName_Prs3_CU  (TDBTableProcess_Prs3 *pData) {return DB.UpdReportFileName_Prs3_CU  (pData);}

    bool DBDelReportFileName_Prs3     (TDBTableProcess_Prs3 *pData) {return DB.DelReportFileName_Prs3     (pData);}
    bool DBUpdReportFileName_Prs3     (TDBTableProcess_Prs3 *pData) {return DB.UpdReportFileName_Prs3     (pData);}

    // методы для работы со всем, что относится к экспериментам компрессионного сжатия

    bool DBGetRecExperimentMetaDataByObrazec_Cmprs (TDBTableExperimentMetaData_Cmprs *p_data) {return DB.GetRecExperimentMetaDataByObrazec_Cmprs (p_data);}

    bool DBAddRecProcess_Cmprs     (TDBTableProcess_Cmprs *pData) {return DB.AddRecProcess_Cmprs     (pData);}
    bool DBDelRecProcess_Cmprs     (TDBTableProcess_Cmprs *pData) {return DB.DelRecProcess_Cmprs     (pData);}
    bool DBDelProcessByProba_Cmprs (TDBTableRecordProba   &Proba) {return DB.DelProcessByProba_Cmprs (Proba);}
    bool DBUpdRecProcess_Cmprs     (TDBTableProcess_Cmprs *pData) {return DB.UpdRecProcess_Cmprs     (pData);}
    bool DBGetRecProcess_Cmprs     (TDBTableProcess_Cmprs *pData) {return DB.GetRecProcess_Cmprs     (pData);}
    bool DBGetProcessByProba_Cmprs (TDBTableRecordProba   &Proba,
                                    TDBTableProcess_Cmprs *pData) {return DB.GetProcessByProba_Cmprs (Proba,
                                                                                                      pData);}
    bool DBDelReportFileName_Cmprs (TDBTableProcess_Cmprs *pData) {return DB.DelReportFileName_Cmprs (pData);}
    bool DBUpdReportFileName_Cmprs (TDBTableProcess_Cmprs *pData) {return DB.UpdReportFileName_Cmprs (pData);}

    // методы для работы со всем, что относится к экспериментам одноплоскостного среза

    bool DBGetRecExperimentMetaDataByObrazec_Shear (TDBTableExperimentMetaData_Shear *p_data) {return DB.GetRecExperimentMetaDataByObrazec_Shear (p_data);}

    bool DBAddRecProcess_Shear     (TDBTableProcess_Shear *pData) {return DB.AddRecProcess_Shear     (pData);}
    bool DBDelRecProcess_Shear     (TDBTableProcess_Shear *pData) {return DB.DelRecProcess_Shear     (pData);}
    bool DBDelProcessByProba_Shear (TDBTableRecordProba   &Proba) {return DB.DelProcessByProba_Shear (Proba);}
    bool DBUpdRecProcess_Shear     (TDBTableProcess_Shear *pData) {return DB.UpdRecProcess_Shear     (pData);}
    bool DBGetRecProcess_Shear     (TDBTableProcess_Shear *pData) {return DB.GetRecProcess_Shear     (pData);}
    bool DBGetProcessByProba_Shear (TDBTableRecordProba   &Proba,
                                    TDBTableProcess_Shear *pData) {return DB.GetProcessByProba_Shear (Proba,
                                                                                                      pData);}
    bool DBDelReportFileName_Shear (TDBTableProcess_Shear *pData) {return DB.DelReportFileName_Shear (pData);}
    bool DBUpdReportFileName_Shear (TDBTableProcess_Shear *pData) {return DB.UpdReportFileName_Shear (pData);}

    // методы для работы со всем, что относится к экспериментам компрессионного сжатия мерзл. грунтов

    bool DBGetRecExperimentMetaDataByObrazec_FrozenCmprs (TDBTableExperimentMetaData_FrozenCmprs *p_data) {return DB.GetRecExperimentMetaDataByObrazec_FrozenCmprs (p_data);}

    bool DBAddRecProcess_FrozenCmprs     (TDBTableProcess_FrozenCmprs *pData) {return DB.AddRecProcess_FrozenCmprs     (pData);}
    bool DBDelRecProcess_FrozenCmprs     (TDBTableProcess_FrozenCmprs *pData) {return DB.DelRecProcess_FrozenCmprs     (pData);}
    bool DBDelProcessByProba_FrozenCmprs (TDBTableRecordProba   &Proba      ) {return DB.DelProcessByProba_FrozenCmprs (Proba);}
    bool DBUpdRecProcess_FrozenCmprs     (TDBTableProcess_FrozenCmprs *pData) {return DB.UpdRecProcess_FrozenCmprs     (pData);}
    bool DBGetRecProcess_FrozenCmprs     (TDBTableProcess_FrozenCmprs *pData) {return DB.GetRecProcess_FrozenCmprs     (pData);}
    bool DBGetProcessByProba_FrozenCmprs (TDBTableRecordProba   &Proba,
                                          TDBTableProcess_FrozenCmprs *pData) {return DB.GetProcessByProba_FrozenCmprs (Proba,
                                                                                                                        pData);}
    bool DBDelReportFileName_FrozenCmprs (TDBTableProcess_FrozenCmprs *pData) {return DB.DelReportFileName_FrozenCmprs (pData);}
    bool DBUpdReportFileName_FrozenCmprs (TDBTableProcess_FrozenCmprs *pData) {return DB.UpdReportFileName_FrozenCmprs (pData);}

    // методы для работы со всем, что относится к экспериментам определения свойств просадочности

//  bool DBGetRecExperimentMetaDataByObrazec_Slump (TDBTableExperimentMetaData_Slump *p_data) {return DB.GetRecExperimentMetaDataByObrazec_Slump (p_data);}
    bool DBGetRecExperimentMetaDataByObrazec_Slump (TDBTableExperimentMetaData_Universal *p_data) {return DB.GetRecExperimentMetaDataByObrazec_Slump (p_data);}
/*
    bool DBAddRecProcess_Slump           (TDBTableProcess_Slump       *pData) {return DB.AddRecProcess_Slump           (pData);}
    bool DBDelRecProcess_Slump           (TDBTableProcess_Slump       *pData) {return DB.DelRecProcess_Slump           (pData);}
    bool DBDelProcessByProba_Slump       (TDBTableRecordProba   &Proba      ) {return DB.DelProcessByProba_Slump       (Proba);}
    bool DBUpdRecProcess_Slump           (TDBTableProcess_Slump       *pData) {return DB.UpdRecProcess_Slump           (pData);}
    bool DBGetRecProcess_Slump           (TDBTableProcess_Slump       *pData) {return DB.GetRecProcess_Slump           (pData);}
    bool DBGetProcessByProba_Slump       (TDBTableRecordProba   &Proba,
                                          TDBTableProcess_Slump       *pData) {return DB.GetProcessByProba_Slump       (Proba,
                                                                                                                        pData);}
    bool DBDelReportFileName_Slump       (TDBTableProcess_Slump       *pData) {return DB.DelReportFileName_Slump       (pData);}
    bool DBUpdReportFileName_Slump       (TDBTableProcess_Slump       *pData) {return DB.UpdReportFileName_Slump       (pData);}
*/
    bool DBAddRecProcess_Slump           (TDBTableProcess_Universal    *pData) {return DB.AddRecProcess_Slump           (pData);}
    bool DBDelRecProcess_Slump           (TDBTableProcess_Universal    *pData) {return DB.DelRecProcess_Slump           (pData);}
    bool DBDelProcessByProba_Slump       (TDBTableRecordProba   &Proba       ) {return DB.DelProcessByProba_Slump       (Proba);}
    bool DBUpdRecProcess_Slump           (TDBTableProcess_Universal    *pData) {return DB.UpdRecProcess_Slump           (pData);}
    bool DBGetRecProcess_Slump           (TDBTableProcess_Universal    *pData) {return DB.GetRecProcess_Slump           (pData);}
    bool DBGetProcessByProba_Slump       (TDBTableRecordProba   &Proba,
                                          TDBTableProcess_Universal    *pData) {return DB.GetProcessByProba_Slump       (Proba,
                                                                                                                        pData);}
    bool DBDelReportFileName_Slump       (TDBTableProcess_Universal    *pData) {return DB.DelReportFileName_Slump       (pData);}
    bool DBUpdReportFileName_Slump       (TDBTableProcess_Universal    *pData) {return DB.UpdReportFileName_Slump       (pData);}

    // принудительное удаление образца и всех данных, которые к нему относятся (зависят от него)
    bool DBForcedDelDataSinceObrazec  (TDBTableRecordObrazec  &Obrazec) {return DB.ForcedDelDataSinceObrazec (Obrazec);}


    /// @brief Считывание всех обработок по пробе в отдельную специальную структуру
    bool DBGetAllProcessOfProba (TDBTableRecordProba &Proba, TDBAllProcessOfProba &ProbaProc) {return DB.GetAllProcessOfProba (Proba, ProbaProc);}

    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с древовидною моделью представления данных
    /// @{

    /// @brief GetpTreeModel - получение ссылки на древовидную модель данных
    /// @return ссылка на древовидную модель данных
    QAbstractItemModel * GetpTreeModel () {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetpTreeModel";    return pTreeModel;}
    /// @brief GetpTreeProxyModel - получение ссылки на proxy-модель - обёртку
    ///        над древовидной моделью данных, которая обеспечивает необходимую
    ///        фильтрацию и сортировку
    /// @return ссылка proxy-модель
    QSortFilterProxyModel * GetpTreeProxyModel () {if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetpTreeProxyModel";    return pTreeProxyModel;}

    /// @brief ResetFiltrForTreeModel - сброс фильтра над древовидной моделью
    ///        (работает через proxy-модель)
    void ResetFiltrForTreeModel  ();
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
    void SetFiltrForTreeModel    (int Type, QString Text);
    /// @brief метод GetObjectFilterType считывает код типа фильтрации
    ///        по объекту (работает через proxy-модель)
    /// @return значение типа int (TTreeSortFiltrModel::TFilterType), определяющее способ использования фильтра по объекту
    /// <br> TTreeSortFiltrModel::fltrtypeNONE      (0) - отсутствие фильтрации
    /// <br> TTreeSortFiltrModel::fltrtypeID_EQ     (1) - жёсткое равенство ИДЕНТИФИКАТОРА
    ///      объекта в текстовом представлении значению, переданному через параметр Text
    /// <br> TTreeSortFiltrModel::fltrtypeNAME_EXP  (2) - наличие вхождения
    ///      подстроки, переданной через параметр Text, в поле ИМЯ объекта
    int GetObjectFilterType ();
    /// @brief метод GetObjectFilterText считывает текст, используемый для фильтрации по объекту
    /// @return значение типа QString. В зависимости от типа фильтра (см. GetObjectFilterType),
    ///         текст фильтра используется либо как идентификатор объекта, либо как часть имени
    QString GetObjectFilterText ();

    /// \brief AddWithDialogObject -
    ///        добавление нового объекта с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    bool AddWithDialogObject (QModelIndex &Idx);
    /// \brief AddWithDialogSkvazhina -
    ///        добавление новой скважины с выдачей диалога
    ///        редактирования её записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели объекта, к
    ///        которому относится скважина
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    bool AddWithDialogSkvazhina (QModelIndex ParentIdx, QModelIndex &Idx);
    /// \brief AddWithDialogProba -
    ///        добавление новой пробы с выдачей диалога
    ///        редактирования её записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели скважины, к
    ///        которой относится проба
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    bool AddWithDialogProba (QModelIndex ParentIdx, QModelIndex &Idx);
    /// \brief AddWithDialogObrazec -
    ///        добавление нового образца с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели пробы, к
    ///        которой относится образец
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    bool AddWithDialogObrazec (QModelIndex ParentIdx, QModelIndex &Idx);
#ifdef __DELETED_FRAGMENT__
    /// \brief AddWithDialogExperimentMetaData -
    ///        добавление нового описателя эксперимента с выдачей диалога
    ///        редактирования его записи. Если в диалоге пользователь
    ///        выберет отмену, то запись добавляться не будет.
    /// \param ParentIdx - индекс в древовидной модели пробы, к
    ///        которой относится эксперимент
    /// \param Idx - индекс в древовидной модели добавленной записи
    /// \return true если запись произведена, false в противном случае
    bool AddWithDialogExperimentMetaData (QModelIndex ParentIdx, QModelIndex &Idx);
#endif /*__DELETED_FRAGMENT__*/
    /// \brief ImportWithDialogDataOfExperiment_Prs3 -
    ///        импорт данных эксперимента трёхосного сжатия.
    ///        Для ввода параметров будет выдан диалог импорта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        импортироваться не будут.
    ///        Сам импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к указываемому образцу.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData);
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
    bool ImportDataOfExperiment_Prs3_Liga (TExperimentDataImportParam_Prs3_Liga &Params);
    /// \brief ImportWithDialogDataOfExperiment_Cmprs -
    ///        импорт данных эксперимента компрессионного сжатия.
    ///        Для ввода параметров будет выдан диалог импорта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        импортироваться не будут.
    ///        Сам импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к указываемому образцу.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData);
    /// \brief ImportDataOfExperiment_Cmprs_Liga -
    ///        бездиалоговый импорт данных эксперимента компрессионного сжатия.
    ///        Импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к образцу с указанным ID.
    /// \param ObrazecID - ID образца, к которому относится эксперимент
    ///        !!!ATT!!! размеры образца должны быть уже заданы
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportDataOfExperiment_Cmprs_Liga (TExperimentDataImportParam_Cmprs_Liga &Params);
    /// \brief ImportWithDialogDataOfExperiment_Shear -
    ///        импорт данных эксперимента одноплоскостного среза.
    ///        Для ввода параметров будет выдан диалог импорта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        импортироваться не будут.
    ///        Сам импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к указываемому образцу.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData);
    /// \brief ImportWithDialogDataOfExperiment_FrozenCmprs -
    ///        импорт данных эксперимента компрессионного сжатия мерзл. грунтов.
    ///        Для ввода параметров будет выдан диалог импорта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        импортироваться не будут.
    ///        Сам импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к указываемому образцу.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData);
    /// \brief ImportWithDialogDataOfExperiment_Slump -
    ///        импорт данных эксперимента определения свойств просадочности.
    ///        Для ввода параметров будет выдан диалог импорта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        импортироваться не будут.
    ///        Сам импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к указываемому образцу.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
//  bool ImportWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump &ExperimentMetaData);
    bool ImportWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData);
    /// \brief ImportDataOfExperiment_FrozenCmprs_Liga -
    ///        бездиалоговый импорт данных эксперимента компрессионного сжатия мерзл. грунтов.
    ///        Импорт включает считывание данных из указываемого в
    ///        диалоге источника в архивный файл и создание в базе дан-
    ///        ных специального описателя. Данные эксперимента будут
    ///        относиться к образцу с указанным ID.
    /// \param ObrazecID - ID образца, к которому относится эксперимент
    ///        !!!ATT!!! размеры образца должны быть уже заданы
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если импорт произведен, false в противном случае
    bool ImportDataOfExperiment_FrozenCmprs_Liga (TExperimentDataImportParam_FrozenCmprs_Liga &Params);
    /// \brief AddWithDialogProcess_Prs3_FCE - добавление расчёта
    ///        значений Fi, C и E для экспериментов трёхосного сжатию
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \param ProcessData - структура данных расчёта. При успешном
    ///        добавлении расчёта сюда также будут занесены
    ///        все данные
    /// \return true если добавление расчёта произведено успешно, false в противном случае
    bool AddWithDialogProcess_Prs3_FCE      (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData);
    bool AddWithDialogProcess_Prs3_FC       (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData);
    bool AddWithDialogProcess_Prs3_E        (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData);
    bool AddWithDialogProcess_Prs3_CU       (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData);
    bool AddWithDialogProcess_Prs3          (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    bool AddWithDialogProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    /// \brief AddWithDialogProcess_Cmprs - добавление расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \param ProcessData - структура данных расчёта. При успешном
    ///        добавлении расчёта сюда также будут занесены
    ///        все данные
    /// \return true если добавление расчёта произведено успешно, false в противном случае
    bool AddWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Cmprs &ProcessData);
    /// \brief AddWithDialogProcess_Shear - добавление расчёта
    ///        значений Fi и C для экспериментов одноплоскостного среза
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \param ProcessData - структура данных расчёта. При успешном
    ///        добавлении расчёта сюда также будут занесены
    ///        все данные
    /// \return true если добавление расчёта произведено успешно, false в противном случае
    bool AddWithDialogProcess_Shear    (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Shear    &ProcessData);
    /// \brief AddWithDialogProcess_FrozenCmprs - добавление расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию мерзл. грунтов
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \param ProcessData - структура данных расчёта. При успешном
    ///        добавлении расчёта сюда также будут занесены
    ///        все данные
    /// \return true если добавление расчёта произведено успешно, false в противном случае
    bool AddWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_FrozenCmprs &ProcessData);
    /// \brief AddWithDialogProcess_Slump - добавление расчёта
    ///        значений для экспериментов определения свойств просадочности.
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \param ProcessData - структура данных расчёта. При успешном
    ///        добавлении расчёта сюда также будут занесены
    ///        все данные
    /// \return true если добавление расчёта произведено успешно, false в противном случае
//  bool AddWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Slump &ProcessData);
    bool AddWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Universal &ProcessData);
    /// \brief MakeWithDialogReportOfProcess_Prs3_FCE -
    ///        создание отчёта по расчёту
    ///        значений Fi, C и E для экспериментов трёхосного сжатию
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если созданиен отчёта произведено успешно, false в противном случае
    bool MakeWithDialogReportOfProcess_Prs3_FCE      (QAbstractItemModel *pProbaDataModel);
    bool MakeWithDialogReportOfProcess_Prs3_FC       (QAbstractItemModel *pProbaDataModel);
    bool MakeWithDialogReportOfProcess_Prs3_E        (QAbstractItemModel *pProbaDataModel);
    bool MakeWithDialogReportOfProcess_Prs3_CU       (QAbstractItemModel *pProbaDataModel);
    bool MakeWithDialogReportOfProcess_Prs3          (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    bool MakeWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    /// \brief MakeWithDialogReportOfProcess_Cmprs -
    ///        создание отчёта по расчёту
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если созданиен отчёта произведено успешно, false в противном случае
    bool MakeWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Cmprs &ProcessData);
    /// \brief MakeWithDialogReportOfProcess_Shear -
    ///        создание отчёта по расчёту
    ///        значений Fi и C для экспериментов
    ///        одноплоскостного среза
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если созданиен отчёта произведено успешно, false в противном случае
    bool MakeWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Shear &ProcessData);
    /// \brief MakeWithDialogReportOfProcess_FrozenCmprs -
    ///        создание отчёта по расчёту
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию мерзл. грунтов
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если созданиен отчёта произведено успешно, false в противном случае
    bool MakeWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_FrozenCmprs &ProcessData);
    /// \brief MakeWithDialogReportOfProcess_Slump -
    ///        создание отчёта по расчёту экспериментов
    ///        определения свойств просадочности.
    ///        Для ввода параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        создаваться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если созданиен отчёта произведено успешно, false в противном случае
//  bool MakeWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Slump &ProcessData);
    bool MakeWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Universal &ProcessData);

    /// \brief DelWithDialogObject -
    ///        удаление данных объекта с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogObject (QModelIndex Idx);
    /// \brief DelWithDialogSkvazhina -
    ///        удаление данных скважины с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogSkvazhina (QModelIndex Idx);
    /// \brief DelWithDialogProba -
    ///        удаление данных пробы с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogProba (QModelIndex Idx);
    /// \brief DelWithDialogObrazec -
    ///        удаление данных образца с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogObrazec (QModelIndex Idx);
#ifdef __DELETED_FRAGMENT__
    /// \brief DelWithDialogExperimentMetaData -
    ///        удаление описания эксперимента с выдачей запроса на
    ///        подтверждение.
    /// \param Idx - индекс в древовидной модели удаляемой записи
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogExperimentMetaData (QModelIndex Idx);
#endif /*__DELETED_FRAGMENT__*/
    /// \brief DelWithDialogDataOfExperiment_Prs3 -
    ///        удаление описания эксперимента трёхосного сжатия
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется описатель эксперимента, относящийся к указан-
    ///        ному образцу. Если почему-либо к образцу оказалось при-
    ///        вязано более одного описателя, то они будут удалены все
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec);
    /// \brief DelWithDialogDataOfExperiment_Cmprs -
    ///        удаление описания эксперимента компрессионного сжатия
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется описатель эксперимента, относящийся к указан-
    ///        ному образцу. Если почему-либо к образцу оказалось при-
    ///        вязано более одного описателя, то они будут удалены все
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec);
    /// \brief DelWithDialogDataOfExperiment_Shear -
    ///        удаление описания эксперимента одноплоскостного среза
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется описатель эксперимента, относящийся к указан-
    ///        ному образцу. Если почему-либо к образцу оказалось при-
    ///        вязано более одного описателя, то они будут удалены все
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec);
    /// \brief DelWithDialogDataOfExperiment_FrozenCmprs -
    ///        удаление описания эксперимента компрессионного сжатия мерзл. грунтов
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется описатель эксперимента, относящийся к указан-
    ///        ному образцу. Если почему-либо к образцу оказалось при-
    ///        вязано более одного описателя, то они будут удалены все
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec);
    /// \brief DelWithDialogDataOfExperiment_Slump -
    ///        удаление описания эксперимента определения свойств просадочности
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется описатель эксперимента, относящийся к указан-
    ///        ному образцу. Если почему-либо к образцу оказалось при-
    ///        вязано более одного описателя, то они будут удалены все
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \return true если удаление произведено успешно,
    ///         false в противном случае
    bool DelWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec);
    /// \brief DelWithDialogProcess_Prs3_FCE -
    ///        удаление расчёта значений Fi, C и E для экспериментов
    ///        трёхосного сжатию с выдачей запроса на подтверждение.
    ///        Удаляется расчёт, включающий данные только образцов,
    ///        относящихся к указанной пробе. Если почему-либо к пробе
    ///        оказалось привязано более одного расчёта Fi, C и E, то
    ///        они будут удалены все
    /// \param ProbaID - ID пробы
    /// \return
    bool DelWithDialogProcess_Prs3_FCE (int ProbaID);
    bool DelWithDialogProcess_Prs3_FC  (int ProbaID);
    bool DelWithDialogProcess_Prs3_E   (int ProbaID);
    bool DelWithDialogProcess_Prs3_CU  (int ProbaID);
    bool DelWithDialogProcess_Prs3           (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    bool DelWithDialogProcess_Prs3_Combined  (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    /// \brief DelWithDialogProcess_Cmprs -
    ///        удаление расчёта значенийзначений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется расчёт, включающий данные только образцов,
    ///        относящихся к указанной пробе. Если почему-либо к пробе
    ///        оказалось привязано более одного расчёта, то
    ///        они будут удалены все
    /// \param ProbaID - ID пробы
    /// \return
    bool DelWithDialogProcess_Cmprs (int ProbaID);
    /// \brief DelWithDialogProcess_Shear -
    ///        удаление расчёта значений для экспериментов
    ///        одноплоскостного среза
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется расчёт, включающий данные только образцов,
    ///        относящихся к указанной пробе. Если почему-либо к пробе
    ///        оказалось привязано более одного расчёта, то
    ///        они будут удалены все
    /// \param ProbaID - ID пробы
    /// \return
    bool DelWithDialogProcess_Shear (int ProbaID);
    /// \brief DelWithDialogProcess_FrozenCmprs -
    ///        удаление расчёта значенийзначений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию мерзл. грунтов
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется расчёт, включающий данные только образцов,
    ///        относящихся к указанной пробе. Если почему-либо к пробе
    ///        оказалось привязано более одного расчёта, то
    ///        они будут удалены все
    /// \param ProbaID - ID пробы
    /// \return
    bool DelWithDialogProcess_FrozenCmprs (int ProbaID);
    /// \brief DelWithDialogProcess_Slump -
    ///        удаление расчёта для экспериментов
    ///        определения свойств просадочности
    ///        с выдачей запроса на подтверждение.
    ///        Удаляется расчёт, включающий данные только образцов,
    ///        относящихся к указанной пробе. Если почему-либо к пробе
    ///        оказалось привязано более одного расчёта, то
    ///        они будут удалены все
    /// \param ProbaID - ID пробы
    /// \return
    bool DelWithDialogProcess_Slump (int ProbaID);

    /// \brief DelWithDialogReportOfProcess_Prs3_FCE -
    ///        удаление отчёта о расчёте значений Fi, C и E для экспериментов
    ///        трёхосного сжатию с выдачей запроса на подтверждение.
    /// \param pProbaDataModel
    /// \return
    bool DelWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel);
    bool DelWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel);
    bool DelWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel);
    bool DelWithDialogReportOfProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool DelWithDialogReportOfProcess_Prs3          (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    bool DelWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    /// \brief DelWithDialogReportOfProcess_Cmprs -
    ///        удаление отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию
    ///        с выдачей запроса на подтверждение.
    /// \param pProbaDataModel
    /// \return
    bool DelWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief DelWithDialogReportOfProcess_Shear -
    ///        удаление отчёта о расчёте значений
    ///        для экспериментов одноплоскостного среза
    ///        с выдачей запроса на подтверждение.
    /// \param pProbaDataModel
    /// \return
    bool DelWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel);
    /// \brief DelWithDialogReportOfProcess_FrozenCmprs -
    ///        удаление отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию мерзл. грунтов
    ///        с выдачей запроса на подтверждение.
    /// \param pProbaDataModel
    /// \return
    bool DelWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief DelWithDialogReportOfProcess_Slump -
    ///        удаление отчёта о расчёте значений
    ///        для экспериментов определения свойств просадочности
    ///        с выдачей запроса на подтверждение.
    /// \param pProbaDataModel
    /// \return
    bool DelWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel);

    /// \brief EditWithDialogObject -
    ///        редактирование данных объекта с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    bool EditWithDialogObject (QModelIndex Idx);
    /// \brief EditWithDialogSkvazhina -
    ///        редактирование данных скважины с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    bool EditWithDialogSkvazhina (QModelIndex Idx);
    /// \brief EditWithDialogProba -
    ///        редактирование данных пробы с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    bool EditWithDialogProba (QModelIndex Idx);
    /// \brief EditWithDialogObrazec -
    ///        редактирование данных образца с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    bool EditWithDialogObrazec (QModelIndex Idx);
#ifdef __DELETED_FRAGMENT__
    /// \brief EditWithDialogExperimentMetaData -
    ///        редактирование описателя эксперимента с выдачей соответ-
    ///        ствующего диалога.
    /// \param Idx - индекс в древовидной модели редактируемой записи
    /// \return true если редактирование произведено успешно,
    ///         false в противном случае
    bool EditWithDialogExperimentMetaData (QModelIndex Idx);
#endif /*__DELETED_FRAGMENT__*/
    /// \brief EditWithDialogDataOfExperiment_Prs3 -
    ///        редактирование описателя данных эксперимента трёхосного сжатия
    ///        в виде отдельного диалога.
    ///        Для редактирования параметров будет выдан диалог корректировки.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если редактирование произведено, false в противном случае
    bool EditWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData);
    /// \brief EditWithDialogDataOfExperiment_Cmprs -
    ///        редактирование описателя данных эксперимента компрессионного сжатия
    ///        в виде отдельного диалога.
    ///        Для редактирования параметров будет выдан диалог корректировки.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если редактирование произведено, false в противном случае
    bool EditWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData);
    /// \brief EditWithDialogDataOfExperiment_Shear -
    ///        редактирование описателя данных эксперимента трёхосного сжатия
    ///        в виде отдельного диалога.
    ///        Для редактирования параметров будет выдан диалог корректировки.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если редактирование произведено, false в противном случае
#ifdef __DELETED_FRAGMENT__
    bool EditWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData);
    bool EditWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Srez &ExperimentMetaData);
#endif /*__DELETED_FRAGMENT__*/
    bool EditWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData);
    /// \brief EditWithDialogDataOfExperiment_FrozenCmprs -
    ///        редактирование описателя данных эксперимента компрессионного сжатия мерзл. грунтов
    ///        в виде отдельного диалога.
    ///        Для редактирования параметров будет выдан диалог корректировки.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если редактирование произведено, false в противном случае
    bool EditWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData);
    /// \brief EditWithDialogDataOfExperiment_Slump -
    ///        редактирование описателя данных эксперимента определения свойств просадочности
    ///        в виде отдельного диалога.
    ///        Для редактирования параметров будет выдан диалог корректировки.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если редактирование произведено, false в противном случае
//  bool EditWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump &ExperimentMetaData);
    bool EditWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData);
    /// \brief EditWithDialogProcess_Prs3_FCE - редактирование расчёта
    ///        значений Fi, C и E для экспериментов трёхосного сжатию
    ///        Для редактирование параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        изменяться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если правка расчёта произведена успешно, false в противном случае
    bool EditWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogProcess_Prs3          (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    bool EditWithDialogProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName);
    /// \brief EditWithDialogProcess_Cmprs - редактирование расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию
    ///        Для редактирование параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        изменяться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если правка расчёта произведена успешно, false в противном случае
    bool EditWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogProcess_Shear - редактирование расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        одноплоскостного среза
    ///        Для редактирование параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        изменяться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel),
    ///        которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если правка расчёта произведена успешно, false в
    ///        противном случае
    bool EditWithDialogProcess_Shear (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogProcess_FrozenCmprs - редактирование расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию мерзл. грунтов
    ///        Для редактирование параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        изменяться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если правка расчёта произведена успешно, false в противном случае
    bool EditWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogProcess_Slump - редактирование расчёта
    ///        значений для экспериментов определения свойств просадочности.
    ///        Для редактирование параметров будет выдан диалог расчёта.
    ///        Если в диалоге пользователь выберет отмену, то данные
    ///        изменяться не будут.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если правка расчёта произведена успешно, false в противном случае
    bool EditWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel);

    /// \brief EditWithDialogReportOfProcess_Prs3_FCE -
    ///        правка отчёта о расчёте значений Fi, C и E для экспериментов
    ///        трёхосного сжатию.
    /// \param pProbaDataModel
    /// \return
    bool EditWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogReportOfProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool EditWithDialogReportOfProcess_Prs3          (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    bool EditWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    /// \brief EditWithDialogReportOfProcess_Cmprs -
    ///        правка отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию.
    /// \param pProbaDataModel
    /// \return
    bool EditWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogReportOfProcess_Shear -
    ///        правка отчёта о расчёте значений
    ///        для экспериментов одноплоскостного среза.
    /// \param pProbaDataModel
    /// \return
    bool EditWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogReportOfProcess_FrozenCmprs -
    ///        правка отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию мерзл. грунтов.
    /// \param pProbaDataModel
    /// \return
    bool EditWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief EditWithDialogReportOfProcess_Slump -
    ///        правка отчёта о расчёте значений
    ///        для экспериментов определения свойств просадочности
    /// \param pProbaDataModel
    /// \return
    bool EditWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel);


    /// \brief ViewWithDialogObject -
    ///        просмотр данных объекта в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    bool ViewWithDialogObject (QModelIndex Idx);
    /// \brief ViewWithDialogSkvazhina -
    ///        просмотр данных скважины в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    bool ViewWithDialogSkvazhina (QModelIndex Idx);
    /// \brief ViewWithDialogProba -
    ///        просмотр данных пробы в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    bool ViewWithDialogProba (QModelIndex Idx);
    /// \brief ViewWithDialogObrazec -
    ///        просмотр данных образца в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    bool ViewWithDialogObrazec (QModelIndex Idx);
#ifdef __DELETED_FRAGMENT__
    /// \brief ViewWithDialogExperimentMetaData -
    ///        просмотр описателя образца в виде отдельного диалога.
    /// \param Idx - индекс в древовидной модели просматриваемой
    ///        записи
    /// \return true если просмотр произведен успешно,
    ///         false в противном случае
    bool ViewWithDialogExperimentMetaData (QModelIndex Idx);
#endif /*__DELETED_FRAGMENT__*/
    /// \brief ViewWithDialogDataOfExperiment_Prs3 -
    ///        просмотр описателя данных эксперимента трёхосного сжатия
    ///        в виде отдельного диалога.
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData);
    /// \brief ViewWithDialogDataOfExperiment_Cmprs -
    ///        просмотр описателя данных эксперимента компрессионного сжатия
    ///        в виде отдельного диалога.
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData);
    /// \brief ViewWithDialogDataOfExperiment_Shear -
    ///        просмотр описателя данных эксперимента одноплоскостного среза
    ///        в виде отдельного диалога.
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData);
    /// \brief ViewWithDialogDataOfExperiment_FrozenCmprs -
    ///        просмотр описателя данных эксперимента компрессионного сжатия мерзл. грунтов
    ///        в виде отдельного диалога.
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData);
    /// \brief ViewWithDialogDataOfExperiment_Slump -
    ///        просмотр описателя данных эксперимента определения свойств просадочности
    ///        в виде отдельного диалога.
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param Obrazec - структура данных образца, к
    ///        которому относится эксперимент
    /// \param ExperimentMetaData - структура метаданных (описателя дан-
    ///        ных) эксперимента
    /// \return true если просмотр произведен, false в противном случае
//  bool ViewWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump &ExperimentMetaData);
    bool ViewWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData);
    /// \brief ViewWithDialogProcess_Prs3_FCE - просмотр расчёта
    ///        значений Fi, C и E для экспериментов трёхосного сжатию
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogProcess_Prs3           (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    bool ViewWithDialogProcess_Prs3_Combined  (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    /// \brief ViewWithDialogProcess_Cmprs - просмотр расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogProcess_Shear - просмотр расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        одноплоскостного среза
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogProcess_Shear (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogProcess_FrozenCmprs - просмотр расчёта
    ///        значений Eoed, Eoed_ref, Ek и m для экспериментов
    ///        компрессионного сжатию мерзл. грунтов
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogProcess_Slump - просмотр расчёта
    ///        значений для экспериментов определения свойств просадочности
    ///        Для показа параметров будет выдан диалог просмотра.
    /// \param pProbaDataModel - ссылка на модель (TProbaDataModel), которая содержит
    ///        данные по пробе и всем относящимся к ней образцам
    /// \return true если просмотр произведен, false в противном случае
    bool ViewWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel);

    /// \brief ViewWithDialogReportOfProcess_Prs3_FCE -
    ///        просмотр отчёта о расчёте значений Fi, C и E для экспериментов
    ///        трёхосного сжатию.
    /// \param pProbaDataModel
    /// \return
    bool ViewWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogReportOfProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogReportOfProcess_Prs3          (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    bool ViewWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName);
    /// \brief ViewWithDialogReportOfProcess_Cmprs -
    ///        просмотр отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию.
    /// \param pProbaDataModel
    /// \return
    bool ViewWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogReportOfProcess_Shear -
    ///        просмотр отчёта о расчёте значений
    ///        для экспериментов одноплоскостного среза.
    /// \param pProbaDataModel
    /// \return
    bool ViewWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogReportOfProcess_FrozenCmprs -
    ///        просмотр отчёта о расчёте значений
    ///        Eoed, Eoed_ref, Ek
    ///        для экспериментов компрессионного сжатию мерзл. грунтов.
    /// \param pProbaDataModel
    /// \return
    bool ViewWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel);
    /// \brief ViewWithDialogReportOfProcess_Slump -
    ///        просмотр отчёта о расчёте значений
    ///        для экспериментов определения свойств просадочности
    /// \param pProbaDataModel
    /// \return
    bool ViewWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel);

    void SetInTreeFlag_Obrazec            (bool Flag) {ShowInTree_Obrazec            = Flag;}
    void SetInTreeFlag_ExperimentMetaData (bool Flag) {ShowInTree_ExperimentMetaData = Flag;}

    /// @}

    bool NeedConfirmToDelete_Obrazec   (TDBTableRecordObrazec   &Obrazec  , QString &Reason);
    bool NeedConfirmToDelete_Proba     (TDBTableRecordProba     &Proba    , QString &Reason);
    bool NeedConfirmToDelete_Skvazhina (TDBTableRecordSkvazhina &Skvazhina, QString &Reason);
    bool NeedConfirmToDelete_Object    (TDBTableRecordObject    &Object   , QString &Reason);

    bool CanBeEdited_Skvazhina         (TDBTableRecordSkvazhina &Skvazhina, QString &Reason);
    bool CanBeEdited_Object            (TDBTableRecordObject    &Object   , QString &Reason);

    bool DBGetChildsIDList_Proba     (TDBTableRecordProba     &Proba    , QList <int> &IDList) {return DB.GetChildsIDList_Proba     (Proba    , IDList);}
    bool DBGetChildsIDList_Skvazhina (TDBTableRecordSkvazhina &Skvazhina, QList <int> &IDList) {return DB.GetChildsIDList_Skvazhina (Skvazhina, IDList);}
    bool DBGetChildsIDList_Object    (TDBTableRecordObject    &Object   , QList <int> &IDList) {return DB.GetChildsIDList_Object    (Object   , IDList);}

    /*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
    /// @name методы работы с отдельной моделью данных описателей экспериментов
    /// @{
    QSqlTableModel *GetExperimentMetaDataModel () {return pExperimentMetaDataModel;}
    /// @}
#endif /*__DELETED_FRAGMENT__*/

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "пробы (монолиты) 
    ///       объекта"
    /// @{
//  QSqlQueryModel *MakeProbaOfObjectModel ();
//  bool            ProbaOfObjectModelSetObjectID (QSqlQueryModel *pModel, int ObjectID);
    QAbstractItemModel *MakeProbaOfObjectModel ();
    bool                ProbaOfObjectModelSetObjectID (QAbstractItemModel *pModel, int ObjectID);
    bool                ProbaOfObjectModelSaveData    (QAbstractItemModel *pModel);
    bool                ProbaOfObjectModelClear       (QAbstractItemModel *pModel);
    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "пробы (монолиты)
    ///       скважины"
    /// @{
//  QSqlQueryModel *MakeProbaOfSkvazhinaModel ();
//  bool            ProbaOfSkvazhinaModelSetSkvazhinaID (QSqlQueryModel *pModel, int SkvazhinaID);
    QAbstractItemModel *MakeProbaOfSkvazhinaModel ();
    bool                ProbaOfSkvazhinaModelSetSkvazhinaID (QAbstractItemModel *pModel, int SkvazhinaID);
    bool                ProbaOfSkvazhinaModelSaveData       (QAbstractItemModel *pModel);
    bool                ProbaOfSkvazhinaModelClear          (QAbstractItemModel *pModel);
    /// @}

    /*------------------------------------------------------------------*/
    /// @name методы работы с отдельной моделью данных "данные пробы
    ///       (монолита)"
    /// @{
    QAbstractItemModel *MakeProbaDataModel ();
//  QStandardItemModel *GetProbaDataHeader () {return pProbaDataHeader;}
    bool                ProbaDataModelSetProbaID (QAbstractItemModel *pModel, int ProbaID);
    bool                ProbaDataModelSaveData   (QAbstractItemModel *pModel);
//  void                ProbaDataModelRefresh    (QAbstractItemModel *pModel);
    bool                ProbaDataModelClear      (QAbstractItemModel *pModel);
    /// @}

    /*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
    /// @name методы работы с отдельными моделями обработок экспериментов
    /// @{
    QSqlTableModel *GetProcessFCEModel () {return pProcessFCEModel;}
    /// @}
#endif /*__DELETED_FRAGMENT__*/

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
//  bool NewVoidRecord          (QModelIndex ParentNodeIndex, QVariant &Data);
    bool NewVoidRecordObject    (                             TDBTableRecordObject    &Data);
    bool NewVoidRecordSkvazhina (QModelIndex ParentNodeIndex, TDBTableRecordSkvazhina &Data);
    bool NewVoidRecordProba     (QModelIndex ParentNodeIndex, TDBTableRecordProba     &Data);
    bool NewVoidRecordObrazec   (QModelIndex ParentNodeIndex, TDBTableRecordObrazec   &Data);

    bool NewVoidRecordObject   (                             TBaseRecordObject   &Data);
    bool NewVoidRecordBorehole (QModelIndex ParentNodeIndex, TBaseRecordBorehole &Data);
    bool NewVoidRecordMonolith (QModelIndex ParentNodeIndex, TBaseRecordMonolith &Data);
    bool NewVoidRecordSpecimen (QModelIndex ParentNodeIndex, TBaseRecordSpecimen &Data);


#ifdef __DELETED_FRAGMENT__
    bool NewVoidRecordExperimentMetaData (QModelIndex ParentNodeIndex, TDBTableRecordExperimentMetaData &Data);
#endif /*__DELETED_FRAGMENT__*/
    bool NewVoidRecordExperimentMetaData_Prs3        (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3        &Data);
    bool NewVoidRecordExperimentMetaData_Cmprs       (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs       &Data);
    bool NewVoidRecordExperimentMetaData_Shear       (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear       &Data);
    bool NewVoidRecordExperimentMetaData_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &Data);
//  bool NewVoidRecordExperimentMetaData_Slump       (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump       &Data);
    bool NewVoidRecordExperimentMetaData_Universal   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal   &Data);
    bool NewVoidRecordProcess_Prs3_FCE               (TDBTableProcess_Prs3        &Process, bool FC, bool E);
    bool NewVoidRecordProcess_Prs3_FCE_CU            (TDBTableProcess_Prs3        &Process                 );
    bool NewVoidRecordProcess_Prs3                   (TDBTableProcess_Prs3        &Process                 );
    bool NewVoidRecordProcess_Cmprs                  (TDBTableProcess_Cmprs       &Process                 );
    bool NewVoidRecordProcess_Shear                  (TDBTableProcess_Shear       &Process                 );
    bool NewVoidRecordProcess_FrozenCmprs            (TDBTableProcess_FrozenCmprs &Process                 );
//  bool NewVoidRecordProcess_Slump                  (TDBTableProcess_Slump       &Process                 );
    bool NewVoidRecordProcess_Slump                  (TDBTableProcess_Universal   &Process                 );

    /// @}

    /// \brief SendDataChangedSignal приводит к тому, что модель данных
    ///        формирует сигнал о том, что её данные изменились (может
    ///        потребоваться для перерисовки использующих эту модель
    ///        widget-ов)
    void SendDataChangedSignal () {emit SignalDataOpened ();}

    /*------------------------------------------------------------------*/
    /// @name методы для работы с Widget-ами управления данными
    /// @{

    QWidget * MakeWidgetTreeView    (QWidget *pParent);
    QWidget * MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView);
    QWidget * MakeWidgetTreeFilter  (QWidget *pParent);
    QWidget * MakeWidgetTwoPanels   (QWidget *pParent);

    void     SetCommonParentWidget  (QWidget *pParent) {pCommonParentWidget = pParent;}
    QWidget *GetpCommonParentWidget ()                 {return pCommonParentWidget   ;}

    QWidget * MakeWidgetTreeView    (                  ) {return MakeWidgetTreeView    (pCommonParentWidget           );}
    QWidget * MakeWidgetTreeButtons (QWidget *pTreeView) {return MakeWidgetTreeButtons (pCommonParentWidget, pTreeView);}
    QWidget * MakeWidgetTreeFilter  (                  ) {return MakeWidgetTreeFilter  (pCommonParentWidget           );}
    QWidget * MakeWidgetTwoPanels   (                  ) {return MakeWidgetTwoPanels   (pCommonParentWidget           );}

    void      WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetType01     (QWidget *pTreeButtons);
    void      WidgetTreeButtonsSetType02     (QWidget *pTreeButtons);

    void      WidgetsSendRepaintSignal ();

#ifdef __DELETED_FRAGMENT__
    QWidget * MakeWidgetDataEnter   (QWidget *pParent, QModelIndex SelectedElement);
#endif /*__DELETED_FRAGMENT__*/

    QModelIndex TreeViewSelectedElementIndex (QWidget *pWidgetWithTreeView);
    void        TreeViewSelectElementByIndex (QWidget *pWidgetWithTreeView, QModelIndex TreeModelIndex);

    void ObrazecSelectButton_SetVisible (QWidget *pWidgetTwoPanels, bool VisibleFlag);
    bool ObrazecSelectButton_IsVisible  (QWidget *pWidgetTwoPanels);

    /// @}

    enum
    {
        exptypePRS3        = 0, ///< эксперимент трёхосного сжатия
        exptypePRS3_RZGR   = 1, ///< эксперимент трёхосного сжатия с разгрузкою
        exptypeCMPRS       = 2, ///< эксперимент компрессионного сжатия
        exptypeSHEAR       = 3, ///< эксперимент одноплоскостного среза
        exptypeFROZENCMPRS = 4, ///< эксперимент компрессионного сжатия мерзл. грунтов
        exptypeSLUMP       = 5, ///< эксперимент определения свойств просадочности

        exptypeStub = -1
    }
    ExperimentTypeIndexes;

    void GetListOfExperimentTypes (QList <QString> &List);
    void GetListOfDataSourceTypes (int ExperimentTypeIdx, QList <QString> &List);
    void GetListOfExperimentExtraParamTypes (QList <QString> &List);

    void GetListsOfDataSourceTypes_ByExperimentID (int ExperimentTypeID, QList <int> &IdxList, QList <QString> &TextList);

    /// признак того, что включена возможность обработки результатов экспериментов
    bool IsProcessingEnabled  ()         {return ProcessingEnabledFlag;}
    void SetProcessingEnabled (bool Val) { ProcessingEnabledFlag = Val;}

    /// задание различных параметров библиотеки через специальную строку.
    /// Предназначено для использования при активации вызывающей программы
    void SetInstallParams (QString ParamsString);


    /*------------------------------------------------------------------*/
    /// @name методы для работы с отчётами по результатам обработки
    /// @{

    static TReportParams_OLD   ReportParams_OLD;

    static QVector <TReportTemplateFileTag> ReportTemplateFileTags;

    /// \brief ReportTemplateFileSelectAndEdit - выбор и редактирование (разметка)
    ///     файла шаблона отчётов.
    /// \return true если файл был выбран и открыт для разметки
    bool ReportTemplateFileSelectAndEdit ();

   /// @}

    /*------------------------------------------------------------------*/
    static void ShowMsg (QString txt);
    static void ShowWrn (QString txt);
    static void ShowErr (QString txt);

    /*------------------------------------------------------------------*/
  signals:

    void SignalDataOpened (); ///< Сигнал о том, что произошло полное открытие данных (открытие базы данных и подключение моделей)
    void SignalDataClosed (); ///< Сигнал о том, что произошло полное закрытие данных (отключение  моделей и закрытие базы данных)

    void SignalDBOpened (); ///< Сигнал о том, что произошло открытие базы данных
    void SignalDBClosed (); ///< Сигнал о том, что произошло закрытие базы данных

    void SignalAddedRecObject      ();
    void SignalAddedRecSkvazhina   ();
    void SignalAddedRecProba       ();
    void SignalAddedRecObrazec     ();
    void SignalAddedRecExperimentMetaData ();

    void SignalDeletedRecObject    ();
    void SignalDeletedRecSkvazhini ();
    void SignalDeletedRecProba     ();
    void SignalDeletedRecObrazec   ();
    void SignalDeletedRecExperimentMetaData ();

    void SignalUpdatedRecObject    ();
    void SignalUpdatedRecSkvazhini ();
    void SignalUpdatedRecProba     ();
    void SignalUpdatedRecObrazec   ();
    void SignalUpdatedRecExperimentMetaData ();

    void SignalReadedRecObject     ();
    void SignalReadedRecSkvazhini  ();
    void SignalReadedRecProba      ();
    void SignalReadedRecObrazec    ();
    void SignalReadedRecExperimentMetaData ();

    void SignalTreeModelOpened (); ///< Сигнал о том, что была открыта (переоткрыта) древовидная модель
    void SignalTreeModelClosed (); ///< Сигнал о том, что была закрыта               древовидная модель

    void SignalDataChangedObject    ();
    void SignalDataChangedSkvazhini ();
    void SignalDataChangedProba     ();
    void SignalDataChangedObrazec   ();
    void SignalDataChangedExperimentMetaData ();

  private slots:

    void SlotEmitBaseSignalObrazecSelectedByButton (const TDBTableRecordObrazec  &aObrazec)
    {
        TBaseRecordSpecimen specimen = *((TBaseRecordSpecimen *)(&aObrazec));
        BaseSignals.EmitSignalObrazecSelectedByButton (specimen);
    }

  private:

    QDir    DBDir;
    QString DBFileName;
    QString DBFullFileName;
    QDir    FileArchieveDir;
//  QDir    LastReportDir;
    QDir    ReportsDir;

    QDir PluginDocDir;

    TDataBase DB;

    TDataBaseTreeNode   *pTreeRootNode  ;
    TDataBaseTreeModel  *pTreeModel     ;
    TTreeSortFiltrModel *pTreeProxyModel;

#ifdef __DELETED_FRAGMENT__
    QSqlTableModel *pExperimentMetaDataModel;
#endif /*__DELETED_FRAGMENT__*/
    QSqlQueryModel *pProbaOfObjectModel     ;
    QSqlQueryModel *pProbaOfSkvazhinaModel  ;

//  QStandardItemModel *pProbaDataHeader;

#ifdef __DELETED_FRAGMENT__
    QSqlTableModel *pProcessFCEModel;
#endif /*__DELETED_FRAGMENT__*/

    TDBSignals   Signals;
    TBaseSignals BaseSignals;


    // считывание данных из БД в древовидную модель (начиная с корневого элемента)
    bool TreeReadAllObjects   (TDataBaseTreeNode *pParent);
    bool TreeReadAllSkvazhina (TDataBaseTreeNode *pParent);
    bool TreeReadAllProba     (TDataBaseTreeNode *pParent);
    bool TreeReadAllObrazec   (TDataBaseTreeNode *pParent);
#ifdef __DELETED_FRAGMENT__
    bool TreeReadAllExperimentMetaData (TDataBaseTreeNode *pParent);
#endif /*__DELETED_FRAGMENT__*/

    bool ShowInTree_Obrazec           ;
    bool ShowInTree_ExperimentMetaData;

    // типы данные и методы для определения списков типов экспериментов и источников данных
    typedef struct TDataSourceType
    {
        int     ID  ;
        QString Name;
    }
    TDataSourceType;

    typedef struct TExperimentType
    {
        int     ID  ;
        QString Name;
        QList <TDataSourceType> DataSources;
    }
    TExperimentType;

    QList <TExperimentType> ExperimentTypes;
    void FillExperimentTypes ();

    QList <QString> ExperimentExtraParamTypes;
    void FillExperimentExtraParamTypes ();

    QWidget *pCommonParentWidget;
/*
    void ShowMsg (QString txt);
    void ShowWrn (QString txt);
    void ShowErr (QString txt);
*/
    bool AddWithDialogProcess_Prs3_FCE_FC_E  (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, bool FC, bool E);
    bool DelWithDialogProcess_Prs3_FCE_FC_E  (int ProbaID, bool FC, bool E);
    bool EditWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E);
//  bool ViewWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E, bool UsePrs3Common = false);
    bool ViewWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E);

    bool DelWithDialogReportOfProcess_Prs3_FCE_FC_E  (QAbstractItemModel *pProbaDataModel, bool FC, bool E);
    bool MakeWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E);
    bool EditWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E);
    bool ViewWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E);
/*
    bool AddWithDialogProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData);
    bool DelWithDialogProcess_Prs3_CU  (int ProbaID);
    bool EditWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel);
    bool ViewWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel);

    bool DelWithDialogReportOfProcess_Prs3_CU  (QAbstractItemModel *pProbaDataModel);
    bool MakeWithDialogReportOfProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel);
*/
    bool ProcessingEnabledFlag; ///< признак того, что включена возможность обработки результатов экспериментов

    /**
     * нхождение пути по которому расположена программа редактирования шаблона
     */
    QString GetPathToTemplateEditProgramm (QString argFileName);
    bool    SearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch);
};



/*------------------------------------------------------------------*/




#endif // TDATAMANAGER_H

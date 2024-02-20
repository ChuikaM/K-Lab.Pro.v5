/** *****************************************************************
 ** @file    datamanager.cpp
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 06.03.2018
 ** @date    last update : 18.02.2022
 ** @brief   LigaProc
 ** @details main file of implementation of plugin functionality
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "datamanager.h"
//#include <QSqlQuery>
//#include <QSqlDatabase>
#include <QMessageBox>
#include <QFileInfo>
#include <QString>
#include <QDir>
#include <QSettings>
#include <QFileDialog>
#include <QMessageBox>
#include <QTemporaryFile>

#include "widgettreeview.h"
#include "widgettreebuttons.h"
#include "widgettreefilter.h"
#include "widgettwopanels.h"
//#include "dialogdataenter.h"
#include "dlg_onerecobjects.h"
#include "dlg_onerecskvazhina.h"
#include "dlg_onerecproba.h"
#include "dlg_onerecobrazec.h"
//#include "dialogonerecexperimentmetadata.h"
//#include "dialogmetadataprs3.h"
#include "dlg_experimentprs3.h"
#include "dlg_experimentcmprs.h"
#include "dlg_experimentshear.h"
#include "dlg_experimentfrozencmprs.h"
#include "dlg_experimentslump.h"
#include "dlg_processprs3fce.h"
#include "dlg_processprs3cu.h"
#include "dlg_processprs3enu.h"
#include "dlg_processprs3e50.h"
#include "dlg_processprs3eur.h"
#include "dlg_processprs3dilatan.h"
#include "dlg_processcmprs.h"
#include "dlg_processhear.h"
#include "dlg_processfrozencmprs.h"
#include "dlg_processslump.h"
#include "probadatamodel.h"
#include "probaofobjectmodel.h"
#include "probaofskvazhinamodel.h"
#include "reportparamsdialog.h"
#include "reportparamsdialog_v3.h"
#include "programm_options.h"
#include "experiment_type_names.h"
#include "experiment_type_data_SLUMP.h"

TReportParams_OLD TDataManager :: ReportParams_OLD;

QVector <TReportTemplateFileTag> TDataManager :: ReportTemplateFileTags;

/*------------------------------------------------------------------*/
/* Выделение места под список названий и других параметров грунтов  */
/* (объявление смотри в datatablestruct.h)                          */
/*------------------------------------------------------------------*/
//QList <TGrunts::TGruntData> TGrunts :: Data;

/*==================================================================*/
/*               служебные и вспомогательные методы                 */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* constructor                                                      */
/*------------------------------------------------------------------*/
TDataManager :: TDataManager ()
{

    DebugCfg::ReadSettings ();

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : constructor: begin";

    // первоначальный сброс имени файла Базы Данных и пути к ней
    DBFileName = "";
    DBFullFileName = QDir::rootPath ();
    DBDir.cd (DBFullFileName);
    FileArchieveDir.cd (QDir::rootPath());
//  LastReportDir  .cd (QDir::rootPath());
//  ReportsDir     .cd (QDir::rootPath());
//  TDataManager::ReportParams.DefaultReportDir = QDir::rootPath ();
    TDataManager::ReportParams_OLD.ReportsDir.cd (QDir::rootPath ());
//  TDataManager::ReportParamsCommon.ReportsDir.cd (QDir::rootPath ());
    ReportsDir     .cd (QDir::rootPath());

    PluginDocDir = QDir ();

    // первоначальное обнуление элементов-указателей
    pTreeRootNode   = NULL;
    pTreeModel      = NULL;
    pTreeProxyModel = NULL;

#ifdef __DELETED_FRAGMENT__
    pExperimentMetaDataModel = NULL;
#endif /*__DELETED_FRAGMENT__*/
    pProbaOfObjectModel      = NULL;
    pProbaOfSkvazhinaModel   = NULL;

//  pProbaDataHeader = TProbaDataModel :: MakeProbaDataHeaderModel (this);

#ifdef __DELETED_FRAGMENT__
    pProcessFCEModel = NULL;
#endif /*__DELETED_FRAGMENT__*/

    pCommonParentWidget = 0;

    ShowInTree_Obrazec            = false;
    ShowInTree_ExperimentMetaData = false;
/*
    ShowInTree_Obrazec            = true ;
    ShowInTree_ExperimentMetaData = true ;
*/
    // формирование сигналов менеджера данных по появлению сигналов базы данных
    QObject :: connect (&DB, SIGNAL(SignalDBOpened ()), this, SIGNAL(SignalDBOpened ()));
    QObject :: connect (&DB, SIGNAL(SignalDBClosed ()), this, SIGNAL(SignalDBClosed ()));

    QObject :: connect (&DB, SIGNAL(SignalAddedRecObject      ()), this, SIGNAL(SignalAddedRecObject      ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecSkvazhina   ()), this, SIGNAL(SignalAddedRecSkvazhina   ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecProba       ()), this, SIGNAL(SignalAddedRecProba       ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecObrazec     ()), this, SIGNAL(SignalAddedRecObrazec     ()));
    QObject :: connect (&DB, SIGNAL(SignalAddedRecExperimentMetaData ()), this, SIGNAL(SignalAddedRecExperimentMetaData ()));

    QObject :: connect (&DB, SIGNAL(SignalDeletedRecObject    ()), this, SIGNAL(SignalDeletedRecObject    ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecSkvazhini ()), this, SIGNAL(SignalDeletedRecSkvazhini ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecProba     ()), this, SIGNAL(SignalDeletedRecProba     ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecObrazec   ()), this, SIGNAL(SignalDeletedRecObrazec   ()));
    QObject :: connect (&DB, SIGNAL(SignalDeletedRecExperimentMetaData ()), this, SIGNAL(SignalDeletedRecExperimentMetaData ()));

    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecObject    ()), this, SIGNAL(SignalUpdatedRecObject    ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecSkvazhini ()), this, SIGNAL(SignalUpdatedRecSkvazhini ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecProba     ()), this, SIGNAL(SignalUpdatedRecProba     ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecObrazec   ()), this, SIGNAL(SignalUpdatedRecObrazec   ()));
    QObject :: connect (&DB, SIGNAL(SignalUpdatedRecExperimentMetaData ()), this, SIGNAL(SignalUpdatedRecExperimentMetaData ()));

    QObject :: connect (&DB, SIGNAL(SignalReadedRecObject     ()), this, SIGNAL(SignalReadedRecObject     ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecSkvazhini  ()), this, SIGNAL(SignalReadedRecSkvazhini  ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecProba      ()), this, SIGNAL(SignalReadedRecProba      ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecObrazec    ()), this, SIGNAL(SignalReadedRecObrazec    ()));
    QObject :: connect (&DB, SIGNAL(SignalReadedRecExperimentMetaData ()), this, SIGNAL(SignalReadedRecExperimentMetaData ()));

    // формирование сигналов элемента Signals по появлению сигналов менеджера данных

    QObject :: connect (this, SIGNAL(SignalDataOpened ()), &(this->Signals), SIGNAL(SignalDataOpened ()));
    QObject :: connect (this, SIGNAL(SignalDataClosed ()), &(this->Signals), SIGNAL(SignalDataClosed ()));

    QObject :: connect (this, SIGNAL(SignalAddedRecObject      ()), &(this->Signals), SIGNAL(SignalAddedRecObject      ()));
    QObject :: connect (this, SIGNAL(SignalAddedRecSkvazhina   ()), &(this->Signals), SIGNAL(SignalAddedRecSkvazhina   ()));
    QObject :: connect (this, SIGNAL(SignalAddedRecProba       ()), &(this->Signals), SIGNAL(SignalAddedRecProba       ()));
    QObject :: connect (this, SIGNAL(SignalAddedRecObrazec     ()), &(this->Signals), SIGNAL(SignalAddedRecObrazec     ()));
    QObject :: connect (this, SIGNAL(SignalAddedRecExperimentMetaData ()), &(this->Signals), SIGNAL(SignalAddedRecExperimentMetaData ()));

    QObject :: connect (this, SIGNAL(SignalDeletedRecObject    ()), &(this->Signals), SIGNAL(SignalDeletedRecObject    ()));
    QObject :: connect (this, SIGNAL(SignalDeletedRecSkvazhini ()), &(this->Signals), SIGNAL(SignalDeletedRecSkvazhini ()));
    QObject :: connect (this, SIGNAL(SignalDeletedRecProba     ()), &(this->Signals), SIGNAL(SignalDeletedRecProba     ()));
    QObject :: connect (this, SIGNAL(SignalDeletedRecObrazec   ()), &(this->Signals), SIGNAL(SignalDeletedRecObrazec   ()));
    QObject :: connect (this, SIGNAL(SignalDeletedRecExperimentMetaData ()), &(this->Signals), SIGNAL(SignalDeletedRecExperimentMetaData ()));

    QObject :: connect (this, SIGNAL(SignalUpdatedRecObject    ()), &(this->Signals), SIGNAL(SignalUpdatedRecObject    ()));
    QObject :: connect (this, SIGNAL(SignalUpdatedRecSkvazhini ()), &(this->Signals), SIGNAL(SignalUpdatedRecSkvazhini ()));
    QObject :: connect (this, SIGNAL(SignalUpdatedRecProba     ()), &(this->Signals), SIGNAL(SignalUpdatedRecProba     ()));
    QObject :: connect (this, SIGNAL(SignalUpdatedRecObrazec   ()), &(this->Signals), SIGNAL(SignalUpdatedRecObrazec   ()));
    QObject :: connect (this, SIGNAL(SignalUpdatedRecExperimentMetaData ()), &(this->Signals), SIGNAL(SignalUpdatedRecExperimentMetaData ()));

    QObject :: connect (this, SIGNAL(SignalReadedRecObject     ()), &(this->Signals), SIGNAL(SignalReadedRecObject     ()));
    QObject :: connect (this, SIGNAL(SignalReadedRecSkvazhini  ()), &(this->Signals), SIGNAL(SignalReadedRecSkvazhini  ()));
    QObject :: connect (this, SIGNAL(SignalReadedRecProba      ()), &(this->Signals), SIGNAL(SignalReadedRecProba      ()));
    QObject :: connect (this, SIGNAL(SignalReadedRecObrazec    ()), &(this->Signals), SIGNAL(SignalReadedRecObrazec    ()));
    QObject :: connect (this, SIGNAL(SignalReadedRecExperimentMetaData ()), &(this->Signals), SIGNAL(SignalReadedRecExperimentMetaData ()));

    QObject :: connect (this, SIGNAL(SignalDataChangedObject    ()), &(this->Signals), SIGNAL(SignalDataChangedObject    ()));
    QObject :: connect (this, SIGNAL(SignalDataChangedSkvazhini ()), &(this->Signals), SIGNAL(SignalDataChangedSkvazhini ()));
    QObject :: connect (this, SIGNAL(SignalDataChangedProba     ()), &(this->Signals), SIGNAL(SignalDataChangedProba     ()));
    QObject :: connect (this, SIGNAL(SignalDataChangedObrazec   ()), &(this->Signals), SIGNAL(SignalDataChangedObrazec   ()));
    QObject :: connect (this, SIGNAL(SignalDataChangedExperimentMetaData ()), &(this->Signals), SIGNAL(SignalDataChangedExperimentMetaData ()));

    // формирование сигналов элемента BaseSignals по появлению сигналов менеджера данных

    QObject :: connect (this, SIGNAL(SignalDataOpened ()), &(this->BaseSignals), SIGNAL(SignalDataOpened ()));
    QObject :: connect (this, SIGNAL(SignalDataClosed ()), &(this->BaseSignals), SIGNAL(SignalDataClosed ()));

    // заполнение списка типов экспериментов и
    // соответствующих им типов источников данных
    FillExperimentTypes ();

    // заполнение списка типов дополнительных параметров
    // в описании эксперимента
    FillExperimentExtraParamTypes ();

    ProcessingEnabledFlag = false;

    ReportTemplateFileTags_Fill (ReportTemplateFileTags);

    ReportParams_OLD.Format_PRS3_Fi .Precision = 0;
    ReportParams_OLD.Format_PRS3_Fi .UnitName  = "град";
    ReportParams_OLD.Format_PRS3_C  .Precision = 0;
    ReportParams_OLD.Format_PRS3_C  .UnitName  = "кПа";
    ReportParams_OLD.Format_PRS3_E50.Precision = 2;
    ReportParams_OLD.Format_PRS3_E50.UnitName  = "МПа";

    ReportParams_OLD.Format_PRS3_Cu .Precision = 0;
    ReportParams_OLD.Format_PRS3_Cu .UnitName  = "кПа";

    ReportParams_OLD.Format_PRS3_PUASSON.Precision = 2;
    ReportParams_OLD.Format_PRS3_PUASSON.UnitName  = "д.e.";

    ReportParams_OLD.Format_PRS3_DILATAN.Precision = 0;
    ReportParams_OLD.Format_PRS3_DILATAN.UnitName  = "град";

    ReportParams_OLD.Format_PRS3_ExperimentData_Pressure.Precision = 0;
    ReportParams_OLD.Format_PRS3_ExperimentData_Pressure.UnitName  = "кПа";
    ReportParams_OLD.Format_PRS3_ConsPressMpa_FiC.Precision = 0;
    ReportParams_OLD.Format_PRS3_ConsPressMpa_FiC.UnitName  = "кПа";
    ReportParams_OLD.Format_PRS3_ConsPressMpa_E50.Precision = 0;
    ReportParams_OLD.Format_PRS3_ConsPressMpa_E50.UnitName  = "кПа";

    ReportParams_OLD.Format_CMPRS_P      .Precision = 0;
    ReportParams_OLD.Format_CMPRS_P      .UnitName  = "кПа";
    ReportParams_OLD.Format_CMPRS_Epsylon.Precision = 0;
    ReportParams_OLD.Format_CMPRS_Epsylon.UnitName  = "кПа";
    ReportParams_OLD.Format_CMPRS_Eoed   .Precision = 2;
    ReportParams_OLD.Format_CMPRS_Eoed   .UnitName  = "МПа";

    ReportParams_OLD.Format_SHEAR_Fi.Precision = 0;
    ReportParams_OLD.Format_SHEAR_Fi.UnitName  = "град";
    ReportParams_OLD.Format_SHEAR_C .Precision = 0;
    ReportParams_OLD.Format_SHEAR_C .UnitName  = "кПа";
    ReportParams_OLD.Format_SHEAR_ExperimentData_Pressure.Precision = 0;
    ReportParams_OLD.Format_SHEAR_ExperimentData_Pressure.UnitName  = "кПа";
/*
    При добавлении нового типа эксперимента FrozenCmprs решено
    реализовать ReportParams, а ReportParams_OLD не делать

    ReportParams_OLD.Format_FROZENCMPRS_P      .Precision = 0;
    ReportParams_OLD.Format_FROZENCMPRS_P      .UnitName  = "кПа";
    ReportParams_OLD.Format_FROZENCMPRS_Epsylon.Precision = 0;
    ReportParams_OLD.Format_FROZENCMPRS_Epsylon.UnitName  = "кПа";
    ReportParams_OLD.Format_FROZENCMPRS_Eoed   .Precision = 2;
    ReportParams_OLD.Format_FROZENCMPRS_Eoed   .UnitName  = "МПа";
*/
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : constructor: end";
}

/*------------------------------------------------------------------*/
/* destructor                                                       */
/*------------------------------------------------------------------*/
TDataManager :: ~TDataManager ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : destructor: begin";

    // уничтожаем элементы для работы с древовидною моделью
    if (pTreeRootNode   != NULL) delete (pTreeRootNode   );    pTreeRootNode   = NULL;
    if (pTreeProxyModel != NULL) delete (pTreeProxyModel );    pTreeProxyModel = NULL;
    if (pTreeModel      != NULL) delete (pTreeModel      );    pTreeModel      = NULL;

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : destructor: end";
}

/*------------------------------------------------------------------*/
/* About - Get text message about this plugin                       */
/*------------------------------------------------------------------*/
QString TDataManager :: About ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : About: begin";

    QString about = QString ("Liga DataManager plugin\n");
    about = about + QString ("Версия ") +
                    QString::number (PLUGIN_VERSION_NO) +
                    "." +
                    QString::number (PLUGIN_SUBVERSION_NO) +
                    QString (", ревизия ") +
                    QString::number (PLUGIN_VERSION_BUILD) +
                    QString ("\n")   +
                    QString ("Время сборки: ")   +
                    QString (__DATE__)   +
                    QString (" ")        +
                    QString (__TIME__)   ;

    if (!IsProcessingEnabled ()) about = about + "\n" + "\n" + "Расчётные функции отключены";

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : About: end";

    return about;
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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetDBFileName: begin";

    DB.SetFileName (s);
    // полный путь файла, приведённый к единому виду Qt (разделители вида "/")
    DBFullFileName = QDir::fromNativeSeparators (s);
    // выделение имени файла из полного пути
    DBFileName = DBFullFileName.section ('/', -1);
    // путь без имени файла
    QString db_path = DBFullFileName;
    db_path.remove (DBFileName);
    DBDir.setPath (db_path);

    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : SetDBFileName: ABSOLUTE FILE PATH: " << DBFullFileName << " , fname: " << DBFileName << " , db_path: " << db_path << " , QDir: " << DBDir.absolutePath ();
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetDBFileName: end";
}
/*------------------------------------------------------------------*/
/* @brief GetDBFileName - Считывание имени файла базы данных        */
/* @return имя файла базы данных                                    */
/*------------------------------------------------------------------*/
QString TDataManager :: GetDBFileName ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetDBFileName";

    return DB.GetFileName ();
}
/*------------------------------------------------------------------*/
/* \brief GetDBDirPath - возвращает полный абсолютный путь к месту  */
/*        расположения хранилища данных (файла базы данных)         */
/* \return если БД не выбрана (не вызывался метод SetDBFileName),   */
/*        то возвращает пустую строку.                              */
/*        Если БД выбрана, то возвращает полный абсолютный путь к   */
/*        ней (модифицированный в соответствии с соглашениями       */
/*        Qt - с прямыми слэшами)                                   */
/*------------------------------------------------------------------*/
QString TDataManager :: GetDBDirPath  ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetDBDirPath";

    if (DBFileName == "") return "";
    else                  return DBDir.absolutePath ();
}
/*------------------------------------------------------------------*/
/* @brief SetFileArchieveDirPath - Задание пути к месту располо-    */
/*        жения файлового хранилища (архивных файлов с данными      */
/*        экспериментов)                                            */
/* @param Path - путь                                               */
/* @return - true если путь успешно установлен, false в противном   */
/*        случае                                                    */
/*------------------------------------------------------------------*/
bool TDataManager :: SetFileArchieveDirPath  (QString Path)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetFileArchieveDirPath";

    FileArchieveDir.setPath (Path);
    if (!FileArchieveDir.exists())         {FileArchieveDir.cd (QDir::rootPath()); return false;}
    if (!DB.SavePathToFileArchieve (Path)) {FileArchieveDir.cd (QDir::rootPath()); return false;}
    return true;
}
/*------------------------------------------------------------------*/
/* \brief GetFileArchieveDirPath - возвращает полный абсолютный     */
/*        путь к месту расположения файлового хранилища (архивных   */
/*        файлов с данными экспериментов)                           */
/* \return если место хранения файлового архива не выбрано (не      */
/*         вызывался метод SetFileArchieveDirPath), то              */
/*        возвращает пустую строку. Иначе возвращает                */
/*        полный абсолютный путь к архиву (модифицированный в       */
/*        соответствии с соглашениями Qt - с прямыми слэшами)       */
/*------------------------------------------------------------------*/
QString TDataManager :: GetFileArchieveDirPath  ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetFileArchieveDirPath";

    return FileArchieveDir.absolutePath ();
}

/*------------------------------------------------------------------*/
/* @brief SetReportsDirPath - Задание пути к месту расположения     */
/*        хранилища отчётов (файлов с отчётами)                     */
/* @param Path - путь                                               */
/* @return - true если путь успешно установлен, false в противном   */
/*        случае                                                    */
/*------------------------------------------------------------------*/
bool TDataManager :: SetReportsDirPath  (QString Path)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetReportsDirPath: begin";
/*
    ReportsDir.setPath (Path);
    if (!ReportsDir.exists())         {ReportsDir.cd (QDir::rootPath()); return false;}
    if (!DB.SavePathToReports (Path)) {ReportsDir.cd (QDir::rootPath()); return false;}
    return true;
*/
/*
    TDataManager::ReportParams.ReportsDir.setPath (Path);
    if (!TDataManager::ReportParams.ReportsDir.exists()) {TDataManager::ReportParams.ReportsDir.cd (QDir::rootPath()); return false;}
    if (!DB.SavePathToReports (Path)                   ) {TDataManager::ReportParams.ReportsDir.cd (QDir::rootPath()); return false;}

    return true;
*/
    bool result = true ;

    TDataManager::ReportParams_OLD.ReportsDir.setPath (Path);
//  TDataManager::ReportParamsCommon.ReportsDir.setPath (Path);
    ReportsDir.setPath (Path);
    if (!TDataManager::ReportParams_OLD  .ReportsDir.exists()) result = false;
//  if (!TDataManager::ReportParamsCommon.ReportsDir.exists()) result = false;
    if (!ReportsDir.exists ()) result = false;

    if (result) result = DB.SavePathToReports (Path);

    if (result == false)
    {
        TDataManager::ReportParams_OLD  .ReportsDir.cd (QDir::rootPath());
//      TDataManager::ReportParamsCommon.ReportsDir.cd (QDir::rootPath());
        ReportsDir.cd (QDir::rootPath ());
    }

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetReportsDirPath: end";

    return result;
}
/*------------------------------------------------------------------*/
/* \brief GetReportsDirPath - возвращает полный абсолютный путь     */
/*        к месту расположения хранилища отчётов (файлов            */
/*        с отчётами)                                               */
/* \return если место хранения отчётов не выбрано (не               */
/*         вызывался метод SetReportsDirPath), то                   */
/*        возвращает пустую строку. Иначе возвращает                */
/*        полный абсолютный путь к хранилищу отчётов                */
/*        (модифицированный в соответствии с соглашениями           */
/*        Qt - с прямыми слэшами)                                   */
/*------------------------------------------------------------------*/
QString TDataManager :: GetReportsDirPath  ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetReportsDirPath";

//  return TDataManager::ReportParams_OLD  .ReportsDir.absolutePath ();
//  return TDataManager::ReportParamsCommon.ReportsDir.absolutePath ();
    return ReportsDir.absolutePath ();
}

/*------------------------------------------------------------------*/
/* @brief SetLastReportDirPath - Задание пути к месту расположения  */
/*        последнего созданного отчёта (пути по умолчанию для       */
/*        сохранения отчётов)                                       */
/* @param Path - путь                                               */
/* @return - true если путь успешно установлен, false в противном   */
/*        случае                                                    */
/*------------------------------------------------------------------*/
/*
bool TDataManager :: SetLastReportDirPath  (QString Path)
{
    QDir    path_to_report;
    path_to_report.setPath (Path);
    if (!path_to_report.exists())        {return false;}
    if (!DB.SavePathToLastReport (Path)) {return false;}
    TDataManager::ReportParams.DefaultReportDir = Path;
    return true;
}
*/
/*------------------------------------------------------------------*/
/* \brief GetLastReportDirPath - возвращает полный абсолютный путь  */
/*        к месту расположения последнего созданного отчёта (пути   */
/*        по умолчанию для сохранения отчётов)                      */
/* \return если место хранения файлового архива не выбрано (не      */
/*         вызывался метод SetFileArchieveDirPath), то              */
/*        возвращает пустую строку. Иначе возвращает                */
/*        полный абсолютный путь к архиву (модифицированный в       */
/*        соответствии с соглашениями Qt - с прямыми слэшами)       */
/*------------------------------------------------------------------*/
/*
QString TDataManager :: GetLastReportDirPath  ()
{
//  return LastReportDir.absolutePath ();
    return TDataManager::ReportParams.DefaultReportDir;
}
*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
QDir TDataManager :: GetReportsDir ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetReportsDirPath";

    return ReportsDir;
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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : ConnectDB";

    return ConnectDBWithOrWithoutDialog (false);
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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : ConnectDBWithDialog";

    return ConnectDBWithOrWithoutDialog (true );
}
/*------------------------------------------------------------------*/
/* \brief ConnectDBWithOrWithoutDialog открытие БД аналогично       */
/*        методу ConnectDB (если параметр WithDialog равен false)   */
/*        или аналогично методу ConnectDBWithDialog (если           */
/*        параметр WithDialog равен true)                           */
/* \param WithDialog выбор с или без диалога                        */
/* @return true если произошло подключение к новой базе данных.     */
/*              если подключение не состоялось или было выбрано     */
/*              решение оставить уже существовавшее соединение,     */
/*              то будет возвращено false                           */
/*------------------------------------------------------------------*/
bool TDataManager :: ConnectDBWithOrWithoutDialog (bool WithDialog)
{
    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : ConnectDBWithOrWithoutDialog: begin";

    bool result = false;

    // предварительно отключаемся от базы данных если ранее уже
    // было произведено подключение
    DisconnectDB ();

    // устанавливаем соединение с базою данных
    if (!WithDialog) result = DB.Connect ();
    else             result = DB.ConnectWithDialog ();

    if (!result) return false;

    // создаём элементы для работы с древовидною моделью
    if (pTreeRootNode != NULL) {delete pTreeRootNode; pTreeRootNode = NULL;}
    pTreeRootNode   = new TDataBaseTreeNode  (0, trndtypeROOT);
    pTreeModel      = new TDataBaseTreeModel (0);
    pTreeModel->SetDataBase (&DB);

    // считывание данных из БД в корневой элемент
    // древовидной модели и её инициализация
    result = TreeReadAllObjects (pTreeRootNode);
    if (!result) return false;
    pTreeModel->SetRootNode (pTreeRootNode);

    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObject    ()), this, SIGNAL(SignalDataChangedObject    ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedSkvazhini ()), this, SIGNAL(SignalDataChangedSkvazhini ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedProba     ()), this, SIGNAL(SignalDataChangedProba     ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedObrazec   ()), this, SIGNAL(SignalDataChangedObrazec   ()));
    QObject :: connect (pTreeModel, SIGNAL(SignalDataChangedExperimentMetaData ()), this, SIGNAL(SignalDataChangedExperimentMetaData ()));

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

    // считывание пути к файловому архиву
    QString path_to_archieve;
    DB.ReadPathToFileArchieve (path_to_archieve);
    FileArchieveDir.setPath (path_to_archieve);
    if (!FileArchieveDir.exists()) {FileArchieveDir.cd (QDir::rootPath());}
/*
    // считывание пути к каталогу по умолчанию для сохранения отчётов
    QString path_to_report_str;
    QDir    path_to_report;
    DB.ReadPathToLastReport (path_to_report_str);
    path_to_report.setPath (path_to_report_str);
    if (!path_to_report.exists()) {path_to_report.cd (QDir::rootPath());}
    TDataManager::ReportParams.DefaultReportDir = path_to_report.absolutePath ();
*/
    // считывание пути к хранилищу отчётов
    QString path_to_reports;
/*
    if (!TDataManager::ReportParams.ReportsDir.exists()) {TDataManager::ReportParams.ReportsDir.cd (QDir::rootPath());}
    TDataManager::ReportParams.ReportsDir.setPath (path_to_reports);
*/
    bool report_path_result = false;
    report_path_result = DB.ReadPathToReports (path_to_reports);

    if (report_path_result)
    {
        TDataManager::ReportParams_OLD  .ReportsDir.setPath (path_to_reports);
//      TDataManager::ReportParamsCommon.ReportsDir.setPath (path_to_reports);
        ReportsDir.setPath (path_to_reports);

        if (!TDataManager::ReportParams_OLD  .ReportsDir.exists()) report_path_result = false;
//      if (!TDataManager::ReportParamsCommon.ReportsDir.exists()) report_path_result = false;
        if (!ReportsDir.exists ()) report_path_result = false;
    }

    if (report_path_result == false)
    {
        TDataManager::ReportParams_OLD  .ReportsDir.cd (QDir::rootPath());
//      TDataManager::ReportParamsCommon.ReportsDir.cd (QDir::rootPath());
        ReportsDir.cd (QDir::rootPath ());
    }

    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : ConnectDBWithOrWithoutDialog: end";

    return true;
}
/*------------------------------------------------------------------*/
/* @brief DisconnectDB - Отcоединение от базы данных                */
/*------------------------------------------------------------------*/
void TDataManager :: DisconnectDB  ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DisconnectDB: begin";

    // отсоединение от сигналов древовидной модели
    if (pTreeModel != NULL)
    {
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedObject    ()), this, SIGNAL(SignalDataChangedObject    ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedSkvazhini ()), this, SIGNAL(SignalDataChangedSkvazhini ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedProba     ()), this, SIGNAL(SignalDataChangedProba     ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedObrazec   ()), this, SIGNAL(SignalDataChangedObrazec   ()));
        QObject :: disconnect (pTreeModel, SIGNAL(SignalDataChangedExperimentMetaData ()), this, SIGNAL(SignalDataChangedExperimentMetaData ()));
    }

    // закрываем открытые таблицы и модели
    // уничтожаем элементы для работы с древовидною моделью, если они
    // были созданы ранее
    if (pTreeProxyModel != NULL) delete (pTreeProxyModel );    pTreeProxyModel = NULL;
    if (pTreeModel      != NULL) delete (pTreeModel      );    pTreeModel      = NULL;
    if (pTreeRootNode   != NULL) delete (pTreeRootNode   );    pTreeRootNode   = NULL;

    if (pProbaOfObjectModel    != NULL) delete (pProbaOfObjectModel   );    pProbaOfObjectModel    = NULL;
    if (pProbaOfSkvazhinaModel != NULL) delete (pProbaOfSkvazhinaModel);    pProbaOfSkvazhinaModel = NULL;

    // отключаемся от базы данных
    DB.Disconnect ();

    // формирование сигнала о том, что произошло полное закрытие
    // данных (отключение моделей и закрытие базы данных)
    emit SignalDataClosed ();

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DisconnectDB: end";
}
/*------------------------------------------------------------------*/
/* @brief IsConnectedDB - Проверка наличия соединения с базою       */
/*                        данных                                    */
/* @return true если в данный момент есть подключение к базе        */
/*                        данных, false в противоположном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: IsConnectedDB ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : IsConnectedDB";

    return DB.IsConnected ();
}
/*------------------------------------------------------------------*/
/* @brief CreateDB - создание новой пустой базы данных c            */
/*                   использованием ранее                           */
/*                   введённого имени файла (см. SetDBFileName).    */
/* @return true если создание произошло, false в противоположном    */
/*                   случае                                         */
/*------------------------------------------------------------------*/
bool TDataManager :: CreateDB ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : CreateDB";

    if (!DB.CreateDB ()) return false;
    return ConnectDB ();
}
/*------------------------------------------------------------------*/
/* @brief DBStructureUpdate - обновление структуры базы данных по   */
/*        сценарию, заданному в специальном командном файле         */
/* @param CommandFileName - полное имя командного файла со          */
/*        сценарием обновления                                      */
/* @return true если обновление прошло успешно, false в             */
/*         противоположном случае                                   */
/*------------------------------------------------------------------*/
bool TDataManager :: DBStructureUpdate (QString CommandFileName, QString &ErrText)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBStructureUpdate: begin";

#ifdef __DELETED_FRAGMENT__
//  return DB.StructureUpdate (CommandFileName);
    Q_UNUSED (CommandFileName);
    return DB.StructureUpdateFromV1toV2 ();
#endif /*__DELETED_FRAGMENT__*/

    int user_choice = QMessageBox::Cancel;
    bool question_result = false;
    QMessageBox *p_msg_box = new QMessageBox (pCommonParentWidget);
    QString     wrn;
/*
    bool exit_flag = false;
    bool backup_copy_result;
*/
    bool step_result;

    ErrText = "";

    Q_UNUSED (CommandFileName)

    /* ----- Переход к БД новой структуры ----- */

    /* -- Запрос на подтверждение перехода к новой структуре БД -- */

    // запрос пользователю на удаление записи
    wrn = QString ("Внимание!\nВы подтверждаете обновление структуры базы данных \"") + DB.GetFileName () + QString ("\"?");
//  wrn = QString ("Внимание!");
    p_msg_box->setText (wrn);
//  p_msg_box->setInformativeText (QString ("Ок - обновить\nCancel - отказаться"));
    p_msg_box->setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    p_msg_box->setIcon            (QMessageBox::Question);
    p_msg_box->setDefaultButton   (QMessageBox::Cancel);
    user_choice = p_msg_box->exec (); // собственно выполнение запроса пользователю
    question_result = (user_choice == QMessageBox::Ok);

    if (!question_result)
    {
        ErrText = "Операция прервана пользователем";
//      return true;
        return false;
    }

    /* -- Шаг 1: Резервное копирование -- */

    do
    {
        QString backup_filename = "";

        step_result = false;

        // Запрос на сохранение резервной копии БД
        wrn = "Сделать резервную копию БД перед обновлением?";
        p_msg_box->setText (wrn);
//      p_msg_box->setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        p_msg_box->setStandardButtons (QMessageBox::Ok | QMessageBox::Ignore | QMessageBox::Abort);
        p_msg_box->setIcon            (QMessageBox::Question);
        p_msg_box->setDefaultButton   (QMessageBox::Ok);
        user_choice = p_msg_box->exec (); // собственно выполнение запроса пользователю

        // если пользователь выбрал "прервать обновление структуры"
        if (user_choice == QMessageBox::Abort)
        {
            ErrText = "Операция прервана пользователем";
            step_result = false;
//          break;
//          return false;
//          return true ;
            return false;
        }

        question_result = (user_choice == QMessageBox::Ok);

        // если пользователь выбрал "не делать резервную копию"
        if (!question_result)
        {
            step_result = true ;
            break;
//          return false;
        }
        // если пользователь выбрал "сделать резервную копию"
        else // if (question_result)
        {

            QString backup_filename = "";

            step_result = DBMakeBackup (backup_filename, ErrText);

            if (step_result)
            {
                break;
            }
            else
            {
                // если резервную копию сделать не получилось
//              return false;
                this->ShowWrn (QString ("Резервная копия базы данных НЕ создана!\n") + ErrText);
                continue;
            }

        }

    } while (true); // конец шага 1 - резервного копирования

    /* -- Если текущая БД подключена, отсоединиться от неё -- */
/*
    // запрос пользователю на удаление записи
    wrn = "Внимание!\nДля обновления структуры, база данных будет закрыта. Продолжить?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    user_choice = msgBox.exec (); // собственно выполнение запроса пользователю
    question_result = (user_choice == QMessageBox::Ok);

    if (!question_result)
    {
        ErrText = "Операция прервана пользователем";
        return false;
    }

    DisconnectDB ();
*/

    /* -- Шаг 2: StructureUpdateFromV1toV2 -- */

    step_result = DB.StructureUpdateFromV1toV2 ();

    if (!step_result)
    {
        ErrText = "Ошибка при обновлении структуры БД";
        ErrText = ErrText + "\n";
        ErrText = ErrText + DB.GetLastErrText ();
        return false;
    }

    /* -- переоткрытие БД -- */

    DisconnectDB ();
    step_result = ConnectDB ();
    if (!step_result)
    {
        ErrText = "Ошибка переоткрытия обновлённой БД";
        ErrText = ErrText + "\n";
        ErrText = ErrText + DB.GetLastErrText ();
        return false;
    }

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBStructureUpdate: end";

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief GetDBStructureVersion - считывание версии структуры       */
/*        текущей                                                   */
/*        открытой БД. Если БД не открыта, то argMajor и argMinor   */
/*        будут установлены в 0                                     */
/*------------------------------------------------------------------*/
void TDataManager :: GetDBStructureVersion  (int &argMajor, int &argMinor)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetDBStructureVersion";

    return DB.GetDBStructureVersion (argMajor, argMinor);
}
/*------------------------------------------------------------------*/
/* @brief DBMakeBackup - создание резервной копии базы данных       */
/*                       (файла БД).                                */
/*                       Будет выдан диалог выбора имени для        */
/*                       резервной копии, после чего произведена    */
/*                       попытка резервного копирования.            */
/*                       В случае успешного копирования             */
/*                       возвращается результат true. При ошибке    */
/*                       снова выдаётся диалог выбора имени и все   */
/*                       действия повторяются.                      */
/*                       Повтор производится пока либо не           */
/*                       произойдёт успешное копирование либо пока  */
/*                       пользователь в диалоге не нажмёт Отмену.   */
/* @param BackupDBName - выбранное имя для резервной копии          */
/* @param ErrText      - текст сообщения об ошибке                  */
/* @return true если резервное копирование прошло успешно, false в  */
/*         противоположном случае (пользователь нажал Отмену)       */
/*------------------------------------------------------------------*/
bool TDataManager :: DBMakeBackup (QString &BackupDBName, QString &ErrText)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBMakeBackup: begin";

    bool result = false;
    bool keep_trying = true ; // Признак продолжения попыток резервного копирования

    QString   default_path_to_find_file = QDir::currentPath();    // каталог по умолчанию для поиска открываемого файла
    QSettings settings (QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));    // элемент для чтения/сохранения настроек программы

    QFileInfo file_info_backup;
    bool file_name_is_no_void = false;
    QString backup_filename = "";

    QMessageBox *p_msg_box = new QMessageBox (pCommonParentWidget);
    QString     wrn;

    ErrText = "";

    // нахождение первоначального имени файла резервной копии и каталога
    // сначала ищем путь, сохранённый в настройках программы
    if (settings.contains (PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH))
    {
        default_path_to_find_file = settings.value(PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH).toString();
    }
    // если в строке BackupDBName уже содержится имя существующего каталога, то по умолчанию используется оно
    if (!BackupDBName.isNull() && (BackupDBName != ""))
    {
        file_info_backup.setFile (BackupDBName);
        if (file_info_backup.isDir  ())
        {
            default_path_to_find_file = BackupDBName;
        }
        else if (file_info_backup.isFile ())
        {
            default_path_to_find_file = BackupDBName;
            file_name_is_no_void = true ;
        }
    }

    while (keep_trying)
    {
        bool backup_result = false;    // Первоначально, результат попытки создания резерной копии - отрицательный

        // Выбор имени файла для резервной копии БД если она ещё не задана
        if (!file_name_is_no_void)
        {
            // собственно выбор файла
            backup_filename = QFileDialog :: getSaveFileName (Q_NULLPTR, QString ("Сохранить резервную копию базы данных"),
                                                              default_path_to_find_file,
                                                              QString ("sqlite Files (*.sqlite2 *.sqlite3)"));

            file_name_is_no_void = (backup_filename.isEmpty() || backup_filename.isNull());
        }
        if (!file_name_is_no_void)
        {
            file_info_backup.setFile (backup_filename);

            // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
            default_path_to_find_file = file_info_backup.absolutePath ();
            settings.setValue (PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH, default_path_to_find_file);
        }
        // конец блока выбора файла

        // если пользователь нажал отмену
        if (file_name_is_no_void)
        {
            ShowWrn ("Не выбрано имя файла для резервного копирования!");
            backup_result = false;    // Результат попытки создания резерной копии - отрицательный
        }
        // если имя файла-резервной копии выбрано
        else
        {
            bool backup_copy_result = false;

            // формирование расширения файла таким же, как и в исходном файле
            QString original_ext = "";
            original_ext = DB.GetFileName ().mid (DB.GetFileName ().lastIndexOf (".") + 1);
            backup_filename = file_info_backup.absolutePath () + QDir::separator () + file_info_backup.completeBaseName () + "." + original_ext;

            // Копирование файла текущей базы данных в файл - резервную копию
            backup_copy_result = QFile::copy (DB.GetFileName (), backup_filename);

            if (backup_copy_result)
            {
                backup_result = true ;    // Результат попытки создания резерной копии - положительный
            }
            else
            {
//              wrn = "Внимание!\nНе удалось сделать резервную копию в файл с именем\"" + DB.GetFileName () + "\"!";
                wrn = "Внимание!\nНе удалось сделать резервную копию в файл с именем\"" + backup_filename   + "\"!";
                ShowErr (wrn);
                backup_result = false;    // Результат попытки создания резерной копии - отрицательный
            }
        }

        if (backup_result)
        {
            keep_trying = false;    // резервное копирование выполнено успешно, повторять попытки не требуется

            BackupDBName = backup_filename;

            // запоминание в настройках программы (в системном реестре) имени последней сделанной резервной копии
            settings.setValue (PROGRAMM_OPTION_PARAM_DB_BACKUP_LAST_FILEPATH, backup_filename);

            // результат выполнения шага положительный - можно продолжать дальнейшие шаги
            result = true ;
        }
        else
        {
            // Запрос на повторение попытки сохранения резервной копии БД
            wrn = "Резервное копирование не произведено!\n"
                  "Пожалуйста, выберите вариант дальнейших действий:\n"
                  "- повторить попытку сделать резервную копию, \n"
                  "- отменить операцию";
            p_msg_box->setText (wrn);
            p_msg_box->setStandardButtons (QMessageBox::Retry | QMessageBox::Cancel);
            p_msg_box->setIcon            (QMessageBox::Question);
            p_msg_box->setDefaultButton   (QMessageBox::Retry);
            int user_choice = p_msg_box->exec (); // собственно выполнение запроса пользователю

            if (user_choice == QMessageBox::Retry)    // повторить попытку сделать резервную копию
            {
                keep_trying = true ;
            }
            else // пользователь нажал отмену
            {
                keep_trying = false;    // повторять попытки не требуется

                ErrText = "Операция прервана пользователем";
                result = false;
            }
        }

        file_name_is_no_void = false;

    } // end while keep trying

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBMakeBackup: end";

    return result;
}
/*------------------------------------------------------------------*/
/* @brief DBCompare - сравнение данных текущей БД с данными из      */
/*                    другой БД                                     */
/*                    Будет выдан диалог выбора сравниваемой БД     */
/*                    после чего произведена попытка сравнения.     */
/* @param DBNameToCompare - имя базы, с которой будет сравниваться  */
/*                    текущая                                       */
/* @param DataCompareResult  - резултат сравнения данных:           */
/*                  0 - данные совпадают                            */
/*                  1 - в текущей БД больше данных (в пределах      */
/*                      совпадения структур)                        */
/*                 -1 - в текущей БД больше данных (в пределах      */
/*                      совпадения структур)                        */
/*                  2 - не совпадают значения                       */
/* @param VersionCompareResult  - резултат сравнения версий         */
/*                  структуры:                                      */
/*                  0 - версии структуры обеих баз данных совпадают */
/*                  1 - в текущей БД версия выше                    */
/*                 -1 - в текущей БД версия ниже                    */
/* @param ResultText - текст результата сравнения или сообщения об  */
/*                  ошибке                                          */
/* @return true если удалось провести сравнение, false в            */
/*         противоположном случае (пользователь нажал Отмену,       */
/*         другие возможные ошибки)                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DBCompare (QString &DBNameToCompare, int &VersionCompareResult, int &DataCompareResult, QString &ResultText)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBCompare: begin";

    bool result = false;

    QString   default_path_to_find_file = QDir::currentPath();    // каталог по умолчанию для поиска открываемого файла
    QSettings settings (QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));    // элемент для чтения/сохранения настроек программы

    QFileInfo file_info_compare;
    bool file_name_is_no_void = false;
    QString compare_filename = "";

//  QMessageBox *p_msg_box = new QMessageBox (pCommonParentWidget);
//  QString     wrn;

    ResultText = "";
    VersionCompareResult = 0;
    DataCompareResult    = 0;

    // нахождение первоначального имени файла сравнения и его каталога
    // сначала ищем путь, сохранённый в настройках программы как Backup
    // (предполагается, что сравнивать обычно будем именно с Backup)
    if (settings.contains (PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH))
    {
        default_path_to_find_file = settings.value(PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH).toString();
    }
    // если в строке DBNameToCompare уже содержится имя существующего каталога, то по умолчанию используется оно
    if (!DBNameToCompare.isNull() && (DBNameToCompare != ""))
    {
        file_info_compare.setFile (DBNameToCompare);
        if (file_info_compare.isDir  ())
        {
            default_path_to_find_file = DBNameToCompare;
        }
        else if (file_info_compare.isFile ())
        {
            default_path_to_find_file = DBNameToCompare;
            file_name_is_no_void = true ;
        }
    }

    // Выбор имени файла для сравнения БД если оно ещё не задано
    if (!file_name_is_no_void)
    {
        // собственно выбор файла
        compare_filename = QFileDialog :: getOpenFileName (Q_NULLPTR, QString ("Выбрать базу данных для сравнения с текущей"),
                                                          default_path_to_find_file,
                                                          QString ("sqlite Files (*.sqlite2 *.sqlite3)"));

        file_name_is_no_void = (compare_filename.isEmpty() || compare_filename.isNull());
    }
    file_info_compare.setFile (compare_filename);
    // конец блока выбора файла

    // если пользователь нажал отмену
    if (file_name_is_no_void)
    {
        ResultText = "Не выбрано имя базы данных для сравнения c текущей";
        result = false;
    }
    // если база данных для сравнения выбрана
    else
    {
        result = DB.CompareWithOtherDBByName (compare_filename, VersionCompareResult, DataCompareResult, ResultText);
    }

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBCompare: end";

    return result;
}
/*------------------------------------------------------------------*/
/* @brief DBRestoreFromBackup - восстановление базы данных из       */
/*                       резервной копии.                           */
/*                       Будет выдан диалог выбора резервной копии, */
/*                       после чего произведена попытка             */
/*                       восстановления. В случае успеха            */
/*                       возвращается результат true. При ошибке    */
/*                       снова выдаётся диалог выбора имени и все   */
/*                       действия повторяются.                      */
/*                       Повтор производится пока либо не           */
/*                       произойдёт  успешное восстановление либо   */
/*                       пока пользователь в диалоге не нажмёт      */
/*                       Отмену.                                    */
/* @param BackupDBName - выбранное имя для резервной копии          */
/* @param ErrText      - текст сообщения об ошибке                  */
/* @return true если восстановление прошло успешно, false в         */
/*         противоположном случае (пользователь нажал Отмену)       */
/*------------------------------------------------------------------*/
bool TDataManager :: DBRestoreFromBackup (QString &BackupDBName, QString &ErrText)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBRestoreFromBackup: begin";

    bool result = false;
    bool keep_trying = true ; // Признак продолжения попыток восстановления

    QString   default_path_to_find_file = QDir::currentPath();    // каталог по умолчанию для поиска открываемого файла
    QSettings settings (QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));    // элемент для чтения/сохранения настроек программы

    QFileInfo file_info_backup;
    bool file_name_is_no_void = false;
    QString backup_filename = "";

    QMessageBox *p_msg_box = new QMessageBox (pCommonParentWidget);
    QString     wrn;

    ErrText = "";

    // нахождение первоначального имени файла резервной копии и каталога
    // сначала ищем путь, сохранённый в настройках программы
    if (settings.contains (PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH))
    {
        default_path_to_find_file = settings.value(PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH).toString();
    }
    // если в строке BackupDBName уже содержится имя существующего каталога, то по умолчанию используется оно
    if (!BackupDBName.isNull() && (BackupDBName != ""))
    {
        file_info_backup.setFile (BackupDBName);
        if (file_info_backup.isDir  ())
        {
            default_path_to_find_file = BackupDBName;
        }
        else if (file_info_backup.isFile ())
        {
            default_path_to_find_file = BackupDBName;
            file_name_is_no_void = true ;
        }
    }

    while (keep_trying)
    {
        bool backup_result = false;    // Первоначально, результат попытки восстановления - отрицательный

        // Выбор имени файла для резервной копии БД если она ещё не задана
        if (!file_name_is_no_void)
        {
            // собственно выбор файла
            backup_filename = QFileDialog :: getOpenFileName (Q_NULLPTR, QString ("Восстановить резервную копию базы данных"),
                                                              default_path_to_find_file,
                                                              QString ("sqlite Files (*.sqlite2 *.sqlite3)"));

            file_name_is_no_void = (backup_filename.isEmpty() || backup_filename.isNull());
        }
        if (!file_name_is_no_void)
        {
            file_info_backup.setFile (backup_filename);

            // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
            default_path_to_find_file = file_info_backup.absolutePath ();
            settings.setValue (PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH, default_path_to_find_file);
        }
        // конец блока выбора файла

        // если пользователь нажал отмену
        if (file_name_is_no_void)
        {
            ShowWrn ("Не выбрано имя файла для восстановления!");
            backup_result = false;    // Результат попытки создания резерной копии - отрицательный
        }
        // если имя файла-резервной копии выбрано
        else
        {
            bool backup_copy_result = false;

#ifdef __DELETED_FRAGMENT__
            // формирование расширения файла таким же, как и в исходном файле
            QString original_ext = "";
            original_ext = DB.GetFileName ().mid (DB.GetFileName ().lastIndexOf (".") + 1);
            backup_filename = file_info_backup.absolutePath () + QDir::separator () + file_info_backup.completeBaseName () + "." + original_ext;
#endif /*__DELETED_FRAGMENT__*/

            // отсоединение от текущей базы данных
            DisconnectDB ();

            // удаление текущего файла базы данных
            QFile::remove (DB.GetFileName ());

            // Копирование файла текущей базы данных в файл - резервную копию
//          backup_copy_result = QFile::copy (DB.GetFileName (), backup_filename);
            backup_copy_result = QFile::copy (backup_filename, DB.GetFileName ());

            if (backup_copy_result)
            {
//              backup_result = true ;    // Результат попытки создания резерной копии - положительный

                // переоткрытие базы данных
                backup_result = ConnectDB ();
                if (!backup_result)
                {
                    wrn = "Внимание!\nНе удалось подключиться к базе данных после восстановления";
                    ShowErr (wrn);
                }
            }
            else
            {
                wrn = "Внимание!\nНе удалось восстановить резервную копию в файл с именем\"" + DB.GetFileName () + "\"!";
                ShowErr (wrn);
                backup_result = false;    // Результат попытки создания резерной копии - отрицательный
            }
        }

        if (backup_result)
        {
            keep_trying = false;    // резервное копирование выполнено успешно, повторять попытки не требуется

            BackupDBName = backup_filename;

            // запоминание в настройках программы (в системном реестре) имени последней сделанной резервной копии
            settings.setValue (PROGRAMM_OPTION_PARAM_DB_BACKUP_LAST_FILEPATH, backup_filename);

            // результат выполнения шага положительный - можно продолжать дальнейшие шаги
            result = true ;
        }
        else
        {
            // Запрос на повторение попытки сохранения резервной копии БД
            wrn = "Восстановление не произведено!\n"
                  "Пожалуйста, выберите вариант дальнейших действий:\n"
                  "- повторить попытку восстановления из резервной копии, \n"
                  "- отменить операцию";
            p_msg_box->setText (wrn);
            p_msg_box->setStandardButtons (QMessageBox::Retry | QMessageBox::Cancel);
            p_msg_box->setIcon            (QMessageBox::Question);
            p_msg_box->setDefaultButton   (QMessageBox::Retry);
            int user_choice = p_msg_box->exec (); // собственно выполнение запроса пользователю

            if (user_choice == QMessageBox::Retry)    // повторить попытку сделать резервную копию
            {
                keep_trying = true ;
            }
            else // пользователь нажал отмену
            {
                keep_trying = false;    // повторять попытки не требуется

                ErrText = "Операция прервана пользователем";
                result = false;
            }
        }

        file_name_is_no_void = false;

    } // end while keep trying

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBRestoreFromBackup: end";

    return result;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* @brief GetDBSignals - доступ к объекту типа TDBSignals,          */
/*        предназначенному для передачи из Plugin сигналов о        */
/*        различных событиях базы данных                            */
/*------------------------------------------------------------------*/
TDBSignals * TDataManager :: GetDBSignals ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetDBSignals";
    return &Signals;
}

/*------------------------------------------------------------------*/
/* @brief GetBaseSignals - доступ к объекту типа TBaseSignals,      */
/*        предназначенному для передачи из Plugin сигналов о        */
/*        различных событиях                                        */
/*------------------------------------------------------------------*/
TBaseSignals * TDataManager :: GetBaseSignals ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetBaseSignals";
    return &BaseSignals;
}

/*------------------------------------------------------------------*/
int TDataManager :: DBGetLastErrCode ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetLastErrCode";
    return DB.GetLastErrCode ();
}
/*------------------------------------------------------------------*/
QString TDataManager :: DBGetLastErrText ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : DBGetLastErrText";
    return DB.GetLastErrText ();
}

/*==================================================================*/
/*     методы работы с древовидною моделью представления данных     */
/*==================================================================*/

/*------------------------------------------------------------------*/
/* @brief ResetFiltrForTreeModel - сброс фильтра над древовидной   */
/*        моделью (работает через proxy-модель)                    */
/*------------------------------------------------------------------*/
void TDataManager :: ResetFiltrForTreeModel  ()
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : ResetFiltrForTreeModel: begin";

    if (pTreeProxyModel != NULL)
    {
//      pTreeProxyModel->SetObjectFilter   (TProbaSortFiltrModel::fltrtypeNONE, "");
        pTreeProxyModel->SetObjectFilter   (0                                 , "");
        pTreeProxyModel->invalidate ();
    }

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : ResetFiltrForTreeModel: end";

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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetFiltrForTreeModel: begin";

    if (pTreeProxyModel != NULL)
    {
        pTreeProxyModel->SetObjectFilter    (Type, Text);
        pTreeProxyModel->invalidate ();
    }

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : SetFiltrForTreeModel: end";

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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetObjectFilterType";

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
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : GetObjectFilterText";

    if (pTreeProxyModel == NULL) return "";
    return pTreeProxyModel->GetObjectFilterText ();
}

/*------------------------------------------------------------------*/
/* \brief AddWithDialogObject -                                     */
/*        добавление нового объекта с выдачей диалога               */
/*        редактирования его записи. Если в диалоге пользователь    */
/*        выберет отмену, то запись добавляться не будет.           */
/* \param Idx - индекс в древовидной модели добавленной записи      */
/* \return true если запись произведена, false в противном случае   */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogObject (QModelIndex &Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main  ; // основная модель древовидной структуры
    QModelIndex         idx_main_new; // индекс добавленного элемента в основной модели
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

    // формирование новой пустой записи
    TDBTableRecordObject rec; // = v.value<TDBTableRecordObject>();
    void_record_result = NewVoidRecordObject (rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A10");
        return false;
    }
    // вызов диалога добавления элемента типа объект
    DBOneRecDialogObjects dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Добавление нового объекта");
    dlg.SetData (rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в модель (при этом они будут записаны и
        // в базу данных)
        // для этого сначала считываем введённые данные
        dlg.GetData (rec);
        // дальше они добавляются в модель, причём, в 2 этапа:
        // 1 - создаём новую пустую запись
        p_mod_main = GetpTreeModel ();
        new_record_row      = p_mod_main->rowCount ();
        model_insert_result = p_mod_main->insertRows (new_record_row, 1);
        if (!model_insert_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A11");
            return false;
        }
        // 2 - заносим в эту новую запись введённые данные
        QVariant v;
        v.setValue (rec);
        idx_main_new = p_mod_main->index (new_record_row, 0);
        if (idx_main_new == QModelIndex())
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A12");
            return false;
        }
        p_mod_main->setData (idx_main_new, v);
        Idx = idx_main_new;

        // 3 - установка курсора на добавленный объект

        return true;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* \brief AddWithDialogSkvazhina -                                  */
/*        добавление новой скважины с выдачей диалога               */
/*        редактирования её записи. Если в диалоге пользователь     */
/*        выберет отмену, то запись добавляться не будет.           */
/* \param ParentIdx - индекс в древовидной модели объекта, к        */
/*        которому относится скважина                               */
/* \param Idx - индекс в древовидной модели добавленной записи      */
/* \return true если запись произведена, false в противном случае   */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogSkvazhina (QModelIndex ParentIdx, QModelIndex &Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main  ; // основная модель древовидной структуры
    QModelIndex         idx_main_new; // индекс добавленного элемента в основной модели
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

    TDBTableRecordSkvazhina rec;
    void_record_result = NewVoidRecordSkvazhina (ParentIdx, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A20");
        return false;
    }
    // вызов диалога добавления элемента типа скважина
    DBOneRecDialogSkvazhini dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Добавление новой скважины");
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в модель (при этом они бужут записаны и
        // в базу данных)
        // для этого сначала считываем введённые данные
        dlg.GetData (&rec);
        // дальше они добавляются в модель, причём, в 2 этапа:
        // 1 - создаём новую пустую запись
        p_mod_main = GetpTreeModel ();
        new_record_row      = p_mod_main->rowCount (ParentIdx);
        model_insert_result = p_mod_main->insertRows (new_record_row, 1, ParentIdx);
        if (!model_insert_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A21");
            return false;
        }
        // 2 - заносим в эту новую запись введённые данные
        QVariant v;
        v.setValue (rec);
        idx_main_new = p_mod_main->index (new_record_row, 0, ParentIdx);
        if (idx_main_new == QModelIndex())
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A22");
            return false;
        }
        p_mod_main->setData (idx_main_new, v);
        Idx = idx_main_new;

        return true;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* \brief AddWithDialogProba -                                      */
/*        добавление новой пробы с выдачей диалога                  */
/*        редактирования её записи. Если в диалоге пользователь     */
/*        выберет отмену, то запись добавляться не будет.           */
/* \param ParentIdx - индекс в древовидной модели скважины, к       */
/*        которой относится проба                                   */
/* \param Idx - индекс в древовидной модели добавленной записи      */
/* \return true если запись произведена, false в противном случае   */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogProba (QModelIndex ParentIdx, QModelIndex &Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main  ; // основная модель древовидной структуры
    QModelIndex         idx_main_new; // индекс добавленного элемента в основной модели
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

    TDBTableRecordProba rec;
    void_record_result = NewVoidRecordProba (ParentIdx, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A30");
        return false;
    }

    // вызов диалога добавления элемента типа проба
    DBOneRecDialogProba dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Монолит");
    dlg.SetMainTitle ("Добавление нового монолита");
    dlg.SetModeEdit ();
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в модель (при этом они бужут записаны и
        // в базу данных)
        // для этого сначала считываем введённые данные
        dlg.GetData (&rec);
        // дальше они добавляются в модель, причём, в 2 этапа:
        // 1 - создаём новую пустую запись
        p_mod_main = GetpTreeModel ();
        new_record_row      = p_mod_main->rowCount (ParentIdx);
        model_insert_result = p_mod_main->insertRows (new_record_row, 1, ParentIdx);
        if (!model_insert_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A31");
            return false;
        }
        // 2 - заносим в эту новую запись введённые данные
        QVariant v;
        v.setValue (rec);
        idx_main_new = p_mod_main->index (new_record_row, 0, ParentIdx);
        if (idx_main_new == QModelIndex())
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A32");
            return false;
        }
        p_mod_main->setData (idx_main_new, v);
        Idx = idx_main_new;

        return true;
    }

    return false;
}
/*------------------------------------------------------------------*/
/* \brief AddWithDialogObrazec -                                    */
/*        добавление нового образца с выдачей диалога               */
/*        редактирования его записи. Если в диалоге пользователь    */
/*        выберет отмену, то запись добавляться не будет.           */
/* \param ParentIdx - индекс в древовидной модели пробы, к          */
/*        которой относится образец                                 */
/* \param Idx - индекс в древовидной модели добавленной записи      */
/* \return true если запись произведена, false в противном случае   */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogObrazec (QModelIndex ParentIdx, QModelIndex &Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main  ; // основная модель древовидной структуры
    QModelIndex         idx_main_new; // индекс добавленного элемента в основной модели
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

    TDBTableRecordObrazec rec;
    void_record_result = NewVoidRecordObrazec (ParentIdx, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A40");
        return false;
    }

    // вызов диалога добавления элемента типа образец
    DBOneRecDialogObrazec dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Образец");
    dlg.SetMainTitle ("Добавление образца");
    dlg.SetModeEdit ();
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в модель (при этом они бужут записаны и
        // в базу данных)
        // для этого сначала считываем введённые данные
        dlg.GetData (&rec);
        // дальше они добавляются в модель, причём, в 2 этапа:
        // 1 - создаём новую пустую запись
        p_mod_main = GetpTreeModel ();
        new_record_row      = p_mod_main->rowCount (ParentIdx);
        model_insert_result = p_mod_main->insertRows (new_record_row, 1, ParentIdx);
        if (!model_insert_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A41");
            return false;
        }
        // 2 - заносим в эту новую запись введённые данные
        QVariant v;
        v.setValue (rec);
        idx_main_new = p_mod_main->index (new_record_row, 0, ParentIdx);
        if (idx_main_new == QModelIndex())
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A42");
            return false;
        }
        p_mod_main->setData (idx_main_new, v);
        Idx = idx_main_new;

        return true;
    }

    return false;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* \brief AddWithDialogExperimentMetaData -                         */
/*        добавление нового описателя эксперимента с выдачей        */
/*        диалога                                                   */
/*        редактирования его записи. Если в диалоге пользователь    */
/*        выберет отмену, то запись добавляться не будет.           */
/* \param ParentIdx - индекс в древовидной модели пробы, к          */
/*        которой относится эксперимент                             */
/* \param Idx - индекс в древовидной модели добавленной записи      */
/* \return true если запись произведена, false в противном случае   */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogExperimentMetaData (QModelIndex ParentIdx, QModelIndex &Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main  ; // основная модель древовидной структуры
    QModelIndex         idx_main_new; // индекс добавленного элемента в основной модели
    bool        void_record_result ;
    bool        model_insert_result;
    int         new_record_row     ;

    TDBTableRecordExperimentMetaData rec;
    void_record_result = NewVoidRecordExperimentMetaData (ParentIdx, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A50");
        return false;
    }

    // вызов диалога добавления элемента типа описатель эксперимента
    DialogOneRecExperimentMetaData dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Описание эксперимента");
    dlg.SetMainTitle ("Добавление описания эксперимента");
    dlg.SetModeEdit ();
    dlg.SetMainObject (this);
    dlg.SetData (&rec);

    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в модель (при этом они бужут записаны и
        // в базу данных)
        // для этого сначала считываем введённые данные
        dlg.GetData (&rec);
        // дальше они добавляются в модель, причём, в 2 этапа:
        // 1 - создаём новую пустую запись
        p_mod_main = GetpTreeModel ();
        new_record_row      = p_mod_main->rowCount (ParentIdx);
        model_insert_result = p_mod_main->insertRows (new_record_row, 1, ParentIdx);
        if (!model_insert_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A51");
            return false;
        }
        // 2 - заносим в эту новую запись введённые данные
        QVariant v;
        v.setValue (rec);
        idx_main_new = p_mod_main->index (new_record_row, 0, ParentIdx);
        if (idx_main_new == QModelIndex())
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A52");
            return false;
        }
        p_mod_main->setData (idx_main_new, v);
        Idx = idx_main_new;

        return true;
    }

    return false;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* \brief ImportWithDialogDataOfExperiment_Prs3 -                   */
/*        импорт данных эксперимента трёхосного сжатия.             */
/*        Для ввода параметров будет выдан диалог импорта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        импортироваться не будут.                                 */
/*        Сам импорт включает считывание данных из указываемого в   */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к указываемому образцу.                        */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    bool result = false;

    bool void_record_result;

    TDBTableExperimentMetaData_Prs3 rec;
    void_record_result = NewVoidRecordExperimentMetaData_Prs3 (Obrazec, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A60");
        return false;
//      goto END;
    }

    // вызов диалога импорта данных эксперимента
    int dlg_result = false;
/*
    DialogMetaDataPrs3 *p_dlg = new DialogMetaDataPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->setWindowTitle ("Описание эксперимента");
    p_dlg->SetMainTitle   ("Импорт данных эксперимента трёхосного сжатия");
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);
*/
    DialogExperimentPrs3 *p_dlg = new DialogExperimentPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecExperimentMetaDataByObrazec_Prs3 (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;

//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief ImportDataOfExperiment_Prs3_Liga -                        */
/*        бездиалоговый импорт данных эксперимента трёхосного       */
/*        сжатия.                                                   */
/*        Импорт включает считывание данных из указываемого в       */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к образцу с указанным ID.                      */
/* \param ObrazecID - ID образца, к которому относится эксперимент  */
/*        !!!ATT!!! размеры образца должны быть уже заданы          */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportDataOfExperiment_Prs3_Liga (TExperimentDataImportParam_Prs3_Liga &Params)
{
    bool tmp_result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // получение данных образца по ID
    TDBTableRecordObrazec obrazec;
    obrazec.ID = Params.ObrazecID;
    tmp_result = DB.GetRecObrazec (&obrazec);
    if (!tmp_result) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // проверка того, что заданы размеры образца (не менее 1 мм)
    if ((obrazec.BEGIN_SIZE_DIAM <= 1.0) || (obrazec.BEGIN_SIZE_H <= 1.0)) {ShowErr ("Не заданы размеры образца!\nКод ошибки E1A71"); return false;}

    // проверка, что выбран файл-источник данных
    QString src_file = Params.FileName;
    if (src_file.isEmpty()) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // считывание данных эксперимента из файла во внутреннюю структуру
    TExperimentData_Prs3 *p_experiment_data = 0;
    p_experiment_data = new TExperimentData_Prs3 (0);
//  p_experiment_data->SetDBDirName (GetDBDirPath());
    p_experiment_data->SetFileArchieveDirName (GetFileArchieveDirPath());
    p_experiment_data->SetSampleHeight_mm   (obrazec.BEGIN_SIZE_H   );
    p_experiment_data->SetSampleDiameter_mm (obrazec.BEGIN_SIZE_DIAM);
//  p_experiment_data->SetSigma3_kPa        (Params.SIGMA3          );
    p_experiment_data->ReadFromExtFile_Liga (src_file);
    if (p_experiment_data->IsError()) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}
    p_experiment_data->SetCTCSigma3AndRecalcSigma1 (Params.SIGMA3   );

    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента (альтернатива
    // значению, заданному через поле Params.SIGMA3)
    double sigma3 = p_experiment_data->GetCTCSigma3_kPa ();
//  if (TVoidValueWork::HasValue(sigma3)) ui->spnSigma3->setValue (sigma3);
/*
    int count = p_experiment_data->GetData()->count();
    double sigma3;
    double sigma3_sum = 0.0;
    int    sigma3_cnt = 0;
    for (int i=0; i<count; i++)
    {
        DataPoint_TriaxialCompression data_point = p_experiment_data->GetData()->at(i);
        sigma3 = data_point.CellPress_kPa;
        if ((data_point.Trajectory == DataPoint_TriaxialCompression::trjCTC) &&             // берутся значения sigma3 только на этапе собственно эксперимента
            (sigma3 > 0.1                                                  )  )             // берутся только ненулевые значения sigma3
        {
            sigma3_sum = sigma3_sum + sigma3;
            sigma3_cnt ++ ;
        }
    }
    if (sigma3_cnt > 0)
    {
        sigma3 = sigma3_sum / sigma3_cnt;
        sigma3 = floor (sigma3 + 0.5);
//      ui->spnSigma3->setValue (sigma3);
    }
*/
    // формируем имя архивного файла
    QString file_in_db_name = p_experiment_data->MakeNewArchiveFileName (src_file);
    if (p_experiment_data->IsError()) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // записываем данные эксперимента в архивный файл
    p_experiment_data->WriteToArchiveFile (file_in_db_name);
    if (p_experiment_data->IsError()) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // создание новой пустой структуры описателя данных эксперимента
    bool void_record_result;
    TDBTableExperimentMetaData_Prs3 rec;
    void_record_result = NewVoidRecordExperimentMetaData_Prs3 (obrazec, rec);
    if (!void_record_result) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // заполнение структуры описателя данных эксперимента
//  rec.NN_KN_KD = Params.NN_KN_KD;
    rec.NN_KN_KD.SetValue (Params.NN_KN_KD);
    rec.SIGMA3   = sigma3;
    rec.CDATA.DATE        = Params.DATE       ;
    rec.CDATA.GRUNT_STATE = Params.GRUNT_STATE;
    rec.CDATA.EQUIPMENT   = Params.EQUIPMENT  ;
    rec.CDATA.DESCRIPTION = Params.DESCRIPTION;
    rec.CDATA.DATASOURCE_TYPE = TDBTableExperimentMetaData_Common::dstLIGA_AUTO;
    rec.CDATA.DATASOURCE_SETTINGS01 = file_in_db_name;
    rec.CDATA.DATASOURCE_SETTINGS02 = src_file;
    rec.CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    = p_experiment_data->GetSampleHeight_mm   ();
    rec.CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM = p_experiment_data->GetSampleDiameter_mm ();

    // занесение описателя данных эксперимента в базу данных
    bool db_result = false;
    db_result = DB.AddRecExperimentMetaDataByObrazec_Prs3 (&rec);
    if (!db_result) {ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E1A60"); return false;}

    // формирование сигнала об изменении данных

    return true;
}


/*------------------------------------------------------------------*/
/* \brief ImportWithDialogDataOfExperiment_Cmprs -                  */
/*        импорт данных эксперимента компрессионного сжатия.        */
/*        Для ввода параметров будет выдан диалог импорта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        импортироваться не будут.                                 */
/*        Сам импорт включает считывание данных из указываемого в   */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к указываемому образцу.                        */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    bool result = false;

    bool void_record_result;

    TDBTableExperimentMetaData_Cmprs rec;
    void_record_result = NewVoidRecordExperimentMetaData_Cmprs (Obrazec, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A60");
        return false;
    }

    // вызов диалога импорта данных эксперимента
    int dlg_result = false;
    DialogExperimentCmprs *p_dlg = new DialogExperimentCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecExperimentMetaDataByObrazec_Cmprs (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief ImportWithDialogDataOfExperiment_Shear -                  */
/*        импорт данных эксперимента одноплоскостного среза.        */
/*        Для ввода параметров будет выдан диалог импорта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        импортироваться не будут.                                 */
/*        Сам импорт включает считывание данных из указываемого в   */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к указываемому образцу.                        */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    bool result = false;

    bool void_record_result;

    TDBTableExperimentMetaData_Shear rec;
    void_record_result = NewVoidRecordExperimentMetaData_Shear (Obrazec, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A60");
        return false;
    }

    // вызов диалога импорта данных эксперимента
    int dlg_result = false;
    DialogExperimentShear *p_dlg = new DialogExperimentShear (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecExperimentMetaDataByObrazec_Shear (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;

//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief ImportWithDialogDataOfExperiment_FrozenCmprs -            */
/*        импорт данных эксперимента компрессионного сжатия         */
/*        мерзл. грунтов.                                           */
/*        Для ввода параметров будет выдан диалог импорта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        импортироваться не будут.                                 */
/*        Сам импорт включает считывание данных из указываемого в   */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к указываемому образцу.                        */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    bool result = false;

    bool void_record_result;

    TDBTableExperimentMetaData_FrozenCmprs rec;
    void_record_result = NewVoidRecordExperimentMetaData_FrozenCmprs (Obrazec, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A60");
        return false;
    }

    // вызов диалога импорта данных эксперимента
    int dlg_result = false;
    DialogExperimentFrozenCmprs *p_dlg = new DialogExperimentFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecExperimentMetaDataByObrazec_FrozenCmprs (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
/* \brief ImportWithDialogDataOfExperiment_Slump -                  */
/*        импорт данных эксперимента определения свойств            */
/*        просадочности                                             */
/*        Для ввода параметров будет выдан диалог импорта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        импортироваться не будут.                                 */
/*        Сам импорт включает считывание данных из указываемого в   */
/*        диалоге источника в архивный файл и создание в базе дан-  */
/*        ных специального описателя. Данные эксперимента будут     */
/*        относиться к указываемому образцу.                        */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ImportWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    bool result = false;

    bool void_record_result;

    TDBTableExperimentMetaData_Universal rec;
//  void_record_result = NewVoidRecordExperimentMetaData_Slump (Obrazec, rec);
    void_record_result = NewVoidRecordExperimentMetaData_Universal (Obrazec, rec);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A60");
        return false;
    }

    // вызов диалога импорта данных эксперимента
    int dlg_result = false;
    DialogExperimentSlump *p_dlg = new DialogExperimentSlump (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeImport  ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecExperimentMetaDataByObrazec_Slump (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* \brief AddWithDialogProcess_Prs3_FCE - добавление расчёта        */
/*        значений Fi, C и E для экспериментов трёхосного сжатию    */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \param ProcessData - структура данных расчёта. При успешном      */
/*        добавлении расчёта сюда также будут занесены              */
/*        все данные                                                */
/* \return true если добавление расчёта произведено успешно,        */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData)
{
    return AddWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, ProcessData, true, true);
#ifdef __DELETED_FRAGMENT__
//  ShowMsg ("Добавление расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool void_record_result;
    TDBTableProcess_Prs3 proc_data;
    void_record_result = NewVoidRecordProcess_Prs3_FCE (/*proba,*/ proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
//  p_dlg->SetData (pProbaDataModel);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecProcess_Prs3_FCE (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
            return false;
        }
        ProcessData = proc_data;
        return true;
    }

    return false;
#endif /*__DELETED_FRAGMENT__*/
}
bool TDataManager :: AddWithDialogProcess_Prs3_FC (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData)
{
    return AddWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, ProcessData, true, false);
}
bool TDataManager :: AddWithDialogProcess_Prs3_E (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData)
{
    return AddWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, ProcessData, false, true);
}
bool TDataManager :: AddWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, bool FC, bool E)
{
//  ShowMsg ("Добавление расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    bool void_record_result;
    TDBTableProcess_Prs3 proc_data;
    void_record_result = NewVoidRecordProcess_Prs3_FCE (/*proba,*/ proc_data, FC, E);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }


    // вызов окна обработки будет относиться только к одному из трёх
    // вариантов: FCE, FC, E. И для каждого из этих вариантов жёстко
    // задаётся список страниц в отчёте (если пользователь захочет
    // сформировать отчёт). Поэтому возможность ручного выбора
    // используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;

    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
//  p_dlg->SetData (pProbaDataModel);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
//  p_dlg->SetCalcFlags_FC_E (FC, E);
    if      (FC && E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FCE);
    else if (FC     ) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC );
    else if (      E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_E  );
//  else              return false;
    else              goto END;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (FC && E) p_dlg->ProcessType = "PRS3_FCE";
    else if (FC     ) p_dlg->ProcessType = "PRS3_FC" ;
    else if (      E) p_dlg->ProcessType = "PRS3_E"  ;
//  else              return false;
    else              goto END;

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        int db_ver_major = -1, db_ver_minor = -1;
        DB.GetDBStructureVersion (db_ver_major, db_ver_minor);
//      if (db_ver_major >= 2) db_result = DB.AddRecProcess_Prs3     (&proc_data);
        if (0);
        else if (FC && E     ) db_result = DB.AddRecProcess_Prs3_FCE (&proc_data);
        else if (FC          ) db_result = DB.AddRecProcess_Prs3_FC  (&proc_data);
        else if (      E     ) db_result = DB.AddRecProcess_Prs3_E   (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data;

//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

bool TDataManager :: AddWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData)
{
//  ShowMsg ("Добавление расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    bool void_record_result;
    TDBTableProcess_Prs3 proc_data;
    void_record_result = NewVoidRecordProcess_Prs3_FCE_CU (proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов окна обработки будет относиться только к одному варианту - Cu
    // И для этого варианта жёстко задаётся список страниц в отчёте
    // (если пользователь захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
    p_dlg->SetMainObject (this);
//  p_dlg->SetData (pProbaDataModel);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
    p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    p_dlg->ProcessType = "PRS3_CU";

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;

        db_result = DB.AddRecProcess_Prs3_CU  (&proc_data);
/*
        if      (FC && E) db_result = DB.AddRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.AddRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.AddRecProcess_Prs3_E   (&proc_data);
*/
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

bool TDataManager :: AddWithDialogProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{
    // при добавлении нового расчёта в области комбинированных данных
    // трёхосного сжатия, всегда создаётся запись типа Prs3 (общий расчёт),
    return AddWithDialogProcess_Prs3 (pProbaDataModel, ProcessData, ParamShortName);
}


bool TDataManager :: AddWithDialogProcess_Prs3 (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{
    bool result = false;

    bool void_record_result;
    TDBTableProcess_Prs3 proc_data;
    void_record_result = NewVoidRecordProcess_Prs3 (proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов окна обработки относиться к универсальному варианту, а это
    // значит, что пользователm может сам выбрать список страниц в отчёте
    // (если он захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц включается
    ReportParams_OLD.PagesByUserChoice = true ;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    if (0);
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_C) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_FI) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_C         ) || (ParamShortName == PARAM_SHORT_NAME_PRS3_FI         )  )
    {

        DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeNew ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//              return false;
            }
            else
            {
                ProcessData = proc_data;
//              return true;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

//      return false;
        return result;
    }
//  else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50) ||
//           (ParamShortName == PARAM_SHORT_NAME_PRS3_E         ) || (ParamShortName == PARAM_SHORT_NAME_PRS3_E50         )  )
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_E50         )  )
    {
        DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3E50::fce_fc_eMODE_E);
        p_dlg->SetModeNew ();
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
            }
            else
            {
                ProcessData = proc_data;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

        return result;
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_CU) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_CU         )  )
    {
        DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeNew ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//              return false;
            }
            else
            {
                ProcessData = proc_data;
//              return true;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

//      return false;
        return result;
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_E         ) || (ParamShortName == PARAM_SHORT_NAME_PRS3_PUASSON         )  )
    {
        DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeNew ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
            }
            else
            {
                ProcessData = proc_data;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

        return result;
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_DILATAN         )  )
    {
        DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeNew ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
            }
            else
            {
                ProcessData = proc_data;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

        return result;
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_EUR) ||
             (ParamShortName == PARAM_SHORT_NAME_PRS3_EUR         )  )
    {
        DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeNew ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            p_dlg->GetData (proc_data);

            // делаем запись описателя в базу данных
            bool db_result = false;
            db_result = DB.AddRecProcess_Prs3 (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
            }
            else
            {
                ProcessData = proc_data;
                result = true;
            }
        }

        delete (p_dlg);
        p_dlg = 0;

        return result;
    }

    return false;
}



/*------------------------------------------------------------------*/
/* \brief AddWithDialogProcess_Cmprs - добавление расчёта           */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию                                    */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \param ProcessData - структура данных расчёта. При успешном      */
/*        добавлении расчёта сюда также будут занесены              */
/*        все данные                                                */
/* \return true если добавление расчёта произведено успешно,        */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Cmprs &ProcessData)
{
//  ShowMsg ("Добавление расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    bool void_record_result;
    TDBTableProcess_Cmprs proc_data;
    void_record_result = NewVoidRecordProcess_Cmprs (proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessCmprs *p_dlg = new DialogProcessCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecProcess_Cmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data;
//      return true;
        result = true;
    }

    Q_UNUSED (pProbaDataModel)
    Q_UNUSED (ProcessData)

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

bool TDataManager :: AddWithDialogProcess_Shear (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Shear &ProcessData)
{
    bool result = false;

//  bool FC = true ;
//  bool E  = false;
    bool void_record_result;
    TDBTableProcess_Shear proc_data;
    void_record_result = NewVoidRecordProcess_Shear (/*proba,*/ proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
//  p_dlg->SetData (pProbaDataModel);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
//  p_dlg->SetCalcFlags_FC_E (FC, E);
/*
    if      (FC && E) p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_FCE);
    else if (FC     ) p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_FC );
    else if (      E) p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_E  );
    else              return false;
*/
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
/*
        if      (FC && E) db_result = DB.AddRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.AddRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.AddRecProcess_Prs3_E   (&proc_data);
*/
        db_result = DB.AddRecProcess_Shear (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
/*------------------------------------------------------------------*/
/* \brief AddWithDialogProcess_FrozenCmprs - добавление расчёта     */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию мерзл. грунтов                     */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \param ProcessData - структура данных расчёта. При успешном      */
/*        добавлении расчёта сюда также будут занесены              */
/*        все данные                                                */
/* \return true если добавление расчёта произведено успешно,        */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: AddWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_FrozenCmprs &ProcessData)
{
//  ShowMsg ("Добавление расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    bool void_record_result;
    TDBTableProcess_FrozenCmprs proc_data;
    void_record_result = NewVoidRecordProcess_FrozenCmprs (proc_data);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessFrozenCmprs *p_dlg = new DialogProcessFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeNew ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.AddRecProcess_FrozenCmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data;
//      return true;
        result = true;
    }

    Q_UNUSED (pProbaDataModel)
    Q_UNUSED (ProcessData)

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief AddWithDialogProcess_Slump - добавление расчёта           */
/*        значений для экспериментов определения свойств            */
/*        просадочности                                             */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \param ProcessData - структура данных расчёта. При успешном      */
/*        добавлении расчёта сюда также будут занесены              */
/*        все данные                                                */
/* \return true если добавление расчёта произведено успешно,        */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
//bool TDataManager :: AddWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Slump &ProcessData)
bool TDataManager :: AddWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Universal &ProcessData)
{
    bool result = false;

    bool void_record_result;
//  TDBTableProcess_Slump     proc_data;
    TDBTableProcess_Universal proc_data_in_db_format;
    void_record_result = NewVoidRecordProcess_Slump (proc_data_in_db_format);
    if (!void_record_result)
    {
        ShowErr ("Ошибка при формировании новой записи!\nКод ошибки E0A70");
        return false;
    }
    spcExpType_SLUMP::TProcessData_Slump proc_data;
    proc_data.ReadFromDBStruct (&proc_data_in_db_format);

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание из модели данных по образцам, относящимся к пробе
    // и считывание данных экспериментов по ним
    QList <spcExpType_SLUMP::TObrazecAndExperimentData> obrazcy;
    obrazcy.clear ();
    int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();
    for (int i=0; i<obrazcy_count; i++)
    {
        // считывание данных, описывающих образец
        spcExpType_SLUMP::TObrazecAndExperimentData obrazec;

        TDBTableRecordObrazec universal_obrazec;
        QModelIndex obrazec_pointer = pProbaDataModel->index (i, 0);
        v = pProbaDataModel->data (obrazec_pointer, pdrltypeGET_OBRAZEC_DATA);
        universal_obrazec = v.value <TDBTableRecordObrazec> ();

        // считывание данных эксперимента, проведённого над данным образцом
        obrazec.ReadObrazecDataFromDBStruct (&universal_obrazec);
        TDBTableExperimentMetaData_Universal meta_data;
        meta_data.CDATA.OBRAZEC_DATA.ID = universal_obrazec.ID;
        bool db_result = false;
        db_result = DBGetRecExperimentMetaDataByObrazec_Slump (&meta_data);
        if (!db_result)
        {
            continue;
        }
        obrazec.ReadExperimentDataFromDBStruct (&meta_data, GetFileArchieveDirPath());

        obrazcy.append (obrazec);
    }

    // вызов диалога обработки результатов экспериментов
    DialogProcessSlump *p_dlg = new DialogProcessSlump (pCommonParentWidget);
    int dlg_result;
    p_dlg->SetModeNew      ();
    p_dlg->SetMonolithData (&proba);
    p_dlg->SetObrazcyList  (&obrazcy);
    p_dlg->SetProcessData  (proc_data);
    dlg_result = p_dlg->exec ();


    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetProcessData (proc_data);
        // делаем запись описателя в базу данных
        proc_data.SaveToDBStruct (&proc_data_in_db_format);
        bool db_result = false;
        db_result = DB.AddRecProcess_Slump (&proc_data_in_db_format);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0A71");
//          return false;
            goto END;
        }
        ProcessData = proc_data_in_db_format;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

    return result;
}

/*------------------------------------------------------------------*/
/* \brief MakeWithDialogReportOfProcess_Prs3_FCE -                  */
/*        создание отчёта по расчёту                                */
/*        значений Fi, C и E для экспериментов трёхосного сжатию    */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если созданиен отчёта произведено успешно, false в  */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel)
{
    return MakeWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , true );
}
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel)
{
    return MakeWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , false);
}
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel)
{
    return MakeWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true );
}
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E)
{
//  ShowMsg ("Формирование отчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

#ifdef __DELETED_FRAGMENT__
    // !!!ATT!!! Внимание! В текущей временной версии обработка экспериментов
    //           одноплоскостного среза хранится в той же таблице БД, что и
    //           расчёт Fi и C для экспериментов трёхосного сжатия.
    //           Признаком того, что обработка относится именно к срезу,
    //           является число 7777.7, записанное в неиспользуемом поле E
    bool is_shear_experiment = false;
    if (FC && (!E) && (proc_data.E50 == 7777.7)) is_shear_experiment = true;

    // вызов диалога обработки результатов экспериментов
    if (!is_shear_experiment)    // если это штатный эксперимент - трёхосное сжатие
    {
#endif /*__DELETED_FRAGMENT__*/

    int dlg_result;
    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
//  p_dlg->SetCalcFlags_FC_E (FC, E);
    if      (FC && E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FCE);
    else if (FC     ) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC );
    else if (      E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_E  );
    else              return false;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (FC && E) p_dlg->ProcessType = "PRS3_FCE";
    else if (FC     ) p_dlg->ProcessType = "PRS3_FC" ;
    else if (      E) p_dlg->ProcessType = "PRS3_E"  ;
    else              return false;

    p_dlg->SetModeView ();
    // собственно вызов диалога
//  dlg_result = p_dlg->exec ();
    p_dlg->ShowWithCallMakeReport ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
    if (p_dlg->WasReportMade (report_filename))
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
//          return false;
            goto END;
        }
//      return true;
        result = true;
    }

#ifdef __DELETED_FRAGMENT__
    }
    else // if (is_shear_experiment)
    {

    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_FC );
    p_dlg->SetModeView ();
    // собственно вызов диалога
//  dlg_result = p_dlg->exec ();
    p_dlg->ShowWithCallMakeReport ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
    if (p_dlg->WasReportMade (report_filename))
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    }
#endif /*__DELETED_FRAGMENT__*/


END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Формирование отчёта Cu по экспериментам трёхосного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
/*
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
*/
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    p_dlg->ProcessType = "PRS3_CU";
    p_dlg->SetModeView ();

    // собственно вызов диалога
//  dlg_result = p_dlg->exec ();
    p_dlg->ShowWithCallMakeReport ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
    if (p_dlg->WasReportMade (report_filename))
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;

        db_result = DB.UpdRecProcess_Prs3_CU  (&proc_data);
/*
        if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
*/
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
//          return false;
            goto END;
        }
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
bool TDataManager :: MakeWithDialogReportOfProcess_Prs3 (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{

//Q_UNUSED (ProcessData   );
Q_UNUSED (ParamShortName);

    // Создаём диалог настройки параметров отчёта
    // передаём в него всё, что нужно для получeния отчётных данных
    // указываем, что тип расчёта, по которому формируется отчёт - PRS3
    // Открываем диалог

    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (this->pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportDir (ReportsDir);
    p_dlg->SetReportType (ReportParamsDialog_v3::reptypePRS3);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Prs3 proc_data;

        proc_read_result = DBGetProcessByProba_Prs3  (proba, &proc_data);
        if (!proc_read_result)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();
        DBUpdReportFileName_Prs3 (&proc_data);
        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;

}


bool TDataManager :: MakeWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{
    // вызов диалога настройки параметров отчёта
    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportType (ReportParamsDialog_v3 :: reptypePRS3_COMBO);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        // считывание текущей обработки для указанной пробы
        QVariant             all_process_v;
        TDBAllProcessOfProba all_process;
        all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
        all_process   = all_process_v.value <TDBAllProcessOfProba> ();

        TDBTableProcess_Prs3            proc_data;
        TDBAllProcessOfProba::TProcType proc_type;

        // параметры Fi, C
        proc_data = all_process.GetProcess_PRS3_FromCombined (ParamShortName);
        proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);
        if (proc_data.ID <= 0)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();

        if (0) return false;
        else if (proc_type == TDBAllProcessOfProba::usedprocPRS3_FCE) DBUpdReportFileName_Prs3_FCE (&proc_data);
        else if (proc_type == TDBAllProcessOfProba::usedprocPRS3_FC ) DBUpdReportFileName_Prs3_FC  (&proc_data);
        else if (proc_type == TDBAllProcessOfProba::usedprocPRS3_E  ) DBUpdReportFileName_Prs3_E   (&proc_data);
        else if (proc_type == TDBAllProcessOfProba::usedprocPRS3_CU ) DBUpdReportFileName_Prs3_CU  (&proc_data);
        else if (proc_type == TDBAllProcessOfProba::usedprocPRS3    ) DBUpdReportFileName_Prs3     (&proc_data);

        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;
}
/*------------------------------------------------------------------*/
/* \brief MakeWithDialogReportOfProcess_Cmprs -                     */
/*        создание отчёта по расчёту                                */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию                                    */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если созданиен отчёта произведено успешно,          */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: MakeWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Cmprs &ProcessData)
{
    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (this->pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportDir (ReportsDir);
    p_dlg->SetReportType (ReportParamsDialog_v3::reptypeCMPRS);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Cmprs proc_data;

        proc_read_result = DBGetProcessByProba_Cmprs (proba, &proc_data);
        if (!proc_read_result)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();
        DBUpdReportFileName_Cmprs (&proc_data);
        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;
}

/*------------------------------------------------------------------*/
/* \brief MakeWithDialogReportOfProcess_Shear -                     */
/*        создание отчёта по расчёту                                */
/*        значений Fi и C для экспериментов                         */
/*        одноплоскостного среза                                    */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если созданиен отчёта произведено успешно, false в  */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: MakeWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Shear &ProcessData)
{
//  ShowMsg ("Формирование отчёта по экспериментам одноплоскостного среза");

    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (this->pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportDir (ReportsDir);
    p_dlg->SetReportType (ReportParamsDialog_v3::reptypeSHEAR);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Shear proc_data;

        proc_read_result = DBGetProcessByProba_Shear (proba, &proc_data);
        if (!proc_read_result)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();
        DBUpdReportFileName_Shear (&proc_data);
        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;
}
#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* \brief MakeWithDialogReportOfProcess_FrozenCmprs -               */
/*        создание отчёта по расчёту                                */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию мерзл. грунтов                     */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если созданиен отчёта произведено успешно,          */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: MakeWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel, TDBTableProcess_FrozenCmprs &ProcessData)
{
    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (this->pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportDir (ReportsDir);
    p_dlg->SetReportType (ReportParamsDialog_v3::reptypeFROZENCMPRS);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_FrozenCmprs proc_data;

        proc_read_result = DBGetProcessByProba_FrozenCmprs (proba, &proc_data);
        if (!proc_read_result)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();
        DBUpdReportFileName_FrozenCmprs (&proc_data);
        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;
}

/*------------------------------------------------------------------*/
/* \brief MakeWithDialogReportOfProcess_Slump -                     */
/*        создание отчёта по расчёту экспериментов                  */
/*        определения свойств просадочности                         */
/*        Для ввода параметров будет выдан диалог расчёта.          */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        создаваться не будут.                                     */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если созданиен отчёта произведено успешно,          */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
//bool TDataManager :: MakeWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Slump &ProcessData)
bool TDataManager :: MakeWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Universal &ProcessData)
{
    ReportParamsDialog_v3 *p_dlg = new ReportParamsDialog_v3 (this->pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetReportDir (ReportsDir);
    p_dlg->SetReportType (ReportParamsDialog_v3::reptypeSLUMP);
    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Universal proc_data;

        proc_read_result = DBGetProcessByProba_Slump (proba, &proc_data);
        if (!proc_read_result)
        {
            ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        proc_data.ReportFileName = p_dlg->GetReportFileName ();
        DBUpdReportFileName_Slump (&proc_data);
        ProcessData.ReportFileName = proc_data.ReportFileName;
    }

    delete (p_dlg);
    p_dlg = 0;

    return true;
}


/*------------------------------------------------------------------*/
/* \brief DelWithDialogObject -                                     */
/*        удаление данных объекта с выдачей запроса на              */
/*        подтверждение.                                            */
/* \param Idx - индекс в древовидной модели удаляемой записи        */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogObject (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBJECT) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные объекта \"" + rec.NAME + "\"?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка перед удалением записи
    QString reason_string;
    if (NeedConfirmToDelete_Object (rec, reason_string))
    {
        QString force_query_text = "Внимание!\n" +
                                   reason_string +
                                   "\nУдаление объекта приведёт к удалению всех"  +
                                   "\nссылающихся на него данных/расчётов/отчётов." +
                                   "\nВсё равно удалить объект?";
        QMessageBox msgBox;
        msgBox.setText (force_query_text);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Critical);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // собственно удаление записи
    p_mod_main->removeRows (Idx.row(), 1, Idx.parent());

    return true;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogSkvazhina -                                  */
/*        удаление данных скважины с выдачей запроса на             */
/*        подтверждение.                                            */
/* \param Idx - индекс в древовидной модели удаляемой записи        */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogSkvazhina (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeSKVAZHINA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordSkvazhina rec = v.value<TDBTableRecordSkvazhina>();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные скважины \"" + rec.NAME + "\"?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка перед удалением записи
    QString reason_string;
    if (NeedConfirmToDelete_Skvazhina (rec, reason_string))
    {
        QString force_query_text = "Внимание!\n" +
                                   reason_string +
                                   "\nУдаление скважины приведёт к удалению всех"  +
                                   "\nссылающихся на неё данных/расчётов/отчётов." +
                                   "\nВсё равно удалить скважину?";
        QMessageBox msgBox;
        msgBox.setText (force_query_text);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Critical);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // собственно удаление записи
    p_mod_main->removeRows (Idx.row(), 1, Idx.parent());

    return true;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogProba -                                      */
/*        удаление данных пробы с выдачей запроса на                */
/*        подтверждение.                                            */
/* \param Idx - индекс в древовидной модели удаляемой записи        */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProba (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypePROBA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordProba rec = v.value<TDBTableRecordProba>();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные пробы \"" + rec.PROBA_NAME + "\" (" + QString::number(rec.DEEP) + " м)" + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка перед удалением записи
    QString reason_string;
    if (NeedConfirmToDelete_Proba (rec, reason_string))
    {
        QString force_query_text = "Внимание!\n" +
                                   reason_string +
                                   "\nУдаление монолита приведёт к удалению всех"   +
                                   "\nссылающихся на него данных/расчётов/отчётов." +
                                   "\nВсё равно удалить монолит?";
        QMessageBox msgBox;
        msgBox.setText (force_query_text);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Critical);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // собственно удаление записи
    p_mod_main->removeRows (Idx.row(), 1, Idx.parent());

    return true;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogObrazec -                                    */
/*        удаление данных образца с выдачей запроса на              */
/*        подтверждение.                                            */
/* \param Idx - индекс в древовидной модели удаляемой записи        */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogObrazec (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBRAZEC) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObrazec rec = v.value<TDBTableRecordObrazec>();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить данные образца \"" + QString::number(rec.OBRAZEC_NO) + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    p_mod_main->removeRows (Idx.row(), 1, Idx.parent());

    return true;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* \brief DelWithDialogExperimentMetaData -                         */
/*        удаление описания эксперимента с выдачей запроса на       */
/*        подтверждение.                                            */
/* \param Idx - индекс в древовидной модели удаляемой записи        */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogExperimentMetaData (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeEXPERIMENT_META_DATA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordExperimentMetaData rec = v.value<TDBTableRecordExperimentMetaData>();

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить описание эксперимента \"" + rec.NAME + "\" (дата эксперимента " + rec.DATE.toString() + ")" + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    p_mod_main->removeRows (Idx.row(), 1, Idx.parent());

    return true;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* \brief DelWithDialogDataOfExperiment_Prs3 -                      */
/*        удаление описания эксперимента трёхосного сжатия          */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется описатель эксперимента, относящийся к указан-   */
/*        ному образцу. Если почему-либо к образцу оказалось при-   */
/*        вязано более одного описателя, то они будут удалены все   */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить данные эксперимента\nдля образца №" +
           QString::number (Obrazec.OBRAZEC_NO) + "\n" + Obrazec.DESCRIPTION + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка, не используются ли данные эксперимента с указанным образцом
    // в различных обработках (расчётах).
    // если да, то выдаётся запрос на подтверждение удаления этих обработок
    // вместе с удалением данных экспериментов
    if ((Obrazec.USED_IN_PROC_PRS3_FCE) || (Obrazec.USED_IN_PROC_PRS3_FC) || (Obrazec.USED_IN_PROC_PRS3_E))
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nДанные эксперимента используются в расчётах";
        if (Obrazec.USED_IN_PROC_PRS3_FCE) wrn = wrn + " (φ, c, E)";
        if (Obrazec.USED_IN_PROC_PRS3_FC ) wrn = wrn + " (φ, c)"   ;
        if (Obrazec.USED_IN_PROC_PRS3_E  ) wrn = wrn + " (E)      ";
        wrn = wrn + "\nПри удалении данных эксперимента также будут удалены все использующие их обработки (расчёты) включая информацию об отчётах.";
        wrn = wrn + "\nВы уверены, что хотите удалить данные эксперимента вместе с обработками?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;

        // удаление обработок, которые используют удаляемые данные эксперимента
        // удаление всех обработок данных экспериментов (вместе с именами
        // файлов отчётов). Данные эксперимента могут использоваться в разных обработ-
        // ках (расчётах), необходимо удалить их все
        bool tmp_result;
        tmp_result = DB.DeleteAllProcessingsHavingObrazec (Obrazec.ID);
        if (!tmp_result) return false;
    }

    // собственно удаление записи описателя данных эксперимента
    int db_result = false;
    db_result = DB.DelExperimentMetaDataByObrazec_Prs3 (Obrazec);
    if (!db_result)
    {
        QString err_text = DB.GetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении данных эксперимента!\nКод ошибки E0D61";
        ShowErr (err_text);
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogDataOfExperiment_Cmprs -                     */
/*        удаление описания эксперимента компрессионного сжатия     */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется описатель эксперимента, относящийся к указан-   */
/*        ному образцу. Если почему-либо к образцу оказалось при-   */
/*        вязано более одного описателя, то они будут удалены все   */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить данные эксперимента\nдля образца №" +
           QString::number (Obrazec.OBRAZEC_NO) + "\n" + Obrazec.DESCRIPTION + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка, не используются ли данные эксперимента с указанным образцом
    // в различных обработках (расчётах).
    // если да, то выдаётся запрос на подтверждение удаления этих обработок
    // вместе с удалением данных экспериментов
    if ((Obrazec.USED_IN_PROC_CMPRS))
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nДанные эксперимента используются в расчётах";
/*
        if (Obrazec.USED_IN_PROC_PRS3_FCE) wrn = wrn + " (φ, c, E)";
        if (Obrazec.USED_IN_PROC_PRS3_FC ) wrn = wrn + " (φ, c)"   ;
        if (Obrazec.USED_IN_PROC_PRS3_E  ) wrn = wrn + " (E)      ";
*/
        wrn = wrn + "\nПри удалении данных эксперимента также будут удалены все использующие их обработки (расчёты) включая информацию об отчётах.";
        wrn = wrn + "\nВы уверены, что хотите удалить данные эксперимента вместе с обработками?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;

        // удаление обработок, которые используют удаляемые данные эксперимента
        // удаление всех обработок данных экспериментов (вместе с именами
        // файлов отчётов). Данные эксперимента могут использоваться в разных обработ-
        // ках (расчётах), необходимо удалить их все
        bool tmp_result;
        tmp_result = DB.DeleteAllProcessingsHavingObrazec (Obrazec.ID);
        if (!tmp_result) return false;
    }

    // собственно удаление записи описателя данных эксперимента
    int db_result = false;
    db_result = DB.DelExperimentMetaDataByObrazec_Cmprs (Obrazec);
    if (!db_result)
    {
        QString err_text = DB.GetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении данных эксперимента!\nКод ошибки E0D61";
        ShowErr (err_text);
        return false;
    }

    return true;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogDataOfExperiment_Shear -                     */
/*        удаление описания эксперимента одноплоскостного среза     */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется описатель эксперимента, относящийся к указан-   */
/*        ному образцу. Если почему-либо к образцу оказалось при-   */
/*        вязано более одного описателя, то они будут удалены все   */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить данные эксперимента\nдля образца №" +
           QString::number (Obrazec.OBRAZEC_NO) + "\n" + Obrazec.DESCRIPTION + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка, не используются ли данные эксперимента с указанным образцом
    // в различных обработках (расчётах).
    // если да, то выдаётся запрос на подтверждение удаления этих обработок
    // вместе с удалением данных экспериментов
//  if ((Obrazec.USED_IN_PROC_PRS3_FCE) || (Obrazec.USED_IN_PROC_PRS3_FC) || (Obrazec.USED_IN_PROC_PRS3_E))
    if (Obrazec.USED_IN_PROC_SHEAR)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nДанные эксперимента используются в расчётах";
        wrn = wrn + "\nПри удалении данных эксперимента также будут удалены все использующие их обработки (расчёты) включая информацию об отчётах.";
        wrn = wrn + "\nВы уверены, что хотите удалить данные эксперимента вместе с обработками?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;

        // удаление обработок, которые используют удаляемые данные эксперимента
        // удаление всех обработок данных экспериментов (вместе с именами
        // файлов отчётов). Данные эксперимента могут использоваться в разных обработ-
        // ках (расчётах), необходимо удалить их все
        bool tmp_result;
        tmp_result = DB.DeleteAllProcessingsHavingObrazec (Obrazec.ID);
        if (!tmp_result) return false;
    }

    // собственно удаление записи описателя данных эксперимента
    int db_result = false;
    db_result = DB.DelExperimentMetaDataByObrazec_Shear (Obrazec);
    if (!db_result)
    {
        QString err_text = DB.GetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении данных эксперимента!\nКод ошибки E0D61";
        ShowErr (err_text);
        return false;
    }

    return true;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogDataOfExperiment_FrozenCmprs -               */
/*        удаление описания эксперимента компрессионного сжатия     */
/*        мерзл. грунтов                                            */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется описатель эксперимента, относящийся к указан-   */
/*        ному образцу. Если почему-либо к образцу оказалось при-   */
/*        вязано более одного описателя, то они будут удалены все   */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить данные эксперимента\nдля образца №" +
           QString::number (Obrazec.OBRAZEC_NO) + "\n" + Obrazec.DESCRIPTION + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка, не используются ли данные эксперимента с указанным образцом
    // в различных обработках (расчётах).
    // если да, то выдаётся запрос на подтверждение удаления этих обработок
    // вместе с удалением данных экспериментов
    if ((Obrazec.USED_IN_PROC_FROZENCMPRS))
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nДанные эксперимента используются в расчётах";
/*
        if (Obrazec.USED_IN_PROC_PRS3_FCE) wrn = wrn + " (φ, c, E)";
        if (Obrazec.USED_IN_PROC_PRS3_FC ) wrn = wrn + " (φ, c)"   ;
        if (Obrazec.USED_IN_PROC_PRS3_E  ) wrn = wrn + " (E)      ";
*/
        wrn = wrn + "\nПри удалении данных эксперимента также будут удалены все использующие их обработки (расчёты) включая информацию об отчётах.";
        wrn = wrn + "\nВы уверены, что хотите удалить данные эксперимента вместе с обработками?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;

        // удаление обработок, которые используют удаляемые данные эксперимента
        // удаление всех обработок данных экспериментов (вместе с именами
        // файлов отчётов). Данные эксперимента могут использоваться в разных обработ-
        // ках (расчётах), необходимо удалить их все
        bool tmp_result;
        tmp_result = DB.DeleteAllProcessingsHavingObrazec (Obrazec.ID);
        if (!tmp_result) return false;
    }

    // собственно удаление записи описателя данных эксперимента
    int db_result = false;
    db_result = DB.DelExperimentMetaDataByObrazec_FrozenCmprs (Obrazec);
    if (!db_result)
    {
        QString err_text = DB.GetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении данных эксперимента!\nКод ошибки E0D61";
        ShowErr (err_text);
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogDataOfExperiment_Slump -                     */
/*        удаление описания эксперимента эксперимента определения   */
/*        свойств просадочности                                     */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется описатель эксперимента, относящийся к указан-   */
/*        ному образцу. Если почему-либо к образцу оказалось при-   */
/*        вязано более одного описателя, то они будут удалены все   */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \return true если удаление произведено успешно,                  */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить данные эксперимента\nдля образца №" +
           QString::number (Obrazec.OBRAZEC_NO) + "\n" + Obrazec.DESCRIPTION + "?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // проверка, не используются ли данные эксперимента с указанным образцом
    // в различных обработках (расчётах).
    // если да, то выдаётся запрос на подтверждение удаления этих обработок
    // вместе с удалением данных экспериментов
//  if ((Obrazec.USED_IN_PROC_SLUMP))
    if (Obrazec.USED_IN_PROC.GetVal (EXPERIMENT_TYPE_SHORTNAME_SLUMP))
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nДанные эксперимента используются в расчётах";
/*
        if (Obrazec.USED_IN_PROC_PRS3_FCE) wrn = wrn + " (φ, c, E)";
        if (Obrazec.USED_IN_PROC_PRS3_FC ) wrn = wrn + " (φ, c)"   ;
        if (Obrazec.USED_IN_PROC_PRS3_E  ) wrn = wrn + " (E)      ";
*/
        wrn = wrn + "\nПри удалении данных эксперимента также будут удалены все использующие их обработки (расчёты) включая информацию об отчётах.";
        wrn = wrn + "\nВы уверены, что хотите удалить данные эксперимента вместе с обработками?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;

        // удаление обработок, которые используют удаляемые данные эксперимента
        // удаление всех обработок данных экспериментов (вместе с именами
        // файлов отчётов). Данные эксперимента могут использоваться в разных обработ-
        // ках (расчётах), необходимо удалить их все
        bool tmp_result;
        tmp_result = DB.DeleteAllProcessingsHavingObrazec (Obrazec.ID);
        if (!tmp_result) return false;
    }

    // собственно удаление записи описателя данных эксперимента
    int db_result = false;
    db_result = DB.DelExperimentMetaDataByObrazec_Slump (Obrazec);
    if (!db_result)
    {
        QString err_text = DB.GetLastErrText ();
        if (err_text == "") err_text = "Ошибка при удалении данных эксперимента!\nКод ошибки E0D61";
        ShowErr (err_text);
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogProcess_Prs3_FCE -                           */
/*        удаление расчёта значений Fi, C и E для экспериментов     */
/*        трёхосного сжатию с выдачей запроса на подтверждение.     */
/*        Удаляется расчёт, включающий данные только образцов,      */
/*        относящихся к указанной пробе. Если почему-либо к пробе   */
/*        оказалось привязано более одного расчёта Fi, C и E, то    */
/*        они будут удалены все                                     */
/* \param ProbaID - ID пробы                                        */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProcess_Prs3_FCE (int ProbaID)
{
    return DelWithDialogProcess_Prs3_FCE_FC_E  (ProbaID, true, true);
#ifdef __DELETED_FRAGMENT__
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Внимание!\nВы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;
    db_result = DB.DelProcessByProba_Prs3_FCE (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
#endif /*__DELETED_FRAGMENT__*/
}
bool TDataManager :: DelWithDialogProcess_Prs3_FC (int ProbaID)
{
    return DelWithDialogProcess_Prs3_FCE_FC_E  (ProbaID, true, false);
}
bool TDataManager :: DelWithDialogProcess_Prs3_E (int ProbaID)
{
    return DelWithDialogProcess_Prs3_FCE_FC_E  (ProbaID, false, true);
}
bool TDataManager :: DelWithDialogProcess_Prs3_FCE_FC_E  (int ProbaID, bool FC, bool E)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;
    if      (FC && E) {flag_reported = proba.IsReported_Prs3_FCE (); /* if (proba.PRS3_FCE_ReportFileName != "") flag_reported = true ;*/}
    else if (FC     ) {flag_reported = proba.IsReported_Prs3_FC  (); /* if (proba.PRS3_FC_ReportFileName  != "") flag_reported = true ;*/}
    else if (      E) {flag_reported = proba.IsReported_Prs3_E   (); /* if (proba.PRS3_E_ReportFileName   != "") flag_reported = true ;*/}
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    if      (FC && E) db_result = DB.DelProcessByProba_Prs3_FCE (proba);
    else if (FC     ) db_result = DB.DelProcessByProba_Prs3_FC  (proba);
    else if (      E) db_result = DB.DelProcessByProba_Prs3_E   (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}
bool TDataManager :: DelWithDialogProcess_Prs3_CU  (int ProbaID)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;

    flag_reported = proba.IsReported_Prs3_CU  ();
/*
    if      (FC && E) {flag_reported = proba.IsReported_Prs3_FCE (); }
    else if (FC     ) {flag_reported = proba.IsReported_Prs3_FC  (); }
    else if (      E) {flag_reported = proba.IsReported_Prs3_E   (); }
*/
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_Prs3_CU  (proba);
/*
    if      (FC && E) db_result = DB.DelProcessByProba_Prs3_FCE (proba);
    else if (FC     ) db_result = DB.DelProcessByProba_Prs3_FC  (proba);
    else if (      E) db_result = DB.DelProcessByProba_Prs3_E   (proba);
*/
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}
bool TDataManager :: DelWithDialogProcess_Prs3  (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    QVariant v = pProbaDataModel->data (QModelIndex (), pdrltypeGET_PROBA_DATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;

    flag_reported = proba.IsReported_Prs3  ();
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_Prs3  (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}

bool TDataManager :: DelWithDialogProcess_Prs3_Combined  (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    QVariant v = pProbaDataModel->data (QModelIndex (), pdrltypeGET_PROBA_DATA);
    TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();
/*
    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
*/
    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
//  TDBTableProcess_Prs3 proc_data;
//  proc_data = all_process.GetProcess_PRS3_FromCombined (ParamShortName);
    TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);

#ifdef __DELETED_FRAGMENT__
// !!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

    bool flag_reported = false;
    if      (FC && E) {flag_reported = proba.IsReported_Prs3_FCE (); /* if (proba.PRS3_FCE_ReportFileName != "") flag_reported = true ;*/}
    else if (FC     ) {flag_reported = proba.IsReported_Prs3_FC  (); /* if (proba.PRS3_FC_ReportFileName  != "") flag_reported = true ;*/}
    else if (      E) {flag_reported = proba.IsReported_Prs3_E   (); /* if (proba.PRS3_E_ReportFileName   != "") flag_reported = true ;*/}
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }
#endif /*__DELETED_FRAGMENT__*/

    // вызов метода удаления обработки данных экспериментов
    if (0);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_FCE) db_result = DB.DelProcessByProba_Prs3_FCE (proba);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_FC ) db_result = DB.DelProcessByProba_Prs3_FC  (proba);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_E  ) db_result = DB.DelProcessByProba_Prs3_E   (proba);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_CU ) db_result = DB.DelProcessByProba_Prs3_CU  (proba);
    else                                                            db_result = DB.DelProcessByProba_Prs3     (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }


    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogProcess_Cmprs -                              */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию                                    */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется расчёт, включающий данные только образцов,      */
/*        относящихся к указанной пробе. Если почему-либо к пробе   */
/*        оказалось привязано более одного расчёта Fi, C и E, то    */
/*        они будут удалены все                                     */
/* \param ProbaID - ID пробы                                        */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProcess_Cmprs (int ProbaID)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;
    flag_reported = proba.IsReported_Cmprs ();
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_Cmprs (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogProcess_Shear -                              */
/*        удаление расчёта значений для экспериментов               */
/*        одноплоскостного среза                                    */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется расчёт, включающий данные только образцов,      */
/*        относящихся к указанной пробе. Если почему-либо к пробе   */
/*        оказалось привязано более одного расчёта Fi, C и E, то    */
/*        они будут удалены все                                     */
/* \param ProbaID - ID пробы                                        */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProcess_Shear (int ProbaID)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;
    flag_reported = proba.IsReported_Cmprs ();
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_Shear (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogProcess_FrozenCmprs -                        */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию мерзл. грунтов                     */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется расчёт, включающий данные только образцов,      */
/*        относящихся к указанной пробе. Если почему-либо к пробе   */
/*        оказалось привязано более одного расчёта Fi, C и E, то    */
/*        они будут удалены все                                     */
/* \param ProbaID - ID пробы                                        */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProcess_FrozenCmprs (int ProbaID)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;
    flag_reported = proba.IsReported_FrozenCmprs ();
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_FrozenCmprs (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogProcess_Slump -                              */
/*        значений для экспериментов                                */
/*        определения свойств просадочности                         */
/*        с выдачей запроса на подтверждение.                       */
/*        Удаляется расчёт, включающий данные только образцов,      */
/*        относящихся к указанной пробе. Если почему-либо к пробе   */
/*        оказалось привязано более одного расчёта, то              */
/*        они будут удалены все                                     */
/* \param ProbaID - ID пробы                                        */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogProcess_Slump (int ProbaID)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // запрос пользователю на удаление записи
    QMessageBox msgBox;
    QString     wrn;
    wrn = "Вы уверены, что хотите удалить результаты обработки данных эксперимента?";
    msgBox.setText (wrn);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление записи
    int db_result = false;
    TDBTableRecordProba proba;
    proba.ID = ProbaID;

    // проверка наличия отчёта по соответствующей обработке и,
    // если такой есть, то запрос на подтверждение удаления
    DB.GetRecProba (&proba);
    bool flag_reported = false;
//  flag_reported = proba.IsReported_Slump ();
    flag_reported = proba.IsReported_ExpType (EXPERIMENT_TYPE_SHORTNAME_SLUMP);
    if (flag_reported)
    {
        QMessageBox msgBox;
        QString     wrn;
        wrn = "Внимание!\nПо результатам обработки был сформирован отчёт.\n"
              "При удалении результатов расчёта также будет удалена и информация об отчёте."
              "Вы всё равно хотите удалить результаты обработки данных эксперимента?";
        msgBox.setText (wrn);
        msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
        msgBox.setIcon            (QMessageBox::Warning);
        msgBox.setDefaultButton   (QMessageBox::Cancel);
        int res = msgBox.exec(); // собственно выполнение запроса пользователю
        if (res != QMessageBox::Ok) return false;
    }

    // вызов метода удаления обработки данных экспериментов
    db_result = DB.DelProcessByProba_Slump (proba);
    if (!db_result)
    {
        ShowErr ("Ошибка при удалении результатов обработки данных эксперимента!\nКод ошибки E0D71");
        return false;
    }

    return true;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogReportOfProcess_Prs3_FCE -                   */
/*        удаление отчёта о расчёте значений Fi, C и E для          */
/*        экспериментов трёхосного сжатию с выдачей запроса на      */
/*        подтверждение.                                            */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel)
{
    return DelWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , true );
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel)
{
    return DelWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , false);
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel)
{
    return DelWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true );
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";
/*
    if      (FCE_FC_E_Mode == fce_fc_eMODE_FCE) question_str = question_str + " φ, c, E";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_FC ) question_str = question_str + " φ, c";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_E  ) question_str = question_str + " E";
*/
    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    if      (FC && E) db_result = DB.DelReportFileName_Prs3_FCE (&proc_data);
    else if (FC     ) db_result = DB.DelReportFileName_Prs3_FC  (&proc_data);
    else if (      E) db_result = DB.DelReportFileName_Prs3_E   (&proc_data);

    if (!db_result) return false;

    return true ;
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
/*
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
*/
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";
/*
    if      (FCE_FC_E_Mode == fce_fc_eMODE_FCE) question_str = question_str + " φ, c, E";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_FC ) question_str = question_str + " φ, c";
    else if (FCE_FC_E_Mode == fce_fc_eMODE_E  ) question_str = question_str + " E";
*/
    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_Prs3_CU  (&proc_data);
/*
    if      (FC && E) db_result = DB.DelReportFileName_Prs3_FCE (&proc_data);
    else if (FC     ) db_result = DB.DelReportFileName_Prs3_FC  (&proc_data);
    else if (      E) db_result = DB.DelReportFileName_Prs3_E   (&proc_data);
*/
    if (!db_result) return false;

    return true ;
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3 (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    Q_UNUSED (ParamShortName);

    curr_record_result = DB.GetProcessByProba_Prs3  (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";
    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_Prs3  (&proc_data);
    if (!db_result) return false;

    return true ;
}
bool TDataManager :: DelWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    curr_record_result = DB.GetProcessByProba_Prs3  (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";
    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
//  QVariant v = pProbaDataModel->data (QModelIndex (), pdrltypeGET_PROBA_DATA);
//  TDBTableRecordProba proba = v.value <TDBTableRecordProba> ();

//  bool curr_record_result = false;
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
    TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);

    // вызов метода удаления отчёта
    bool db_result = false;
    if (0);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_FCE) db_result = DB.DelReportFileName_Prs3_FCE (&proc_data);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_FC ) db_result = DB.DelReportFileName_Prs3_FC  (&proc_data);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_E  ) db_result = DB.DelReportFileName_Prs3_E   (&proc_data);
    else if (proc_type == TDBAllProcessOfProba :: usedprocPRS3_CU ) db_result = DB.DelReportFileName_Prs3_CU  (&proc_data);
    else                                                            db_result = DB.DelReportFileName_Prs3     (&proc_data);
    db_result = DB.DelReportFileName_Prs3  (&proc_data);
    if (!db_result) return false;

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogReportOfProcess_Cmprs -                      */
/*        удаление отчёта о расчёте значений                        */
/*        Eoed, Eoed_ref, Ek                                        */
/*        для экспериментов компрессионного сжатию                  */
/*        с выдачей запроса на подтверждение.                       */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Cmprs proc_data;
    curr_record_result = DB.GetProcessByProba_Cmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";

    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_Cmprs (&proc_data);

    if (!db_result) return false;

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogReportOfProcess_Shear -                      */
/*        удаление отчёта о расчёте значений                        */
/*        для экспериментов одноплоскостного среза                  */
/*        с выдачей запроса на подтверждение.                       */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Shear proc_data;
    curr_record_result = DB.GetProcessByProba_Shear (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";

    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_Shear (&proc_data);

    if (!db_result) return false;

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief DelWithDialogReportOfProcess_FrozenCmprs -                */
/*        удаление отчёта о расчёте значений                        */
/*        Eoed, Eoed_ref, Ek                                        */
/*        для экспериментов компрессионного сжатию мерзл. грунтов   */
/*        с выдачей запроса на подтверждение.                       */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_FrozenCmprs proc_data;
    curr_record_result = DB.GetProcessByProba_FrozenCmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";

    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_FrozenCmprs (&proc_data);

    if (!db_result) return false;

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief DelWithDialogReportOfProcess_Slump -                      */
/*        удаление отчёта о расчёте значений                        */
/*        для экспериментов определения свойств просадочности       */
/*        с выдачей запроса на подтверждение.                       */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: DelWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
//  TDBTableProcess_Slump proc_data;
    TDBTableProcess_Universal proc_data;
    curr_record_result = DB.GetProcessByProba_Slump (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    QMessageBox msgBox;
    QString question_str = "Вы уверены, что хотите удалить отчёт о результатах расчёта";

    question_str = question_str + "?";
    msgBox.setText (question_str);
    msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setIcon            (QMessageBox::Question);
    msgBox.setDefaultButton   (QMessageBox::Cancel);
    int res = msgBox.exec(); // собственно выполнение запроса пользователю
    if (res != QMessageBox::Ok) return false;

    // собственно удаление отчёта
    int db_result = false;
    db_result = DB.DelReportFileName_Slump (&proc_data);

    if (!db_result) return false;

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogObject -                                    */
/*        редактирование данных объекта с выдачей соответ-          */
/*        ствующего диалога.                                        */
/* \param Idx - индекс в древовидной модели редактируемой записи    */
/* \return true если редактирование произведено успешно,            */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogObject (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBJECT) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

    // проверка того, что редактирование объекта допустимо
    QString reason_string;
    if (!CanBeEdited_Object (rec, reason_string))
    {
        ShowErr (reason_string);
        return false;
    }

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogObjects dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Редактирование данных объекта");
    dlg.SetData (rec);
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (rec);
        // и заносим её в базу данных
        v.setValue (rec);
        p_mod_main->setData (Idx, v);

        return true;
    }
    return false;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogSkvazhina -                                 */
/*        редактирование данных скважины с выдачей соответ-         */
/*        ствующего диалога.                                        */
/* \param Idx - индекс в древовидной модели редактируемой записи    */
/* \return true если редактирование произведено успешно,            */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogSkvazhina (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeSKVAZHINA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordSkvazhina rec = v.value <TDBTableRecordSkvazhina> ();

    // проверка того, что редактирование скважины допустимо
    QString reason_string;
    if (!CanBeEdited_Skvazhina (rec, reason_string))
    {
        ShowErr (reason_string);
        return false;
    }

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogSkvazhini dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Редактирование данных скважины");
    dlg.SetData (&rec);
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);
        // и заносим её в базу данных
        v.setValue (rec);
        p_mod_main->setData (Idx, v);

        return true;
    }
    return false;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogProba -                                     */
/*        редактирование данных пробы с выдачей соответ-            */
/*        ствующего диалога.                                        */
/* \param Idx - индекс в древовидной модели редактируемой записи    */
/* \return true если редактирование произведено успешно,            */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProba (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypePROBA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordProba rec = v.value <TDBTableRecordProba> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogProba dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Монолит");
    dlg.SetMainTitle ("Редактирование данных монолита");
    dlg.SetData (&rec);
    dlg.SetModeEdit ();
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);
        // и заносим её в базу данных
        v.setValue (rec);
        p_mod_main->setData (Idx, v);

        return true;
    }
    return false;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogObrazec -                                   */
/*        редактирование данных образца с выдачей соответ-          */
/*        ствующего диалога.                                        */
/* \param Idx - индекс в древовидной модели редактируемой записи    */
/* \return true если редактирование произведено успешно,            */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogObrazec (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBRAZEC) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogObrazec dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Описание эксперимента");
    dlg.SetMainTitle ("Редактирование описания эксперимента");
    dlg.SetData (&rec);
    dlg.SetModeEdit ();
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);
        // и заносим её в базу данных
        v.setValue (rec);
        p_mod_main->setData (Idx, v);

        return true;
    }
    return false;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* \brief EditWithDialogExperimentMetaData -                        */
/*        редактирование описателя эксперимента с выдачей соответ-  */
/*        ствующего диалога.                                        */
/* \param Idx - индекс в древовидной модели редактируемой записи    */
/* \return true если редактирование произведено успешно,            */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogExperimentMetaData (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeEXPERIMENT_META_DATA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordExperimentMetaData rec = v.value <TDBTableRecordExperimentMetaData> ();

    // запись текущих значений в диалог просмотра и его открытие
    DialogOneRecExperimentMetaData dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Описание эксперимента");
    dlg.SetMainTitle ("Редактирование описания эксперимента");
    dlg.SetMainObject (this);
    dlg.SetData (&rec);
    dlg.SetModeEdit ();
    if (dlg.exec () == QDialog :: Accepted)
    {
        // если пользователь подтвердил сохранение изменений, то
        // считываем отредактированную запись
        dlg.GetData (&rec);
        // и заносим её в базу данных
        v.setValue (rec);
        p_mod_main->setData (Idx, v);

        return true;
    }
    return false;
}
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
/* \brief EditWithDialogDataOfExperiment_Prs3 -                     */
/*        редактирование описателя данных эксперимента трёхосного   */
/*        сжатия в виде отдельного диалога.                         */
/*        Для редактирования параметров будет выдан диалог коррек-  */
/*        тировки.                                                  */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если редактирование произведено,                    */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData)
{
    bool result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Prs3 rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Prs3 (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0E60");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
/*
    DialogMetaDataPrs3 *p_dlg = new DialogMetaDataPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->setWindowTitle ("Описание эксперимента");
    p_dlg->SetMainTitle   ("Редактирование параметров эксперимента трёхосного сжатия");
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);
*/
    DialogExperimentPrs3 *p_dlg = new DialogExperimentPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл новые данные для элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        int db_result = false;
        db_result = DB.UpdRecExperimentMetaDataByObrazec_Prs3 (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при сохранении\nотредактированной записи!\nКод ошибки E0E61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogDataOfExperiment_Cmprs -                    */
/*        редактирование описателя данных эксперимента компрессион- */
/*        ного сжатия в виде отдельного диалога.                    */
/*        Для редактирования параметров будет выдан диалог коррек-  */
/*        тировки.                                                  */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если редактирование произведено,                    */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData)
{
    bool result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Cmprs rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Cmprs (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0E60");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentCmprs *p_dlg = new DialogExperimentCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл новые данные для элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        int db_result = false;
        db_result = DB.UpdRecExperimentMetaDataByObrazec_Cmprs (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при сохранении\nотредактированной записи!\nКод ошибки E0E61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogDataOfExperiment_Shear -                    */
/*        редактирование описателя данных эксперимента трёхосного   */
/*        сжатия в виде отдельного диалога.                         */
/*        Для редактирования параметров будет выдан диалог коррек-  */
/*        тировки.                                                  */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если редактирование произведено,                    */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData)
{
    bool result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Shear rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Shear (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0E60");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
/*
    DialogMetaDataPrs3 *p_dlg = new DialogMetaDataPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->setWindowTitle ("Описание эксперимента");
    p_dlg->SetMainTitle   ("Редактирование параметров эксперимента трёхосного сжатия");
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);
*/
    DialogExperimentShear *p_dlg = new DialogExperimentShear (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл новые данные для элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        int db_result = false;
//      db_result = DB.UpdRecExperimentMetaData_Srez (&rec);
//      db_result = DB.UpdRecExperimentMetaData_Prs3 (&rec);
        db_result = DB.UpdRecExperimentMetaDataByObrazec_Shear (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при сохранении\nотредактированной записи!\nКод ошибки E0E61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogDataOfExperiment_FrozenCmprs -              */
/*        редактирование описателя данных эксперимента компрессион- */
/*        ного сжатия мерзл. грунтов в виде отдельного диалога.     */
/*        Для редактирования параметров будет выдан диалог коррек-  */
/*        тировки.                                                  */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если редактирование произведено,                    */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData)
{
    bool result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_FrozenCmprs rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_FrozenCmprs (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0E60");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentFrozenCmprs *p_dlg = new DialogExperimentFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл новые данные для элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        int db_result = false;
        db_result = DB.UpdRecExperimentMetaDataByObrazec_FrozenCmprs (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при сохранении\nотредактированной записи!\nКод ошибки E0E61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogDataOfExperiment_Slump -                    */
/*        редактирование описателя данных эксперимента определения  */
/*        свойств просадочности в виде отдельного диалога.          */
/*        Для редактирования параметров будет выдан диалог коррек-  */
/*        тировки.                                                  */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если редактирование произведено,                    */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData)
{
    bool result = false;

    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Universal rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Slump (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0E60");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentSlump *p_dlg = new DialogExperimentSlump (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeEdit    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл новые данные для элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (&rec);
        // делаем запись описателя в базу данных
        int db_result = false;
        db_result = DB.UpdRecExperimentMetaDataByObrazec_Slump (&rec);
        if (!db_result)
        {
            ShowErr ("Ошибка при сохранении\nотредактированной записи!\nКод ошибки E0E61");
//          return false;
            goto END;
        }
        ExperimentMetaData = rec;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogProcess_Prs3_FCE - редактирование расчёта   */
/*        значений Fi, C и E для экспериментов трёхосного сжатию    */
/*        Для редактирование параметров будет выдан диалог          */
/*        расчёта.                                                  */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        изменяться не будут.                                      */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит данные по пробе и всем относящимся к     */
/*        ней образцам                                              */
/* \return true если правка расчёта произведена успешно,            */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel)
{
    return EditWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, true);
#ifdef __DELETED_FRAGMENT__
//  ShowMsg ("Редактирование расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Prs3 proc_data;
    curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_Prs3_FCE (pProbaDataModel, proc_data);
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeEdit ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
            return false;
        }
//      ProcessData = proc_data;
        return true;
    }

    return false;
#endif /*__DELETED_FRAGMENT__*/
}
bool TDataManager :: EditWithDialogProcess_Prs3_FC (QAbstractItemModel *pProbaDataModel)
{
    return EditWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, false);
}
bool TDataManager :: EditWithDialogProcess_Prs3_E (QAbstractItemModel *pProbaDataModel)
{
    return EditWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true );
}
bool TDataManager :: EditWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E)
{
//  ShowMsg ("Редактирование расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Prs3 proc_data;
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        if      (FC && E) return AddWithDialogProcess_Prs3_FCE (pProbaDataModel, proc_data);
        else if (FC     ) return AddWithDialogProcess_Prs3_FC  (pProbaDataModel, proc_data);
        else if (      E) return AddWithDialogProcess_Prs3_E   (pProbaDataModel, proc_data);
    }

    // вызов окна обработки будет относиться только к одному из трёх
    // вариантов: FCE, FC, E. И для каждого из этих вариантов жёстко
    // задаётся список страниц в отчёте (если пользователь захочет
    // сформировать отчёт). Поэтому возможность ручного выбора
    // используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

#ifdef __DELETED_FRAGMENT__
    // !!!ATT!!! Внимание! В текущей временной версии обработка экспериментов
    //           одноплоскостного среза хранится в той же таблице БД, что и
    //           расчёт Fi и C для экспериментов трёхосного сжатия.
    //           Признаком того, что обработка относится именно к срезу,
    //           является число 7777.7, записанное в неиспользуемом поле E
    bool is_shear_experiment = false;
    if (FC && (!E) && (proc_data.E50 == 7777.7)) is_shear_experiment = true;


    // вызов диалога обработки результатов экспериментов
    if (!is_shear_experiment)    // если это штатный эксперимент - трёхосное сжатие
    {
#endif /*__DELETED_FRAGMENT__*/

    int dlg_result;

    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
//  p_dlg->SetCalcFlags_FC_E (FC, E);
    if      (FC && E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FCE);
    else if (FC     ) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC );
    else if (      E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_E  );
    else              return false;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (FC && E) p_dlg->ProcessType = "PRS3_FCE";
    else if (FC     ) p_dlg->ProcessType = "PRS3_FC" ;
    else if (      E) p_dlg->ProcessType = "PRS3_E"  ;
    else              return false;
    p_dlg->SetModeEdit ();

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data;
//      return true;
        result = true;
    }

#ifdef __DELETED_FRAGMENT__
    }
    else // if (is_shear_experiment)
    {

    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_FC );
    p_dlg->SetModeEdit ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
            return false;
        }
//      ProcessData = proc_data;
        return true;
    }


    }
#endif /*__DELETED_FRAGMENT__*/

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
bool TDataManager :: EditWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Редактирование расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Prs3 proc_data;
    curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
/*
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
*/
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_Prs3_CU  (pProbaDataModel, proc_data);
/*
        if      (FC && E) return AddWithDialogProcess_Prs3_FCE (pProbaDataModel, proc_data);
        else if (FC     ) return AddWithDialogProcess_Prs3_FC  (pProbaDataModel, proc_data);
        else if (      E) return AddWithDialogProcess_Prs3_E   (pProbaDataModel, proc_data);
*/
    }

    // вызов окна обработки будет относиться только к одному варианту - Cu
    // И для этого варианта жёстко задаётся список страниц в отчёте
    // (если пользователь захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    p_dlg->ProcessType = "PRS3_CU";
    p_dlg->SetModeEdit ();

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_CU  (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
bool TDataManager :: EditWithDialogProcess_Prs3          (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    curr_record_result = DB.GetProcessByProba_Prs3  (proba, &ProcessData);
    if (!curr_record_result)
    {
        return AddWithDialogProcess_Prs3  (pProbaDataModel, ProcessData, ParamShortName);
    }
    TDBTableProcess_Prs3 proc_data = ProcessData;

    // вызов окна обработки относиться к универсальному варианту, а это
    // значит, что пользователm может сам выбрать список страниц в отчёте
    // (если он захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц включается
    ReportParams_OLD.PagesByUserChoice = true ;

    // вызов диалога обработки результатов экспериментов
    int dlg_result = QDialog ::Rejected;
    if (0);
//  else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_C         ) || (ParamShortName == PARAM_SHORT_NAME_PRS3_FI          ) ||
//           (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_C) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_FI)  )
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_C         ) || (ParamShortName == PARAM_SHORT_NAME_PRS3_FI          ))
    {
        DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();

        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Fi = proc_data.Fi;
            ProcessData.C  = proc_data.C ;
/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
            ProcessData.USED_EXP_ID_FC01 = proc_data.USED_EXP_ID_FC01;
            ProcessData.USED_EXP_ID_FC02 = proc_data.USED_EXP_ID_FC02;
            ProcessData.USED_EXP_ID_FC03 = proc_data.USED_EXP_ID_FC03;
            ProcessData.USED_EXP_ID_FC04 = proc_data.USED_EXP_ID_FC04;
            ProcessData.USED_EXP_ID_FC05 = proc_data.USED_EXP_ID_FC05;
            ProcessData.USED_EXP_ID_FC06 = proc_data.USED_EXP_ID_FC06;
            ProcessData.USED_EXP_ID_FC07 = proc_data.USED_EXP_ID_FC07;
            ProcessData.USED_EXP_ID_FC08 = proc_data.USED_EXP_ID_FC08;
            ProcessData.USED_EXP_ID_FC09 = proc_data.USED_EXP_ID_FC09;
            ProcessData.USED_EXP_ID_FC10 = proc_data.USED_EXP_ID_FC10;
*/
            ProcessData.USED_EXP_FC01 = proc_data.USED_EXP_FC01;
            ProcessData.USED_EXP_FC02 = proc_data.USED_EXP_FC02;
            ProcessData.USED_EXP_FC03 = proc_data.USED_EXP_FC03;
            ProcessData.USED_EXP_FC04 = proc_data.USED_EXP_FC04;
            ProcessData.USED_EXP_FC05 = proc_data.USED_EXP_FC05;
            ProcessData.USED_EXP_FC06 = proc_data.USED_EXP_FC06;
            ProcessData.USED_EXP_FC07 = proc_data.USED_EXP_FC07;
            ProcessData.USED_EXP_FC08 = proc_data.USED_EXP_FC08;
            ProcessData.USED_EXP_FC09 = proc_data.USED_EXP_FC09;
            ProcessData.USED_EXP_FC10 = proc_data.USED_EXP_FC10;

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
//  else if (/*(ParamShortName == PARAM_SHORT_NAME_PRS3_E         ) ||*/ (ParamShortName == PARAM_SHORT_NAME_PRS3_E50         ) ||
//           /*(ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) ||*/ (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50)  )
//  else if (/*(ParamShortName == PARAM_SHORT_NAME_PRS3_E         ) ||*/ (ParamShortName == PARAM_SHORT_NAME_PRS3_E50         ) )
    else if (ParamShortName == PARAM_SHORT_NAME_PRS3_E50)
    {
        DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3E50::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Set_E50 (proc_data.Get_E50 ());
            ProcessData.USED_EXP_E50.ExpID = proc_data.USED_EXP_E50.ExpID;

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
            }
            else
            {
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
//  else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_CU         ) ||
//           (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_CU)  )
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_CU         ) )
    {
        DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Cu = proc_data.Cu;
            ProcessData.USED_EXP_CU.ExpID   = proc_data.USED_EXP_CU.ExpID;

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_PRS3_PUASSON))
    {
        DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;

        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Set_Etangent (proc_data.Get_Etangent ());
            ProcessData.USED_EXP_ETANGENT.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;
            ProcessData.Puasson = proc_data.Puasson;
            ProcessData.USED_EXP_PUASSON.ExpID = proc_data.USED_EXP_PUASSON.ExpID;
            ProcessData.Set_ENuRangeP1 (proc_data.Get_ENuRangeP1_Sigma1 (), proc_data.Get_ENuRangeP1_Epsylon1 (), proc_data.Get_ENuRangeP1_EpsylonV ());
            ProcessData.Set_ENuRangeP2 (proc_data.Get_ENuRangeP2_Sigma1 (), proc_data.Get_ENuRangeP2_Epsylon1 (), proc_data.Get_ENuRangeP2_EpsylonV ());

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_DILATAN))
    {
        DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
/*
        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;
*/
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);

            ProcessData.Dilatan = proc_data.Dilatan;
            ProcessData.USED_EXP_DILATAN.ExpID = proc_data.USED_EXP_DILATAN.ExpID;
            ProcessData.Set_DilatanRangeP1 (proc_data.Get_DilatanRangeP1_Sigma1 (), proc_data.Get_DilatanRangeP1_Deviator (), proc_data.Get_DilatanRangeP1_Epsylon1 (), proc_data.Get_DilatanRangeP1_EpsylonV ());
            ProcessData.Set_DilatanRangeP2 (proc_data.Get_DilatanRangeP2_Sigma1 (), proc_data.Get_DilatanRangeP2_Deviator (), proc_data.Get_DilatanRangeP2_Epsylon1 (), proc_data.Get_DilatanRangeP2_EpsylonV ());

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_EUR))
    {
        DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
/*
        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;
*/
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);

            ProcessData.Eur = proc_data.Eur;
            ProcessData.USED_EXP_EUR.ExpID = proc_data.USED_EXP_EUR.ExpID;
            ProcessData.Set_EurRangeP1 (proc_data.Get_EurRangeP1_Sigma1 (), proc_data.Get_EurRangeP1_Epsylon1 ());
            ProcessData.Set_EurRangeP2 (proc_data.Get_EurRangeP2_Sigma1 (), proc_data.Get_EurRangeP2_Epsylon1 ());

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }

    return true ;
}
bool TDataManager :: EditWithDialogProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, TDBTableProcess_Prs3 &ProcessData, QString ParamShortName)
{
    bool result = false;

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();

    TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);
/*  if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) return EditWithDialogProcess_Prs3     (pProbaDataModel, ProcessData, ParamShortName);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) return EditWithDialogProcess_Prs3_FCE (pProbaDataModel);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) return EditWithDialogProcess_Prs3_FC  (pProbaDataModel);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) return EditWithDialogProcess_Prs3_E   (pProbaDataModel);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) return EditWithDialogProcess_Prs3_CU  (pProbaDataModel);
    else                                                           return EditWithDialogProcess_Prs3     (pProbaDataModel, ProcessData, ParamShortName);
*/
/*
    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) return EditWithDialogProcess_Prs3     (pProbaDataModel, ProcessData, ParamShortName);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC );
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  );
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU );
    else                                                           return EditWithDialogProcess_Prs3     (pProbaDataModel, ProcessData, ParamShortName);
*/
//  ProcessData = all_process.GetProcess_PRS3_ByParamName (ParamShortName);
    ProcessData = all_process.GetProcess_PRS3_FromCombined (ParamShortName);
    TDBTableProcess_Prs3 proc_data = ProcessData;

    // В зависимости от того, какой тип обработки используется,
    // может отличаться возможность настройки отчёта: если сейчас
    // идёт обработка FCE, FC, E или Cu, то в отчёте присутствуют только
    // жёстко заданные страницы, а если идёт универсальная обработка,
    // то пользователь сам выбирает страницы, попадающие в отчёт.
    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) ReportParams_OLD.PagesByUserChoice = true ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) ReportParams_OLD.PagesByUserChoice = false;
    else                                                           ReportParams_OLD.PagesByUserChoice = false;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    QString str_proc_type = "PRS3";
    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) str_proc_type = "PRS3"    ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) str_proc_type = "PRS3_FCE";
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) str_proc_type = "PRS3_FC" ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) str_proc_type = "PRS3_E"  ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) str_proc_type = "PRS3_CU" ;
    else                                                           str_proc_type = "PRS3"    ;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    if (0);
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_C) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_FI))
    {
        DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;



        p_dlg->SetModeEdit ();


        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Fi = proc_data.Fi;
            ProcessData.C  = proc_data.C ;
            //MKMK
            QString str;
            str.setNum(ProcessData.Fi);
            qDebug()<<"ProcessData.Fi "+str;

 ///           QMessageBox::information(NULL,"222",str);

/* !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
            ProcessData.USED_EXP_ID_FC01 = proc_data.USED_EXP_ID_FC01;
            ProcessData.USED_EXP_ID_FC02 = proc_data.USED_EXP_ID_FC02;
            ProcessData.USED_EXP_ID_FC03 = proc_data.USED_EXP_ID_FC03;
            ProcessData.USED_EXP_ID_FC04 = proc_data.USED_EXP_ID_FC04;
            ProcessData.USED_EXP_ID_FC05 = proc_data.USED_EXP_ID_FC05;
            ProcessData.USED_EXP_ID_FC06 = proc_data.USED_EXP_ID_FC06;
            ProcessData.USED_EXP_ID_FC07 = proc_data.USED_EXP_ID_FC07;
            ProcessData.USED_EXP_ID_FC08 = proc_data.USED_EXP_ID_FC08;
            ProcessData.USED_EXP_ID_FC09 = proc_data.USED_EXP_ID_FC09;
            ProcessData.USED_EXP_ID_FC10 = proc_data.USED_EXP_ID_FC10;
*/
            ProcessData.USED_EXP_FC01 = proc_data.USED_EXP_FC01;
            ProcessData.USED_EXP_FC02 = proc_data.USED_EXP_FC02;
            ProcessData.USED_EXP_FC03 = proc_data.USED_EXP_FC03;
            ProcessData.USED_EXP_FC04 = proc_data.USED_EXP_FC04;
            ProcessData.USED_EXP_FC05 = proc_data.USED_EXP_FC05;
            ProcessData.USED_EXP_FC06 = proc_data.USED_EXP_FC06;
            ProcessData.USED_EXP_FC07 = proc_data.USED_EXP_FC07;
            ProcessData.USED_EXP_FC08 = proc_data.USED_EXP_FC08;
            ProcessData.USED_EXP_FC09 = proc_data.USED_EXP_FC09;
            ProcessData.USED_EXP_FC10 = proc_data.USED_EXP_FC10;

            bool db_result = false;
//          db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (0);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) db_result = DB.UpdRecProcess_Prs3     (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) db_result = DB.UpdRecProcess_Prs3_FCE (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) db_result = DB.UpdRecProcess_Prs3_FC  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50))
    {
        DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3E50::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Set_E50 (proc_data.Get_E50 ());
            ProcessData.USED_EXP_E50.ExpID = proc_data.USED_EXP_E50.ExpID;

            bool db_result = false;
//          db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (0);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) db_result = DB.UpdRecProcess_Prs3     (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) db_result = DB.UpdRecProcess_Prs3_FCE (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) db_result = DB.UpdRecProcess_Prs3_E   (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_CU))
    {
        DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);
            ProcessData.Cu = proc_data.Cu;
            ProcessData.USED_EXP_CU.ExpID = proc_data.USED_EXP_CU.ExpID;

            bool db_result = false;
//          db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (0);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) db_result = DB.UpdRecProcess_Prs3     (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) db_result = DB.UpdRecProcess_Prs3_CU  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON))
    {
        DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
//      p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeEdit ();

        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;
        proc_data.Set_ENuRangeP1 (ProcessData.Get_ENuRangeP1_Sigma1 (), ProcessData.Get_ENuRangeP1_Epsylon1 (), ProcessData.Get_ENuRangeP1_EpsylonV ());
        proc_data.Set_ENuRangeP2 (ProcessData.Get_ENuRangeP2_Sigma1 (), ProcessData.Get_ENuRangeP2_Epsylon1 (), ProcessData.Get_ENuRangeP2_EpsylonV ());

        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        p_dlg->SetModeEdit ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);

            ProcessData.Set_Etangent (proc_data.Get_Etangent ());
            ProcessData.USED_EXP_ETANGENT.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;

            ProcessData.Puasson = proc_data.Puasson;
            ProcessData.USED_EXP_PUASSON.ExpID = proc_data.USED_EXP_PUASSON.ExpID;
            ProcessData.Set_ENuRangeP1 (proc_data.Get_ENuRangeP1_Sigma1 (), proc_data.Get_ENuRangeP1_Epsylon1 (), proc_data.Get_ENuRangeP1_EpsylonV ());
            ProcessData.Set_ENuRangeP2 (proc_data.Get_ENuRangeP2_Sigma1 (), proc_data.Get_ENuRangeP2_Epsylon1 (), proc_data.Get_ENuRangeP2_EpsylonV ());

            bool db_result = false;
            if (0);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) db_result = DB.UpdRecProcess_Prs3     (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) db_result = DB.UpdRecProcess_Prs3_FCE (&ProcessData);
            else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) db_result = DB.UpdRecProcess_Prs3_E   (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
            }
            else
            {
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN))
    {
        DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
/*
        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;
*/
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        proc_data.Set_DilatanRangeP1 (ProcessData.Get_DilatanRangeP1_Sigma1 (), proc_data.Get_DilatanRangeP1_Deviator (), ProcessData.Get_DilatanRangeP1_Epsylon1 (), ProcessData.Get_DilatanRangeP1_EpsylonV ());
        proc_data.Set_DilatanRangeP2 (ProcessData.Get_DilatanRangeP2_Sigma1 (), proc_data.Get_DilatanRangeP2_Deviator (), ProcessData.Get_DilatanRangeP2_Epsylon1 (), ProcessData.Get_DilatanRangeP2_EpsylonV ());

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);

            ProcessData.Dilatan = proc_data.Dilatan;
            ProcessData.USED_EXP_DILATAN.ExpID = proc_data.USED_EXP_DILATAN.ExpID;
            ProcessData.Set_DilatanRangeP1 (proc_data.Get_DilatanRangeP1_Sigma1 (), proc_data.Get_DilatanRangeP1_Deviator (), proc_data.Get_DilatanRangeP1_Epsylon1 (), proc_data.Get_DilatanRangeP1_EpsylonV ());
            ProcessData.Set_DilatanRangeP2 (proc_data.Get_DilatanRangeP2_Sigma1 (), proc_data.Get_DilatanRangeP2_Deviator (), proc_data.Get_DilatanRangeP2_Epsylon1 (), proc_data.Get_DilatanRangeP2_EpsylonV ());

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_EUR))
    {
        DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
/*
        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;
*/
        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeEdit ();

        proc_data.Set_EurRangeP1 (ProcessData.Get_EurRangeP1_Sigma1 (), ProcessData.Get_EurRangeP1_Epsylon1 ());
        proc_data.Set_EurRangeP2 (ProcessData.Get_EurRangeP2_Sigma1 (), ProcessData.Get_EurRangeP2_Epsylon1 ());

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        // запись обработки в БД если пользователь так решил
        if (dlg_result == QDialog :: Accepted)
        {
            // если пользователь ввёл данные для нового элемента, то
            // записываем их в базу данных
            // для этого сначала считываем введённые данные
            // делаем запись описателя в базу данных
            p_dlg->GetData (proc_data);

            ProcessData.Eur = proc_data.Eur;
            ProcessData.USED_EXP_EUR.ExpID = proc_data.USED_EXP_EUR.ExpID;
            ProcessData.Set_EurRangeP1 (proc_data.Get_EurRangeP1_Sigma1 (), proc_data.Get_EurRangeP1_Epsylon1 ());
            ProcessData.Set_EurRangeP2 (proc_data.Get_EurRangeP2_Sigma1 (), proc_data.Get_EurRangeP2_Epsylon1 ());

            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3  (&ProcessData);
            if (!db_result)
            {
                ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//              return false;
            }
            else
            {
//              return true;
                result = true;
            }

            delete (p_dlg);
            p_dlg = 0;

            return result;
        }
    }

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogProcess_Cmprs - редактирование расчёта      */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию                                    */
/*        Для редактирование параметров будет выдан диалог расчёта. */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        изменяться не будут.                                      */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если правка расчёта произведена успешно, false в    */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Редактирование расчёта Eoed и др. по экспериментам компрессионного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Cmprs proc_data;
    curr_record_result = DB.GetProcessByProba_Cmprs (proba, &proc_data);
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_Cmprs (pProbaDataModel, proc_data);
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessCmprs *p_dlg = new DialogProcessCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeEdit ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Cmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogProcess_Shear - редактирование расчёта      */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        одноплоскостного среза                                    */
/*        Для редактирование параметров будет выдан диалог расчёта. */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        изменяться не будут.                                      */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если правка расчёта произведена успешно, false в    */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProcess_Shear (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Редактирование расчёта Eoed и др. по экспериментам компрессионного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Shear proc_data;
    curr_record_result = DB.GetProcessByProba_Shear (proba, &proc_data);
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_Shear (pProbaDataModel, proc_data);
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeEdit ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Shear (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}
/*------------------------------------------------------------------*/
/* \brief EditWithDialogProcess_FrozenCmprs - редактирование        */
/*        расчёта значений Eoed, Eoed_ref, Ek и m для               */
/*        экспериментов компрессионного сжатию мерзл. грунтов       */
/*        Для редактирование параметров будет выдан диалог расчёта. */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        изменяться не будут.                                      */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если правка расчёта произведена успешно, false в    */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Редактирование расчёта Eoed и др. по экспериментам компрессионного сжатия");

    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_FrozenCmprs proc_data;
    curr_record_result = DB.GetProcessByProba_FrozenCmprs (proba, &proc_data);
    if (!curr_record_result)
    {
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_FrozenCmprs (pProbaDataModel, proc_data);
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessFrozenCmprs *p_dlg = new DialogProcessFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeEdit ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_FrozenCmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

//  return false;
    return result;
}

/*------------------------------------------------------------------*/
/* \brief EditWithDialogProcess_Slump - редактирование              */
/*        расчёта значений для                                      */
/*        экспериментов определения свойств просадочности           */
/*        Для редактирование параметров будет выдан диалог расчёта. */
/*        Если в диалоге пользователь выберет отмену, то данные     */
/*        изменяться не будут.                                      */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если правка расчёта произведена успешно, false в    */
/*        противном случае                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: EditWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel)
{
    bool result = false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Universal proc_data_in_db_format;
    curr_record_result = DB.GetProcessByProba_Slump (proba, &proc_data_in_db_format);
    if (!curr_record_result)
    {
        // !!!ATT!!! если произошла считывания записи, то можно
        //           выдать ошибку и выйти, но здесь решено по-другому:
        //           предполагается, что ошибка считывания вызвана
        //           тем, что такая запись просто отсутствует. И мы
        //           вместо редактирования существующей записи выполняем
        //           создание новой записи.
//      ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0U70");
//      return false;
        return AddWithDialogProcess_Slump (pProbaDataModel, proc_data_in_db_format);
    }
    spcExpType_SLUMP::TProcessData_Slump proc_data;
    proc_data.ReadFromDBStruct (&proc_data_in_db_format);

    // считывание из модели данных по образцам, относящимся к пробе
    // и считывание данных экспериментов по ним
    QList <spcExpType_SLUMP::TObrazecAndExperimentData> obrazcy;
    obrazcy.clear ();
    int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();
    for (int i=0; i<obrazcy_count; i++)
    {
        // считывание данных, описывающих образец
        spcExpType_SLUMP::TObrazecAndExperimentData obrazec;

        TDBTableRecordObrazec universal_obrazec;
        QModelIndex obrazec_pointer = pProbaDataModel->index (i, 0);
        v = pProbaDataModel->data (obrazec_pointer, pdrltypeGET_OBRAZEC_DATA);
        universal_obrazec = v.value <TDBTableRecordObrazec> ();

        // считывание данных эксперимента, проведённого над данным образцом
        obrazec.ReadObrazecDataFromDBStruct (&universal_obrazec);
        TDBTableExperimentMetaData_Universal meta_data;
        meta_data.CDATA.OBRAZEC_DATA.ID = universal_obrazec.ID;
        bool db_result = false;
        db_result = DBGetRecExperimentMetaDataByObrazec_Slump (&meta_data);
        if (!db_result)
        {
            continue;
        }
        obrazec.ReadExperimentDataFromDBStruct (&meta_data, GetFileArchieveDirPath());

        obrazcy.append (obrazec);
    }

    // вызов диалога обработки результатов экспериментов
    DialogProcessSlump *p_dlg = new DialogProcessSlump (pCommonParentWidget);
    int dlg_result;
    p_dlg->SetModeEdit     ();
    p_dlg->SetMonolithData (&proba);
    p_dlg->SetObrazcyList  (&obrazcy);
    p_dlg->SetProcessData  (proc_data);
    dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetProcessData (proc_data);
        // делаем запись описателя в базу данных
        proc_data.SaveToDBStruct (&proc_data_in_db_format);
        bool db_result = false;
        db_result = DB.UpdRecProcess_Slump (&proc_data_in_db_format);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0U71");
//          return false;
            goto END;
        }
//      ProcessData = proc_data_in_db_format;
//      return true;
        result = true;
    }

END:
    delete (p_dlg);
    p_dlg = 0;

    return result;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogObject -                                    */
/*        просмотр данных объекта в виде отдельного диалога.        */
/* \param Idx - индекс в древовидной модели просматриваемой         */
/*        записи                                                    */
/* \return true если просмотр произведен успешно,                   */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogObject (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBJECT) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObject rec = v.value<TDBTableRecordObject>();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogObjects dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Объект");
    dlg.SetMainTitle ("Просмотр данных объекта");
    dlg.SetData (rec);
    dlg.SetViewMode ();
    dlg.exec ();

    return true;
}
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogSkvazhina -                                 */
/*        просмотр данных скважины в виде отдельного диалога.       */
/* \param Idx - индекс в древовидной модели просматриваемой         */
/*        записи                                                    */
/* \return true если просмотр произведен успешно,                   */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogSkvazhina (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeSKVAZHINA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordSkvazhina rec = v.value <TDBTableRecordSkvazhina> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogSkvazhini dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Скважина");
    dlg.SetMainTitle ("Просмотр данных скважины");
    dlg.SetData (&rec);
    dlg.SetViewMode ();
    dlg.exec ();

    return true;
}
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProba -                                     */
/*        просмотр данных пробы в виде отдельного диалога.          */
/* \param Idx - индекс в древовидной модели просматриваемой         */
/*        записи                                                    */
/* \return true если просмотр произведен успешно,                   */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogProba (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypePROBA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordProba rec = v.value <TDBTableRecordProba> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogProba dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Монолит");
    dlg.SetMainTitle ("Просмотр данных монолита");
    dlg.SetData (&rec);
    dlg.SetModeView ();
    dlg.exec ();

    return true;
}
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogObrazec -                                   */
/*        просмотр данных образца в виде отдельного диалога.        */
/* \param Idx - индекс в древовидной модели просматриваемой         */
/*        записи                                                    */
/* \return true если просмотр произведен успешно,                   */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogObrazec (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeOBRAZEC) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordObrazec rec = v.value <TDBTableRecordObrazec> ();

    // запись текущих значений в диалог просмотра и его открытие
    DBOneRecDialogObrazec dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Описание эксперимента");
    dlg.SetMainTitle ("Просмотр описания эксперимента");
    dlg.SetData (&rec);
    dlg.SetModeView ();
    dlg.exec ();

    return true;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogExperimentMetaData -                        */
/*        просмотр описателя образца в виде отдельного диалога.     */
/* \param Idx - индекс в древовидной модели просматриваемой         */
/*        записи                                                    */
/* \return true если просмотр произведен успешно,                   */
/*         false в противном случае                                 */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogExperimentMetaData (QModelIndex Idx)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    QAbstractItemModel *p_mod_main; // основная модель древовидной структуры
    p_mod_main = GetpTreeModel ();

    // считывание типа записи и проверка на соответствие желаемому типу
    int type = p_mod_main->data (Idx, trrltypeTYPE).toInt();
    if (type != trndtypeEXPERIMENT_META_DATA) return false;

    // считывание текущих значений для выделенной записи
    QVariant v = p_mod_main->data (Idx, trrltypePDATA); // получение данных происходит не через индекс с соответствующим столбцом (почему-то не работает), а через роль
    TDBTableRecordExperimentMetaData rec = v.value <TDBTableRecordExperimentMetaData> ();

    // запись текущих значений в диалог просмотра и его открытие
    DialogOneRecExperimentMetaData dlg (pCommonParentWidget);
    dlg.setWindowTitle ("Описание эксперимента");
    dlg.SetMainTitle ("Просмотр описания эксперимента");
    dlg.SetMainObject (this);
    dlg.SetData (&rec);
    dlg.SetModeView ();
    dlg.exec ();

    return true;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogDataOfExperiment_Prs3 -                     */
/*        просмотр описателя данных эксперимента трёхосного сжатия  */
/*        в виде отдельного диалога.                                */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogDataOfExperiment_Prs3 (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Prs3 rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Prs3 (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0R61");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
/*
    DialogMetaDataPrs3 *p_dlg = new DialogMetaDataPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->setWindowTitle ("Описание эксперимента");
    p_dlg->SetMainTitle   ("Просмотр параметров эксперимента трёхосного сжатия");
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);
*/
    DialogExperimentPrs3 *p_dlg = new DialogExperimentPrs3 (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)

    delete (p_dlg);
    p_dlg = 0;

    return false;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogDataOfExperiment_Cmprs -                    */
/*        просмотр описателя данных эксперимента компрессионного    */
/*        сжатия в виде отдельного диалога.                         */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogDataOfExperiment_Cmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Cmprs rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Cmprs (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0R61");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentCmprs *p_dlg = new DialogExperimentCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)

    delete (p_dlg);
    p_dlg = 0;

    return false;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogDataOfExperiment_Shear -                    */
/*        просмотр описателя данных эксперимента одноплоскостного   */
/*        среза в виде отдельного диалога.                          */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogDataOfExperiment_Shear (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Shear rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Shear (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0R61");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;

    DialogExperimentShear *p_dlg = new DialogExperimentShear (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)

    delete (p_dlg);
    p_dlg = 0;

    return false;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogDataOfExperiment_FrozenCmprs -              */
/*        просмотр описателя данных эксперимента компрессионного    */
/*        сжатия мерзл. грунтов в виде отдельного диалога.          */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogDataOfExperiment_FrozenCmprs (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_FrozenCmprs rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_FrozenCmprs (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0R61");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentFrozenCmprs *p_dlg = new DialogExperimentFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)

    delete (p_dlg);
    p_dlg = 0;

    return false;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogDataOfExperiment_Slump -                    */
/*        просмотр описателя данных эксперимента определения        */
/*        свойств просадочности в виде отдельного диалога.          */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param Obrazec - структура данных образца, к                     */
/*        которому относится эксперимент                            */
/* \param ExperimentMetaData - структура метаданных (описателя дан- */
/*        ных) эксперимента                                         */
/* \return true если импорт произведен, false в противном случае    */
/*------------------------------------------------------------------*/
//bool TDataManager :: ViewWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump &ExperimentMetaData)
bool TDataManager :: ViewWithDialogDataOfExperiment_Slump (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &ExperimentMetaData)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считываем запись описателя эксперимента из базы данных
    TDBTableExperimentMetaData_Universal rec;
    rec.CDATA.OBRAZEC_DATA = Obrazec;
    int db_result = false;
    db_result = DB.GetRecExperimentMetaDataByObrazec_Slump (&rec);
    if (!db_result)
    {
        ShowErr ("Ошибка при считывании записи!\nКод ошибки E0R61");
        return false;
    }
    ExperimentMetaData = rec;

    // вызов диалога просмотра описания эксперимента
    int dlg_result = false;
    DialogExperimentSlump *p_dlg = new DialogExperimentSlump (pCommonParentWidget);
    p_dlg->SetMainObject  (this);
    p_dlg->SetModeView    ();
    p_dlg->SetData (&rec);

    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)

    delete (p_dlg);
    p_dlg = 0;

    return false;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProcess_Prs3_FCE - просмотр расчёта         */
/*        значений Fi, C и E для экспериментов трёхосного сжатию    */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если просмотр произведен, false в противном случае  */
/*------------------------------------------------------------------*/
//bool TDataManager :: ViewWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel, bool UsePrs3Common)
bool TDataManager :: ViewWithDialogProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel)
{
//  return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, true, UsePrs3Common);
    return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, true );
#ifdef __DELETED_FRAGMENT__
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result;
    TDBTableProcess_Prs3 proc_data;
    curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
//      return AddWithDialogProcess_Prs3_FCE (pProbaDataModel, proc_data);
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeView ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    // запись обработки в БД если пользователь так решил
/*
    if (dlg_result == QDialog :: Accepted)
    {
        // если пользователь ввёл данные для нового элемента, то
        // записываем их в базу данных
        // для этого сначала считываем введённые данные
        p_dlg->GetData (proc_data);
        // делаем запись описателя в базу данных
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при добавлении записи!\nКод ошибки E0R71");
            return false;
        }
//      ProcessData = proc_data;
        return true;
    }

    return false;
*/
    return true ;
#endif /*__DELETED_FRAGMENT__*/
}
//bool TDataManager :: ViewWithDialogProcess_Prs3_FC (QAbstractItemModel *pProbaDataModel, bool UsePrs3Common)
bool TDataManager :: ViewWithDialogProcess_Prs3_FC (QAbstractItemModel *pProbaDataModel)
{
//  return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, false, UsePrs3Common);
    return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, true, false);
}
//bool TDataManager :: ViewWithDialogProcess_Prs3_E (QAbstractItemModel *pProbaDataModel, bool UsePrs3Common)
bool TDataManager :: ViewWithDialogProcess_Prs3_E (QAbstractItemModel *pProbaDataModel)
{
//  return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true, UsePrs3Common);
    return ViewWithDialogProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true );
}
//bool TDataManager :: ViewWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E, bool UsePrs3Common)
bool TDataManager :: ViewWithDialogProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;
//  if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    if (0);
/*
    else if (UsePrs3Common)
    {
        TDBTableProcess_Prs3 proc_data_common;
        TDBTableProcess_Prs3 proc_data_fce   ;
        TDBTableProcess_Prs3 proc_data_fc    ;
        TDBTableProcess_Prs3 proc_data_e     ;

        curr_record_result = true;
        if (curr_record_result) curr_record_result = DB.GetProcessByProba_Prs3     (proba, &proc_data_common);
        if (curr_record_result) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data_fce   );
        if (curr_record_result) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data_fc    );
        if (curr_record_result) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data_e     );

    }
*/
    else if (FC && E)  curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     )  curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E)  curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов окна обработки будет относиться только к одному из трёх
    // вариантов: FCE, FC, E. И для каждого из этих вариантов жёстко
    // задаётся список страниц в отчёте (если пользователь захочет
    // сформировать отчёт). Поэтому возможность ручного выбора
    // используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

#ifdef __DELETED_FRAGMENT__
    // !!!ATT!!! Внимание! В текущей временной версии обработка экспериментов
    //           одноплоскостного среза хранится в той же таблице БД, что и
    //           расчёт Fi и C для экспериментов трёхосного сжатия.
    //           Признаком того, что обработка относится именно к срезу,
    //           является число 7777.7, записанное в неиспользуемом поле E
    bool is_shear_experiment = false;
    if (FC && (!E) && (proc_data.E50 == 7777.7)) is_shear_experiment = true;


    // вызов диалога обработки результатов экспериментов
    if (!is_shear_experiment)    // если это штатный эксперимент - трёхосное сжатие
    {
#endif /*__DELETED_FRAGMENT__*/

    int dlg_result;

    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
//  p_dlg->SetCalcFlags_FC_E (FC, E);
    if      (FC && E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FCE);
    else if (FC     ) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC );
    else if (      E) p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_E  );
    else              return false;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    if      (FC && E) p_dlg->ProcessType = "PRS3_FCE";
    else if (FC     ) p_dlg->ProcessType = "PRS3_FC" ;
    else if (      E) p_dlg->ProcessType = "PRS3_E"  ;
    else              return false;
    p_dlg->SetModeView ();

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
//  if (p_dlg->WasReportMade (report_filename))
    bool was_report_made = p_dlg->WasReportMade (report_filename);
    delete (p_dlg);
    p_dlg = 0;
    if (was_report_made)
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
        else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

#ifdef __DELETED_FRAGMENT__
    }
    else // if (is_shear_experiment)
    {

    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetFCE_FC_E (DialogProcessShear::fce_fc_eMODE_FC );
    p_dlg->SetModeView ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
    if (p_dlg->WasReportMade (report_filename))
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    }
#endif /*__DELETED_FRAGMENT__*/

    return true ;
}
//bool TDataManager :: ViewWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel, bool UsePrs3Common)
bool TDataManager :: ViewWithDialogProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;
    curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
//  if (UsePrs3Common) curr_record_result = DB.GetProcessByProba_Prs3     (proba, &proc_data);
//  else               curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
/*
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
*/
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов окна обработки будет относиться только к одному варианту - Cu
    // И для этого варианта жёстко задаётся список страниц в отчёте
    // (если пользователь захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц сбрасывается
    ReportParams_OLD.PagesByUserChoice = false;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
//  p_dlg->SetCalcFlags_FC_E (FC, E);
    p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    p_dlg->ProcessType = "PRS3_CU";
    p_dlg->SetModeView ();

    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
//  if (p_dlg->WasReportMade (report_filename))
    bool was_report_made = p_dlg->WasReportMade (report_filename);
    delete (p_dlg);
    p_dlg = 0;
    if (was_report_made)
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_Prs3_CU  (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    return true ;
}

bool TDataManager :: ViewWithDialogProcess_Prs3 (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
/*
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
    TDBTableProcess_Prs3 proc_data;
    proc_data = all_process.GetProcess_PRS3_FromCombined (ParamShortName);
*/
    TDBTableProcess_Prs3 proc_data;
    curr_record_result = DB.GetProcessByProba_Prs3  (proba, &proc_data);


    // вызов окна обработки относиться к универсальному варианту, а это
    // значит, что пользователm может сам выбрать список страниц в отчёте
    // (если он захочет сформировать отчёт).
    // Поэтому возможность ручного выбора используемых страниц включается
    ReportParams_OLD.PagesByUserChoice = true ;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    if (0);
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_C) || (ParamShortName == PARAM_SHORT_NAME_PRS3_FI))
    {

        DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__
// !!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;

            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
//  else if (/*(ParamShortName == PARAM_SHORT_NAME_PRS3_E) || */(ParamShortName == PARAM_SHORT_NAME_PRS3_E50))
    else if (ParamShortName == PARAM_SHORT_NAME_PRS3_E50)
    {
        DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3E50::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_CU))
    {
        DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3_CU  (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_PRS3_PUASSON))
    {
        DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;

        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_DILATAN))
    {
        DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

//      proc_data.Set_E50 ( -proc_data.Get_Etangent () );
//      proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;

        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_PRS3_EUR))
    {
        DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

//      proc_data.Set_E50 ( -proc_data.Get_Etangent () );
//      proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;

        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = "PRS3";
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    return true ;
}

bool TDataManager :: ViewWithDialogProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
    TDBTableProcess_Prs3 proc_data;
    proc_data = all_process.GetProcess_PRS3_FromCombined (ParamShortName);

    TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);

    // В зависимости от того, какой тип обработки используется,
    // может отличаться возможность настройки отчёта: если сейчас
    // идёт обработка FCE, FC, E или Cu, то в отчёте присутствуют только
    // жёстко заданные страницы, а если идёт универсальная обработка,
    // то пользователь сам выбирает страницы, попадающие в отчёт.
    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) ReportParams_OLD.PagesByUserChoice = true ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) ReportParams_OLD.PagesByUserChoice = false;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) ReportParams_OLD.PagesByUserChoice = false;
    else                                                           ReportParams_OLD.PagesByUserChoice = false;
    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    QString str_proc_type = "PRS3";
    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) str_proc_type = "PRS3"    ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) str_proc_type = "PRS3_FCE";
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) str_proc_type = "PRS3_FC" ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) str_proc_type = "PRS3_E"  ;
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) str_proc_type = "PRS3_CU" ;
    else                                                           str_proc_type = "PRS3"    ;

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    if (0);
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_C) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_FI))
    {
        DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__
// !!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;

            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
//  else if (/*(ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) ||*/ (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50))
    else if (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E50)
    {
        DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3E50::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_CU))
    {
        DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->SetFCE_FC_E (DialogProcessPrs3CU::fce_fc_eMODE_FC );
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)
        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
//      if (p_dlg->WasReportMade (report_filename))
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            db_result = DB.UpdRecProcess_Prs3_CU  (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }
    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_E) || (ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_PUASSON))
    {
        DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

        proc_data.Set_E50 ( -proc_data.Get_Etangent () );
        proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;

        p_dlg->SetData (proc_data);
//      p_dlg->SetFCE_FC_E (DialogProcessPrs3ENU::fce_fc_eMODE_E);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN))
    {
        DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    else if ((ParamShortName == PARAM_SHORT_NAME_COMBINED_PRS3_EUR))
    {
        DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (pCommonParentWidget);
        p_dlg->SetMainObject (this);
        p_dlg->SetProbaDataModel (pProbaDataModel);

        p_dlg->SetData (proc_data);
        // временный способ указать какой тип обработки PRS3 используется,
        // чтобы знать, с какой таблицей в БД иметь дело.
        // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
        p_dlg->ProcessType = str_proc_type;
        p_dlg->SetModeView ();

        // собственно вызов диалога
        dlg_result = p_dlg->exec ();
        Q_UNUSED (dlg_result)

        // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
        QString report_filename;
        bool was_report_made = p_dlg->WasReportMade (report_filename);
        delete (p_dlg);
        p_dlg = 0;
        if (was_report_made)
        {
#ifdef __DELETED_FRAGMENT__

!!!ATT!!! РЕАЛИЗОВАТЬ работу с отчётами в случае COMBINED PRS3

            // если пользователь сформировал отчёт для элемента, то
            // записываем имя отчёта в базу данных
            proc_data.ReportFileName = report_filename;
            bool db_result = false;
            if      (FC && E) db_result = DB.UpdRecProcess_Prs3_FCE (&proc_data);
            else if (FC     ) db_result = DB.UpdRecProcess_Prs3_FC  (&proc_data);
            else if (      E) db_result = DB.UpdRecProcess_Prs3_E   (&proc_data);
            if (!db_result)
            {
                ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
                return false;
            }
            return true;
#endif /*__DELETED_FRAGMENT__*/
        }
    }

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProcess_Cmprs - просмотр расчёта            */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию                                    */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если просмотр произведен,                           */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogProcess_Cmprs (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Cmprs proc_data;
    curr_record_result = DB.GetProcessByProba_Cmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessCmprs *p_dlg = new DialogProcessCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeView ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
//  if (p_dlg->WasReportMade (report_filename))
    bool was_report_made = p_dlg->WasReportMade (report_filename);
    delete (p_dlg);
    p_dlg = 0;
    if (was_report_made)
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_Cmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    Q_UNUSED (pProbaDataModel)

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProcess_Shear - просмотр расчёта            */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        одноплоскостного среза                                    */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если просмотр произведен,                           */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogProcess_Shear (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Shear proc_data;
    curr_record_result = DB.GetProcessByProba_Shear (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessShear *p_dlg = new DialogProcessShear (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeView ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
//  if (p_dlg->WasReportMade (report_filename))
    bool was_report_made = p_dlg->WasReportMade (report_filename);
    delete (p_dlg);
    p_dlg = 0;
    if (was_report_made)
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_Shear (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    Q_UNUSED (pProbaDataModel)

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProcess_FrozenCmprs - просмотр расчёта      */
/*        значений Eoed, Eoed_ref, Ek и m для экспериментов         */
/*        компрессионного сжатию мерзл. грунтов                     */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если просмотр произведен,                           */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel)
{
//  ShowMsg ("Просмотр расчёта Fi, C и E по экспериментам трёхосного сжатия");

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_FrozenCmprs proc_data;
    curr_record_result = DB.GetProcessByProba_FrozenCmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }

    // вызов диалога обработки результатов экспериментов
    int dlg_result;
    DialogProcessFrozenCmprs *p_dlg = new DialogProcessFrozenCmprs (pCommonParentWidget);
    p_dlg->SetMainObject (this);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeView ();
    // собственно вызов диалога
    dlg_result = p_dlg->exec ();
    Q_UNUSED (dlg_result)
    // запись обработки в БД если пользователь не только просмотрел данные, но и создал отчёт
    QString report_filename;
//  if (p_dlg->WasReportMade (report_filename))
    bool was_report_made = p_dlg->WasReportMade (report_filename);
    delete (p_dlg);
    p_dlg = 0;
    if (was_report_made)
    {
        // если пользователь сформировал отчёт для элемента, то
        // записываем имя отчёта в базу данных
        proc_data.ReportFileName = report_filename;
        bool db_result = false;
        db_result = DB.UpdRecProcess_FrozenCmprs (&proc_data);
        if (!db_result)
        {
            ShowErr ("Ошибка при записи данных в БД!\nКод ошибки E0U72");
            return false;
        }
        return true;
    }

    Q_UNUSED (pProbaDataModel)

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogProcess_Slump - просмотр расчёта            */
/*        значений для экспериментов                                */
/*        экспериментов определения свойств просадочности           */
/*        Для показа параметров будет выдан диалог просмотра.       */
/* \param pProbaDataModel - ссылка на модель (TProbaDataModel),     */
/*        которая содержит                                          */
/*        данные по пробе и всем относящимся к ней образцам         */
/* \return true если просмотр произведен,                           */
/*        false в противном случае                                  */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogProcess_Slump (QAbstractItemModel *pProbaDataModel)
{
    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание из модели данных по образцам, относящимся к пробе
    // и считывание данных экспериментов по ним
    QList <spcExpType_SLUMP::TObrazecAndExperimentData> obrazcy;
    obrazcy.clear ();
    int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();
    for (int i=0; i<obrazcy_count; i++)
    {
        // считывание данных, описывающих образец
        spcExpType_SLUMP::TObrazecAndExperimentData obrazec;

        TDBTableRecordObrazec universal_obrazec;
        QModelIndex obrazec_pointer = pProbaDataModel->index (i, 0);
        v = pProbaDataModel->data (obrazec_pointer, pdrltypeGET_OBRAZEC_DATA);
        universal_obrazec = v.value <TDBTableRecordObrazec> ();

        // считывание данных эксперимента, проведённого над данным образцом
        obrazec.ReadObrazecDataFromDBStruct (&universal_obrazec);
        TDBTableExperimentMetaData_Universal meta_data;
        meta_data.CDATA.OBRAZEC_DATA.ID = universal_obrazec.ID;
        bool db_result = false;
        db_result = DBGetRecExperimentMetaDataByObrazec_Slump (&meta_data);
        if (!db_result)
        {
            continue;
        }
        obrazec.ReadExperimentDataFromDBStruct (&meta_data, GetFileArchieveDirPath ());

        obrazcy.append (obrazec);
    }

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Universal proc_data_in_db_format;
    curr_record_result = DB.GetProcessByProba_Slump (proba, &proc_data_in_db_format);
    if (!curr_record_result)
    {
        ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
        return false;
    }
    spcExpType_SLUMP::TProcessData_Slump proc_data;
    proc_data.ReadFromDBStruct (&proc_data_in_db_format);

    // вызов диалога обработки результатов экспериментов
    DialogProcessSlump *p_dlg = new DialogProcessSlump (pCommonParentWidget);
    int dlg_result;
    p_dlg->SetModeView     ();
    p_dlg->SetMonolithData (&proba);
    p_dlg->SetObrazcyList  (&obrazcy);
    p_dlg->SetProcessData  (proc_data);
    dlg_result = p_dlg->exec ();

    Q_UNUSED (dlg_result)
    delete (p_dlg);
    p_dlg = 0;

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogReportOfProcess_Prs3_FCE -                  */
/*        просмотр отчёта о расчёте значений Fi, C и E для          */
/*        экспериментов трёхосного сжатию.                          */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_FCE (QAbstractItemModel *pProbaDataModel)
{
    return ViewWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , true );
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_FC  (QAbstractItemModel *pProbaDataModel)
{
    return ViewWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, true , false);
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_E   (QAbstractItemModel *pProbaDataModel)
{
    return ViewWithDialogReportOfProcess_Prs3_FCE_FC_E (pProbaDataModel, false, true );
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_FCE_FC_E (QAbstractItemModel *pProbaDataModel, bool FC, bool E)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;
    if      (FC && E) curr_record_result = DB.GetProcessByProba_Prs3_FCE (proba, &proc_data);
    else if (FC     ) curr_record_result = DB.GetProcessByProba_Prs3_FC  (proba, &proc_data);
    else if (      E) curr_record_result = DB.GetProcessByProba_Prs3_E   (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_CU (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    curr_record_result = DB.GetProcessByProba_Prs3_CU  (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3 (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    Q_UNUSED (ParamShortName);

    curr_record_result = DB.GetProcessByProba_Prs3  (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}
bool TDataManager :: ViewWithDialogReportOfProcess_Prs3_Combined (QAbstractItemModel *pProbaDataModel, QString ParamShortName)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Prs3 proc_data;

    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
    TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (ParamShortName);

    if (0);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3    ) curr_record_result = DB.GetProcessByProba_Prs3      (proba, &proc_data);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FCE) curr_record_result = DB.GetProcessByProba_Prs3_FCE  (proba, &proc_data);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_FC ) curr_record_result = DB.GetProcessByProba_Prs3_FC   (proba, &proc_data);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_E  ) curr_record_result = DB.GetProcessByProba_Prs3_E    (proba, &proc_data);
    else if (proc_type == TDBAllProcessOfProba ::usedprocPRS3_CU ) curr_record_result = DB.GetProcessByProba_Prs3_CU   (proba, &proc_data);
    else                                                           curr_record_result = DB.GetProcessByProba_Prs3      (proba, &proc_data);

    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;


    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogReportOfProcess_Cmprs -                     */
/*        просмотр отчёта о расчёте значений                        */
/*        Eoed, Eoed_ref, Ek                                        */
/*        для экспериментов компрессионного сжатию.                 */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogReportOfProcess_Cmprs (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Cmprs proc_data;
    curr_record_result = DB.GetProcessByProba_Cmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogReportOfProcess_Shear -                     */
/*        просмотр отчёта о расчёте значений                        */
/*        для экспериментов одноплоскостного среза.                 */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogReportOfProcess_Shear (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_Shear proc_data;
    curr_record_result = DB.GetProcessByProba_Shear (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}
/*------------------------------------------------------------------*/
/* \brief ViewWithDialogReportOfProcess_FrozenCmprs -               */
/*        просмотр отчёта о расчёте значений                        */
/*        Eoed, Eoed_ref, Ek                                        */
/*        для экспериментов компрессионного сжатию мерзл. грунтов.  */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogReportOfProcess_FrozenCmprs (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    TDBTableProcess_FrozenCmprs proc_data;
    curr_record_result = DB.GetProcessByProba_FrozenCmprs (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
}

/*------------------------------------------------------------------*/
/* \brief ViewWithDialogReportOfProcess_Slump -                     */
/*        просмотр отчёта о расчёте значений                        */
/*        для экспериментов определения свойств просадочности       */
/* \param pProbaDataModel                                           */
/* \return                                                          */
/*------------------------------------------------------------------*/
bool TDataManager :: ViewWithDialogReportOfProcess_Slump (QAbstractItemModel *pProbaDataModel)
{
    // проверка того, что соединение с БД установлено
    if (!IsConnectedDB ()) return false;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
//  TDBTableProcess_Slump proc_data;
    TDBTableProcess_Universal proc_data;
    curr_record_result = DB.GetProcessByProba_Slump (proba, &proc_data);
    if (!curr_record_result)
    {
        return false;
    }

    // собственно просмотр отчёта
    QString reports_dir = ReportsDir.absolutePath ();
    if (reports_dir.isEmpty())
    {
        QMessageBox :: warning (GetpCommonParentWidget(), "Ошибка!", "Не удалось считать файл отчёта\nКод ошибки: 2200:0001");
        return false;
    }
    if      (reports_dir.right(1) == "/" ) reports_dir = reports_dir.left(reports_dir.size()-1);
    else if (reports_dir.right(1) == "\\") reports_dir = reports_dir.left(reports_dir.size()-1);

    QFileInfo file_info (proc_data.ReportFileName);
    QString rep_file_name     = file_info.fileName();
    QString rep_file_fullname = reports_dir + "/" + rep_file_name;

    QDesktopServices :: openUrl (QUrl(QString("file:///") + rep_file_fullname, QUrl::TolerantMode));

    return true ;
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
    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    QList <int> id_list;

    if (!DB.GetIDListObjects (id_list)) return false;

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<id_list.count(); i++)
    {
        TDBTableRecordObject rec;
        rec.ID = id_list.at (i);
        DB.GetRecObject (&rec);

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeOBJECT);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // считывание данных из таблицы "skvazhina" для данного объекта
        TreeReadAllSkvazhina (pTreeNode);
    }
#ifdef __DELETED_FRAGMENT__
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
//  if (query_size <= 0) {return false;}
    if (query_size <  0) {return false;}

    // становимся на первую запись
    p_query->first ();

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<query_size; i++)
    {
        TDBTableRecordObject rec;
        rec.ID          = p_query->value(TDataBase::fldidxOBJECT_ID         ).toInt ();
        DB.GetRecObject (&rec);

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
//END:
#endif /*__DELETED_FRAGMENT__*/

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllSkvazhina (TDataBaseTreeNode *pParent)
{
    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    QList <int> id_list;

    // получаем ID Родительского объекта
    int parent_id = pParent->GetID ();

    if (!DB.GetIDListSkvazhiniOfObject (id_list, parent_id)) return false;

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<id_list.count(); i++)
    {
        TDBTableRecordSkvazhina rec;
        rec.ID = id_list.at (i);
        DB.GetRecSkvazhina (&rec);

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeSKVAZHINA);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // считывание данных из таблицы "proba" для данной скважины
        TreeReadAllProba (pTreeNode);
    }


#ifdef __DELETED_FRAGMENT__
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
#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
        // запись считанных данных в структуру данных
        TDBTableRecordSkvazhina rec;
        rec.ID             = p_query->value(TDataBase::fldidxSKVAZHINA_ID         ).toInt    ();
//      rec.OBJECT_ID      = p_query->value(TDataBase::fldidxSKVAZHINA_OBJECT_ID  ).toInt    ();
        rec.NAME           = p_query->value(TDataBase::fldidxSKVAZHINA_NAME       ).toString ();
        rec.DESCRIPTION    = p_query->value(TDataBase::fldidxSKVAZHINA_DESCRIPTION).toString ();
        rec.OBJECT_DATA.ID = p_query->value(TDataBase::fldidxSKVAZHINA_OBJECT_ID  ).toInt    ();
#endif /*__DELETED_FRAGMENT__*/
#ifdef __DELETED_FRAGMENT__
        TDBTableRecordSkvazhina rec;
        rec.ID             = p_query->value(TDataBase::fldidxSKVAZHINA_ID         ).toInt    ();
        DB.GetRecSkvazhina (&rec);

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
//END:
#endif /*__DELETED_FRAGMENT__*/

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllProba     (TDataBaseTreeNode *pParent)
{
    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    QList <int> id_list;

    // получаем ID Родительского объекта
    int parent_id = pParent->GetID ();

    if (!DB.GetIDListProbaOfSkvazhina (id_list, parent_id)) return false;

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<id_list.count(); i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordProba rec;
        rec.ID = id_list.at (i);
        DB.GetRecProba (&rec);

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypePROBA);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // !!!ATT!!! в настоящий момент показ образцов и данных экспериментов
        //           древовидном представлении может быть включен или отключен

        // считывание данных из таблицы образцов для данной пробы
        if (ShowInTree_Obrazec)
        {
            TreeReadAllObrazec (pTreeNode);
        }
    }

#ifdef __DELETED_FRAGMENT__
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

#ifdef __DELETED_FRAGMENT__
        // Общие данные
        rec.ID            = p_query->value(TDataBase::fldidxPROBA_ID            ).toInt ();
//      rec.VEDOMOST_ID   = p_query->value(TDataBase::fldidxPROBA_VEDOMOST_ID   ).toInt ();
//      rec.VEDOMOST_NAME = p_query->value(TDataBase::fldidxPROBA_VEDOMOSTI_NAME).toString ();
//      rec.SKVAZHINA_ID  = p_query->value(TDataBase::fldidxPROBA_SKVAZHINA_ID  ).toInt ();
//      rec.SKVAZHINA_NAME= p_query->value(TDataBase::fldidxPROBA_SKVAZHINI_NAME).toString ();
        rec.PROBA_NAME    = p_query->value(TDataBase::fldidxPROBA_PROBA_NAME    ).toString ();
//      rec.GRUNT_NAME    = p_query->value(TDataBase::fldidxPROBA_GRUNT_NAME    ).toString ();
        rec.GRUNT_TYPE    = p_query->value(TDataBase::fldidxPROBA_GRUNT_TYPE    ).toInt ();
        rec.GRUNT_NAME    = TGrunts::Name (rec.GRUNT_TYPE);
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

        // Результаты обработки
        rec.PRS3_FCE_C  = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_C ).toDouble ();
        rec.PRS3_FCE_FI = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_FI).toDouble ();
        rec.PRS3_FCE_E  = p_query->value(TDataBase::fldidxPROBA_PRS3_FCE_E ).toDouble ();
        rec.PRS3_FC_C   = p_query->value(TDataBase::fldidxPROBA_PRS3_FC_C  ).toDouble ();
        rec.PRS3_FC_FI  = p_query->value(TDataBase::fldidxPROBA_PRS3_FC_FI ).toDouble ();
        rec.PRS3_FC_E   = p_query->value(TDataBase::fldidxPROBA_PRS3_FC_E  ).toDouble ();
        rec.PRS3_E_C    = p_query->value(TDataBase::fldidxPROBA_PRS3_E_C   ).toDouble ();
        rec.PRS3_E_FI   = p_query->value(TDataBase::fldidxPROBA_PRS3_E_FI  ).toDouble ();
        rec.PRS3_E_E    = p_query->value(TDataBase::fldidxPROBA_PRS3_E_E   ).toDouble ();

        rec.SKVAZHINA_DATA.ID  = p_query->value(TDataBase::fldidxPROBA_SKVAZHINA_ID  ).toInt ();
#endif /*__DELETED_FRAGMENT__*/

        rec.ID = p_query->value(TDataBase::fldidxPROBA_ID).toInt ();
        DB.GetRecProba (&rec);

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypePROBA);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);

        // !!!ATT!!! в настоящий момент показ образцов и данных экспериментов
        //           древовидном представлении может быть включен или отключен

        // считывание данных из таблицы образцов для данной пробы
        if (ShowInTree_Obrazec)
        {
            TreeReadAllObrazec (pTreeNode);
        }
#ifdef __DELETED_FRAGMENT__
        // считывание данных из таблицы описателей экспериментов для данной пробы
        if (ShowInTree_ExperimentMetaData)
        {
            TreeReadAllExperimentMetaData (pTreeNode);
        }
#endif /*__DELETED_FRAGMENT__*/

        // переходим на следующую запись
        p_query->next ();
    }
//END:
#endif /*__DELETED_FRAGMENT__*/
    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: TreeReadAllObrazec   (TDataBaseTreeNode *pParent)
{
#ifdef __DELETED_FRAGMENT__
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
//      rec.SIGMA3          = p_query->value(TDataBase::fldidxOBRAZCY_SIGMA3         ).toDouble   ();
        rec.EXPERIMENT_TYPE = p_query->value(TDataBase::fldidxOBRAZCY_EXPERIMENT_TYPE).toInt      ();
        rec.DATE            = p_query->value(TDataBase::fldidxOBRAZCY_DATE           ).toDateTime ();

        // Гранулометрический состав
        rec.GRAN_P10      = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_P10     ).toDouble ();
        rec.GRAN_10_5     = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_10_5    ).toDouble ();
        rec.GRAN_5_2      = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_5_2     ).toDouble ();
        rec.GRAN_2_1      = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_2_1     ).toDouble ();
        rec.GRAN_1_05     = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_1_05    ).toDouble ();
        rec.GRAN_05_025   = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_05_025  ).toDouble ();
        rec.GRAN_025_01   = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_025_01  ).toDouble ();
        rec.GRAN_01_005   = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_01_005  ).toDouble ();
        rec.GRAN_005_001  = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_005_001 ).toDouble ();
        rec.GRAN_001_0005 = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_001_0005).toDouble ();
        rec.GRAN_m0005    = p_query->value(TDataBase::fldidxOBRAZCY_GRAN_M0005   ).toDouble ();

        // Плотность (г/см3)
        rec.RO_S = p_query->value(TDataBase::fldidxOBRAZCY_RO_S).toDouble ();
        rec.RO   = p_query->value(TDataBase::fldidxOBRAZCY_RO  ).toDouble ();
        rec.RO_D = p_query->value(TDataBase::fldidxOBRAZCY_RO_D).toDouble ();

        // Прочие физ. параметры
        rec.PORIST_N = p_query->value(TDataBase::fldidxOBRAZCY_PORIST_N).toDouble ();
        rec.PORIST_E = p_query->value(TDataBase::fldidxOBRAZCY_PORIST_E).toDouble ();
        rec.WLAZHN_W = p_query->value(TDataBase::fldidxOBRAZCY_WLAZHN_W).toDouble ();
        rec.WLAZHN_G = p_query->value(TDataBase::fldidxOBRAZCY_WLAZHN_G).toDouble ();

        // Пластичность/Текучесть
        rec.PLAST_GR_TEK = p_query->value(TDataBase::fldidxOBRAZCY_PLAST_GR_TEK).toDouble ();
        rec.PLAST_GR_RAS = p_query->value(TDataBase::fldidxOBRAZCY_PLAST_GR_RAS).toDouble ();
        rec.PLAST_IP     = p_query->value(TDataBase::fldidxOBRAZCY_PLAST_IP    ).toDouble ();
        rec.PLAST_IL     = p_query->value(TDataBase::fldidxOBRAZCY_PLAST_IL    ).toDouble ();

        // доп. геологические параметры
        rec.ORG_CONT     = p_query->value(TDataBase::fldidxOBRAZCY_ORG_CONT    ).toDouble ();
        rec.STRAT_IDX    = p_query->value(TDataBase::fldidxOBRAZCY_STRAT_IDX   ).toDouble ();
        rec.IGE_NO       = p_query->value(TDataBase::fldidxOBRAZCY_IGE_NO      ).toDouble ();
        rec.GRWATER_DEEP = p_query->value(TDataBase::fldidxOBRAZCY_GRWATER_DEEP).toDouble ();
        rec.BUILD_PRESS  = p_query->value(TDataBase::fldidxOBRAZCY_BUILD_PRESS ).toDouble ();
        rec.COTL_DEEP    = p_query->value(TDataBase::fldidxOBRAZCY_COTL_DEEP   ).toDouble ();
/*
        // Результаты обработки
        rec.PRS3_FCE_C  = p_query->value(TDataBase::fldidxOBRAZCY_PRS3_FCE_C ).toDouble ();
        rec.PRS3_FCE_FI = p_query->value(TDataBase::fldidxOBRAZCY_PRS3_FCE_FI).toDouble ();
        rec.PRS3_FCE_E  = p_query->value(TDataBase::fldidxOBRAZCY_PRS3_FCE_E ).toDouble ();
*/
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
#endif /*__DELETED_FRAGMENT__*/

    // проверка того, что Родительский элемент создан
    if (pParent == NULL) return false;

    QList <int> id_list;

    // получаем ID Родительского объекта
    int parent_id = pParent->GetID ();

    if (!DB.GetIDListObrazcyOfProba (id_list, parent_id)) return false;

    // цикл считывания записей и занесения их в модель
    for (int i=0; i<id_list.count(); i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordObrazec rec;
        rec.ID = id_list.at (i);
        DB.GetRecObrazec (&rec);

        QVariant value;
        value.setValue (rec);

        // создаём новый элемент в древовидной модели и заносим в него считанные данные
        TDataBaseTreeNode *pTreeNode = new TDataBaseTreeNode (rec.ID, trndtypeOBRAZEC);
        pParent->AddChild (pTreeNode);
        pTreeNode->SetData (value);
    }
//END:
    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/



/*==================================================================*/
/*    методы для открытия/закрытия модели данных "пробы объекта"    */
/*==================================================================*/

/*------------------------------------------------------------------*/
QAbstractItemModel * TDataManager :: MakeProbaOfObjectModel ()
{
    if (!DB.IsConnected ()) return 0;

    TProbaOfObjectModel * p_model = 0;
    p_model = new TProbaOfObjectModel;

    return p_model;
}
/*------------------------------------------------------------------*/
bool  TDataManager :: ProbaOfObjectModelSetObjectID (QAbstractItemModel *pModel, int ObjectID)
{
    // получаем список ID всех проб, относящихся к данному объекту
    QList <int> id_list;
    if (!DB.GetIDListProbaOfObject (id_list, ObjectID)) return false;

    QVector <TDBTableRecordProba> proba_of_object;
    proba_of_object.clear ();
    QVector <TDBAllProcessOfProba> process_of_proba;
    process_of_proba.clear ();

    // цикл считывания записей
    for (int i=0; i<id_list.count(); i++)
    {
        // считывание данных для проб по списку проб данного объекта

        // запись считанных данных в структуру данных
        TDBTableRecordProba rec;
        rec.ID = id_list.at (i);
        DB.GetRecProba (&rec);

        QVariant value;
        value.setValue (rec);

        // добавляем считанную запись к списку данных
        proba_of_object.append (rec);

        // считывание данных обработок по пробе

        TDBAllProcessOfProba rec_process;
        DB.GetAllProcessOfProba (rec, rec_process);
        process_of_proba.append (rec_process);
    }
    // заносим данные в модель
    TProbaOfObjectModel *p_model = static_cast <TProbaOfObjectModel *> (pModel);
    p_model->SetData (proba_of_object, process_of_proba);

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: ProbaOfObjectModelSaveData (QAbstractItemModel *pModel)
{
    if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    TProbaOfObjectModel *p_model = static_cast <TProbaOfObjectModel *> (pModel);
    if (!p_model) return false;

    QVector <TDBTableRecordProba> proba;
    QVector <TDBAllProcessOfProba> process_of_proba;

    // считывание из модели данных по пробам
    p_model->GetData (proba, process_of_proba);

    // цикл записи данных проб из модели в базу данных
    for (int i=0; i<proba.count(); i++)
    {
        if (!DB.UpdRecProba (&(proba[i]))) return false;
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    return true;
}
/*------------------------------------------------------------------*/
bool                 TDataManager :: ProbaOfObjectModelClear       (QAbstractItemModel *pModel)
{
//  if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    // пустой список проб
    QVector <TDBTableRecordProba> proba_of_object;
    proba_of_object.clear ();

    // пустой список обработок
    QVector <TDBAllProcessOfProba> process_of_proba;
    process_of_proba.clear ();

    // заносим данные по пробе и её образцам в модель
    TProbaOfObjectModel *p_model = static_cast <TProbaOfObjectModel *> (pModel);
    p_model->SetData (proba_of_object, process_of_proba);

    return true;
}
/*------------------------------------------------------------------*/


/*==================================================================*/
/*    методы для открытия/закрытия модели данных "пробы скважины"   */
/*==================================================================*/

/*------------------------------------------------------------------*/
QAbstractItemModel * TDataManager :: MakeProbaOfSkvazhinaModel ()
{
    if (!DB.IsConnected ()) return 0;

    TProbaOfSkvazhinaModel * p_model = 0;
    p_model = new TProbaOfSkvazhinaModel;

    return p_model;
}
/*------------------------------------------------------------------*/
bool TDataManager :: ProbaOfSkvazhinaModelSetSkvazhinaID (QAbstractItemModel *pModel, int SkvazhinaID)
{
    // получаем список ID всех проб, относящихся к данной скважине
    QList <int> id_list;
    if (!DB.GetIDListProbaOfSkvazhina (id_list, SkvazhinaID)) return false;

    QVector <TDBTableRecordProba> proba_of_skvazhina;
    proba_of_skvazhina.clear ();
    QVector <TDBAllProcessOfProba> process_of_proba;
    process_of_proba.clear ();

    // цикл считывания записей
    for (int i=0; i<id_list.count(); i++)
    {
        // считывание данных для проб по списку проб данного объекта

        // запись считанных данных в структуру данных
        TDBTableRecordProba rec;
        rec.ID = id_list.at (i);
        DB.GetRecProba (&rec);

        QVariant value;
        value.setValue (rec);

        // добавляем считанную запись к списку данных
        proba_of_skvazhina.append (rec);

        // считывание данных обработок по пробе

        TDBAllProcessOfProba rec_process;
        DB.GetAllProcessOfProba (rec, rec_process);
        process_of_proba.append (rec_process);
    }
    // заносим данные по пробе и её образцам в модель
    TProbaOfSkvazhinaModel *p_model = static_cast <TProbaOfSkvazhinaModel *> (pModel);
    p_model->SetData (proba_of_skvazhina, process_of_proba);

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: ProbaOfSkvazhinaModelSaveData (QAbstractItemModel *pModel)
{
    if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    TProbaOfSkvazhinaModel *p_model = static_cast <TProbaOfSkvazhinaModel *> (pModel);
    if (!p_model) return false;

    QVector <TDBTableRecordProba> proba;
    QVector <TDBAllProcessOfProba> process_of_proba;

    // считывание из модели данных по пробам
    p_model->GetData (proba, process_of_proba);

    // цикл записи данных проб из модели в базу данных
    for (int i=0; i<proba.count(); i++)
    {
        if (!DB.UpdRecProba (&(proba[i]))) return false;
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    return true;
}
/*------------------------------------------------------------------*/
bool                 TDataManager :: ProbaOfSkvazhinaModelClear (QAbstractItemModel *pModel)
{
//  if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    // пустой список проб
    QVector <TDBTableRecordProba> proba_of_skvazhina;
    proba_of_skvazhina.clear ();

    // пустой список обработок
    QVector <TDBAllProcessOfProba> process_of_proba;
    process_of_proba.clear ();

    // заносим данные по пробе и её образцам в модель
    TProbaOfSkvazhinaModel *p_model = static_cast <TProbaOfSkvazhinaModel *> (pModel);
    p_model->SetData (proba_of_skvazhina, process_of_proba);

    return true;
}
/*------------------------------------------------------------------*/

/*==================================================================*/
/* методы работы с отдельн. моделью данных "данные пробы (монолита)"*/
/*==================================================================*/

/*------------------------------------------------------------------*/
QAbstractItemModel * TDataManager :: MakeProbaDataModel ()
{
    if (!DB.IsConnected ()) return 0;

    TProbaDataModel * p_model = 0;
    p_model = new TProbaDataModel;

    return p_model;
}
/*------------------------------------------------------------------*/
bool TDataManager :: ProbaDataModelSetProbaID (QAbstractItemModel *pModel, int ProbaID)
{
    if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    // считывание данных по пробе
    TDBTableRecordObject    object;
    TDBTableRecordSkvazhina skvazhina;
    TDBTableRecordProba     proba;
    proba.ID = ProbaID;
    DB.GetRecProba (&proba);
    skvazhina.ID = proba.SKVAZHINA_DATA.ID;
    DB.GetRecSkvazhina (&skvazhina);
    object.ID = skvazhina.OBJECT_DATA.ID;
    DB.GetRecObject (&object);
    skvazhina.OBJECT_DATA    = object   ;
    proba    .SKVAZHINA_DATA = skvazhina;

    // получаем список ID всех образцов, относящихся к данной пробе
    QList <int> id_list;
    if (!DB.GetIDListObrazcyOfProba (id_list, ProbaID)) return false;

    // считывание данных для образцов по списку образцов данной пробы
    QVector <TDBTableRecordObrazec> obrazcy;
    obrazcy.clear ();
    // цикл считывания записей
    for (int i=0; i<id_list.count(); i++)
    {
        // запись считанных данных в структуру данных
        TDBTableRecordObrazec rec;

        rec.ID = id_list.at (i);
        DB.GetRecObrazec (&rec);

        rec.PROBA_DATA = proba;

        // добавляем считанную запись к списку данных образцов
        obrazcy.append (rec);

    }

    // считывание данных обработок по пробе
    TDBAllProcessOfProba process_of_proba;
    DB.GetAllProcessOfProba (proba, process_of_proba);

    // заносим данные по пробе и её образцам в модель
    TProbaDataModel *p_model = static_cast <TProbaDataModel *> (pModel);
    p_model->SetData (proba, obrazcy, process_of_proba);

    p_model->setData (QModelIndex(), "", pdrltypeWARNED_FLAG_RESET);

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: ProbaDataModelSaveData (QAbstractItemModel *pModel)
{
    if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    TProbaDataModel *p_model = static_cast <TProbaDataModel *> (pModel);
    if (!p_model) return false;

    TDBTableRecordProba proba;
    QVector <TDBTableRecordObrazec> obrazcy;

    TDBAllProcessOfProba process_of_proba;

    // считывание из модели данных по пробе и относящимся к ней образцам
    p_model->GetData (proba, obrazcy, process_of_proba);

    // запись данных пробы из модели в базу данных
    if (!DB.UpdRecProba (&proba)) return false;

    // цикл записи данных образцов из модели в базу данных
    for (int i=0; i<obrazcy.count(); i++)
    {
        if (!DB.UpdRecObrazec (&(obrazcy[i]))) return false;
    }

#ifdef __DELETED_FRAGMENT__
#endif /*__DELETED_FRAGMENT__*/

    p_model->setData (QModelIndex(), "", pdrltypeWARNED_FLAG_RESET);

    return true;
}
/*------------------------------------------------------------------*/
/*
void TDataManager :: ProbaDataModelRefresh    (QAbstractItemModel *pModel)
{
    TProbaDataModel *p_model = static_cast <TProbaDataModel *> (pModel);
    p_model->EmitSignal_AllChanged ();
}
*/
/*------------------------------------------------------------------*/
bool                TDataManager :: ProbaDataModelClear (QAbstractItemModel *pModel)
{
//  if (!DB.IsConnected ()) return false;
    if (pModel == 0)        return false;

    // считывание данных по пробе
    TDBTableRecordObject    object;
    TDBTableRecordSkvazhina skvazhina;
    TDBTableRecordProba     proba;
/*
    proba.ID = ProbaID;
    DB.GetRecProba (&proba);
    skvazhina.ID = proba.SKVAZHINA_DATA.ID;
    DB.GetRecSkvazhina (&skvazhina);
    object.ID = skvazhina.OBJECT_DATA.ID;
    DB.GetRecObject (&object);
    skvazhina.OBJECT_DATA    = object   ;
    proba    .SKVAZHINA_DATA = skvazhina;
*/
    // считывание данных из таблицы "exp_obrazcy" для данной пробы
    QVector <TDBTableRecordObrazec> obrazcy;
    obrazcy.clear ();

    TDBAllProcessOfProba process_of_proba;
    process_of_proba.Clear ();

    // заносим данные по пробе и её образцам в модель
    TProbaDataModel *p_model = static_cast <TProbaDataModel *> (pModel);
    p_model->SetData (proba, obrazcy, process_of_proba);

    return true;
}
/*------------------------------------------------------------------*/

/*==================================================================*/
/* методы формирования новых записей для добавления в базу данных и */
/*                       древовидную модель                         */
/*==================================================================*/

bool TDataManager :: NewVoidRecordObject (TBaseRecordObject &Data)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordObject: begin";

    bool result = false;

    // для формирования данных класса TBaseRecordObject используется функция
    // NewVoidRecordObject, работающая с дочерним классом TDBTableRecordObject,
    // поэтому здесь используется приведение типов
    TDBTableRecordObject object ;

    result = NewVoidRecordObject (object);
    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : NewVoidRecordObject: result = " << (result ? "true " : "false");

    if (result) Data = *((TBaseRecordObject*)(&object));

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordObject: end  ";

    return result;
}
bool TDataManager :: NewVoidRecordBorehole (QModelIndex ParentNodeIndex, TBaseRecordBorehole &Data)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordBorehole: begin";

    bool result = false;

    // для формирования данных класса TBaseRecordBorehole используется функция
    // NewVoidRecordSkvazhina, работающая с дочерним классом TDBTableRecordSkvazhina,
    // поэтому здесь используется приведение типов
    TDBTableRecordSkvazhina skvazhina;

    result = NewVoidRecordSkvazhina (ParentNodeIndex, skvazhina);
    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : NewVoidRecordBorehole: result = " << (result ? "true " : "false");

    if (result) Data = *((TBaseRecordBorehole*)(&skvazhina));

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordBorehole: end  ";

    return result;
}
bool TDataManager :: NewVoidRecordMonolith (QModelIndex ParentNodeIndex, TBaseRecordMonolith &Data)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordMonolith: begin";

    bool result = false;

    // для формирования данных класса TBaseRecordMonolith используется функция
    // NewVoidRecordProba, работающая с дочерним классом TDBTableRecordProba,
    // поэтому здесь используется приведение типов
    TDBTableRecordProba proba;

    result = NewVoidRecordProba (ParentNodeIndex, proba);
    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : NewVoidRecordMonolith: result = " << (result ? "true " : "false");

    if (result) Data = *((TBaseRecordMonolith*)(&proba));

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordMonolith: end  ";

    return result;
}
bool TDataManager :: NewVoidRecordSpecimen (QModelIndex ParentNodeIndex, TBaseRecordSpecimen &Data)
{
    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordSpecimen: begin";

    bool result = false;

    // для формирования данных класса TBaseRecordSpecimen используется функция
    // NewVoidRecordObrazec, работающая с дочерним классом TDBTableRecordObrazec,
    // поэтому здесь используется приведение типов
    TDBTableRecordObrazec obrazec;

    result = NewVoidRecordObrazec (ParentNodeIndex, obrazec);
    if (DebugCfg::LevelReaches (2)) qDebug () << " -- DataManager -- : NewVoidRecordSpecimen: result = " << (result ? "true " : "false");

    if (result) Data = *((TBaseRecordSpecimen*)(&obrazec));

    if (DebugCfg::LevelReaches (1)) qDebug () << " -- DataManager -- : NewVoidRecordSpecimen: end  ";

    return result;
}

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
    Data.PROBA_NAME = "Новая проба"; ///< Лаб. № пробы
//  Data.SHURF_NAME = ""           ; ///< № скв. (шурфа) !!!ATT!!! должно быть то же, что и SKVAZHINA_NAME
    Data.DEEP       = 0.0; ///< Глубина отбора образца, м
//  Data.GRUNT_NAME = "неопределён"; ///< Наименование грунта
    Data.GRUNT_TYPE = -1           ; ///< Номер типа грунта
//  Data.GRUNT_NAME = TGrunts::Name (Data.GRUNT_TYPE); ///< Наименование грунта
    Data.GRUNT_NAME = Soil::nameByTypeID (Data.GRUNT_TYPE); ///< Наименование грунта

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

    Data.SKALN_SIGMA_SZH  = 0.0; ///< предел прочности скального грунта, сжатие
    Data.SKALN_SIGMA_RAST = 0.0; ///< предел прочности скального грунта, растяжение

    Data.NATURAL_PRESSURE = 0.0; ///< Давление от собственного веса грунта (бытовое давление) (кПа)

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
//  Data.SIGMA3          = 0.0        ; ///< sigma 3
/* удалено 11.12.2019 г.
    Data.EXPERIMENT_TYPE = 0          ; ///< тип эксперимента (код типа)
*/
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

/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordExperimentMetaData_Prs3   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Prs3 &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_Prs3 ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    // заполнение данных, специфичных для экспериментов трёхосного сжатия
//  Data.NN_KN_KD = 0;
    Data.NN_KN_KD.Clear ();
    Data.SIGMA3 = 0.0;

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordExperimentMetaData_Cmprs   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Cmprs &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_Cmprs ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    // заполнение данных, специфичных для экспериментов компрессионного сжатия
    Data.DREN_TYPE  = 0;
    Data.PRESS_TYPE = 0;
    Data.BETA = 0.0;

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordExperimentMetaData_Shear   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Shear &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_Shear ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    // заполнение данных, специфичных для экспериментов одноплоскостного среза
//  Data.NN_KD = 0;
    Data.NN_KD.Clear ();
    Data.SIGMA = 0.0;

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordExperimentMetaData_FrozenCmprs   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_FrozenCmprs &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_FrozenCmprs ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    // заполнение данных, специфичных для экспериментов компрессионного сжатия мерзлых грунтов
    /// @todo Эти вещи нужно инкапсулировать внутри класса TDBTableExperimentMetaData_FrozenCmprs
    ///       Аналогично сделать и для других типов экспериментов
//  Data.DREN_TYPE  = 0;
//  Data.PRESS_TYPE = 0;
    Data.BETA = 0.8;    // В соответствии с ГОСТ 12248.10 (на 2021 г.) Beta, используемое при расчёте Ek всегда равно 0.8
    Data.IS_THAWING = false;
    Data.Temperature = "";


    return true;
}

/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
bool TDataManager :: NewVoidRecordExperimentMetaData_Slump   (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Slump &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_Slump ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    // заполнение данных, специфичных для экспериментов компрессионного сжатия мерзлых грунтов
    /// @todo Эти вещи нужно инкапсулировать внутри класса TDBTableExperimentMetaData_Slump
    ///       Аналогично сделать и для других типов экспериментов
//  Data.DREN_TYPE  = 0;
//  Data.PRESS_TYPE = 0;
    Data.BETA = 0.8;    // В соответствии с ГОСТ 12248.10 (на 2021 г.) Beta, используемое при расчёте Ek всегда равно 0.8
    Data.IS_THAWING = false;
    Data.Temperature = "";

    return true;
}
#endif /*__DELETED_FRAGMENT__*/


/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordExperimentMetaData_Universal (TDBTableRecordObrazec &Obrazec, TDBTableExperimentMetaData_Universal &Data)
{
    if (!DB.IsConnected ()) return false;

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewExperimentMetaData_Universal ();
    if (new_rec_idx <= 0) return false;

    /// @todo Возможно, лучше сначала вызвать полное очищение Data, а потом
    ///       заполнить отдельные поля. Может быть, все эти вещи нужно инкапсулировать
    ///       внутри класса TDBTableExperimentMetaData_Universal.
    ///       Аналогично сделать и для других типов экспериментов

    // заполняем данные, относящиеся к новой записи
    Data.CDATA.ID        = new_rec_idx; ///< ID - внутренний уникальный идентификатор образца
    Data.CDATA.DATE      = QDateTime::currentDateTime (); ///< дата проведения эксперимента
    Data.CDATA.DESCRIPTION     = ""         ; ///< пояснение
    Data.CDATA.GRUNT_STATE     = ""         ; ///< состояние грунта
    Data.CDATA.EQUIPMENT       = ""         ; ///< оборудование, на котором проводился эксперимент

    Data.CDATA.DATASOURCE_TYPE       = TDBTableExperimentMetaData_Common::dstStub;
    Data.CDATA.DATASOURCE_SETTINGS01 = "";
    Data.CDATA.DATASOURCE_SETTINGS02 = "";
    Data.CDATA.DATASOURCE_SETTINGS03 = "";
    Data.CDATA.DATASOURCE_SETTINGS04 = "";
    Data.CDATA.DATASOURCE_SETTINGS05 = "";

    // записываем данные Родительского элемента в новую запись
    Data.CDATA.OBRAZEC_DATA = Obrazec; ///< Данные образца, к которому относятся данные эксперимента

    Data.PropertiesDouble.Clear ();
    Data.PropertiesString.Clear ();
    Data.PropertiesInt   .Clear ();
    Data.PropertiesBool  .Clear ();

    return true;
}


/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_Prs3_FCE (/*TDBTableRecordProba &Proba,*/ TDBTableProcess_Prs3 &Process, bool FC, bool E)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Prs3_FCE (FC, E);
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

#ifdef __DELETED_FRAGMENT__
/*
    Process.Fi  = -1.0;
    Process.C   = -1.0;
    Process.E50 = -1.0;

    Process.Calculated_Fi  = false;
    Process.Calculated_C   = false;
    Process.Calculated_E50 = false;
*/
    TVoidValueWork :: SetNoValue (Process.Fi );
    TVoidValueWork :: SetNoValue (Process.C  );
    TVoidValueWork :: SetNoValue (Process.Old_E50);

    Process.USED_EXP_ID_FC01 = -1;
    Process.USED_EXP_ID_FC02 = -1;
    Process.USED_EXP_ID_FC03 = -1;
    Process.USED_EXP_ID_FC04 = -1;
    Process.USED_EXP_ID_FC05 = -1;
    Process.USED_EXP_ID_FC06 = -1;
    Process.USED_EXP_ID_FC07 = -1;
    Process.USED_EXP_ID_FC08 = -1;
    Process.USED_EXP_ID_FC09 = -1;
    Process.USED_EXP_ID_FC10 = -1;

    Process.USED_EXP_ID_OLD_E_E50 = -1;
#endif /*__DELETED_FRAGMENT__*/

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/
    return true;
}

/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_Prs3_FCE_CU (/*TDBTableRecordProba &Proba,*/ TDBTableProcess_Prs3 &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Prs3_CU ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

#ifdef __DELETED_FRAGMENT__
/*
    Process.Fi  = -1.0;
    Process.C   = -1.0;
    Process.E50 = -1.0;

    Process.Calculated_Fi  = false;
    Process.Calculated_C   = false;
    Process.Calculated_E50 = false;
*/
    TVoidValueWork :: SetNoValue (Process.Fi );
    TVoidValueWork :: SetNoValue (Process.C  );
    TVoidValueWork :: SetNoValue (Process.Old_E50);
    TVoidValueWork :: SetNoValue (Process.Cu );

    Process.USED_EXP_ID_FC01 = -1;
    Process.USED_EXP_ID_FC02 = -1;
    Process.USED_EXP_ID_FC03 = -1;
    Process.USED_EXP_ID_FC04 = -1;
    Process.USED_EXP_ID_FC05 = -1;
    Process.USED_EXP_ID_FC06 = -1;
    Process.USED_EXP_ID_FC07 = -1;
    Process.USED_EXP_ID_FC08 = -1;
    Process.USED_EXP_ID_FC09 = -1;
    Process.USED_EXP_ID_FC10 = -1;

    Process.USED_EXP_ID_OLD_E_E50 = -1;

    Process.USED_EXP_ID_CU = -1;
#endif /*__DELETED_FRAGMENT__*/

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/
    return true;
}

/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_Prs3 (/*TDBTableRecordProba &Proba,*/ TDBTableProcess_Prs3 &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Prs3 ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных


    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта

    return true;
}

/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_Cmprs (TDBTableProcess_Cmprs &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Cmprs ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/

    // задание значений тем параметрам, для которых в програмее сть настройки по умолчанию

    QSettings settings(QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));

    if (settings.contains (PROGRAMM_OPTION_PROCESS_CMPRS_APPROX_TYPE))
    {
        // Метод проведения сглаживающей кривой между точками данных эксперимента.
        // Сглаживание используется при расчёте EoedK для определения касательной
        // в точке SigmaZG, а также просто для отрисовки графика
        QString param_value = settings.value(PROGRAMM_OPTION_PROCESS_CMPRS_APPROX_TYPE).toString();
        Process.ExtraPropertiesString.Add (TDBTableProcess_Cmprs :: EXTRA_PROPERTY_ApproxType, param_value);
    }

    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_Shear (TDBTableProcess_Shear &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Shear ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/
    return true;
}
/*------------------------------------------------------------------*/
bool TDataManager :: NewVoidRecordProcess_FrozenCmprs (TDBTableProcess_FrozenCmprs &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_FrozenCmprs ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/
    return true;
}
/*------------------------------------------------------------------*/
//bool TDataManager :: NewVoidRecordProcess_Slump (TDBTableProcess_Slump &Process)
bool TDataManager :: NewVoidRecordProcess_Slump (TDBTableProcess_Universal &Process)
{
    if (!DB.IsConnected ()) return false;

    // Первоначально очищаем структуру данных
    Process.ClearFull ();

    // получаем индекс для новой записи
    int new_rec_idx = DB.GetIdxForNewProcess_Slump ();
    if (new_rec_idx <= 0) return false;

    // заполняем данные, относящиеся к новой записи
    Process.ID           = new_rec_idx; ///< ID - внутренний уникальный идентификатор обработки данных

    Process.DATE            = QDateTime::currentDateTime (); ///< дата проведения расчёта
/*
    // считываем данные Родительского элемента
    QVariant parent_data = pTreeModel->data (ParentNodeIndex, trrltypePDATA);
    if (parent_data == QVariant()) return false;
    TDBTableRecordProba proba_data = parent_data.value <TDBTableRecordProba> ();

    // записываем данные Родительского элемента в новую запись
    Process.PROBA_DATA = proba_data; ///< Данные пробы, к которой относится (из которой вырезан) этот образец
*/
    return true;
}
/*------------------------------------------------------------------*/

/*==================================================================*/
/*        методы для работы с Widget-ами управления данными         */
/*==================================================================*/

/*------------------------------------------------------------------*/
QWidget * TDataManager :: MakeWidgetTreeView    (QWidget *pParent)
{
    WidgetTreeView    *p_widget_tree_view = new WidgetTreeView (pParent);
    p_widget_tree_view->SetMainObject (this);

    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrentChanged ()), &Signals, SIGNAL (SignalItemSelected ()));

    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToObject    (const TDBTableRecordObject    &)), &Signals, SIGNAL (SignalItemSelectedObject    (const TDBTableRecordObject    &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &)), &Signals, SIGNAL (SignalItemSelectedSkvazhina (const TDBTableRecordSkvazhina &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToProba     (const TDBTableRecordProba     &)), &Signals, SIGNAL (SignalItemSelectedProba     (const TDBTableRecordProba     &)));
    QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &)), &Signals, SIGNAL (SignalItemSelectedObrazec   (const TDBTableRecordObrazec   &)));
//  QObject :: connect (p_widget_tree_view, SIGNAL (SignalCurrChangedToExperimentMetaData (const TDBTableRecordExperimentMetaData &)), &Signals, SIGNAL (SignalItemSelectedExperimentMetaData (const TDBTableRecordExperimentMetaData &)));
//  QObject :: connect (p_widget_tree_view, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec  &)), &Signals, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec &)));

    return p_widget_tree_view;
}
/*------------------------------------------------------------------*/
QWidget * TDataManager :: MakeWidgetTreeButtons (QWidget *pParent, QWidget *pTreeView)
{
    WidgetTreeButtons *p_widget_tree_buttons = new WidgetTreeButtons (pParent);
    p_widget_tree_buttons->SetTreeView (pTreeView);
    return p_widget_tree_buttons;
}
/*------------------------------------------------------------------*/
QWidget * TDataManager :: MakeWidgetTreeFilter  (QWidget *pParent)
{
    WidgetTreeFilter    *p_widget_tree_filter = new WidgetTreeFilter (pParent);
    p_widget_tree_filter->SetMainObject (this);
    return p_widget_tree_filter;
}
/*------------------------------------------------------------------*/
QWidget * TDataManager :: MakeWidgetTwoPanels    (QWidget *pParent)
{
    WidgetTwoPanels    *p_widget_two_panels = new WidgetTwoPanels (pParent);
    p_widget_two_panels->SetMainObject (this);

    QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrentChanged ()), &Signals, SIGNAL (SignalItemSelected ()));

    QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrChangedToObject    (const TDBTableRecordObject    &)), &Signals, SIGNAL (SignalItemSelectedObject    (const TDBTableRecordObject    &)));
    QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrChangedToSkvazhina (const TDBTableRecordSkvazhina &)), &Signals, SIGNAL (SignalItemSelectedSkvazhina (const TDBTableRecordSkvazhina &)));
    QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrChangedToProba     (const TDBTableRecordProba     &)), &Signals, SIGNAL (SignalItemSelectedProba     (const TDBTableRecordProba     &)));
    QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrChangedToObrazec   (const TDBTableRecordObrazec   &)), &Signals, SIGNAL (SignalItemSelectedObrazec   (const TDBTableRecordObrazec   &)));
//  QObject :: connect (p_widget_two_panels, SIGNAL (SignalCurrChangedToExperimentMetaData (const TDBTableRecordExperimentMetaData &)), &Signals, SIGNAL (SignalItemSelectedExperimentMetaData (const TDBTableRecordExperimentMetaData &)));
    QObject :: connect (p_widget_two_panels, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec  &)), &Signals, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec &)));

    QObject :: connect (p_widget_two_panels, SIGNAL (SignalObrazecSelectedByButton (const TDBTableRecordObrazec  &)), this    , SLOT (SlotEmitBaseSignalObrazecSelectedByButton (const TDBTableRecordObrazec &)));

    return p_widget_two_panels;
}
/*------------------------------------------------------------------*/
void TDataManager :: WidgetTreeButtonsSetVertical   (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetVertical ();
}
void TDataManager :: WidgetTreeButtonsSetHorizontal (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetHorizontal ();
}
void TDataManager :: WidgetTreeButtonsSetType01     (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetButtonsWithText ();
}
void TDataManager :: WidgetTreeButtonsSetType02     (QWidget *pTreeButtons)
{
    WidgetTreeButtons *p_tree_buttons;
    p_tree_buttons = (WidgetTreeButtons *) pTreeButtons;
    p_tree_buttons->SetButtonsWithoutText ();
}
void TDataManager :: WidgetsSendRepaintSignal ()
{
    this->SendDataChangedSignal ();
}


/*------------------------------------------------------------------*/
void TDataManager :: ObrazecSelectButton_SetVisible (QWidget *pWidgetTwoPanels, bool VisibleFlag)
{
    if (!pWidgetTwoPanels) return;
    WidgetTwoPanels    *p_widget_two_panels;
    p_widget_two_panels = (WidgetTwoPanels *) pWidgetTwoPanels;
    p_widget_two_panels->ObrazecSelectButton_SetVisible (VisibleFlag);
    return;
}
bool TDataManager :: ObrazecSelectButton_IsVisible  (QWidget *pWidgetTwoPanels)
{
    if (!pWidgetTwoPanels) return false;
    WidgetTwoPanels    *p_widget_two_panels;
    p_widget_two_panels = (WidgetTwoPanels *) pWidgetTwoPanels;
    return p_widget_two_panels->ObrazecSelectButton_IsVisible ();
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__

QWidget * TDataManager :: MakeWidgetDataEnter   (QWidget *pParent, QModelIndex SelectedElement)
{
    DialogDataEnter *p_dlg = new DialogDataEnter (pParent);
    p_dlg->SetDataManager (this);
    p_dlg->SetAndLockTreeElement (SelectedElement);
    return p_dlg;
}
#endif /*__DELETED_FRAGMENT__*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
QModelIndex TDataManager :: TreeViewSelectedElementIndex (QWidget *pWidgetWithTreeView)
{
    WidgetTreeView *p_tree_view = (WidgetTreeView *) pWidgetWithTreeView;
    return p_tree_view->SelectedElementIndex ();
}
void        TDataManager :: TreeViewSelectElementByIndex (QWidget *pWidgetWithTreeView, QModelIndex TreeModelIndex)
{
    WidgetTreeView *p_tree_view = (WidgetTreeView *) pWidgetWithTreeView;
    p_tree_view->SelectElementByIndex (TreeModelIndex);
}
/*------------------------------------------------------------------*/
void TDataManager :: GetListOfExperimentTypes (QList <QString> &List)
{
    List.clear ();
    for (int i=0; i<ExperimentTypes.count(); i++)
    {
        List.append (ExperimentTypes[i].Name);
    }
}
/*------------------------------------------------------------------*/
void TDataManager :: GetListOfDataSourceTypes (int ExperimentTypeIdx, QList <QString> &List)
{
    List.clear ();
    if (ExperimentTypeIdx <  0                      ) return;
    if (ExperimentTypeIdx >= ExperimentTypes.count()) return;
    for (int i=0; i<ExperimentTypes[ExperimentTypeIdx].DataSources.count(); i++)
    {
        List.append (ExperimentTypes[ExperimentTypeIdx].DataSources[i].Name);
    }
}
/*------------------------------------------------------------------*/
void TDataManager :: GetListOfExperimentExtraParamTypes (QList <QString> &List)
{
    List.clear ();
    for (int i=0; i<ExperimentExtraParamTypes.count(); i++)
    {
        List.append (ExperimentExtraParamTypes[i]);
    }
}
/*------------------------------------------------------------------*/
void TDataManager :: GetListsOfDataSourceTypes_ByExperimentID (int ExperimentTypeID, QList <int> &IdxList, QList <QString> &TextList)
{
    IdxList. clear ();
    TextList.clear ();

    int exptype_idx = -1;
    for (int i=0; i<ExperimentTypes.count(); i++) if (ExperimentTypes[i].ID == ExperimentTypeID) exptype_idx = i;
    if (exptype_idx < 0) return;

    for (int i=0; i<ExperimentTypes[exptype_idx].DataSources.count(); i++)
    {
        IdxList .append (ExperimentTypes[exptype_idx].DataSources[i].ID  );
        TextList.append (ExperimentTypes[exptype_idx].DataSources[i].Name);
    }
}
/*------------------------------------------------------------------*/
/// @brief заполнение структуры описателей типов экспериментов
void TDataManager :: FillExperimentTypes ()
{
    // первоначальная очистка структуры описателей типов экспериментов
    for (int i=0; i<ExperimentTypes.count(); i++)
    {
        ExperimentTypes[i].DataSources.clear ();
    }
    ExperimentTypes.clear ();

    // заполнение данными структуры описателей типов экспериментов
    TExperimentType curr_type;
    TDataSourceType curr_source;
/*
    ExperimentTypes.append (curr_type);
    ExperimentTypes[0].Name = "3-осное сжатие";
    ExperimentTypes[0].ID   = exptypePRS3;
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[0].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[0].DataSources[0].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[1].Name = "Автоматическое получение данных с прибора LIGA";
    ExperimentTypes[0].DataSources[1].ID = TDBTableExperimentMetaData_Common :: dstLIGA_AUTO;
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[2].Name = "Выгрузка с прибора GIESA";
    ExperimentTypes[0].DataSources[2].ID   = TDBTableExperimentMetaData_Common :: dstGIESA_FILE;
*/
    ExperimentTypes.append (curr_type);
    ExperimentTypes[0].Name = "3-осное сжатие";
    ExperimentTypes[0].ID   = exptypePRS3;
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[0].Name = "Выгрузка с прибора LIGA";
    ExperimentTypes[0].DataSources[0].ID = TDBTableExperimentMetaData_Common :: dstLIGA_FILE;
    ExperimentTypes[0].DataSources.append (curr_source);
    ExperimentTypes[0].DataSources[1].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[0].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;

    ExperimentTypes.append (curr_type);
    ExperimentTypes[1].Name = "3-осное сжатие с разгрузкою";
    ExperimentTypes[1].ID   = exptypePRS3_RZGR;
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[0].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[1].DataSources[0].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[1].Name = "Выгрузка с прибора GIESA";
    ExperimentTypes[1].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstGIESA_FILE;
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[2].Name = "Выгрузка с прибора GEOMATION";
    ExperimentTypes[1].DataSources[2].ID   = TDBTableExperimentMetaData_Common :: dstGEOMATION_FILE;
    ExperimentTypes[1].DataSources.append (curr_source);
    ExperimentTypes[1].DataSources[3].Name = "файл формата csv";
    ExperimentTypes[1].DataSources[3].ID   = TDBTableExperimentMetaData_Common :: dstCSV_FILE;

    ExperimentTypes.append (curr_type);
    ExperimentTypes[2].Name = "компрессионное сжатие";
    ExperimentTypes[2].ID   = exptypeCMPRS;
    ExperimentTypes[2].DataSources.append (curr_source);
    ExperimentTypes[2].DataSources[0].Name = "Выгрузка с прибора LIGA";
    ExperimentTypes[2].DataSources[0].ID = TDBTableExperimentMetaData_Common :: dstLIGA_FILE;
    ExperimentTypes[2].DataSources.append (curr_source);
    ExperimentTypes[2].DataSources[1].Name = "Копирование из таблицы";
    ExperimentTypes[2].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstCOPY_FROM_TABLE;
    ExperimentTypes[2].DataSources.append (curr_source);
    ExperimentTypes[2].DataSources[2].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[2].DataSources[2].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;

    ExperimentTypes.append (curr_type);
    ExperimentTypes[3].Name = "одноплоскостной срез";
    ExperimentTypes[3].ID   = exptypeSHEAR;
    ExperimentTypes[3].DataSources.append (curr_source);
    ExperimentTypes[3].DataSources[0].Name = "Выгрузка с прибора LIGA";
    ExperimentTypes[3].DataSources[0].ID = TDBTableExperimentMetaData_Common :: dstLIGA_FILE;
    ExperimentTypes[3].DataSources.append (curr_source);
    ExperimentTypes[3].DataSources[1].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[3].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;

    ExperimentTypes.append (curr_type);
    ExperimentTypes[4].Name = "компр. сж. мерзл. грунтов";
    ExperimentTypes[4].ID   = exptypeFROZENCMPRS;
    ExperimentTypes[4].DataSources.append (curr_source);
    ExperimentTypes[4].DataSources[0].Name = "Выгрузка с прибора LIGA";
    ExperimentTypes[4].DataSources[0].ID = TDBTableExperimentMetaData_Common :: dstLIGA_FILE;
/*  ExperimentTypes[4].DataSources.append (curr_source);
    ExperimentTypes[4].DataSources[1].Name = "Копирование из таблицы";
    ExperimentTypes[4].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstCOPY_FROM_TABLE;
    ExperimentTypes[4].DataSources.append (curr_source);
    ExperimentTypes[4].DataSources[2].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[4].DataSources[2].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;
*/
    ExperimentTypes.append (curr_type);
    ExperimentTypes[5].Name = "определение свойств просадочности";
    ExperimentTypes[5].ID   = exptypeSLUMP;
    ExperimentTypes[5].DataSources.append (curr_source);
    ExperimentTypes[5].DataSources[0].Name = "Выгрузка с прибора LIGA";
    ExperimentTypes[5].DataSources[0].ID = TDBTableExperimentMetaData_Common :: dstLIGA_FILE;
/*  ExperimentTypes[5].DataSources.append (curr_source);
    ExperimentTypes[5].DataSources[1].Name = "Копирование из таблицы";
    ExperimentTypes[5].DataSources[1].ID   = TDBTableExperimentMetaData_Common :: dstCOPY_FROM_TABLE;
    ExperimentTypes[5].DataSources.append (curr_source);
    ExperimentTypes[5].DataSources[2].Name = "Выгрузка с прибора ГЕОТЕК";
    ExperimentTypes[5].DataSources[2].ID   = TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE;
*/
    // очистка данных эксперимента
//  Data_TriaxialCompression.clear ();
}
/*------------------------------------------------------------------*/
/// @brief заполнение списка типов дополнительных параметров в
///        описании эксперимента
void TDataManager :: FillExperimentExtraParamTypes ()
{
    // первоначальная очистка списка
    ExperimentExtraParamTypes.clear ();

    // заполнение данными структуры описателей типов экспериментов
    QString param_name;

    ExperimentExtraParamTypes.append (param_name); ExperimentExtraParamTypes [0] = " ";
    ExperimentExtraParamTypes.append (param_name); ExperimentExtraParamTypes [1] = "Диаметр образца в начале эксперимента (мм)";
    ExperimentExtraParamTypes.append (param_name); ExperimentExtraParamTypes [2] = "Диаметр образца в конце эксперимента (мм)";
    ExperimentExtraParamTypes.append (param_name); ExperimentExtraParamTypes [3] = "Высота образца в начале эксперимента (мм)";
    ExperimentExtraParamTypes.append (param_name); ExperimentExtraParamTypes [4] = "Высота образца в конце эксперимента (мм)";
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/// @name методы для работы с отчётами по результатам обработки
/// @{
/*
/// ReportDialog - Вызов диалога формирования отчёта по результатам
///     обработки данных консолидации. Из этого диалога также производится
///     настройка параметров отчёта
bool TDataManager :: MakeReportWithDialog (QString &ReportFileName)
{
    ::ReportParamsDialog dlg (0);
    int dlg_result;
    dlg_result = dlg.exec ();
    if (dlg_result != QDialog::Accepted)
    {
        ReportFileName = "";
        return false;
    }
    ReportFileName = dlg.GetReportFileName ();

    // здесь производится сохранение пути к каталогу отчётов.
    // SetLastReportDirPath занесёт путь в TDataManager::ReportParams.DefaultReportDir,
    // то есть, получится сохранение значения самого в себя. Но кроме этого метод также
    // сохранит значение в базе данных, благодаря чему путь восстановится при следующих
    // открытиях базы данных
    SetLastReportDirPath (TDataManager::ReportParams.DefaultReportDir);

    return true ;
}
*/
/*
/// SetConsProcReportParams - задание различных данных,
///     используемых в отчётах, формируемых plugin-ом
/// @param argData - Структура, содержашая данные, используемые в отчётах
void TDataManager :: SetCurrReportParams (TReportParams &argData)
{
}

/// GetConsProcReportParams - считывание различных данных,
///     используемых в отчётах, формируемых plugin-ом
/// @param argData - Структура, содержашая данные, используемые в отчётах
void TDataManager :: GetCurrReportParams (TReportParams &argData)
{
}

/// ReportParamsDialog - Вызов диалога просмотра/редактирования параметров отчёта
void TDataManager :: ReportParamsDialog
(
)
{
}

/// ReportDialog - Вызов диалога формирования отчёта по результатам
///     обработки данных консолидации. Из этого диалога также может быть
///     открыт диалог параметров отчёта
void TDataManager :: ReportDialog
(
)
{
    ::ReportParamsDialog dlg (0);
    int dlg_result;
    dlg_result = dlg.exec ();

    // здесь производится сохранение пути к каталогу отчётов.
    // SetLastReportDirPath занесёт путь в TDataManager::ReportParams.DefaultReportDir,
    // то есть, получится сохранение значения самого в себя. Но кроме этого метод также
    // сохранит значение в базе данных, благодаря чему путь восстановится при следующих
    // открытиях базы данных
    SetLastReportDirPath (TDataManager::ReportParams.DefaultReportDir);
}

/// Report_Prs3_FCE - Автоматическое (без диалога) формирование отчёта по
///     результатам обработки данных эксперимента трёхосного сжатия (Fi, C, E).
/// @param argReportFileName - имя файла (формат .pdf), в который будет
///     сохранён отчёт
void TDataManager :: Report_Prs3_FCE
(
    QString argReportFileName
)
{
    ReportDialog ();
}

/// Report_Prs3_FC - Автоматическое (без диалога) формирование отчёта по
///     результатам обработки данных эксперимента трёхосного сжатия (Fi, C).
/// @param argReportFileName - имя файла (формат .pdf), в который будет
///     сохранён отчёт
void TDataManager :: Report_Prs3_FC
(
    QString argReportFileName
)
{
    ReportDialog ();
}

/// Report_Prs3_E - Автоматическое (без диалога) формирование отчёта по
///     результатам обработки данных эксперимента трёхосного сжатия (E).
/// @param argReportFileName - имя файла (формат .pdf), в который будет
///     сохранён отчёт
void TDataManager :: Report_Prs3_E
(
    QString argReportFileName
)
{
    ReportDialog ();
}
*/
/// @}

/*------------------------------------------------------------------*/
bool TDataManager :: NeedConfirmToDelete_Obrazec   (TDBTableRecordObrazec   &Obrazec  , QString &Reason)
{
    // предварительная проверка на наличие у образца причин, мешающих
    // его удалению - наличие данных эксперимента, участие в расчётах
    // (обработках) и наличие других подчинённых данных, ссылающихся
    // на этот образец

    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается только самая важная.
    //           Если main_reason_only установить в false, то в Reason
    //           будет включён текст всех причин, мешающих удалению
    //           (каждая будет начинаться с новой строки)
    const bool main_reason_only = true ;

    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на участие в расчётах (обработках)
        QString tmp_str = "";
        if (Obrazec.USED_IN_PROC_PRS3_FCE  ) tmp_str = tmp_str + " (φ, c, E)";
        if (Obrazec.USED_IN_PROC_PRS3_FC   ) tmp_str = tmp_str + " (φ, c)"   ;
        if (Obrazec.USED_IN_PROC_PRS3_E    ) tmp_str = tmp_str + " (E)"      ;
        if (tmp_str != "") reason_text = ((reason_text != "") ? QString ("\n") : QString ("")) +
                                         "Указанный образец участвует в расчёте" + tmp_str;
    }
    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у образца данных эксперимента
//      if (Obrazec.PRS3_IS_EXPERIMENT_DATA) reason_text = ((reason_text != "") ? QString ("\n") : QString ("")) +
        if (Obrazec.PRS3_IS_EXPERIMENT_DATA()) reason_text = ((reason_text != "") ? QString ("\n") : QString ("")) +
                                         "По указанному образцу есть данные эксперимента";
    }

    // если сформировалась непустая строка причины, мешающей удалению,
    // то возвращаем результат true - то есть, требуется дополнительное
    // подтверждение удаления
    Reason = reason_text;
    return (Reason != "");
}

bool TDataManager :: NeedConfirmToDelete_Proba     (TDBTableRecordProba     &Proba    , QString &Reason)
{
    // предварительная проверка на наличие у пробы причин, мешающих
    // её удалению (наличие отчётов, обработок и других подчинённых
    // данных, ссылающихся на данную пробу)

    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается только самая важная.
    //           Если main_reason_only установить в false, то в Reason
    //           будет включён текст всех причин, мешающих удалению
    //           (каждая будет начинаться с новой строки)
//  const bool main_reason_only = true ;
    const bool main_reason_only = false;

    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у пробы отчётов
        QString tmp_str = "";
        if (Proba.IsReported_Prs3_FCE    ()) tmp_str = tmp_str + " (φ, c, E)";
        if (Proba.IsReported_Prs3_FC     ()) tmp_str = tmp_str + " (φ, c)"   ;
        if (Proba.IsReported_Prs3_E      ()) tmp_str = tmp_str + " (E)"      ;
        if (Proba.IsReported_Prs3_CU     ()) tmp_str = tmp_str + " (Cu)"     ;
        if (Proba.IsReported_Cmprs       ()) tmp_str = tmp_str + " компр. сж.";
        if (Proba.IsReported_FrozenCmprs ()) tmp_str = tmp_str + " компр. сж. мерзл. грунтов";
        if (tmp_str != "") reason_text = reason_text + ((reason_text != "") ? QString ("\n") : QString ("")) +
                                         "По данному монолиту есть сформированные отчёты" + tmp_str;
    }
    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у пробы расчётов (обработок)
        QString tmp_str = "";

#ifdef __DELETED_FRAGMENT__

переделано 18.06.2020 г.

        if (Proba.IsProcessed_Prs3_FCE_Fi () || Proba.IsProcessed_Prs3_FCE_C () || Proba.IsProcessed_Prs3_FCE_E ()) tmp_str = tmp_str + " (φ, c, E)";
        if (Proba.IsProcessed_Prs3_FC_Fi  () || Proba.IsProcessed_Prs3_FC_C  () || Proba.IsProcessed_Prs3_FC_E  ()) tmp_str = tmp_str + " (φ, c)"   ;
        if (Proba.IsProcessed_Prs3_E_Fi   () || Proba.IsProcessed_Prs3_E_C   () || Proba.IsProcessed_Prs3_E_E   ()) tmp_str = tmp_str + " (E)"      ;
#endif /*__DELETED_FRAGMENT__*/

        TDBAllProcessOfProba proba_proc;
        DB.GetAllProcessOfProba (Proba, proba_proc);
        proba_proc.IsSomeProcess (tmp_str);

        if (tmp_str != "") reason_text = reason_text + ((reason_text != "") ? QString ("\n") : QString ("")) +
                                         "По данному монолиту произведены расчёты/обработка" + tmp_str;
    }
    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у пробы образцов, имеющих, в свою очередь,
        // причины, мешающие их удалению
        QString tmp_str = "";
        QList <int> childs_id_list;
        DBGetChildsIDList_Proba (Proba, childs_id_list);
        for (int i = 0; i<childs_id_list.count(); i++)
        {
            TDBTableRecordObrazec obrazec;
            obrazec.ID = childs_id_list.at (i);
            DB.GetRecObrazec (&obrazec);

            QString tmp_str_obrazec = "";
            if (NeedConfirmToDelete_Obrazec (obrazec, tmp_str_obrazec)) tmp_str = tmp_str + ((tmp_str != "") ? QString ("\n") : QString ("")) +
                                         "Образец " + QString::number (obrazec.OBRAZEC_NO) + ": " + tmp_str_obrazec;
        }
        if (tmp_str != "") reason_text = reason_text + ((reason_text != "") ? QString("\n") : QString("")) +
                                         "Монолит содержит образцы, которые также будут удалены.\n" + tmp_str;
    }

    // если сформировалась непустая строка причины, мешающей удалению,
    // то возвращаем результат true - то есть, требуется дополнительное
    // подтверждение удаления
    Reason = reason_text;
    return (Reason != "");
}

bool TDataManager :: NeedConfirmToDelete_Skvazhina (TDBTableRecordSkvazhina &Skvazhina, QString &Reason)
{
    // предварительная проверка на наличие у скважины причин, мешающих
    // её удалению (наличие отчётов, обработок и других подчинённых
    // данных, ссылающихся на данную скважину)

    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается только самая важная.
    //           Если main_reason_only установить в false, то в Reason
    //           будет включён текст всех причин, мешающих удалению
    //           (каждая будет начинаться с новой строки)
//  const bool main_reason_only = true ;
    const bool main_reason_only = false;

    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у скважины проб, имеющих, в свою очередь,
        // причины, мешающие их удалению
        QString tmp_str = "";
        QList <int> childs_id_list;
        DBGetChildsIDList_Skvazhina (Skvazhina, childs_id_list);
        for (int i = 0; i<childs_id_list.count(); i++)
        {
            TDBTableRecordProba proba;
            proba.ID = childs_id_list.at (i);
            DB.GetRecProba (&proba);

            QString tmp_str_proba = "";
            if (NeedConfirmToDelete_Proba (proba, tmp_str_proba)) tmp_str = tmp_str + ((tmp_str != "") ? QString ("\n") : QString ("")) +
                                         "Монолит " + proba.PROBA_NAME + ", глуб. " + QString::number (proba.DEEP) + ": " + tmp_str_proba;
        }
        if (tmp_str != "") reason_text = reason_text + ((reason_text != "") ? QString("\n") : QString("")) +
                                         "Скважина содержит данные по монолитам, которые также будут удалены.\n" + tmp_str;
    }

    // если сформировалась непустая строка причины, мешающей удалению,
    // то возвращаем результат true - то есть, требуется дополнительное
    // подтверждение удаления
    Reason = reason_text;
    return (Reason != "");
}

bool TDataManager :: NeedConfirmToDelete_Object    (TDBTableRecordObject    &Object, QString &Reason)
{
    // предварительная проверка на наличие у объекта причин, мешающих
    // его удалению (наличие отчётов, обработок и других подчинённых
    // данных, ссылающихся на данный объект)

    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается только самая важная.
    //           Если main_reason_only установить в false, то в Reason
    //           будет включён текст всех причин, мешающих удалению
    //           (каждая будет начинаться с новой строки)
//  const bool main_reason_only = true ;
    const bool main_reason_only = false;

    if ((reason_text == "") || (!main_reason_only))
    {
        // проверка на наличие у скважины проб, имеющих, в свою очередь,
        // причины, мешающие их удалению
        QString tmp_str = "";
        QList <int> childs_id_list;
        DBGetChildsIDList_Object (Object, childs_id_list);
        for (int i = 0; i<childs_id_list.count(); i++)
        {
            TDBTableRecordSkvazhina skvazhina;
            skvazhina.ID = childs_id_list.at (i);
            DB.GetRecSkvazhina (&skvazhina);

            QString tmp_str_skvazhina = "";
            if (NeedConfirmToDelete_Skvazhina (skvazhina, tmp_str_skvazhina)) tmp_str = tmp_str + ((tmp_str != "") ? QString ("\n") : QString ("")) +
                                         "Скважина " + skvazhina.NAME + ": " + tmp_str_skvazhina;
        }
        if (tmp_str != "") reason_text = reason_text + ((reason_text != "") ? QString("\n") : QString("")) +
                                         "Объект содержит данные по скважинам, которые также будут удалены.\n" + tmp_str;
    }

    // если сформировалась непустая строка причины, мешающей удалению,
    // то возвращаем результат true - то есть, требуется дополнительное
    // подтверждение удаления
    Reason = reason_text;
    return (Reason != "");
}

/*------------------------------------------------------------------*/


/*------------------------------------------------------------------*/
bool TDataManager :: CanBeEdited_Skvazhina (TDBTableRecordSkvazhina &Skvazhina, QString &Reason)
{
    // проверка того, что редактирование скважины допустимо
    // смотрим на все пробы (монолиты), относящиеся к данной скважине
    // для каждой пробы смотрим, не формировались ли ещё по ней отчёты.
    // если отчётов не было, то можно смело править скважину,
    // иначе выставляется предупреждение и правка скважины запрещается

    bool    result = true;
    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается детальная информация
    //           о причинах запрета редактирования (каждая будет начинаться
    //           с новой строки).
    //           Если reason_details установить в false, то в Reason
    //           будет включён только общий текст.
//  const bool reason_details = true ;
    const bool reason_details = false;

    QString tmp_str = "";
    QList <int> childs_id_list;
    DBGetChildsIDList_Skvazhina (Skvazhina, childs_id_list);
    for (int i = 0; i<childs_id_list.count(); i++)
    {
        TDBTableRecordProba proba;
        proba.ID = childs_id_list.at (i);
        DB.GetRecProba (&proba);

//      if ( ( (proba.IsReported_Prs3_FCE () || proba.IsReported_Prs3_FC () || proba.IsReported_Prs3_E ()) ) )
        if (proba.IsReported_AnyType ())
        {
            result  = false;
            if (!reason_details) break;

            tmp_str = tmp_str + ((tmp_str != "") ? QString ("\n") : QString ("")) +
                      "По монолиту " + proba.PROBA_NAME + ", глуб. " + QString::number (proba.DEEP) + " был создан отчёт";
        }
    }
    if (!reason_details) tmp_str = "";
    if (!result) reason_text = "Внимание!\nПо данной скважине есть сформированные отчёты.\n" + tmp_str + ((tmp_str != "") ? QString("\n") : QString("")) +
                               "Без удаления отчётов редактирование данных скважины невозможно!\n";

    Reason = reason_text;
    return result;
}

bool TDataManager :: CanBeEdited_Object    (TDBTableRecordObject    &Object, QString &Reason)
{
    // проверка того, что редактирование объекта допустимо
    // смотрим на все пробы (монолиты), относящиеся к данному объекту
    // для каждой пробы смотрим, не формировались ли ещё по ней отчёты.
    // если отчётов не было, то можно смело править объект,
    // иначе выставляется предупреждение и правка объекта запрещается

    bool    result = true;
    QString reason_text = "";

    // !!!ATT!!! Сейчас в строку причины включается детальная информация
    //           о причинах запрета редактирования (каждая будет начинаться
    //           с новой строки).
    //           Если reason_details установить в false, то в Reason
    //           будет включён только общий текст.
//  const bool reason_details = true ;
    const bool reason_details = false;

    QString tmp_str = "";
    QList <int> childs_id_list;
    DBGetChildsIDList_Object (Object, childs_id_list);
    for (int i = 0; i<childs_id_list.count(); i++)
    {
        TDBTableRecordSkvazhina skvazhina;
        skvazhina.ID = childs_id_list.at (i);
        DB.GetRecSkvazhina (&skvazhina);

        if (!CanBeEdited_Skvazhina (skvazhina, tmp_str))
        {
            result  = false;
            if (!reason_details) break;
/*
            tmp_str = tmp_str + ((tmp_str != "") ? QString ("\n") : QString ("")) +
                      "По монолиту " + proba.PROBA_NAME + ", глуб. " + QString::number (proba.DEEP) + " был создан отчёт";
*/
         }
    }
    if (!reason_details) tmp_str = "";
    if (!result) reason_text = "Внимание!\nПо данному объекту есть сформированные отчёты.\n" + tmp_str + ((tmp_str != "") ? QString("\n") : QString("")) +
                               "Без удаления отчётов редактирование данных объекта невозможно!\n";

QString ParamsString;
ParamsString.remove (1, 1);

    Reason = reason_text;
    return result;
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/* задание различных параметров библиотеки через специальную        */
/* строку.                                                          */
/* Предназначено для использования при активации вызывающей         */
/* программы                                                        */
/*------------------------------------------------------------------*/
void TDataManager :: SetInstallParams (QString ParamsString)
{
    const int MAX_BLOCKS_IN_STRING = 10;

    int  block_idx    = 0;
    int  block_length [MAX_BLOCKS_IN_STRING+1];

    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));

    bool exit_flag = false;

    /* задание длин (в символах) для каждого блока */
    for (int i=0; i<=MAX_BLOCKS_IN_STRING; i++) block_length [i] = -1;
    block_length [ 0] = 1; // начальный символ "#"
    block_length [ 1] = 1; // один символ - уровень доступа к инструментам
                           // ExperimentData

    /* первоначальный сброс значений задваемых параметров */
    // 1-ый параметр - уровень доступа при работе с данными эксперимента
//  settings.setValue ("ExperimentDataPermissions", " ");

    // очистка параметров если ParamsString == " "
    if (ParamsString == " ")
    {
        settings.setValue ("ExperimentDataPermissions", " ");
        return;
    }

    /* основная работа - разбор строки параметров и установка нужных значений */
    while (!exit_flag)
    {
        int curr_block_length = block_length [block_idx];
        QString curr_block = "";

        // если для текущего блока не определена длина, то
        // это означает, что формат дальнейших символов строки не
        // определён, эти символы игнорируются, завершаем разбор
        if (curr_block_length < 1) break;

        // если в строке недостаточно символов для того, чтобы там
        // поместился следующий блок, то завершаем разбор
        if (ParamsString.count() < curr_block_length) break;

        // считываем блок из строки
        curr_block = ParamsString.left (curr_block_length);

        // разбор считанного блока
        if (block_idx == 0)
        {
            // блок 0 - признак начала строки - символ "#"
            //          если там находится другой символ,
            //          то завершаем разбор
            if (curr_block != QString("#")) break;
        }
        else if (block_idx == 1)
        {
            // Первый символ строки - уровень доступности инструментов
            // обработки (подготовки) данных эксперимента.
            // Этот символ просто записывается в настройки как есть,
            // его разбор производится при подготовке данных экспери-
            // ментов
            // Настройка хранится в ключе ExperimentDataPermissions
            settings.setValue ("ExperimentDataPermissions", curr_block);
        }

        // убираем рассмотрнную часть строки для облегчения
        // обработки следующих
        ParamsString.remove (0, curr_block_length);

        // переход к следующему блоку
        block_idx ++;
    }

    goto END;

END:
    return;
}
/*------------------------------------------------------------------*/

#define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME  "/ReportTemplateEdit.exe --noopen --msexcel"

#define TEMPLATE_EDIT_PROGRAMM_NAME       "ReportTemplateEdit.exe"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON  "--noopen"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD  "--msword"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL "--msexcel"

#define KEYNAME_REPORT_TEMPLATE_FILE_PATH "ReportTemplateFilePath"


#define MSWORD_FILES  "MS Word files (*.doc *.docx)"
#define MSEXCEL_FILES "MS Excel files (*.xls *.xlsx)"
#define ANY_FILES     "Any files (*)"

/// \brief ReportTemplateFileSelectAndEdit - выбор и редактирование (разметка)
///     файла шаблона отчётов.
/// \return true если файл был выбран и открыт для разметки
bool TDataManager :: ReportTemplateFileSelectAndEdit ()
{
    // # Выбор файла, содержащего данные эксперимента

    QString selected_file_filter;

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains (KEYNAME_REPORT_TEMPLATE_FILE_PATH))
    {
        default_path_to_find_file = settings.value(KEYNAME_REPORT_TEMPLATE_FILE_PATH).toString();
    }

    // выбор имени файла для сохранения отчёта
    QString file_name = QFileDialog :: getOpenFileName
                       (
                           0, //pCommonParentWidget,
                           QString::fromUtf8 ("Выбрать файл с шаблоном отчёта"),
                           default_path_to_find_file,
                           MSWORD_FILES   ";;"
                           MSEXCEL_FILES     ,
                           &selected_file_filter
                       );
    if ((file_name == "") || (file_name == 0) || (file_name == QString()))
    {
        QMessageBox :: warning     (0, //CommonParentWidget,
                                    QString::fromUtf8("Предупреждение")  ,
                                    QString::fromUtf8("Не выбран файл шаблона!")  );
        return false;
    }

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!file_name.isEmpty ())
    {
        QFileInfo file_info (file_name);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue (KEYNAME_REPORT_TEMPLATE_FILE_PATH, default_path_to_find_file);
    }

    // определяем, к какому типу относится выбранный файл
    enum
    {
        filetypeMSWORD  = 1,
        filetypeMSEXCEL = 2,

        filetypeUNKNOWN = -1
    };

    int file_type = filetypeUNKNOWN;

    if (0);
    else if (selected_file_filter == MSWORD_FILES ) file_type = filetypeMSWORD ;
    else if (selected_file_filter == MSEXCEL_FILES) file_type = filetypeMSEXCEL;
    else
    {
        ShowWrn ("Недопустимый тип файла шаблона!");
        return false;
    }

    // запуск программы редактирования шаблона

    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = GetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;

    programm_full_name = QDir::cleanPath (programm_full_name);
    programm_full_name = QString ("\"") + QDir::toNativeSeparators (programm_full_name) + QString ("\"");
    QStringList arguments;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON;
    if      (file_type == filetypeMSWORD ) arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD ;
    else if (file_type == filetypeMSEXCEL) arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL;

    file_name = QDir::cleanPath (file_name);
    //filename.replace (" ", "%20");
    file_name = QString ("\"") + QDir::toNativeSeparators (file_name) + QString ("\"");
    arguments << file_name;

    QProcess template_edit_process;
    bool template_editor_start_result;

    template_editor_start_result = template_edit_process.startDetached (programm_full_name, arguments);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования шаблона отчёта") +
//                                         QString ("\n") + filename +
                                           QString ("\n") + programm_full_name +
                                           QString ("\n") + template_edit_process.errorString ();
//                                         QString ("\n") + template_edit_process.errorString () +
//                                         QString ("\n") + command_line;

        QMessageBox :: critical (0, title, text);
    }

    return true ;
}
/*------------------------------------------------------------------*/
/*
 * нхождение пути по которому расположена программа редактирования шаблона
 */
QString TDataManager :: GetPathToTemplateEditProgramm (QString argFileName)
{
    bool    find_result = false;
    QString dir_path    = ""   ;
    QDir cur_dir;
    dir_path = cur_dir.absolutePath ();
    find_result = SearchFilePath (dir_path, argFileName, dir_path, true);
    if (find_result)
    {
        return dir_path;
    }
    else
    {
        return QString (".");
    }
}
/*------------------------------------------------------------------*/
bool TDataManager :: SearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch)
{
    Q_UNUSED (IsStartSearch);

    QDir dir (StartDirAbsolutePath);

    QDirIterator it (StartDirAbsolutePath, QStringList() << FileNameToFind, QDir::NoFilter, QDirIterator::Subdirectories);
    while (it.hasNext())
    {
        QFile f (it.next());
        QFileInfo file_info (f.fileName());
        Path = file_info.absolutePath ();
//      qDebug() << "File find: " << f.fileName () << ", Path = " << Path;
        return true;
    }

    {
        if (!dir.cdUp()) {Path = ""; return false;}
        bool result_in_subdir = SearchFilePath (dir.absolutePath(), FileNameToFind, Path, false);
        if (result_in_subdir) return true ;
        else                  return false;
    }
}
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void TDataManager :: ShowMsg (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Information);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}
void TDataManager :: ShowWrn (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
//  msgBox.setInformativeText ("Ок - удалить\nCancel - отказаться");
//  msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
    msgBox.setStandardButtons (QMessageBox::Close);
//  msgBox.setIcon            (QMessageBox::Question);
    msgBox.setIcon            (QMessageBox::Warning);
//  msgBox.setDefaultButton   (QMessageBox::Cancel);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}
void TDataManager :: ShowErr (QString txt)
{
    QMessageBox msgBox;
    QString msg = txt;
    msgBox.setText (msg);
    msgBox.setStandardButtons (QMessageBox::Close);
    msgBox.setIcon            (QMessageBox::Critical);
    msgBox.setDefaultButton   (QMessageBox::Close);
    int res = msgBox.exec(); // собственно выдача сообщения пользователю
    Q_UNUSED (res)
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

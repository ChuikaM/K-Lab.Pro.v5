/**
  ******************************************************************
  * @file    programm_options.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 20.10.2021
  * @date    last update : 28.01.2022
  * @brief   K-Lab.Pro
  * @details header file for work with application options
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef __PROGRAMM_OPTIONS_H__
#define __PROGRAMM_OPTIONS_H__

#include <QSettings>
#include <QDir>

#define PROGRAMM_SETTINGS_ROOT "options.ini"

// DebugCfg: уровень (глубина) отладочной печати
#define PROGRAMM_OPTION_DEBUG_CFG_LEVEL "DebugCfgLevel"

// DBMakeBackup: первоначальное имя файла резервной копии и каталога
#define PROGRAMM_OPTION_PARAM_DB_BACKUP_FILEPATH "DataBaseBackupFilePath"

// DBMakeBackup: имя последней сделанной резервной копии
#define PROGRAMM_OPTION_PARAM_DB_BACKUP_LAST_FILEPATH "DataBaseBackupLastFileName"


// ProcessCmprs: Признак "показывать легенду на расчётных графиках"
#define PROGRAMM_OPTION_PROCESS_CMPRS_CALC_PLOT_LeGeND_SHOW "ProcessCmprs_CalcPlotLegendShow"
// ProcessCmprs: Метод проведения сглаживающей кривой между точками данных эксперимента
#define PROGRAMM_OPTION_PROCESS_CMPRS_APPROX_TYPE "ProcessCmprs_ApproxType"


// DialogExperimentXXXX: Код доступа к функциям подготовки данных эксперимента,
//                       в частности, определяющий режим показа/скрытия инструментов подготовки 
//                       данных эксперимента ("волшебные кнопки") 
#define PROGRAMM_OPTION_EXPERIMENT_DATA_PERMISSIONS "ExperimentDataPermissions"


#endif /*__PROGRAMM_OPTIONS_H__*/

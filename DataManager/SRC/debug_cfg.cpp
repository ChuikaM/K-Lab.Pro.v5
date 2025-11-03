/** *****************************************************************
 ** @file    debug_cfg.cpp
 ** @author  Kamenika-Lab
 ** @version 0.2
 ** @date    first commit: 28.01.2022
 ** @date    last update : 27.01.2022
 ** @brief   K-Lab.Pro
 ** @details debug configuration object (singleton)
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2022 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "debug_cfg.h"
#include "programm_options.h"
#include <QSettings>


#define DEBUG_CFG_LEVEL_MIN 0
#define DEBUG_CFG_LEVEL_MAX 32000

// метод для доступа к единственному объекту типа DebugCfg
DebugCfg * DebugCfg :: Data ()
{
    static DebugCfg m_Data;
    return &m_Data;
}

void DebugCfg :: SaveSettings ()
{
    QSettings settings (QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));

    // запоминаем уровень (глубину) отладочной печати
    int level = DebugCfg::Data()->GetLevel();
    settings.setValue (PROGRAMM_OPTION_DEBUG_CFG_LEVEL, QString::number(level));

    return;
}

void DebugCfg :: ReadSettings ()
{
    QSettings settings (QDir(qApp->applicationDirPath()).filePath(PROGRAMM_SETTINGS_ROOT));

    // считывание уровня (глубины) отладочной печати
    DebugCfg::Data()->m_Level = DEBUG_CFG_DEFAULT_LEVEL;
    if (settings.contains (PROGRAMM_OPTION_DEBUG_CFG_LEVEL))
    {
        int level = settings.value(PROGRAMM_OPTION_DEBUG_CFG_LEVEL).toInt();
        DebugCfg::Data()->m_Level = level;
    }
    DebugCfg::Data()->LevelCheckRange ();
//  LevelCheckRange ();

    return;
}

void DebugCfg :: LevelCheckRange ()
{
    int level = DebugCfg::Data()->m_Level;

    if (level < DEBUG_CFG_LEVEL_MIN) level = DEBUG_CFG_LEVEL_MIN;
    if (level > DEBUG_CFG_LEVEL_MAX) level = DEBUG_CFG_LEVEL_MAX;

    DebugCfg::Data()->m_Level = level;

    return;
}


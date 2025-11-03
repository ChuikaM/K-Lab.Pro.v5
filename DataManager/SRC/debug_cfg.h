/** *****************************************************************
 ** @file    debug_cfg.h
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

#ifndef DEBUG_CFG_H
#define DEBUG_CFG_H


//#define DEBUG_CFG_DEFAULT_LEVEL 1 // по умолчанию печатаются сообщения только самого общего плана
#define DEBUG_CFG_DEFAULT_LEVEL 0

#include <QtCore>
#include <QObject>
/*
class DebugCfg : public QObject
{
  Q_OBJECT

  private:

    // конструктор (приватный, чтобы обеспечить единственный экземпляр DebugCfg)
    DebugCfg () : QObject () {Init ();}
*/
class DebugCfg
{
  private:

    // конструктор (приватный, чтобы обеспечить единственный экземпляр DebugCfg)
    DebugCfg () {Init ();}

  public:

    // метод для доступа к единственному объекту типа DebugCfg
    static DebugCfg* Data ();
/*
    static DebugCfg* Data ()
    {
        static DebugCfg m_Data;
        return &m_Data;
    }
*/
    static bool LevelReaches (int a_Level)
    {
        int curr_lev = DebugCfg::Data ()->m_Level;
        return (curr_lev >= a_Level);
    }

    static int GetLevel ()
    {
        return DebugCfg::Data ()->m_Level;
    }
    static void SetLevel (int a_Level)
    {
        DebugCfg::Data ()->m_Level = a_Level;

        SaveSettings ();
    }

    static void SaveSettings ();
    static void ReadSettings ();

  private:

    int m_Level;    ///< уровень (глубина) отладочной печати

    void Init ()
    {
        m_Level = DEBUG_CFG_DEFAULT_LEVEL;

//      ReadSettings ();
    }

    static void LevelCheckRange ();

};

#endif // DEBUG_CFG_H

/**
  ******************************************************************
  * @file    void_value_work.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 15.12.2021
  * @brief   K-Lab.Pro
  * @details Методы для работы с величиной "нет значения" 
  *          для типа double
  *          Methods for work with NotANumber value of double
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef __VOID_VALUE_WORK_H__
#define __VOID_VALUE_WORK_H__


/*------------------------------------------------------------------*/
/**         @class TVoidValueWork
 * @brief Класс для работы с double-величинами типа "значение не
 *     определено
<!----------------------------------------------------------------->*/
class TVoidValueWork
{
public :
    static void   SetNoValue (double &Var) {Var = std::numeric_limits<double>::quiet_NaN();}
    static bool   HasValue   (double  Var) {return (Var == Var);}
    static double GetValue   ()            {double nothing; SetNoValue (nothing); return nothing;}
    static bool   IsEqual    (double Val1, double Val2)
    {
        if ((!HasValue(Val1)) && (!HasValue(Val2))) return true ;
        if (Val1 == Val2)                           return true ;
        return false;
    }
private:
    TVoidValueWork ();
};
// TVoidValueWork


#endif /*__VOID_VALUE_WORK_H__*/

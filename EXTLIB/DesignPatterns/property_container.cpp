/**
  ******************************************************************
  * @file    property_container.cpp
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 17.11.2021
  * @brief   K-Lab.Pro
  * @details Классы для реализации шаблона проектирования
  *          "контейнер свойств"
  *          Classes for Design Pattern "Property Container"
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */


#include "property_container.h"

/*------------------------------------------------------------------*/
bool operator== (const TPropertyContainerDouble &arg1, const TPropertyContainerDouble &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        double  val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;
        
        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

bool operator!= (const TPropertyContainerDouble &arg1, const TPropertyContainerDouble &arg2)
{
    return ! (arg1 == arg2);
}

/*------------------------------------------------------------------*/
bool operator== (const TPropertyContainerInt &arg1, const TPropertyContainerInt &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        int     val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;
        
        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

bool operator!= (const TPropertyContainerInt &arg1, const TPropertyContainerInt &arg2)
{
    return ! (arg1 == arg2);
}

/*------------------------------------------------------------------*/
bool operator== (const TPropertyContainerString &arg1, const TPropertyContainerString &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        QString val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;
        
        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

bool operator!= (const TPropertyContainerString &arg1, const TPropertyContainerString &arg2)
{
    return ! (arg1 == arg2);
}

/*------------------------------------------------------------------*/
bool operator== (const TPropertyContainerBool &arg1, const TPropertyContainerBool &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        bool    val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;

        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

bool operator!= (const TPropertyContainerBool &arg1, const TPropertyContainerBool &arg2)
{
    return ! (arg1 == arg2);
}

/*------------------------------------------------------------------*/
template <class T> bool operator== (const TPropertyUniversal <T> &arg1, const TPropertyUniversal <T> &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        T       val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;

        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

template <class T> bool operator!= (const TPropertyUniversal <T> &arg1, const TPropertyUniversal <T> &arg2)
{
    return ! (arg1 == arg2);
}
/*------------------------------------------------------------------*/
template <class T> bool operator== (const TPropertyContainerUniversal <T> &arg1, const TPropertyContainerUniversal <T> &arg2)
{

    // если в контейнерах содержится разное число свойств - они не равны
    if (arg1.Count() != arg2.Count()) return false;

    // если в контейнерах не содержится свойств - они равны
    if (arg1.Count() <= 0) return true ;

    // проход по всем свойствам 1-го контейнера и их сравнение с такими же свойствами 2-го контейнера
    for (int i=0; i<arg1.Count(); i++)
    {
        bool read_res1, read_res2;

        QString name1 , name2 ;
        T       val1  , val2  ;
        QString descr1, descr2;
        QString unit1 , unit2 ;

        read_res1 = arg1.Get (i, name1, val1, descr1, unit1);
        if (!read_res1) return false;

        name2 = name1;
        read_res2 = arg2.Get (name2, val2, descr2, unit2);
        if (!read_res2) return false;

        if (
             (val1   != val2  ) ||
             (descr1 != descr2) ||
             (unit1  != unit2 ) ||

           false)
        {
            return false;
        }
    }

    return true;
}

template <class T> bool operator!= (const TPropertyContainerUniversal <T> &arg1, const TPropertyContainerUniversal <T> &arg2)
{
    return ! (arg1 == arg2);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


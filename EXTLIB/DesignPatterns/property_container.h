/**
  ******************************************************************
  * @file    property_container.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 28.12.2021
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

#ifndef __PROPERTY_CONTAINER__
#define __PROPERTY_CONTAINER__

#include <QString>
#include <QList>
#include "void_value_work.h"

// !!!ATT!!! Сейчас для каждого типа данных используется свой
//           класс контейнеров. В будущем следует переработать
//           код использовав шаблоны (templates) классов

/*------------------------------------------------------------------*/
/** @brief The TPropertyDouble class
 * Свойство типа double. Это свойство будет использоваться в
 * контейнерах свойств различных классов.
 * Дело в том, что в процессе развития программы оказалось, что
 * почти в каждом из основных классов возникает необходимость
 * добавления новых свойств. Первоначально это требовало переделки
 * структуры БД и переписывания классов. Потом в БД (начиная с
 * версии 2.0) были введены поля JSDATA, где в формате JSON могут
 * храниться любые свойства в любом количестве без переделки
 * структуры БД. Теперь же, чтобы избежать необходимости править
 * классы при добавлении свойств, к имеющимся свойствам будет
 * добавлен контейнер свойств (см. шаблон проектирования
 * Property Container). Все новые свойства будут добавляться уже в
 * него.
 * Так как свойства имеют различный тип, решено сделать несколько
 * контейнеров свойств, каждый для своего типа (QString, double и т.д.)
<!----------------------------------------------------------------->*/
class TPropertyDouble
{
  public:

    TPropertyDouble () {Clear ();}
    TPropertyDouble (QString aName, double aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        SetData (aName, aVal, aDescription, aUnitName);
    }
   ~TPropertyDouble () {Clear ();}

    void Clear ()
    {
        mName        = QString ("");
        TVoidValueWork::SetNoValue (mVal);
        mDescription = QString ("");
        mUnitName    = QString ("");
    }
    void SetData (QString aName, double aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        mName        = aName       ;
        mVal         = aVal        ;
        mDescription = aDescription;
        mUnitName    = aUnitName   ;
    }
    void GetData (QString &aName, double &aVal, QString &aDescription, QString &aUnitName)
    {
        aName        = mName       ;
        aVal         = mVal        ;
        aDescription = mDescription;
        aUnitName    = mUnitName   ;
    }
    void SetVal (double aVal)
    {
        mVal         = aVal        ;
    }
    double GetVal () const {return mVal;}

    QString GetName        () const {return mName       ;}
    QString GetDescription () const {return mDescription;}
    QString GetUnitName    () const {return mUnitName   ;}

  private:

    QString mName       ;    ///< Имя свойства
    double  mVal        ;    ///< Значение свойства
    QString mDescription;    ///< Описание смысла
    QString mUnitName   ;    ///< Единицы измерения
};

class TPropertyContainerDouble
{
  public:
    TPropertyContainerDouble () {Clear ();}
   ~TPropertyContainerDouble () {Clear ();}

    /// \brief Clear
    /// Очищает контейнер (удаляет все свойства)
    void   Clear () {mData.clear ();}

    /// \brief Count
    /// Возвращает число имеющихся свойств
    /// \return Число свойств
    int    Count () const {return mData.count ();}

    /// \brief Add
    /// Добавляет новое свойство с заданными именем и другими характеристиками.
    /// Если свойство с таким именем уже существует, то поведение будет зависеть
    /// от значения параметра aReplaceFlag. При aReplaceFlag == true, параметры
    /// существующего поля будут переписаны новыми, иначе никаких действий не
    /// будет произведено.
    /// \param aName - имя свойства
    /// \param aVal - числовое значение свойства
    /// \param aDescription - описание смысла
    /// \param aUnitName - единицы измерения
    /// \param aReplaceFlag - признак перезаписи при наличии уже существующего
    ///        одноимённого свойства
    void Add (QString aName, double aVal, QString aDescription = QString(""), QString aUnitName = QString(""), bool aReplaceFlag = false)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (!found)
        {
            TPropertyDouble property (aName, aVal, aDescription, aUnitName);
            mData.append (property);
        }
        else if (aReplaceFlag)
        {
            mData[idx].SetData (aName, aVal, aDescription, aUnitName);
        }
        else return;
    }

    /// \brief Del
    /// Удаляет свойство с заданными именем.
    /// Если свойство с таким именем уже существует, то оно будет удалено,
    /// если такого свойства нет, то действий произведено не будет.
    /// Если почему-то свойств с таким именем оказалось несколько, то
    /// будут удалены они все.
    /// \param aName - имя свойства
    void Del (QString aName)
    {
        // sddf
        int i=0;
        int iter_max = mData.count();
        for (int iter=0; iter<iter_max; iter++)
        {
            if (i >= mData.count()) break;

            QString name = mData.at(i).GetName ();
            if (name != aName) i++;
            else               mData.removeAt (i);
        }

        return;
    }

    /// \brief Get
    /// Считать все данные свойства с заданным именем.
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aName - имя свойства
    /// \param aVal (output) - числовое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что своство с заданным именем в контейнере найдено
    bool Get (QString aName, double &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyDouble property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief Get
    /// Считать все данные свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \param aName (output) - имя свойства
    /// \param aVal (output) - числовое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что свойство с заданным индексом в контейнере найдено
    bool Get (int aIdx, QString &aName, double &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            aName        = mData.at(idx).GetName        ();
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyDouble property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief GetNameByIdx
    /// Считать имя свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет QString ()
    QString GetNameByIdx (int aIdx)
    {
        bool found = false;
        if ((aIdx >= 0) && (aIdx < mData.count())) found = true ;
        if (found) return mData.at(aIdx).GetName ();
        else       return QString ();
    }

    /// \brief HasProperty
    /// Возвращает признак наличия в контейнере свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия свойства с именем, заданным через aName
    bool HasProperty (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        return found;
    }

    /// \brief SetVal
    /// Записывает числовое значение в свойство с заданным именем.
    /// Если свойство с заданным именем в контейнере отсутствует, то
    /// поведение определяется значением параметра aCreateIfNoExist.
    /// При aCreateIfNoExist == true, в контейнер будет добавлено
    /// новое свойство с указанным именем. Ему будет присвоено заданное
    /// числовое значение, а остальные параметры - по умолчанию.
    /// Если же aCreateIfNoExist не установлено, то никаких действий
    /// с отсутствующим свойством производиться не будет.
    /// \param aName - имя свойства
    /// \param aVal - числовое значение
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void   SetVal (QString aName, double aVal, bool aCreateIfNoExist = true)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            mData[idx].SetVal (aVal);
        }
        else if (aCreateIfNoExist)
        {
            Add (aName, aVal);
        }
        else return;
    }

    /// \brief SetValWithVoidCheck
    /// Задаёт значение свойства с указанным именем. Если же задаётся пустое
    /// значение (отсутствие значения, NaN), то свойство с таким именем
    /// удаляется из контейнера
    /// \param aName - имя свойства
    /// \param aVal - значение типа double (в том числе и MaM)
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void SetValWithVoidCheck (QString aName, double aVal, bool aCreateIfNoExist = true)
    {
        if (TVoidValueWork::HasValue (aVal)) SetVal (aName, aVal, aCreateIfNoExist);
        else                                 Del    (aName);
    }

    /// \brief GetVal
    /// Считывание числового значения свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Числовое значение свойства. Если свойство с заданным именем
    ///         отсутствует, то будет возвращено значение nan (то есть,
    ///         функция TVoidValueWork::HasValue от него будет возвращать false)
    double GetVal (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return TVoidValueWork::GetValue ();
        }
    }

    /// \brief GetVal
    /// Считывание числового значения свойства по заданному индексу во внутреннем хранилище
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \return Числовое значение свойства. Если свойство с заданным индексом
    ///         отсутствует, то будет возвращено значение nan (то есть,
    ///         функция TVoidValueWork::HasValue от него будет возвращать false)
    double GetVal (int aIdx) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return TVoidValueWork::GetValue ();
        }
    }

    /// \brief HasVal
    /// Возвращает признак наличия в контейнере числового значения для
    /// свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия числового значения для свойства с именем,
    ///         заданным через aName
    bool HasVal (QString aName) const
    {
//      double val = GetVal (aName);
//      return TVoidValueWork::HasValue (val);
        bool found = false;
        int idx = -1;
        FindByName (aName, found, idx);
        return (found);
    }

  private:

    /// \brief FindByName
    /// Поиск свойства в контейнере по заданному имени
    /// \param aName - имя свойства
    /// \param aFound (output) - признак того, что свойство с заданным именем
    ///        в контейнере содержится
    /// \param aIdx (output) - индекс свойства во внутреннем хранилище. Если
    ///        свойство с заданным именем отсутствует, то будет установлено
    ///        значение -1
    void  FindByName (QString aName, bool &aFound, int &aIdx) const
    {
        aFound = false;
        aIdx   = -1;
        for (int i=0; i<mData.count(); i++)
        {
            if (mData.at(i).GetName() == aName)
            {
                aFound = true ;
                aIdx   = i;
                return;
            }
        }
    }

    /// \brief mData - внутреннее хранилище свойств
    QList <TPropertyDouble> mData;
};



/*------------------------------------------------------------------*/
/** @brief The TPropertyInt class
 * Свойство типа int. Это свойство будет использоваться в
 * контейнерах свойств различных классов.
 * Дело в том, что в процессе развития программы оказалось, что
 * почти в каждом из основных классов возникает необходимость
 * добавления новых свойств. Первоначально это требовало переделки
 * структуры БД и переписывания классов. Потом в БД (начиная с
 * версии 2.0) были введены поля JSDATA, где в формате JSON могут
 * храниться любые свойства в любом количестве без переделки
 * структуры БД. Теперь же, чтобы избежать необходимости править
 * классы при добавлении свойств, к имеющимся свойствам будет
 * добавлен контейнер свойств (см. шаблон проектирования
 * Property Container). Все новые свойства будут добавляться уже в
 * него.
 * Так как свойства имеют различный тип, решено сделать несколько
 * контейнеров свойств, каждый для своего типа (QString, double и т.д.)
<!----------------------------------------------------------------->*/
class TPropertyInt
{
  public:

    TPropertyInt () {Clear ();}
    TPropertyInt (QString aName, int aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        SetData (aName, aVal, aDescription, aUnitName);
    }
   ~TPropertyInt () {Clear ();}

    void Clear ()
    {
        mName        = QString ("");
        mVal         = -1;                      // !!!ATT!!! в будущем заменить на константу
        mDescription = QString ("");
        mUnitName    = QString ("");
    }
    void SetData (QString aName, int aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        mName        = aName       ;
        mVal         = aVal        ;
        mDescription = aDescription;
        mUnitName    = aUnitName   ;
    }
    void GetData (QString &aName, int &aVal, QString &aDescription, QString &aUnitName)
    {
        aName        = mName       ;
        aVal         = mVal        ;
        aDescription = mDescription;
        aUnitName    = mUnitName   ;
    }
    void SetVal (int aVal)
    {
        mVal         = aVal        ;
    }
    int GetVal () const {return mVal;}

    QString GetName        () const {return mName       ;}
    QString GetDescription () const {return mDescription;}
    QString GetUnitName    () const {return mUnitName   ;}

  private:

    QString mName       ;    ///< Имя свойства
    int     mVal        ;    ///< Значение свойства
    QString mDescription;    ///< Описание смысла
    QString mUnitName   ;    ///< Единицы измерения
};

class TPropertyContainerInt
{
  public:
    TPropertyContainerInt () {Clear ();}
   ~TPropertyContainerInt () {Clear ();}

    /// \brief Clear
    /// Очищает контейнер (удаляет все свойства)
    void   Clear () {mData.clear ();}

    /// \brief Count
    /// Возвращает число имеющихся свойств
    /// \return Число свойств
    int    Count () const {return mData.count ();}

    /// \brief Add
    /// Добавляет новое свойство с заданными именем и другими характеристиками.
    /// Если свойство с таким именем уже существует, то поведение будет зависеть
    /// от значения параметра aReplaceFlag. При aReplaceFlag == true, параметры
    /// существующего поля будут переписаны новыми, иначе никаких действий не
    /// будет произведено.
    /// \param aName - имя свойства
    /// \param aVal - числовое значение свойства
    /// \param aDescription - описание смысла
    /// \param aUnitName - единицы измерения
    /// \param aReplaceFlag - признак перезаписи при наличии уже существующего
    ///        одноимённого свойства
    void Add (QString aName, int aVal, QString aDescription = QString(""), QString aUnitName = QString(""), bool aReplaceFlag = false)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (!found)
        {
            TPropertyInt property (aName, aVal, aDescription, aUnitName);
            mData.append (property);
        }
        else if (aReplaceFlag)
        {
            mData[idx].SetData (aName, aVal, aDescription, aUnitName);
        }
        else return;
    }

    /// \brief Get
    /// Считать все данные свойства с заданным именем.
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aName - имя свойства
    /// \param aVal (output) - числовое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что своство с заданным именем в контейнере найдено
    bool Get (QString aName, int &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyInt property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief Get
    /// Считать все данные свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \param aName (output) - имя свойства
    /// \param aVal (output) - числовое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что свойство с заданным индексом в контейнере найдено
    bool Get (int aIdx, QString &aName, int &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            aName        = mData.at(idx).GetName        ();
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyInt property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief GetNameByIdx
    /// Считать имя свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет QString ()
    QString GetNameByIdx (int aIdx)
    {
        bool found = false;
        if ((aIdx >= 0) && (aIdx < mData.count())) found = true ;
        if (found) return mData.at(aIdx).GetName ();
        else       return QString ();
    }


    /// \brief HasProperty
    /// Возвращает признак наличия в контейнере свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия свойства с именем, заданным через aName
    bool HasProperty (QString aName)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        return found;
    }

    /// \brief SetVal
    /// Записывает числовое значение в свойство с заданным именем.
    /// Если свойство с заданным именем в контейнере отсутствует, то
    /// поведение определяется значением параметра aCreateIfNoExist.
    /// При aCreateIfNoExist == true, в контейнер будет добавлено
    /// новое свойство с указанным именем. Ему будет присвоено заданное
    /// числовое значение, а остальные параметры - по умолчанию.
    /// Если же aCreateIfNoExist не установлено, то никаких действий
    /// с отсутствующим свойством производиться не будет.
    /// \param aName - имя свойства
    /// \param aVal - числовое значение
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void   SetVal (QString aName, int aVal, bool aCreateIfNoExist = true)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            mData[idx].SetVal (aVal);
        }
        else if (aCreateIfNoExist)
        {
            Add (aName, aVal);
        }
        else return;
    }

    /// \brief GetVal
    /// Считывание числового значения свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Числовое значение свойства. Если свойство с заданным именем
    ///         отсутствует, то будет возвращено значение -1
    int GetVal (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
//          return TVoidValueWork::GetValue ();
            return -1;
        }
    }

    /// \brief GetVal
    /// Считывание числового значения свойства по заданному индексу во внутреннем хранилище
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \return Числовое значение свойства. Если свойство с заданным индексом
    ///         отсутствует, то будет возвращено значение -1
    int GetVal (int aIdx) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
//          return TVoidValueWork::GetValue ();
            return -1;
        }
    }

    /// \brief HasVal
    /// Возвращает признак наличия в контейнере числового значения для
    /// свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия числового значения для свойства с именем,
    ///         заданным через aName
    bool HasVal (QString aName) const
    {
//      int val = GetVal (aName);
//      return TVoidValueWork::HasValue (val);
        bool found = false;
        int idx = -1;
        FindByName (aName, found, idx);
        int val = GetVal (aName);
        return (found && TVoidValueWork::HasValue (val));
    }

    friend bool operator== (const TPropertyContainerInt &arg1, const TPropertyContainerInt &arg2);
    friend bool operator!= (const TPropertyContainerInt &arg1, const TPropertyContainerInt &arg2);

  private:

    /// \brief FindByName
    /// Поиск свойства в контейнере по заданному имени
    /// \param aName - имя свойства
    /// \param aFound (output) - признак того, что свойство с заданным именем
    ///        в контейнере содержится
    /// \param aIdx (output) - индекс свойства во внутреннем хранилище. Если
    ///        свойство с заданным именем отсутствует, то будет установлено
    ///        значение -1
    void  FindByName (QString aName, bool &aFound, int &aIdx) const
    {
        aFound = false;
        aIdx   = -1;
        for (int i=0; i<mData.count(); i++)
        {
            if (mData.at(i).GetName() == aName)
            {
                aFound = true ;
                aIdx   = i;
                return;
            }
        }
    }

    /// \brief mData - внутреннее хранилище свойств
    QList <TPropertyInt> mData;
};



/*------------------------------------------------------------------*/
/** @brief The TPropertyString class
 * Свойство типа QString. Это свойство будет использоваться в
 * контейнерах свойств различных классов.
 * Дело в том, что в процессе развития программы оказалось, что
 * почти в каждом из основных классов возникает необходимость
 * добавления новых свойств. Первоначально это требовало переделки
 * структуры БД и переписывания классов. Потом в БД (начиная с
 * версии 2.0) были введены поля JSDATA, где в формате JSON могут
 * храниться любые свойства в любом количестве без переделки
 * структуры БД. Теперь же, чтобы избежать необходимости править
 * классы при добавлении свойств, к имеющимся свойствам будет
 * добавлен контейнер свойств (см. шаблон проектирования
 * Property Container). Все новые свойства будут добавляться уже в
 * него.
 * Так как свойства имеют различный тип, решено сделать несколько
 * контейнеров свойств, каждый для своего типа (QString, double и т.д.)
<!----------------------------------------------------------------->*/
class TPropertyString
{
  public:

    TPropertyString () {Clear ();}
    TPropertyString (QString aName, QString aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        SetData (aName, aVal, aDescription, aUnitName);
    }
   ~TPropertyString () {Clear ();}

    void Clear ()
    {
        mName        = QString ("");
        mVal         = QString ();
        mDescription = QString ("");
        mUnitName    = QString ("");
    }
    void SetData (QString aName, QString aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        mName        = aName       ;
        mVal         = aVal        ;
        mDescription = aDescription;
        mUnitName    = aUnitName   ;
    }
    void GetData (QString &aName, QString &aVal, QString &aDescription, QString &aUnitName)
    {
        aName        = mName       ;
        aVal         = mVal        ;
        aDescription = mDescription;
        aUnitName    = mUnitName   ;
    }
    void SetVal (QString aVal)
    {
        mVal         = aVal        ;
    }
    QString GetVal () const {return mVal;}

    QString GetName        () const {return mName       ;}
    QString GetDescription () const {return mDescription;}
    QString GetUnitName    () const {return mUnitName   ;}

  private:

    QString mName       ;    ///< Имя свойства
    QString mVal        ;    ///< Значение свойства
    QString mDescription;    ///< Описание смысла
    QString mUnitName   ;    ///< Единицы измерения
};

class TPropertyContainerString
{
  public:
    TPropertyContainerString () {Clear ();}
   ~TPropertyContainerString () {Clear ();}

    /// \brief Clear
    /// Очищает контейнер (удаляет все свойства)
    void   Clear () {mData.clear ();}

    /// \brief Count
    /// Возвращает число имеющихся свойств
    /// \return Число свойств
    int    Count () const {return mData.count ();}

    /// \brief Add
    /// Добавляет новое свойство с заданными именем и другими характеристиками.
    /// Если свойство с таким именем уже существует, то поведение будет зависеть
    /// от значения параметра aReplaceFlag. При aReplaceFlag == true, параметры
    /// существующего поля будут переписаны новыми, иначе никаких действий не
    /// будет произведено.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение свойства
    /// \param aDescription - описание смысла
    /// \param aUnitName - единицы измерения
    /// \param aReplaceFlag - признак перезаписи при наличии уже существующего
    ///        одноимённого свойства
    void Add (QString aName, QString aVal, QString aDescription = QString(""), QString aUnitName = QString(""), bool aReplaceFlag = false)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (!found)
        {
            TPropertyString property (aName, aVal, aDescription, aUnitName);
            mData.append (property);
        }
        else if (aReplaceFlag)
        {
            mData[idx].SetData (aName, aVal, aDescription, aUnitName);
        }
        else return;
    }

    /// \brief Get
    /// Считать все данные свойства с заданным именем.
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aName - имя свойства
    /// \param aVal (output) - строковое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что своство с заданным именем в контейнере найдено
    bool Get (QString aName, QString &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyString property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief Get
    /// Считать все данные свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \param aName (output) - имя свойства
    /// \param aVal (output) - строковое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что свойство с заданным индексом в контейнере найдено
    bool Get (int aIdx, QString &aName, QString &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            aName        = mData.at(idx).GetName        ();
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyString property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief GetNameByIdx
    /// Считать имя свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет QString ()
    QString GetNameByIdx (int aIdx)
    {
        bool found = false;
        if ((aIdx >= 0) && (aIdx < mData.count())) found = true ;
        if (found) return mData.at(aIdx).GetName ();
        else       return QString ();
    }

    /// \brief HasProperty
    /// Возвращает признак наличия в контейнере свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия свойства с именем, заданным через aName
    bool HasProperty (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        return found;
    }

    /// \brief SetVal
    /// Записывает строкового значение в свойство с заданным именем.
    /// Если свойство с заданным именем в контейнере отсутствует, то
    /// поведение определяется значением параметра aCreateIfNoExist.
    /// При aCreateIfNoExist == true, в контейнер будет добавлено
    /// новое свойство с указанным именем. Ему будет присвоено заданное
    /// строковое значение, а остальные параметры - по умолчанию.
    /// Если же aCreateIfNoExist не установлено, то никаких действий
    /// с отсутствующим свойством производиться не будет.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void   SetVal (QString aName, QString aVal, bool aCreateIfNoExist = true)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            mData[idx].SetVal (aVal);
        }
        else if (aCreateIfNoExist)
        {
            Add (aName, aVal);
        }
        else return;
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Строковое значение свойства. Если свойство с заданным именем
    ///         отсутствует, то будет возвращено значение QString()
    QString GetVal (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return QString();
        }
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства по заданному индексу во внутреннем хранилище
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \return Строковое значение свойства. Если свойство с заданным индексом
    ///         отсутствует, то будет возвращено значение QString()
    QString GetVal (int aIdx) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return QString();
        }
    }

    /// \brief HasVal
    /// Возвращает признак наличия в контейнере строкового значения для
    /// свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия строкового значения для свойства с именем,
    ///         заданным через aName
    bool HasVal (QString aName) const
    {
//      QString val = GetVal (aName);
//      return ((val != QString()) /*&& (val != QString("")) && (val.size() > 0)*/);
        bool found = false;
        int idx = -1;
        FindByName (aName, found, idx);
        QString val = GetVal (aName);
        return (found && (val != QString()));
    }

  private:

    /// \brief FindByName
    /// Поиск свойства в контейнере по заданному имени
    /// \param aName - имя свойства
    /// \param aFound (output) - признак того, что свойство с заданным именем
    ///        в контейнере содержится
    /// \param aIdx (output) - индекс свойства во внутреннем хранилище. Если
    ///        свойство с заданным именем отсутствует, то будет установлено
    ///        значение -1
    void  FindByName (QString aName, bool &aFound, int &aIdx) const
    {
        aFound = false;
        aIdx   = -1;
        for (int i=0; i<mData.count(); i++)
        {
            if (mData.at(i).GetName() == aName)
            {
                aFound = true ;
                aIdx   = i;
                return;
            }
        }
    }

    /// \brief mData - внутреннее хранилище свойств
    QList <TPropertyString> mData;
};


/*------------------------------------------------------------------*/
/** @brief The TPropertyBool class
 * Свойство типа bool. Это свойство будет использоваться в
 * контейнерах свойств различных классов.
 * Дело в том, что в процессе развития программы оказалось, что
 * почти в каждом из основных классов возникает необходимость
 * добавления новых свойств. Первоначально это требовало переделки
 * структуры БД и переписывания классов. Потом в БД (начиная с
 * версии 2.0) были введены поля JSDATA, где в формате JSON могут
 * храниться любые свойства в любом количестве без переделки
 * структуры БД. Теперь же, чтобы избежать необходимости править
 * классы при добавлении свойств, к имеющимся свойствам будет
 * добавлен контейнер свойств (см. шаблон проектирования
 * Property Container). Все новые свойства будут добавляться уже в
 * него.
 * Так как свойства имеют различный тип, решено сделать несколько
 * контейнеров свойств, каждый для своего типа (QString, double и т.д.)
<!----------------------------------------------------------------->*/
class TPropertyBool
{
  public:

    TPropertyBool () {Clear ();}
    TPropertyBool (QString aName, bool aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        SetData (aName, aVal, aDescription, aUnitName);
    }
   ~TPropertyBool () {Clear ();}

    void Clear ()
    {
        mName        = QString ("");
        mVal         = false;
        mDescription = QString ("");
        mUnitName    = QString ("");
    }
    void SetData (QString aName, bool aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        mName        = aName       ;
        mVal         = aVal        ;
        mDescription = aDescription;
        mUnitName    = aUnitName   ;
    }
    void GetData (QString &aName, bool &aVal, QString &aDescription, QString &aUnitName)
    {
        aName        = mName       ;
        aVal         = mVal        ;
        aDescription = mDescription;
        aUnitName    = mUnitName   ;
    }
    void SetVal (bool aVal)
    {
        mVal         = aVal        ;
    }
    bool GetVal () const {return mVal;}

    QString GetName        () const {return mName       ;}
    QString GetDescription () const {return mDescription;}
    QString GetUnitName    () const {return mUnitName   ;}

  private:

    QString mName       ;    ///< Имя свойства
    bool    mVal        ;    ///< Значение свойства
    QString mDescription;    ///< Описание смысла
    QString mUnitName   ;    ///< Единицы измерения
};

class TPropertyContainerBool
{
  public:
    TPropertyContainerBool () {Clear ();}
   ~TPropertyContainerBool () {Clear ();}

    /// \brief Clear
    /// Очищает контейнер (удаляет все свойства)
    void   Clear () {mData.clear ();}

    /// \brief Count
    /// Возвращает число имеющихся свойств
    /// \return Число свойств
    int    Count () const {return mData.count ();}

    /// \brief Add
    /// Добавляет новое свойство с заданными именем и другими характеристиками.
    /// Если свойство с таким именем уже существует, то поведение будет зависеть
    /// от значения параметра aReplaceFlag. При aReplaceFlag == true, параметры
    /// существующего поля будут переписаны новыми, иначе никаких действий не
    /// будет произведено.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение свойства
    /// \param aDescription - описание смысла
    /// \param aUnitName - единицы измерения
    /// \param aReplaceFlag - признак перезаписи при наличии уже существующего
    ///        одноимённого свойства
    void Add (QString aName, bool aVal, QString aDescription = QString(""), QString aUnitName = QString(""), bool aReplaceFlag = false)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (!found)
        {
            TPropertyBool property (aName, aVal, aDescription, aUnitName);
            mData.append (property);
        }
        else if (aReplaceFlag)
        {
            mData[idx].SetData (aName, aVal, aDescription, aUnitName);
        }
        else return;
    }

    /// \brief Get
    /// Считать все данные свойства с заданным именем.
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aName - имя свойства
    /// \param aVal (output) - строковое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что своство с заданным именем в контейнере найдено
    bool Get (QString aName, bool &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyBool property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief Get
    /// Считать все данные свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \param aName (output) - имя свойства
    /// \param aVal (output) - булево значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что свойство с заданным индексом в контейнере найдено
    bool Get (int aIdx, QString &aName, bool &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            aName        = mData.at(idx).GetName        ();
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyBool property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief GetNameByIdx
    /// Считать имя свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет QString ()
    QString GetNameByIdx (int aIdx)
    {
        bool found = false;
        if ((aIdx >= 0) && (aIdx < mData.count())) found = true ;
        if (found) return mData.at(aIdx).GetName ();
        else       return QString ();
    }

    /// \brief HasProperty
    /// Возвращает признак наличия в контейнере свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия свойства с именем, заданным через aName
    bool HasProperty (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        return found;
    }

    /// \brief SetVal
    /// Записывает строкового значение в свойство с заданным именем.
    /// Если свойство с заданным именем в контейнере отсутствует, то
    /// поведение определяется значением параметра aCreateIfNoExist.
    /// При aCreateIfNoExist == true, в контейнер будет добавлено
    /// новое свойство с указанным именем. Ему будет присвоено заданное
    /// строковое значение, а остальные параметры - по умолчанию.
    /// Если же aCreateIfNoExist не установлено, то никаких действий
    /// с отсутствующим свойством производиться не будет.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void   SetVal (QString aName, bool aVal, bool aCreateIfNoExist = true)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            mData[idx].SetVal (aVal);
        }
        else if (aCreateIfNoExist)
        {
            Add (aName, aVal);
        }
        else return;
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Строковое значение свойства. Если свойство с заданным именем
    ///         отсутствует, то будет возвращено значение QString()
    bool GetVal (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return bool();
        }
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства по заданному индексу во внутреннем хранилище
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \return Строковое значение свойства. Если свойство с заданным индексом
    ///         отсутствует, то будет возвращено значение QString()
    bool GetVal (int aIdx) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return bool();
        }
    }

    /// \brief HasVal
    /// Возвращает признак наличия в контейнере строкового значения для
    /// свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия строкового значения для свойства с именем,
    ///         заданным через aName
    bool HasVal (QString aName) const
    {
//      bool val = GetVal (aName);
//      return ((val != QString()) /*&& (val != QString("")) && (val.size() > 0)*/);
        bool found = false;
        int idx = -1;
        FindByName (aName, found, idx);
        return (found);
    }

  private:

    /// \brief FindByName
    /// Поиск свойства в контейнере по заданному имени
    /// \param aName - имя свойства
    /// \param aFound (output) - признак того, что свойство с заданным именем
    ///        в контейнере содержится
    /// \param aIdx (output) - индекс свойства во внутреннем хранилище. Если
    ///        свойство с заданным именем отсутствует, то будет установлено
    ///        значение -1
    void  FindByName (QString aName, bool &aFound, int &aIdx) const
    {
        aFound = false;
        aIdx   = -1;
        for (int i=0; i<mData.count(); i++)
        {
            if (mData.at(i).GetName() == aName)
            {
                aFound = true ;
                aIdx   = i;
                return;
            }
        }
    }

    /// \brief mData - внутреннее хранилище свойств
    QList <TPropertyBool> mData;
};


bool operator== (const TPropertyContainerDouble &arg1, const TPropertyContainerDouble &arg2);
bool operator!= (const TPropertyContainerDouble &arg1, const TPropertyContainerDouble &arg2);

bool operator== (const TPropertyContainerInt    &arg1, const TPropertyContainerInt    &arg2);
bool operator!= (const TPropertyContainerInt    &arg1, const TPropertyContainerInt    &arg2);

bool operator== (const TPropertyContainerString &arg1, const TPropertyContainerString &arg2);
bool operator!= (const TPropertyContainerString &arg1, const TPropertyContainerString &arg2);

bool operator== (const TPropertyContainerBool   &arg1, const TPropertyContainerBool   &arg2);
bool operator!= (const TPropertyContainerBool   &arg1, const TPropertyContainerBool   &arg2);


/*------------------------------------------------------------------*/
/** @brief The TPropertyUniversal class
 * Свойство произвольного типа. Это свойство будет использоваться в
 * контейнерах свойств различных классов.
 * Дело в том, что в процессе развития программы оказалось, что
 * почти в каждом из основных классов возникает необходимость
 * добавления новых свойств. Первоначально это требовало переделки
 * структуры БД и переписывания классов. Потом в БД (начиная с
 * версии 2.0) были введены поля JSDATA, где в формате JSON могут
 * храниться любые свойства в любом количестве без переделки
 * структуры БД. Теперь же, чтобы избежать необходимости править
 * классы при добавлении свойств, к имеющимся свойствам будет
 * добавлен контейнер свойств (см. шаблон проектирования
 * Property Container). Все новые свойства будут добавляться уже в
 * него.
 * Так как свойства имеют различный тип, решено сделать несколько
 * контейнеров свойств, каждый для своего типа (QString, double и т.д.)
<!----------------------------------------------------------------->*/
template <class T> class TPropertyUniversal
{
  public:

    TPropertyUniversal () {Clear ();}
    TPropertyUniversal (QString aName, T aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        SetData (aName, aVal, aDescription, aUnitName);
    }
   ~TPropertyUniversal () {Clear ();}

    void Clear ()
    {
        mName        = QString ("");
        mVal         = T ();
        mDescription = QString ("");
        mUnitName    = QString ("");
    }
    void SetData (QString aName, T aVal, QString aDescription = QString(""), QString aUnitName = QString(""))
    {
        mName        = aName       ;
        mVal         = aVal        ;
        mDescription = aDescription;
        mUnitName    = aUnitName   ;
    }
    void GetData (QString &aName, T &aVal, QString &aDescription, QString &aUnitName)
    {
        aName        = mName       ;
        aVal         = mVal        ;
        aDescription = mDescription;
        aUnitName    = mUnitName   ;
    }
    void SetVal (T aVal)
    {
        mVal         = aVal        ;
    }
    T GetVal () const {return mVal;}

    QString GetName        () const {return mName       ;}
    QString GetDescription () const {return mDescription;}
    QString GetUnitName    () const {return mUnitName   ;}

  private:

    QString mName       ;    ///< Имя свойства
    T       mVal        ;    ///< Значение свойства
    QString mDescription;    ///< Описание смысла
    QString mUnitName   ;    ///< Единицы измерения
};

template <class T> class TPropertyContainerUniversal
{
  public:
    TPropertyContainerUniversal () {Clear ();}
   ~TPropertyContainerUniversal () {Clear ();}

    /// \brief Clear
    /// Очищает контейнер (удаляет все свойства)
    void   Clear () {mData.clear ();}

    /// \brief Count
    /// Возвращает число имеющихся свойств
    /// \return Число свойств
    int    Count () const {return mData.count ();}

    /// \brief Add
    /// Добавляет новое свойство с заданными именем и другими характеристиками.
    /// Если свойство с таким именем уже существует, то поведение будет зависеть
    /// от значения параметра aReplaceFlag. При aReplaceFlag == true, параметры
    /// существующего поля будут переписаны новыми, иначе никаких действий не
    /// будет произведено.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение свойства
    /// \param aDescription - описание смысла
    /// \param aUnitName - единицы измерения
    /// \param aReplaceFlag - признак перезаписи при наличии уже существующего
    ///        одноимённого свойства
    void Add (QString aName, T aVal, QString aDescription = QString(""), QString aUnitName = QString(""), bool aReplaceFlag = false)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (!found)
        {
            TPropertyUniversal <T> property (aName, aVal, aDescription, aUnitName);
            mData.append (property);
        }
        else if (aReplaceFlag)
        {
            mData[idx].SetData (aName, aVal, aDescription, aUnitName);
        }
        else return;
    }

    /// \brief Get
    /// Считать все данные свойства с заданным именем.
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aName - имя свойства
    /// \param aVal (output) - строковое значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что своство с заданным именем в контейнере найдено
    bool Get (QString aName, T &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyBool property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief Get
    /// Считать все данные свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет false, а значения
    /// всех параметров будут установлены по умолчанию (кроме Name)
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \param aName (output) - имя свойства
    /// \param aVal (output) - булево значение
    /// \param aDescription (output) - описание смысла
    /// \param aUnitName (output) - единицы измерения
    /// \return признак того, что свойство с заданным индексом в контейнере найдено
    bool Get (int aIdx, QString &aName, T &aVal, QString &aDescription, QString &aUnitName) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            aName        = mData.at(idx).GetName        ();
            aVal         = mData.at(idx).GetVal         ();
            aDescription = mData.at(idx).GetDescription ();
            aUnitName    = mData.at(idx).GetUnitName    ();
            return true;
        }
        else
        {
            TPropertyUniversal <T> property;
//          aName        = property.GetName        ();
            aVal         = property.GetVal         ();
            aDescription = property.GetDescription ();
            aUnitName    = property.GetUnitName    ();
            return false;
        }
    }

    /// \brief GetNameByIdx
    /// Считать имя свойства по заданному индексу во внутреннем хранилище
    /// Если такого свойства в контейнере нет, то результат будет QString ()
    QString GetNameByIdx (int aIdx)
    {
        bool found = false;
        if ((aIdx >= 0) && (aIdx < mData.count())) found = true ;
        if (found) return mData(aIdx).GetName ();
        else       return QString ();
    }

    /// \brief HasProperty
    /// Возвращает признак наличия в контейнере свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия свойства с именем, заданным через aName
    bool HasProperty (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        return found;
    }

    /// \brief SetVal
    /// Записывает строкового значение в свойство с заданным именем.
    /// Если свойство с заданным именем в контейнере отсутствует, то
    /// поведение определяется значением параметра aCreateIfNoExist.
    /// При aCreateIfNoExist == true, в контейнер будет добавлено
    /// новое свойство с указанным именем. Ему будет присвоено заданное
    /// строковое значение, а остальные параметры - по умолчанию.
    /// Если же aCreateIfNoExist не установлено, то никаких действий
    /// с отсутствующим свойством производиться не будет.
    /// \param aName - имя свойства
    /// \param aVal - строковое значение
    /// \param aCreateIfNoExist - признак создания свойства с заданным
    ///        именем, если в контейнере такого ещё нет
    void   SetVal (QString aName, T aVal, bool aCreateIfNoExist = true)
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            mData[idx].SetVal (aVal);
        }
        else if (aCreateIfNoExist)
        {
            Add (aName, aVal);
        }
        else return;
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Строковое значение свойства. Если свойство с заданным именем
    ///         отсутствует, то будет возвращено значение QString()
    T GetVal (QString aName) const
    {
        bool found;
        int  idx  ;
        FindByName (aName, found, idx);
        if (found)
        {
            TPropertyUniversal <T> t = mData.at(idx);
            T val = t.GetVal ();
            return val;
        }
        else
        {
            return T();
        }
    }

    /// \brief GetVal
    /// Считывание строкового значения свойства по заданному индексу во внутреннем хранилище
    /// \param aIdx - заданный индекс свойства во внутреннем хранилище
    /// \return Строковое значение свойства. Если свойство с заданным индексом
    ///         отсутствует, то будет возвращено значение QString()
    T GetVal (int aIdx) const
    {
        bool found = false;
        int  idx   = aIdx ;
        if ((idx >= 0) && (idx < mData.count())) found = true ;
        if (found)
        {
            return mData.at(idx).GetVal();
        }
        else
        {
            return T();
        }
    }

    /// \brief HasVal
    /// Возвращает признак наличия в контейнере строкового значения для
    /// свойства с заданным именем
    /// \param aName - имя свойства
    /// \return Признак наличия строкового значения для свойства с именем,
    ///         заданным через aName
    bool HasVal (QString aName) const
    {
//      T val = GetVal (aName);
//      return ((val != T()) /*&& (val != QString("")) && (val.size() > 0)*/);
        bool found = false;
        int idx = -1;
        FindByName (aName, found, idx);
        T val = GetVal (aName);
        return (found /*&& (val != T())*/);
    }

  private:

    /// \brief FindByName
    /// Поиск свойства в контейнере по заданному имени
    /// \param aName - имя свойства
    /// \param aFound (output) - признак того, что свойство с заданным именем
    ///        в контейнере содержится
    /// \param aIdx (output) - индекс свойства во внутреннем хранилище. Если
    ///        свойство с заданным именем отсутствует, то будет установлено
    ///        значение -1
    void  FindByName (QString aName, bool &aFound, int &aIdx) const
    {
        aFound = false;
        aIdx   = -1;
        for (int i=0; i<mData.count(); i++)
        {
            if (mData.at(i).GetName() == aName)
            {
                aFound = true ;
                aIdx   = i;
                return;
            }
        }
    }

    /// \brief mData - внутреннее хранилище свойств
    QList <TPropertyUniversal <T> > mData;
};

template <class T> bool operator== (const TPropertyUniversal <T> &arg1, const TPropertyUniversal <T> &arg2);
template <class T> bool operator!= (const TPropertyUniversal <T> &arg1, const TPropertyUniversal <T> &arg2);

template <class T> bool operator== (const TPropertyContainerUniversal <T> &arg1, const TPropertyContainerUniversal <T> &arg2);
template <class T> bool operator!= (const TPropertyContainerUniversal <T> &arg1, const TPropertyContainerUniversal <T> &arg2);

#endif /*__PROPERTY_CONTAINER__*/

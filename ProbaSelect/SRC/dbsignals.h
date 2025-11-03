#ifndef DBSIGNALS_H
#define DBSIGNALS_H

#include <QtCore>
#include <QWidget>

#include "dbtablestruct.h"

/*------------------------------------------------------------------*/
/** @class Класс DBSignals предназначен для передачи из Plugin
 *         сигналов о различных событиях базы данных
 */
class TDBSignals : public QObject
{
Q_OBJECT
public:
    explicit TDBSignals (               ) : QObject(0     ) {}
    explicit TDBSignals (QWidget *parent) : QObject(parent) {}
            ~TDBSignals (               )                   {}
signals:
/*
    SignalDBOpened (); ///< Сигнал о том, что произошло открытие базы данных
    SignalDBClosed (); ///< Сигнал о том, что произошло закрытие базы данных
*/
//    SignalDataOpened ();
//    SignalDataClosed ();

//    SignalAddedRecObject      ();
//    SignalAddedRecSkvazhina   ();
//    SignalAddedRecProba       ();
//    SignalAddedRecObrazec     ();

//    SignalDeletedRecObject    ();
//    SignalDeletedRecSkvazhini ();
//    SignalDeletedRecProba     ();
//    SignalDeletedRecObrazec   ();

//    SignalUpdatedRecObject    ();
//    SignalUpdatedRecSkvazhini ();
//    SignalUpdatedRecProba     ();
//    SignalUpdatedRecObrazec   ();

//    SignalReadedRecObject     ();
//    SignalReadedRecSkvazhini  ();
//    SignalReadedRecProba      ();
//    SignalReadedRecObrazec    ();
///*
//    SignalTreeModelOpened (); ///< Сигнал о том, что была открыта (переоткрыта) древовидная модель
//    SignalTreeModelClosed (); ///< Сигнал о том, что была закрыта               древовидная модель
//*/
//    SignalDataChangedObject    ();
//    SignalDataChangedSkvazhini ();
//    SignalDataChangedProba     ();
//    SignalDataChangedObrazec   ();

//    SignalItemSelected ();
//    SignalItemSelectedObject    (const TDBTableRecordObject    &);
//    SignalItemSelectedSkvazhina (const TDBTableRecordSkvazhina &);
//    SignalItemSelectedProba     (const TDBTableRecordProba     &);
//    SignalItemSelectedObrazec   (const TDBTableRecordObrazec   &);

private:
    int tmp;
};


#endif // DBSIGNALS_H

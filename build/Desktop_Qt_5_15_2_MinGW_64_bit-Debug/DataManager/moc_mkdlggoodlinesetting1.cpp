/****************************************************************************
** Meta object code from reading C++ file 'mkdlggoodlinesetting1.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/mkdlggoodlinesetting1.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mkdlggoodlinesetting1.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MKDlgGoodLineSetting1_t {
    QByteArrayData data[15];
    char stringdata0[190];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MKDlgGoodLineSetting1_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MKDlgGoodLineSetting1_t qt_meta_stringdata_MKDlgGoodLineSetting1 = {
    {
QT_MOC_LITERAL(0, 0, 21), // "MKDlgGoodLineSetting1"
QT_MOC_LITERAL(1, 22, 15), // "signalCalcRound"
QT_MOC_LITERAL(2, 38, 0), // ""
QT_MOC_LITERAL(3, 39, 1), // "c"
QT_MOC_LITERAL(4, 41, 2), // "fi"
QT_MOC_LITERAL(5, 44, 7), // "double*"
QT_MOC_LITERAL(6, 52, 3), // "pkR"
QT_MOC_LITERAL(7, 56, 18), // "sigLineCalcUsingKR"
QT_MOC_LITERAL(8, 75, 3), // "KR1"
QT_MOC_LITERAL(9, 79, 3), // "pfi"
QT_MOC_LITERAL(10, 83, 10), // "signalSave"
QT_MOC_LITERAL(11, 94, 7), // "kRCoint"
QT_MOC_LITERAL(12, 102, 30), // "on_pushButtonCalcRound_clicked"
QT_MOC_LITERAL(13, 133, 29), // "on_pushButton_NewCalc_clicked"
QT_MOC_LITERAL(14, 163, 26) // "on_pushButton_Save_clicked"

    },
    "MKDlgGoodLineSetting1\0signalCalcRound\0"
    "\0c\0fi\0double*\0pkR\0sigLineCalcUsingKR\0"
    "KR1\0pfi\0signalSave\0kRCoint\0"
    "on_pushButtonCalcRound_clicked\0"
    "on_pushButton_NewCalc_clicked\0"
    "on_pushButton_Save_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MKDlgGoodLineSetting1[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    3,   44,    2, 0x06 /* Public */,
       7,    3,   51,    2, 0x06 /* Public */,
      10,    2,   58,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      12,    0,   63,    2, 0x08 /* Private */,
      13,    0,   64,    2, 0x08 /* Private */,
      14,    0,   65,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Int, QMetaType::Double, QMetaType::Double, 0x80000000 | 5,    3,    4,    6,
    QMetaType::Void, 0x80000000 | 5, 0x80000000 | 5, 0x80000000 | 5,    8,    9,    3,
    QMetaType::Void, 0x80000000 | 5, QMetaType::Int,    8,   11,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MKDlgGoodLineSetting1::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MKDlgGoodLineSetting1 *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: { int _r = _t->signalCalcRound((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2])),(*reinterpret_cast< double*(*)>(_a[3])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 1: _t->sigLineCalcUsingKR((*reinterpret_cast< double*(*)>(_a[1])),(*reinterpret_cast< double*(*)>(_a[2])),(*reinterpret_cast< double*(*)>(_a[3]))); break;
        case 2: _t->signalSave((*reinterpret_cast< double*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 3: _t->on_pushButtonCalcRound_clicked(); break;
        case 4: _t->on_pushButton_NewCalc_clicked(); break;
        case 5: _t->on_pushButton_Save_clicked(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = int (MKDlgGoodLineSetting1::*)(double , double , double * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MKDlgGoodLineSetting1::signalCalcRound)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (MKDlgGoodLineSetting1::*)(double * , double * , double * );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MKDlgGoodLineSetting1::sigLineCalcUsingKR)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (MKDlgGoodLineSetting1::*)(double * , int );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MKDlgGoodLineSetting1::signalSave)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MKDlgGoodLineSetting1::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_MKDlgGoodLineSetting1.data,
    qt_meta_data_MKDlgGoodLineSetting1,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MKDlgGoodLineSetting1::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MKDlgGoodLineSetting1::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MKDlgGoodLineSetting1.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int MKDlgGoodLineSetting1::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
int MKDlgGoodLineSetting1::signalCalcRound(double _t1, double _t2, double * _t3)
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
    return _t0;
}

// SIGNAL 1
void MKDlgGoodLineSetting1::sigLineCalcUsingKR(double * _t1, double * _t2, double * _t3)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t3))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void MKDlgGoodLineSetting1::signalSave(double * _t1, int _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

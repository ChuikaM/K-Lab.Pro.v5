/****************************************************************************
** Meta object code from reading C++ file 'database.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../ProbaSelect/SRC/database.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'database.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TDataBase_t {
    QByteArrayData data[20];
    char stringdata0[409];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TDataBase_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TDataBase_t qt_meta_stringdata_TDataBase = {
    {
QT_MOC_LITERAL(0, 0, 9), // "TDataBase"
QT_MOC_LITERAL(1, 10, 14), // "SignalDBOpened"
QT_MOC_LITERAL(2, 25, 0), // ""
QT_MOC_LITERAL(3, 26, 14), // "SignalDBClosed"
QT_MOC_LITERAL(4, 41, 20), // "SignalAddedRecObject"
QT_MOC_LITERAL(5, 62, 23), // "SignalAddedRecSkvazhina"
QT_MOC_LITERAL(6, 86, 19), // "SignalAddedRecProba"
QT_MOC_LITERAL(7, 106, 21), // "SignalAddedRecObrazec"
QT_MOC_LITERAL(8, 128, 22), // "SignalDeletedRecObject"
QT_MOC_LITERAL(9, 151, 25), // "SignalDeletedRecSkvazhini"
QT_MOC_LITERAL(10, 177, 21), // "SignalDeletedRecProba"
QT_MOC_LITERAL(11, 199, 23), // "SignalDeletedRecObrazec"
QT_MOC_LITERAL(12, 223, 22), // "SignalUpdatedRecObject"
QT_MOC_LITERAL(13, 246, 25), // "SignalUpdatedRecSkvazhini"
QT_MOC_LITERAL(14, 272, 21), // "SignalUpdatedRecProba"
QT_MOC_LITERAL(15, 294, 23), // "SignalUpdatedRecObrazec"
QT_MOC_LITERAL(16, 318, 21), // "SignalReadedRecObject"
QT_MOC_LITERAL(17, 340, 24), // "SignalReadedRecSkvazhini"
QT_MOC_LITERAL(18, 365, 20), // "SignalReadedRecProba"
QT_MOC_LITERAL(19, 386, 22) // "SignalReadedRecObrazec"

    },
    "TDataBase\0SignalDBOpened\0\0SignalDBClosed\0"
    "SignalAddedRecObject\0SignalAddedRecSkvazhina\0"
    "SignalAddedRecProba\0SignalAddedRecObrazec\0"
    "SignalDeletedRecObject\0SignalDeletedRecSkvazhini\0"
    "SignalDeletedRecProba\0SignalDeletedRecObrazec\0"
    "SignalUpdatedRecObject\0SignalUpdatedRecSkvazhini\0"
    "SignalUpdatedRecProba\0SignalUpdatedRecObrazec\0"
    "SignalReadedRecObject\0SignalReadedRecSkvazhini\0"
    "SignalReadedRecProba\0SignalReadedRecObrazec"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TDataBase[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      18,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  104,    2, 0x06 /* Public */,
       3,    0,  105,    2, 0x06 /* Public */,
       4,    0,  106,    2, 0x06 /* Public */,
       5,    0,  107,    2, 0x06 /* Public */,
       6,    0,  108,    2, 0x06 /* Public */,
       7,    0,  109,    2, 0x06 /* Public */,
       8,    0,  110,    2, 0x06 /* Public */,
       9,    0,  111,    2, 0x06 /* Public */,
      10,    0,  112,    2, 0x06 /* Public */,
      11,    0,  113,    2, 0x06 /* Public */,
      12,    0,  114,    2, 0x06 /* Public */,
      13,    0,  115,    2, 0x06 /* Public */,
      14,    0,  116,    2, 0x06 /* Public */,
      15,    0,  117,    2, 0x06 /* Public */,
      16,    0,  118,    2, 0x06 /* Public */,
      17,    0,  119,    2, 0x06 /* Public */,
      18,    0,  120,    2, 0x06 /* Public */,
      19,    0,  121,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,

       0        // eod
};

void TDataBase::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TDataBase *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: { int _r = _t->SignalDBOpened();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 1: { int _r = _t->SignalDBClosed();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 2: { int _r = _t->SignalAddedRecObject();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 3: { int _r = _t->SignalAddedRecSkvazhina();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 4: { int _r = _t->SignalAddedRecProba();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 5: { int _r = _t->SignalAddedRecObrazec();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 6: { int _r = _t->SignalDeletedRecObject();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 7: { int _r = _t->SignalDeletedRecSkvazhini();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 8: { int _r = _t->SignalDeletedRecProba();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 9: { int _r = _t->SignalDeletedRecObrazec();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 10: { int _r = _t->SignalUpdatedRecObject();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 11: { int _r = _t->SignalUpdatedRecSkvazhini();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 12: { int _r = _t->SignalUpdatedRecProba();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 13: { int _r = _t->SignalUpdatedRecObrazec();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 14: { int _r = _t->SignalReadedRecObject();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 15: { int _r = _t->SignalReadedRecSkvazhini();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 16: { int _r = _t->SignalReadedRecProba();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 17: { int _r = _t->SignalReadedRecObrazec();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDBOpened)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDBClosed)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalAddedRecObject)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalAddedRecSkvazhina)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalAddedRecProba)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalAddedRecObrazec)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDeletedRecObject)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDeletedRecSkvazhini)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDeletedRecProba)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalDeletedRecObrazec)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalUpdatedRecObject)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalUpdatedRecSkvazhini)) {
                *result = 11;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalUpdatedRecProba)) {
                *result = 12;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalUpdatedRecObrazec)) {
                *result = 13;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalReadedRecObject)) {
                *result = 14;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalReadedRecSkvazhini)) {
                *result = 15;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalReadedRecProba)) {
                *result = 16;
                return;
            }
        }
        {
            using _t = int (TDataBase::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBase::SignalReadedRecObrazec)) {
                *result = 17;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TDataBase::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_TDataBase.data,
    qt_meta_data_TDataBase,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TDataBase::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TDataBase::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TDataBase.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int TDataBase::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 18;
    }
    return _id;
}

// SIGNAL 0
int TDataBase::SignalDBOpened()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
    return _t0;
}

// SIGNAL 1
int TDataBase::SignalDBClosed()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
    return _t0;
}

// SIGNAL 2
int TDataBase::SignalAddedRecObject()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
    return _t0;
}

// SIGNAL 3
int TDataBase::SignalAddedRecSkvazhina()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
    return _t0;
}

// SIGNAL 4
int TDataBase::SignalAddedRecProba()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
    return _t0;
}

// SIGNAL 5
int TDataBase::SignalAddedRecObrazec()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
    return _t0;
}

// SIGNAL 6
int TDataBase::SignalDeletedRecObject()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
    return _t0;
}

// SIGNAL 7
int TDataBase::SignalDeletedRecSkvazhini()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
    return _t0;
}

// SIGNAL 8
int TDataBase::SignalDeletedRecProba()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
    return _t0;
}

// SIGNAL 9
int TDataBase::SignalDeletedRecObrazec()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
    return _t0;
}

// SIGNAL 10
int TDataBase::SignalUpdatedRecObject()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
    return _t0;
}

// SIGNAL 11
int TDataBase::SignalUpdatedRecSkvazhini()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
    return _t0;
}

// SIGNAL 12
int TDataBase::SignalUpdatedRecProba()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
    return _t0;
}

// SIGNAL 13
int TDataBase::SignalUpdatedRecObrazec()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 13, _a);
    return _t0;
}

// SIGNAL 14
int TDataBase::SignalReadedRecObject()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 14, _a);
    return _t0;
}

// SIGNAL 15
int TDataBase::SignalReadedRecSkvazhini()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 15, _a);
    return _t0;
}

// SIGNAL 16
int TDataBase::SignalReadedRecProba()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 16, _a);
    return _t0;
}

// SIGNAL 17
int TDataBase::SignalReadedRecObrazec()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 17, _a);
    return _t0;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

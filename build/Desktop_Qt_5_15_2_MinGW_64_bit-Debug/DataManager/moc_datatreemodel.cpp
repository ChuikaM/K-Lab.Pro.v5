/****************************************************************************
** Meta object code from reading C++ file 'datatreemodel.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/datatreemodel.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'datatreemodel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TDataBaseTreeModel_t {
    QByteArrayData data[9];
    char stringdata0[179];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TDataBaseTreeModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TDataBaseTreeModel_t qt_meta_stringdata_TDataBaseTreeModel = {
    {
QT_MOC_LITERAL(0, 0, 18), // "TDataBaseTreeModel"
QT_MOC_LITERAL(1, 19, 11), // "dataChanged"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 11), // "QModelIndex"
QT_MOC_LITERAL(4, 44, 23), // "SignalDataChangedObject"
QT_MOC_LITERAL(5, 68, 26), // "SignalDataChangedSkvazhini"
QT_MOC_LITERAL(6, 95, 22), // "SignalDataChangedProba"
QT_MOC_LITERAL(7, 118, 24), // "SignalDataChangedObrazec"
QT_MOC_LITERAL(8, 143, 35) // "SignalDataChangedExperimentMe..."

    },
    "TDataBaseTreeModel\0dataChanged\0\0"
    "QModelIndex\0SignalDataChangedObject\0"
    "SignalDataChangedSkvazhini\0"
    "SignalDataChangedProba\0SignalDataChangedObrazec\0"
    "SignalDataChangedExperimentMetaData"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TDataBaseTreeModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   44,    2, 0x06 /* Public */,
       4,    0,   49,    2, 0x06 /* Public */,
       5,    0,   50,    2, 0x06 /* Public */,
       6,    0,   51,    2, 0x06 /* Public */,
       7,    0,   52,    2, 0x06 /* Public */,
       8,    0,   53,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3, 0x80000000 | 3,    2,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void TDataBaseTreeModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TDataBaseTreeModel *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->dataChanged((*reinterpret_cast< QModelIndex(*)>(_a[1])),(*reinterpret_cast< QModelIndex(*)>(_a[2]))); break;
        case 1: _t->SignalDataChangedObject(); break;
        case 2: _t->SignalDataChangedSkvazhini(); break;
        case 3: _t->SignalDataChangedProba(); break;
        case 4: _t->SignalDataChangedObrazec(); break;
        case 5: _t->SignalDataChangedExperimentMetaData(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TDataBaseTreeModel::*)(QModelIndex , QModelIndex );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::dataChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TDataBaseTreeModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::SignalDataChangedObject)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (TDataBaseTreeModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::SignalDataChangedSkvazhini)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (TDataBaseTreeModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::SignalDataChangedProba)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (TDataBaseTreeModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::SignalDataChangedObrazec)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (TDataBaseTreeModel::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TDataBaseTreeModel::SignalDataChangedExperimentMetaData)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TDataBaseTreeModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractItemModel::staticMetaObject>(),
    qt_meta_stringdata_TDataBaseTreeModel.data,
    qt_meta_data_TDataBaseTreeModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TDataBaseTreeModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TDataBaseTreeModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TDataBaseTreeModel.stringdata0))
        return static_cast<void*>(this);
    return QAbstractItemModel::qt_metacast(_clname);
}

int TDataBaseTreeModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractItemModel::qt_metacall(_c, _id, _a);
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
void TDataBaseTreeModel::dataChanged(QModelIndex _t1, QModelIndex _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void TDataBaseTreeModel::SignalDataChangedObject()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void TDataBaseTreeModel::SignalDataChangedSkvazhini()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void TDataBaseTreeModel::SignalDataChangedProba()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void TDataBaseTreeModel::SignalDataChangedObrazec()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void TDataBaseTreeModel::SignalDataChangedExperimentMetaData()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
struct qt_meta_stringdata_TTreeSortFiltrModel_t {
    QByteArrayData data[1];
    char stringdata0[20];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TTreeSortFiltrModel_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TTreeSortFiltrModel_t qt_meta_stringdata_TTreeSortFiltrModel = {
    {
QT_MOC_LITERAL(0, 0, 19) // "TTreeSortFiltrModel"

    },
    "TTreeSortFiltrModel"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TTreeSortFiltrModel[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void TTreeSortFiltrModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject TTreeSortFiltrModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QSortFilterProxyModel::staticMetaObject>(),
    qt_meta_stringdata_TTreeSortFiltrModel.data,
    qt_meta_data_TTreeSortFiltrModel,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TTreeSortFiltrModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TTreeSortFiltrModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TTreeSortFiltrModel.stringdata0))
        return static_cast<void*>(this);
    return QSortFilterProxyModel::qt_metacast(_clname);
}

int TTreeSortFiltrModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QSortFilterProxyModel::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

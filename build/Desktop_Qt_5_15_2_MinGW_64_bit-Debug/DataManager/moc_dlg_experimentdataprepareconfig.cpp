/****************************************************************************
** Meta object code from reading C++ file 'dlg_experimentdataprepareconfig.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/dlg_experimentdataprepareconfig.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dlg_experimentdataprepareconfig.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DialogExperimentDataPrepareConfig_t {
    QByteArrayData data[11];
    char stringdata0[182];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DialogExperimentDataPrepareConfig_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DialogExperimentDataPrepareConfig_t qt_meta_stringdata_DialogExperimentDataPrepareConfig = {
    {
QT_MOC_LITERAL(0, 0, 33), // "DialogExperimentDataPrepareCo..."
QT_MOC_LITERAL(1, 34, 19), // "ShowCurrentSettings"
QT_MOC_LITERAL(2, 54, 0), // ""
QT_MOC_LITERAL(3, 55, 11), // "SaveAndExit"
QT_MOC_LITERAL(4, 67, 4), // "Exit"
QT_MOC_LITERAL(5, 72, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(6, 94, 27), // "on_btnDefaultValues_clicked"
QT_MOC_LITERAL(7, 122, 14), // "SlotAdjustSize"
QT_MOC_LITERAL(8, 137, 20), // "on_buttonBox_clicked"
QT_MOC_LITERAL(9, 158, 16), // "QAbstractButton*"
QT_MOC_LITERAL(10, 175, 6) // "button"

    },
    "DialogExperimentDataPrepareConfig\0"
    "ShowCurrentSettings\0\0SaveAndExit\0Exit\0"
    "on_pushButton_clicked\0on_btnDefaultValues_clicked\0"
    "SlotAdjustSize\0on_buttonBox_clicked\0"
    "QAbstractButton*\0button"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DialogExperimentDataPrepareConfig[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x08 /* Private */,
       3,    0,   50,    2, 0x08 /* Private */,
       4,    0,   51,    2, 0x08 /* Private */,
       5,    0,   52,    2, 0x08 /* Private */,
       6,    0,   53,    2, 0x08 /* Private */,
       7,    0,   54,    2, 0x08 /* Private */,
       8,    1,   55,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 9,   10,

       0        // eod
};

void DialogExperimentDataPrepareConfig::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DialogExperimentDataPrepareConfig *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->ShowCurrentSettings(); break;
        case 1: _t->SaveAndExit(); break;
        case 2: _t->Exit(); break;
        case 3: _t->on_pushButton_clicked(); break;
        case 4: _t->on_btnDefaultValues_clicked(); break;
        case 5: _t->SlotAdjustSize(); break;
        case 6: _t->on_buttonBox_clicked((*reinterpret_cast< QAbstractButton*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractButton* >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DialogExperimentDataPrepareConfig::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_DialogExperimentDataPrepareConfig.data,
    qt_meta_data_DialogExperimentDataPrepareConfig,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DialogExperimentDataPrepareConfig::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DialogExperimentDataPrepareConfig::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DialogExperimentDataPrepareConfig.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int DialogExperimentDataPrepareConfig::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

/****************************************************************************
** Meta object code from reading C++ file 'dlg_metadataprs3_sigma3question.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/dlg_metadataprs3_sigma3question.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dlg_metadataprs3_sigma3question.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question_t {
    QByteArrayData data[7];
    char stringdata0[135];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question_t qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question = {
    {
QT_MOC_LITERAL(0, 0, 33), // "DialogMetaDataPrs3_Sigma3Ques..."
QT_MOC_LITERAL(1, 34, 28), // "on_rbtRecalcDeviator_toggled"
QT_MOC_LITERAL(2, 63, 0), // ""
QT_MOC_LITERAL(3, 64, 7), // "checked"
QT_MOC_LITERAL(4, 72, 26), // "on_rbtRecalcSigma1_toggled"
QT_MOC_LITERAL(5, 99, 20), // "on_rbtCancel_toggled"
QT_MOC_LITERAL(6, 120, 14) // "SlotAdjustSize"

    },
    "DialogMetaDataPrs3_Sigma3Question\0"
    "on_rbtRecalcDeviator_toggled\0\0checked\0"
    "on_rbtRecalcSigma1_toggled\0"
    "on_rbtCancel_toggled\0SlotAdjustSize"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DialogMetaDataPrs3_Sigma3Question[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   34,    2, 0x08 /* Private */,
       4,    1,   37,    2, 0x08 /* Private */,
       5,    1,   40,    2, 0x08 /* Private */,
       6,    0,   43,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void, QMetaType::Bool,    3,
    QMetaType::Void,

       0        // eod
};

void DialogMetaDataPrs3_Sigma3Question::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DialogMetaDataPrs3_Sigma3Question *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_rbtRecalcDeviator_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 1: _t->on_rbtRecalcSigma1_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 2: _t->on_rbtCancel_toggled((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 3: _t->SlotAdjustSize(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DialogMetaDataPrs3_Sigma3Question::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question.data,
    qt_meta_data_DialogMetaDataPrs3_Sigma3Question,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DialogMetaDataPrs3_Sigma3Question::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DialogMetaDataPrs3_Sigma3Question::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DialogMetaDataPrs3_Sigma3Question.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int DialogMetaDataPrs3_Sigma3Question::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

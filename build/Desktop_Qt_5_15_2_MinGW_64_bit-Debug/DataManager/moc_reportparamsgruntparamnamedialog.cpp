/****************************************************************************
** Meta object code from reading C++ file 'reportparamsgruntparamnamedialog.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/reportparamsgruntparamnamedialog.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'reportparamsgruntparamnamedialog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ReportParamsGruntParamNameDialog_t {
    QByteArrayData data[6];
    char stringdata0[98];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ReportParamsGruntParamNameDialog_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ReportParamsGruntParamNameDialog_t qt_meta_stringdata_ReportParamsGruntParamNameDialog = {
    {
QT_MOC_LITERAL(0, 0, 32), // "ReportParamsGruntParamNameDialog"
QT_MOC_LITERAL(1, 33, 15), // "SlotTextChanged"
QT_MOC_LITERAL(2, 49, 0), // ""
QT_MOC_LITERAL(3, 50, 27), // "on_edtParamName_textChanged"
QT_MOC_LITERAL(4, 78, 4), // "arg1"
QT_MOC_LITERAL(5, 83, 14) // "SlotAdjustSize"

    },
    "ReportParamsGruntParamNameDialog\0"
    "SlotTextChanged\0\0on_edtParamName_textChanged\0"
    "arg1\0SlotAdjustSize"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ReportParamsGruntParamNameDialog[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x08 /* Private */,
       3,    1,   30,    2, 0x08 /* Private */,
       5,    0,   33,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::Void,

       0        // eod
};

void ReportParamsGruntParamNameDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<ReportParamsGruntParamNameDialog *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SlotTextChanged(); break;
        case 1: _t->on_edtParamName_textChanged((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->SlotAdjustSize(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject ReportParamsGruntParamNameDialog::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_ReportParamsGruntParamNameDialog.data,
    qt_meta_data_ReportParamsGruntParamNameDialog,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ReportParamsGruntParamNameDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ReportParamsGruntParamNameDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ReportParamsGruntParamNameDialog.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int ReportParamsGruntParamNameDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

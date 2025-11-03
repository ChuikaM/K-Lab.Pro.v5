/****************************************************************************
** Meta object code from reading C++ file 'dlg_treeelementselect.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/dlg_treeelementselect.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dlg_treeelementselect.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DialogTreeElementSelect_t {
    QByteArrayData data[14];
    char stringdata0[262];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DialogTreeElementSelect_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DialogTreeElementSelect_t qt_meta_stringdata_DialogTreeElementSelect = {
    {
QT_MOC_LITERAL(0, 0, 23), // "DialogTreeElementSelect"
QT_MOC_LITERAL(1, 24, 17), // "SlotSelectChanged"
QT_MOC_LITERAL(2, 42, 0), // ""
QT_MOC_LITERAL(3, 43, 18), // "SlotOnObjectSelect"
QT_MOC_LITERAL(4, 62, 20), // "TDBTableRecordObject"
QT_MOC_LITERAL(5, 83, 21), // "SlotOnSkvazhinaSelect"
QT_MOC_LITERAL(6, 105, 23), // "TDBTableRecordSkvazhina"
QT_MOC_LITERAL(7, 129, 17), // "SlotOnProbaSelect"
QT_MOC_LITERAL(8, 147, 19), // "TDBTableRecordProba"
QT_MOC_LITERAL(9, 167, 19), // "SlotOnObrazecSelect"
QT_MOC_LITERAL(10, 187, 21), // "TDBTableRecordObrazec"
QT_MOC_LITERAL(11, 209, 16), // "on_btnOk_clicked"
QT_MOC_LITERAL(12, 226, 20), // "on_btnCancel_clicked"
QT_MOC_LITERAL(13, 247, 14) // "SlotAdjustSize"

    },
    "DialogTreeElementSelect\0SlotSelectChanged\0"
    "\0SlotOnObjectSelect\0TDBTableRecordObject\0"
    "SlotOnSkvazhinaSelect\0TDBTableRecordSkvazhina\0"
    "SlotOnProbaSelect\0TDBTableRecordProba\0"
    "SlotOnObrazecSelect\0TDBTableRecordObrazec\0"
    "on_btnOk_clicked\0on_btnCancel_clicked\0"
    "SlotAdjustSize"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DialogTreeElementSelect[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x08 /* Private */,
       3,    1,   55,    2, 0x08 /* Private */,
       5,    1,   58,    2, 0x08 /* Private */,
       7,    1,   61,    2, 0x08 /* Private */,
       9,    1,   64,    2, 0x08 /* Private */,
      11,    0,   67,    2, 0x08 /* Private */,
      12,    0,   68,    2, 0x08 /* Private */,
      13,    0,   69,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    2,
    QMetaType::Void, 0x80000000 | 6,    2,
    QMetaType::Void, 0x80000000 | 8,    2,
    QMetaType::Void, 0x80000000 | 10,    2,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void DialogTreeElementSelect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DialogTreeElementSelect *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SlotSelectChanged(); break;
        case 1: _t->SlotOnObjectSelect((*reinterpret_cast< const TDBTableRecordObject(*)>(_a[1]))); break;
        case 2: _t->SlotOnSkvazhinaSelect((*reinterpret_cast< const TDBTableRecordSkvazhina(*)>(_a[1]))); break;
        case 3: _t->SlotOnProbaSelect((*reinterpret_cast< const TDBTableRecordProba(*)>(_a[1]))); break;
        case 4: _t->SlotOnObrazecSelect((*reinterpret_cast< const TDBTableRecordObrazec(*)>(_a[1]))); break;
        case 5: _t->on_btnOk_clicked(); break;
        case 6: _t->on_btnCancel_clicked(); break;
        case 7: _t->SlotAdjustSize(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< TDBTableRecordObject >(); break;
            }
            break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< TDBTableRecordSkvazhina >(); break;
            }
            break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< TDBTableRecordProba >(); break;
            }
            break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< TDBTableRecordObrazec >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DialogTreeElementSelect::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_DialogTreeElementSelect.data,
    qt_meta_data_DialogTreeElementSelect,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DialogTreeElementSelect::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DialogTreeElementSelect::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DialogTreeElementSelect.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int DialogTreeElementSelect::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

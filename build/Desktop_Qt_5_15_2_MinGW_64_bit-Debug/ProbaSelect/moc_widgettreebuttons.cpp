/****************************************************************************
** Meta object code from reading C++ file 'widgettreebuttons.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../ProbaSelect/SRC/widgettreebuttons.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widgettreebuttons.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_WidgetTreeButtons_t {
    QByteArrayData data[12];
    char stringdata0[223];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_WidgetTreeButtons_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_WidgetTreeButtons_t qt_meta_stringdata_WidgetTreeButtons = {
    {
QT_MOC_LITERAL(0, 0, 17), // "WidgetTreeButtons"
QT_MOC_LITERAL(1, 18, 16), // "ClickedButtonAdd"
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 17), // "ClickedButtonEdit"
QT_MOC_LITERAL(4, 54, 16), // "ClickedButtonDel"
QT_MOC_LITERAL(5, 71, 17), // "ClickedButtonView"
QT_MOC_LITERAL(6, 89, 21), // "ClickedButtonAddChild"
QT_MOC_LITERAL(7, 111, 20), // "SlotClickedButtonAdd"
QT_MOC_LITERAL(8, 132, 21), // "SlotClickedButtonEdit"
QT_MOC_LITERAL(9, 154, 20), // "SlotClickedButtonDel"
QT_MOC_LITERAL(10, 175, 21), // "SlotClickedButtonView"
QT_MOC_LITERAL(11, 197, 25) // "SlotClickedButtonAddChild"

    },
    "WidgetTreeButtons\0ClickedButtonAdd\0\0"
    "ClickedButtonEdit\0ClickedButtonDel\0"
    "ClickedButtonView\0ClickedButtonAddChild\0"
    "SlotClickedButtonAdd\0SlotClickedButtonEdit\0"
    "SlotClickedButtonDel\0SlotClickedButtonView\0"
    "SlotClickedButtonAddChild"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_WidgetTreeButtons[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x06 /* Public */,
       3,    0,   65,    2, 0x06 /* Public */,
       4,    0,   66,    2, 0x06 /* Public */,
       5,    0,   67,    2, 0x06 /* Public */,
       6,    0,   68,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    0,   69,    2, 0x08 /* Private */,
       8,    0,   70,    2, 0x08 /* Private */,
       9,    0,   71,    2, 0x08 /* Private */,
      10,    0,   72,    2, 0x08 /* Private */,
      11,    0,   73,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,
    QMetaType::Int,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void WidgetTreeButtons::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<WidgetTreeButtons *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: { int _r = _t->ClickedButtonAdd();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 1: { int _r = _t->ClickedButtonEdit();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 2: { int _r = _t->ClickedButtonDel();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 3: { int _r = _t->ClickedButtonView();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 4: { int _r = _t->ClickedButtonAddChild();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 5: _t->SlotClickedButtonAdd(); break;
        case 6: _t->SlotClickedButtonEdit(); break;
        case 7: _t->SlotClickedButtonDel(); break;
        case 8: _t->SlotClickedButtonView(); break;
        case 9: _t->SlotClickedButtonAddChild(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = int (WidgetTreeButtons::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeButtons::ClickedButtonAdd)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = int (WidgetTreeButtons::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeButtons::ClickedButtonEdit)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = int (WidgetTreeButtons::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeButtons::ClickedButtonDel)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = int (WidgetTreeButtons::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeButtons::ClickedButtonView)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = int (WidgetTreeButtons::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeButtons::ClickedButtonAddChild)) {
                *result = 4;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject WidgetTreeButtons::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_WidgetTreeButtons.data,
    qt_meta_data_WidgetTreeButtons,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *WidgetTreeButtons::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *WidgetTreeButtons::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_WidgetTreeButtons.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int WidgetTreeButtons::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
int WidgetTreeButtons::ClickedButtonAdd()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
    return _t0;
}

// SIGNAL 1
int WidgetTreeButtons::ClickedButtonEdit()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
    return _t0;
}

// SIGNAL 2
int WidgetTreeButtons::ClickedButtonDel()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
    return _t0;
}

// SIGNAL 3
int WidgetTreeButtons::ClickedButtonView()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
    return _t0;
}

// SIGNAL 4
int WidgetTreeButtons::ClickedButtonAddChild()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
    return _t0;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

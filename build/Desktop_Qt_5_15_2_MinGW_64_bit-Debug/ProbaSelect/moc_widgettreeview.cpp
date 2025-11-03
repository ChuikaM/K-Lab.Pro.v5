/****************************************************************************
** Meta object code from reading C++ file 'widgettreeview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../ProbaSelect/SRC/widgettreeview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widgettreeview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_WidgetTreeView_t {
    QByteArrayData data[19];
    char stringdata0[369];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_WidgetTreeView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_WidgetTreeView_t qt_meta_stringdata_WidgetTreeView = {
    {
QT_MOC_LITERAL(0, 0, 14), // "WidgetTreeView"
QT_MOC_LITERAL(1, 15, 20), // "SignalCurrentChanged"
QT_MOC_LITERAL(2, 36, 0), // ""
QT_MOC_LITERAL(3, 37, 25), // "SignalCurrChangedToObject"
QT_MOC_LITERAL(4, 63, 20), // "TDBTableRecordObject"
QT_MOC_LITERAL(5, 84, 28), // "SignalCurrChangedToSkvazhina"
QT_MOC_LITERAL(6, 113, 23), // "TDBTableRecordSkvazhina"
QT_MOC_LITERAL(7, 137, 24), // "SignalCurrChangedToProba"
QT_MOC_LITERAL(8, 162, 19), // "TDBTableRecordProba"
QT_MOC_LITERAL(9, 182, 26), // "SignalCurrChangedToObrazec"
QT_MOC_LITERAL(10, 209, 21), // "TDBTableRecordObrazec"
QT_MOC_LITERAL(11, 231, 27), // "SlotOnDataBaseStatusChanged"
QT_MOC_LITERAL(12, 259, 15), // "SlotElementView"
QT_MOC_LITERAL(13, 275, 15), // "SlotElementEdit"
QT_MOC_LITERAL(14, 291, 14), // "SlotElementDel"
QT_MOC_LITERAL(15, 306, 14), // "SlotElementAdd"
QT_MOC_LITERAL(16, 321, 8), // "AddChild"
QT_MOC_LITERAL(17, 330, 19), // "SlotElementAddChild"
QT_MOC_LITERAL(18, 350, 18) // "SlotCurrentChanged"

    },
    "WidgetTreeView\0SignalCurrentChanged\0"
    "\0SignalCurrChangedToObject\0"
    "TDBTableRecordObject\0SignalCurrChangedToSkvazhina\0"
    "TDBTableRecordSkvazhina\0"
    "SignalCurrChangedToProba\0TDBTableRecordProba\0"
    "SignalCurrChangedToObrazec\0"
    "TDBTableRecordObrazec\0SlotOnDataBaseStatusChanged\0"
    "SlotElementView\0SlotElementEdit\0"
    "SlotElementDel\0SlotElementAdd\0AddChild\0"
    "SlotElementAddChild\0SlotCurrentChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_WidgetTreeView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      13,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   79,    2, 0x06 /* Public */,
       3,    1,   80,    2, 0x06 /* Public */,
       5,    1,   83,    2, 0x06 /* Public */,
       7,    1,   86,    2, 0x06 /* Public */,
       9,    1,   89,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      11,    0,   92,    2, 0x0a /* Public */,
      12,    0,   93,    2, 0x0a /* Public */,
      13,    0,   94,    2, 0x0a /* Public */,
      14,    0,   95,    2, 0x0a /* Public */,
      15,    1,   96,    2, 0x0a /* Public */,
      15,    0,   99,    2, 0x2a /* Public | MethodCloned */,
      17,    0,  100,    2, 0x0a /* Public */,
      18,    0,  101,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Int,
    QMetaType::Int, 0x80000000 | 4,    2,
    QMetaType::Int, 0x80000000 | 6,    2,
    QMetaType::Int, 0x80000000 | 8,    2,
    QMetaType::Int, 0x80000000 | 10,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,   16,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void WidgetTreeView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<WidgetTreeView *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: { int _r = _t->SignalCurrentChanged();
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 1: { int _r = _t->SignalCurrChangedToObject((*reinterpret_cast< const TDBTableRecordObject(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 2: { int _r = _t->SignalCurrChangedToSkvazhina((*reinterpret_cast< const TDBTableRecordSkvazhina(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 3: { int _r = _t->SignalCurrChangedToProba((*reinterpret_cast< const TDBTableRecordProba(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 4: { int _r = _t->SignalCurrChangedToObrazec((*reinterpret_cast< const TDBTableRecordObrazec(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< int*>(_a[0]) = std::move(_r); }  break;
        case 5: _t->SlotOnDataBaseStatusChanged(); break;
        case 6: _t->SlotElementView(); break;
        case 7: _t->SlotElementEdit(); break;
        case 8: _t->SlotElementDel(); break;
        case 9: _t->SlotElementAdd((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 10: _t->SlotElementAdd(); break;
        case 11: _t->SlotElementAddChild(); break;
        case 12: _t->SlotCurrentChanged(); break;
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
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = int (WidgetTreeView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeView::SignalCurrentChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = int (WidgetTreeView::*)(const TDBTableRecordObject & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeView::SignalCurrChangedToObject)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = int (WidgetTreeView::*)(const TDBTableRecordSkvazhina & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeView::SignalCurrChangedToSkvazhina)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = int (WidgetTreeView::*)(const TDBTableRecordProba & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeView::SignalCurrChangedToProba)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = int (WidgetTreeView::*)(const TDBTableRecordObrazec & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTreeView::SignalCurrChangedToObrazec)) {
                *result = 4;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject WidgetTreeView::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_WidgetTreeView.data,
    qt_meta_data_WidgetTreeView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *WidgetTreeView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *WidgetTreeView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_WidgetTreeView.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int WidgetTreeView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    return _id;
}

// SIGNAL 0
int WidgetTreeView::SignalCurrentChanged()
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
    return _t0;
}

// SIGNAL 1
int WidgetTreeView::SignalCurrChangedToObject(const TDBTableRecordObject & _t1)
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
    return _t0;
}

// SIGNAL 2
int WidgetTreeView::SignalCurrChangedToSkvazhina(const TDBTableRecordSkvazhina & _t1)
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
    return _t0;
}

// SIGNAL 3
int WidgetTreeView::SignalCurrChangedToProba(const TDBTableRecordProba & _t1)
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
    return _t0;
}

// SIGNAL 4
int WidgetTreeView::SignalCurrChangedToObrazec(const TDBTableRecordObrazec & _t1)
{
    int _t0{};
    void *_a[] = { const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t0))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
    return _t0;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

/****************************************************************************
** Meta object code from reading C++ file 'qgebcomplextableview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../EXTLIB/QgebComplexTableView/qgebcomplextableview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'qgebcomplextableview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ProxyModelWithHeaderModels_t {
    QByteArrayData data[1];
    char stringdata0[27];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ProxyModelWithHeaderModels_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ProxyModelWithHeaderModels_t qt_meta_stringdata_ProxyModelWithHeaderModels = {
    {
QT_MOC_LITERAL(0, 0, 26) // "ProxyModelWithHeaderModels"

    },
    "ProxyModelWithHeaderModels"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ProxyModelWithHeaderModels[] = {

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

void ProxyModelWithHeaderModels::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject ProxyModelWithHeaderModels::staticMetaObject = { {
    QMetaObject::SuperData::link<QSortFilterProxyModel::staticMetaObject>(),
    qt_meta_stringdata_ProxyModelWithHeaderModels.data,
    qt_meta_data_ProxyModelWithHeaderModels,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ProxyModelWithHeaderModels::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ProxyModelWithHeaderModels::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ProxyModelWithHeaderModels.stringdata0))
        return static_cast<void*>(this);
    return QSortFilterProxyModel::qt_metacast(_clname);
}

int ProxyModelWithHeaderModels::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QSortFilterProxyModel::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_HierarchicalHeaderView_t {
    QByteArrayData data[4];
    char stringdata0[55];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_HierarchicalHeaderView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_HierarchicalHeaderView_t qt_meta_stringdata_HierarchicalHeaderView = {
    {
QT_MOC_LITERAL(0, 0, 22), // "HierarchicalHeaderView"
QT_MOC_LITERAL(1, 23, 17), // "on_sectionResized"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 12) // "logicalIndex"

    },
    "HierarchicalHeaderView\0on_sectionResized\0"
    "\0logicalIndex"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_HierarchicalHeaderView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   19,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int,    3,

       0        // eod
};

void HierarchicalHeaderView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HierarchicalHeaderView *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_sectionResized((*reinterpret_cast< int(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject HierarchicalHeaderView::staticMetaObject = { {
    QMetaObject::SuperData::link<QHeaderView::staticMetaObject>(),
    qt_meta_stringdata_HierarchicalHeaderView.data,
    qt_meta_data_HierarchicalHeaderView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *HierarchicalHeaderView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *HierarchicalHeaderView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_HierarchicalHeaderView.stringdata0))
        return static_cast<void*>(this);
    return QHeaderView::qt_metacast(_clname);
}

int HierarchicalHeaderView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QHeaderView::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
    }
    return _id;
}
struct qt_meta_stringdata_HideShowColumnsCTV_t {
    QByteArrayData data[3];
    char stringdata0[33];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_HideShowColumnsCTV_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_HideShowColumnsCTV_t qt_meta_stringdata_HideShowColumnsCTV = {
    {
QT_MOC_LITERAL(0, 0, 18), // "HideShowColumnsCTV"
QT_MOC_LITERAL(1, 19, 12), // "fixedColumns"
QT_MOC_LITERAL(2, 32, 0) // ""

    },
    "HideShowColumnsCTV\0fixedColumns\0"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_HideShowColumnsCTV[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   19,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,

       0        // eod
};

void HideShowColumnsCTV::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<HideShowColumnsCTV *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->fixedColumns(); break;
        default: ;
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject HideShowColumnsCTV::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_HideShowColumnsCTV.data,
    qt_meta_data_HideShowColumnsCTV,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *HideShowColumnsCTV::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *HideShowColumnsCTV::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_HideShowColumnsCTV.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int HideShowColumnsCTV::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
    }
    return _id;
}
struct qt_meta_stringdata_TFrozemTableView_t {
    QByteArrayData data[1];
    char stringdata0[17];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TFrozemTableView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TFrozemTableView_t qt_meta_stringdata_TFrozemTableView = {
    {
QT_MOC_LITERAL(0, 0, 16) // "TFrozemTableView"

    },
    "TFrozemTableView"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TFrozemTableView[] = {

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

void TFrozemTableView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject TFrozemTableView::staticMetaObject = { {
    QMetaObject::SuperData::link<QTableView::staticMetaObject>(),
    qt_meta_stringdata_TFrozemTableView.data,
    qt_meta_data_TFrozemTableView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TFrozemTableView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TFrozemTableView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TFrozemTableView.stringdata0))
        return static_cast<void*>(this);
    return QTableView::qt_metacast(_clname);
}

int TFrozemTableView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QTableView::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_QgebComplexTableView_t {
    QByteArrayData data[16];
    char stringdata0[240];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_QgebComplexTableView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_QgebComplexTableView_t qt_meta_stringdata_QgebComplexTableView = {
    {
QT_MOC_LITERAL(0, 0, 20), // "QgebComplexTableView"
QT_MOC_LITERAL(1, 21, 19), // "SignalMouseReleased"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 24), // "SignalMouseDoubleClicked"
QT_MOC_LITERAL(4, 67, 18), // "SignalMouseClicked"
QT_MOC_LITERAL(5, 86, 18), // "updateSectionWidth"
QT_MOC_LITERAL(6, 105, 12), // "logicalIndex"
QT_MOC_LITERAL(7, 118, 7), // "newSize"
QT_MOC_LITERAL(8, 126, 25), // "updateSectionWidthFromFix"
QT_MOC_LITERAL(9, 152, 19), // "updateSectionHeight"
QT_MOC_LITERAL(10, 172, 19), // "setSelectedFixedRow"
QT_MOC_LITERAL(11, 192, 11), // "QModelIndex"
QT_MOC_LITERAL(12, 204, 5), // "index"
QT_MOC_LITERAL(13, 210, 10), // "hideColumn"
QT_MOC_LITERAL(14, 221, 7), // "outHtml"
QT_MOC_LITERAL(15, 229, 10) // "printTable"

    },
    "QgebComplexTableView\0SignalMouseReleased\0"
    "\0SignalMouseDoubleClicked\0SignalMouseClicked\0"
    "updateSectionWidth\0logicalIndex\0newSize\0"
    "updateSectionWidthFromFix\0updateSectionHeight\0"
    "setSelectedFixedRow\0QModelIndex\0index\0"
    "hideColumn\0outHtml\0printTable"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_QgebComplexTableView[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x06 /* Public */,
       3,    0,   65,    2, 0x06 /* Public */,
       4,    0,   66,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    3,   67,    2, 0x08 /* Private */,
       8,    3,   74,    2, 0x08 /* Private */,
       9,    3,   81,    2, 0x08 /* Private */,
      10,    1,   88,    2, 0x08 /* Private */,
      13,    0,   91,    2, 0x08 /* Private */,
      14,    0,   92,    2, 0x08 /* Private */,
      15,    0,   93,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int,    6,    2,    7,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int,    6,    2,    7,
    QMetaType::Void, QMetaType::Int, QMetaType::Int, QMetaType::Int,    6,    2,    7,
    QMetaType::Void, 0x80000000 | 11,   12,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void QgebComplexTableView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<QgebComplexTableView *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SignalMouseReleased(); break;
        case 1: _t->SignalMouseDoubleClicked(); break;
        case 2: _t->SignalMouseClicked(); break;
        case 3: _t->updateSectionWidth((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 4: _t->updateSectionWidthFromFix((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 5: _t->updateSectionHeight((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 6: _t->setSelectedFixedRow((*reinterpret_cast< QModelIndex(*)>(_a[1]))); break;
        case 7: _t->hideColumn(); break;
        case 8: _t->outHtml(); break;
        case 9: _t->printTable(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (QgebComplexTableView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&QgebComplexTableView::SignalMouseReleased)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (QgebComplexTableView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&QgebComplexTableView::SignalMouseDoubleClicked)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (QgebComplexTableView::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&QgebComplexTableView::SignalMouseClicked)) {
                *result = 2;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject QgebComplexTableView::staticMetaObject = { {
    QMetaObject::SuperData::link<QTableView::staticMetaObject>(),
    qt_meta_stringdata_QgebComplexTableView.data,
    qt_meta_data_QgebComplexTableView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *QgebComplexTableView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *QgebComplexTableView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_QgebComplexTableView.stringdata0))
        return static_cast<void*>(this);
    return QTableView::qt_metacast(_clname);
}

int QgebComplexTableView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QTableView::qt_metacall(_c, _id, _a);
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
void QgebComplexTableView::SignalMouseReleased()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void QgebComplexTableView::SignalMouseDoubleClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void QgebComplexTableView::SignalMouseClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

/****************************************************************************
** Meta object code from reading C++ file 'widgettwopanels.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../DataManager/SRC/widgettwopanels.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widgettwopanels.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_TProbaDataTableView_t {
    QByteArrayData data[1];
    char stringdata0[20];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TProbaDataTableView_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TProbaDataTableView_t qt_meta_stringdata_TProbaDataTableView = {
    {
QT_MOC_LITERAL(0, 0, 19) // "TProbaDataTableView"

    },
    "TProbaDataTableView"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TProbaDataTableView[] = {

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

void TProbaDataTableView::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject TProbaDataTableView::staticMetaObject = { {
    QMetaObject::SuperData::link<QgebComplexTableView::staticMetaObject>(),
    qt_meta_stringdata_TProbaDataTableView.data,
    qt_meta_data_TProbaDataTableView,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TProbaDataTableView::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TProbaDataTableView::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TProbaDataTableView.stringdata0))
        return static_cast<void*>(this);
    return QgebComplexTableView::qt_metacast(_clname);
}

int TProbaDataTableView::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QgebComplexTableView::qt_metacall(_c, _id, _a);
    return _id;
}
struct qt_meta_stringdata_TExtraContextMenu_t {
    QByteArrayData data[7];
    char stringdata0[108];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_TExtraContextMenu_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_TExtraContextMenu_t qt_meta_stringdata_TExtraContextMenu = {
    {
QT_MOC_LITERAL(0, 0, 17), // "TExtraContextMenu"
QT_MOC_LITERAL(1, 18, 28), // "Signal_PRS3_NonCombined_Hide"
QT_MOC_LITERAL(2, 47, 0), // ""
QT_MOC_LITERAL(3, 48, 28), // "Signal_PRS3_NonCombined_Show"
QT_MOC_LITERAL(4, 77, 13), // "slotActivated"
QT_MOC_LITERAL(5, 91, 8), // "QAction*"
QT_MOC_LITERAL(6, 100, 7) // "pAction"

    },
    "TExtraContextMenu\0Signal_PRS3_NonCombined_Hide\0"
    "\0Signal_PRS3_NonCombined_Show\0"
    "slotActivated\0QAction*\0pAction"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_TExtraContextMenu[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x06 /* Public */,
       3,    0,   30,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    1,   31,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 5,    6,

       0        // eod
};

void TExtraContextMenu::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<TExtraContextMenu *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->Signal_PRS3_NonCombined_Hide(); break;
        case 1: _t->Signal_PRS3_NonCombined_Show(); break;
        case 2: _t->slotActivated((*reinterpret_cast< QAction*(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAction* >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (TExtraContextMenu::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TExtraContextMenu::Signal_PRS3_NonCombined_Hide)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (TExtraContextMenu::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&TExtraContextMenu::Signal_PRS3_NonCombined_Show)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject TExtraContextMenu::staticMetaObject = { {
    QMetaObject::SuperData::link<QLabel::staticMetaObject>(),
    qt_meta_stringdata_TExtraContextMenu.data,
    qt_meta_data_TExtraContextMenu,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *TExtraContextMenu::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TExtraContextMenu::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_TExtraContextMenu.stringdata0))
        return static_cast<void*>(this);
    return QLabel::qt_metacast(_clname);
}

int TExtraContextMenu::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QLabel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void TExtraContextMenu::Signal_PRS3_NonCombined_Hide()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void TExtraContextMenu::Signal_PRS3_NonCombined_Show()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
struct qt_meta_stringdata_WidgetTwoPanels_t {
    QByteArrayData data[120];
    char stringdata0[3477];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_WidgetTwoPanels_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_WidgetTwoPanels_t qt_meta_stringdata_WidgetTwoPanels = {
    {
QT_MOC_LITERAL(0, 0, 15), // "WidgetTwoPanels"
QT_MOC_LITERAL(1, 16, 20), // "SignalCurrentChanged"
QT_MOC_LITERAL(2, 37, 0), // ""
QT_MOC_LITERAL(3, 38, 25), // "SignalCurrChangedToObject"
QT_MOC_LITERAL(4, 64, 20), // "TDBTableRecordObject"
QT_MOC_LITERAL(5, 85, 28), // "SignalCurrChangedToSkvazhina"
QT_MOC_LITERAL(6, 114, 23), // "TDBTableRecordSkvazhina"
QT_MOC_LITERAL(7, 138, 24), // "SignalCurrChangedToProba"
QT_MOC_LITERAL(8, 163, 19), // "TDBTableRecordProba"
QT_MOC_LITERAL(9, 183, 26), // "SignalCurrChangedToObrazec"
QT_MOC_LITERAL(10, 210, 21), // "TDBTableRecordObrazec"
QT_MOC_LITERAL(11, 232, 29), // "SignalObrazecSelectedByButton"
QT_MOC_LITERAL(12, 262, 27), // "SlotOnDataBaseStatusChanged"
QT_MOC_LITERAL(13, 290, 27), // "SlotOnMainTreeSelectChanged"
QT_MOC_LITERAL(14, 318, 13), // "SlotObjectAdd"
QT_MOC_LITERAL(15, 332, 13), // "SlotObjectDel"
QT_MOC_LITERAL(16, 346, 14), // "SlotObjectEdit"
QT_MOC_LITERAL(17, 361, 14), // "SlotObjectView"
QT_MOC_LITERAL(18, 376, 16), // "SlotSkvazhinaAdd"
QT_MOC_LITERAL(19, 393, 16), // "SlotSkvazhinaDel"
QT_MOC_LITERAL(20, 410, 17), // "SlotSkvazhinaEdit"
QT_MOC_LITERAL(21, 428, 17), // "SlotSkvazhinaView"
QT_MOC_LITERAL(22, 446, 12), // "SlotProbaAdd"
QT_MOC_LITERAL(23, 459, 12), // "SlotProbaDel"
QT_MOC_LITERAL(24, 472, 13), // "SlotProbaEdit"
QT_MOC_LITERAL(25, 486, 13), // "SlotProbaView"
QT_MOC_LITERAL(26, 500, 36), // "SlotTableViewObjectsSelection..."
QT_MOC_LITERAL(27, 537, 38), // "SlotTableViewSkvazhinaSelecti..."
QT_MOC_LITERAL(28, 576, 34), // "SlotTableViewProbaSelectionCh..."
QT_MOC_LITERAL(29, 611, 31), // "SlotProbaOfObjectCurrentChanged"
QT_MOC_LITERAL(30, 643, 28), // "ProbaOfObjectButtonsShowHide"
QT_MOC_LITERAL(31, 672, 34), // "SlotProbaOfSkvazhinaCurrentCh..."
QT_MOC_LITERAL(32, 707, 31), // "ProbaOfSkvazhinaButtonsShowHide"
QT_MOC_LITERAL(33, 739, 27), // "SlotProbaDataCurrentChanged"
QT_MOC_LITERAL(34, 767, 11), // "QModelIndex"
QT_MOC_LITERAL(35, 779, 7), // "current"
QT_MOC_LITERAL(36, 787, 8), // "previous"
QT_MOC_LITERAL(37, 796, 24), // "ProbaDataButtonsShowHide"
QT_MOC_LITERAL(38, 821, 31), // "SetColumnUnionsInProbaDataTable"
QT_MOC_LITERAL(39, 853, 25), // "SlotPRS3_NonCombined_Hide"
QT_MOC_LITERAL(40, 879, 25), // "SlotPRS3_NonCombined_Show"
QT_MOC_LITERAL(41, 905, 24), // "SlotProbaDataContextMenu"
QT_MOC_LITERAL(42, 930, 30), // "SlotProbaDataDoubleClickAction"
QT_MOC_LITERAL(43, 961, 31), // "SlotImportDataOfExperiment_Prs3"
QT_MOC_LITERAL(44, 993, 31), // "SlotDeleteDataOfExperiment_Prs3"
QT_MOC_LITERAL(45, 1025, 29), // "SlotViewDataOfExperiment_Prs3"
QT_MOC_LITERAL(46, 1055, 32), // "SlotCorrectDataOfExperiment_Prs3"
QT_MOC_LITERAL(47, 1088, 32), // "SlotImportDataOfExperiment_Cmprs"
QT_MOC_LITERAL(48, 1121, 32), // "SlotDeleteDataOfExperiment_Cmprs"
QT_MOC_LITERAL(49, 1154, 30), // "SlotViewDataOfExperiment_Cmprs"
QT_MOC_LITERAL(50, 1185, 33), // "SlotCorrectDataOfExperiment_C..."
QT_MOC_LITERAL(51, 1219, 32), // "SlotImportDataOfExperiment_Shear"
QT_MOC_LITERAL(52, 1252, 32), // "SlotDeleteDataOfExperiment_Shear"
QT_MOC_LITERAL(53, 1285, 30), // "SlotViewDataOfExperiment_Shear"
QT_MOC_LITERAL(54, 1316, 33), // "SlotCorrectDataOfExperiment_S..."
QT_MOC_LITERAL(55, 1350, 38), // "SlotImportDataOfExperiment_Fr..."
QT_MOC_LITERAL(56, 1389, 38), // "SlotDeleteDataOfExperiment_Fr..."
QT_MOC_LITERAL(57, 1428, 36), // "SlotViewDataOfExperiment_Froz..."
QT_MOC_LITERAL(58, 1465, 39), // "SlotCorrectDataOfExperiment_F..."
QT_MOC_LITERAL(59, 1505, 32), // "SlotImportDataOfExperiment_Slump"
QT_MOC_LITERAL(60, 1538, 32), // "SlotDeleteDataOfExperiment_Slump"
QT_MOC_LITERAL(61, 1571, 30), // "SlotViewDataOfExperiment_Slump"
QT_MOC_LITERAL(62, 1602, 33), // "SlotCorrectDataOfExperiment_S..."
QT_MOC_LITERAL(63, 1636, 36), // "SlotMakeProcessOfExperiment_P..."
QT_MOC_LITERAL(64, 1673, 36), // "SlotViewProcessOfExperiment_P..."
QT_MOC_LITERAL(65, 1710, 39), // "SlotCorrectProcessOfExperimen..."
QT_MOC_LITERAL(66, 1750, 38), // "SlotDeleteProcessOfExperiment..."
QT_MOC_LITERAL(67, 1789, 33), // "SlotMakeProcessOfExperiment_C..."
QT_MOC_LITERAL(68, 1823, 33), // "SlotViewProcessOfExperiment_C..."
QT_MOC_LITERAL(69, 1857, 36), // "SlotCorrectProcessOfExperimen..."
QT_MOC_LITERAL(70, 1894, 35), // "SlotDeleteProcessOfExperiment..."
QT_MOC_LITERAL(71, 1930, 33), // "SlotMakeProcessOfExperiment_S..."
QT_MOC_LITERAL(72, 1964, 33), // "SlotViewProcessOfExperiment_S..."
QT_MOC_LITERAL(73, 1998, 36), // "SlotCorrectProcessOfExperimen..."
QT_MOC_LITERAL(74, 2035, 35), // "SlotDeleteProcessOfExperiment..."
QT_MOC_LITERAL(75, 2071, 39), // "SlotMakeProcessOfExperiment_F..."
QT_MOC_LITERAL(76, 2111, 39), // "SlotViewProcessOfExperiment_F..."
QT_MOC_LITERAL(77, 2151, 42), // "SlotCorrectProcessOfExperimen..."
QT_MOC_LITERAL(78, 2194, 41), // "SlotDeleteProcessOfExperiment..."
QT_MOC_LITERAL(79, 2236, 33), // "SlotMakeProcessOfExperiment_S..."
QT_MOC_LITERAL(80, 2270, 33), // "SlotViewProcessOfExperiment_S..."
QT_MOC_LITERAL(81, 2304, 36), // "SlotCorrectProcessOfExperimen..."
QT_MOC_LITERAL(82, 2341, 35), // "SlotDeleteProcessOfExperiment..."
QT_MOC_LITERAL(83, 2377, 34), // "SlotDeleteReportOfProcess_Prs..."
QT_MOC_LITERAL(84, 2412, 32), // "SlotMakeReportOfProcess_Prs3_All"
QT_MOC_LITERAL(85, 2445, 32), // "SlotEditReportOfProcess_Prs3_All"
QT_MOC_LITERAL(86, 2478, 32), // "SlotViewReportOfProcess_Prs3_All"
QT_MOC_LITERAL(87, 2511, 31), // "SlotDeleteReportOfProcess_Cmprs"
QT_MOC_LITERAL(88, 2543, 29), // "SlotMakeReportOfProcess_Cmprs"
QT_MOC_LITERAL(89, 2573, 29), // "SlotEditReportOfProcess_Cmprs"
QT_MOC_LITERAL(90, 2603, 29), // "SlotViewReportOfProcess_Cmprs"
QT_MOC_LITERAL(91, 2633, 31), // "SlotDeleteReportOfProcess_Shear"
QT_MOC_LITERAL(92, 2665, 29), // "SlotMakeReportOfProcess_Shear"
QT_MOC_LITERAL(93, 2695, 29), // "SlotEditReportOfProcess_Shear"
QT_MOC_LITERAL(94, 2725, 29), // "SlotViewReportOfProcess_Shear"
QT_MOC_LITERAL(95, 2755, 37), // "SlotDeleteReportOfProcess_Fro..."
QT_MOC_LITERAL(96, 2793, 35), // "SlotMakeReportOfProcess_Froze..."
QT_MOC_LITERAL(97, 2829, 35), // "SlotEditReportOfProcess_Froze..."
QT_MOC_LITERAL(98, 2865, 35), // "SlotViewReportOfProcess_Froze..."
QT_MOC_LITERAL(99, 2901, 31), // "SlotDeleteReportOfProcess_Slump"
QT_MOC_LITERAL(100, 2933, 29), // "SlotMakeReportOfProcess_Slump"
QT_MOC_LITERAL(101, 2963, 29), // "SlotEditReportOfProcess_Slump"
QT_MOC_LITERAL(102, 2993, 29), // "SlotViewReportOfProcess_Slump"
QT_MOC_LITERAL(103, 3023, 26), // "on_btnObrazecAdd_3_clicked"
QT_MOC_LITERAL(104, 3050, 27), // "on_btnObrazecEdit_3_clicked"
QT_MOC_LITERAL(105, 3078, 26), // "on_btnObrazecDel_3_clicked"
QT_MOC_LITERAL(106, 3105, 27), // "on_btnProbaDataSave_clicked"
QT_MOC_LITERAL(107, 3133, 29), // "on_btnProbaDataCancel_clicked"
QT_MOC_LITERAL(108, 3163, 31), // "on_btnProbaOfObjectSave_clicked"
QT_MOC_LITERAL(109, 3195, 33), // "on_btnProbaOfObjectCancel_cli..."
QT_MOC_LITERAL(110, 3229, 34), // "on_btnProbaOfSkvazhinaSave_cl..."
QT_MOC_LITERAL(111, 3264, 36), // "on_btnProbaOfSkvazhinaCancel_..."
QT_MOC_LITERAL(112, 3301, 20), // "on_btnTest01_clicked"
QT_MOC_LITERAL(113, 3322, 20), // "on_btnTest02_clicked"
QT_MOC_LITERAL(114, 3343, 20), // "on_btnTest03_clicked"
QT_MOC_LITERAL(115, 3364, 20), // "on_btnTest04_clicked"
QT_MOC_LITERAL(116, 3385, 20), // "on_btnTest05_clicked"
QT_MOC_LITERAL(117, 3406, 20), // "on_btnTest06_clicked"
QT_MOC_LITERAL(118, 3427, 21), // "on_pushButton_clicked"
QT_MOC_LITERAL(119, 3449, 27) // "on_btnSelectObrazec_clicked"

    },
    "WidgetTwoPanels\0SignalCurrentChanged\0"
    "\0SignalCurrChangedToObject\0"
    "TDBTableRecordObject\0SignalCurrChangedToSkvazhina\0"
    "TDBTableRecordSkvazhina\0"
    "SignalCurrChangedToProba\0TDBTableRecordProba\0"
    "SignalCurrChangedToObrazec\0"
    "TDBTableRecordObrazec\0"
    "SignalObrazecSelectedByButton\0"
    "SlotOnDataBaseStatusChanged\0"
    "SlotOnMainTreeSelectChanged\0SlotObjectAdd\0"
    "SlotObjectDel\0SlotObjectEdit\0"
    "SlotObjectView\0SlotSkvazhinaAdd\0"
    "SlotSkvazhinaDel\0SlotSkvazhinaEdit\0"
    "SlotSkvazhinaView\0SlotProbaAdd\0"
    "SlotProbaDel\0SlotProbaEdit\0SlotProbaView\0"
    "SlotTableViewObjectsSelectionChanged\0"
    "SlotTableViewSkvazhinaSelectionChanged\0"
    "SlotTableViewProbaSelectionChanged\0"
    "SlotProbaOfObjectCurrentChanged\0"
    "ProbaOfObjectButtonsShowHide\0"
    "SlotProbaOfSkvazhinaCurrentChanged\0"
    "ProbaOfSkvazhinaButtonsShowHide\0"
    "SlotProbaDataCurrentChanged\0QModelIndex\0"
    "current\0previous\0ProbaDataButtonsShowHide\0"
    "SetColumnUnionsInProbaDataTable\0"
    "SlotPRS3_NonCombined_Hide\0"
    "SlotPRS3_NonCombined_Show\0"
    "SlotProbaDataContextMenu\0"
    "SlotProbaDataDoubleClickAction\0"
    "SlotImportDataOfExperiment_Prs3\0"
    "SlotDeleteDataOfExperiment_Prs3\0"
    "SlotViewDataOfExperiment_Prs3\0"
    "SlotCorrectDataOfExperiment_Prs3\0"
    "SlotImportDataOfExperiment_Cmprs\0"
    "SlotDeleteDataOfExperiment_Cmprs\0"
    "SlotViewDataOfExperiment_Cmprs\0"
    "SlotCorrectDataOfExperiment_Cmprs\0"
    "SlotImportDataOfExperiment_Shear\0"
    "SlotDeleteDataOfExperiment_Shear\0"
    "SlotViewDataOfExperiment_Shear\0"
    "SlotCorrectDataOfExperiment_Shear\0"
    "SlotImportDataOfExperiment_FrozenCmprs\0"
    "SlotDeleteDataOfExperiment_FrozenCmprs\0"
    "SlotViewDataOfExperiment_FrozenCmprs\0"
    "SlotCorrectDataOfExperiment_FrozenCmprs\0"
    "SlotImportDataOfExperiment_Slump\0"
    "SlotDeleteDataOfExperiment_Slump\0"
    "SlotViewDataOfExperiment_Slump\0"
    "SlotCorrectDataOfExperiment_Slump\0"
    "SlotMakeProcessOfExperiment_Prs3_All\0"
    "SlotViewProcessOfExperiment_Prs3_All\0"
    "SlotCorrectProcessOfExperiment_Prs3_All\0"
    "SlotDeleteProcessOfExperiment_Prs3_All\0"
    "SlotMakeProcessOfExperiment_Cmprs\0"
    "SlotViewProcessOfExperiment_Cmprs\0"
    "SlotCorrectProcessOfExperiment_Cmprs\0"
    "SlotDeleteProcessOfExperiment_Cmprs\0"
    "SlotMakeProcessOfExperiment_Shear\0"
    "SlotViewProcessOfExperiment_Shear\0"
    "SlotCorrectProcessOfExperiment_Shear\0"
    "SlotDeleteProcessOfExperiment_Shear\0"
    "SlotMakeProcessOfExperiment_FrozenCmprs\0"
    "SlotViewProcessOfExperiment_FrozenCmprs\0"
    "SlotCorrectProcessOfExperiment_FrozenCmprs\0"
    "SlotDeleteProcessOfExperiment_FrozenCmprs\0"
    "SlotMakeProcessOfExperiment_Slump\0"
    "SlotViewProcessOfExperiment_Slump\0"
    "SlotCorrectProcessOfExperiment_Slump\0"
    "SlotDeleteProcessOfExperiment_Slump\0"
    "SlotDeleteReportOfProcess_Prs3_All\0"
    "SlotMakeReportOfProcess_Prs3_All\0"
    "SlotEditReportOfProcess_Prs3_All\0"
    "SlotViewReportOfProcess_Prs3_All\0"
    "SlotDeleteReportOfProcess_Cmprs\0"
    "SlotMakeReportOfProcess_Cmprs\0"
    "SlotEditReportOfProcess_Cmprs\0"
    "SlotViewReportOfProcess_Cmprs\0"
    "SlotDeleteReportOfProcess_Shear\0"
    "SlotMakeReportOfProcess_Shear\0"
    "SlotEditReportOfProcess_Shear\0"
    "SlotViewReportOfProcess_Shear\0"
    "SlotDeleteReportOfProcess_FrozenCmprs\0"
    "SlotMakeReportOfProcess_FrozenCmprs\0"
    "SlotEditReportOfProcess_FrozenCmprs\0"
    "SlotViewReportOfProcess_FrozenCmprs\0"
    "SlotDeleteReportOfProcess_Slump\0"
    "SlotMakeReportOfProcess_Slump\0"
    "SlotEditReportOfProcess_Slump\0"
    "SlotViewReportOfProcess_Slump\0"
    "on_btnObrazecAdd_3_clicked\0"
    "on_btnObrazecEdit_3_clicked\0"
    "on_btnObrazecDel_3_clicked\0"
    "on_btnProbaDataSave_clicked\0"
    "on_btnProbaDataCancel_clicked\0"
    "on_btnProbaOfObjectSave_clicked\0"
    "on_btnProbaOfObjectCancel_clicked\0"
    "on_btnProbaOfSkvazhinaSave_clicked\0"
    "on_btnProbaOfSkvazhinaCancel_clicked\0"
    "on_btnTest01_clicked\0on_btnTest02_clicked\0"
    "on_btnTest03_clicked\0on_btnTest04_clicked\0"
    "on_btnTest05_clicked\0on_btnTest06_clicked\0"
    "on_pushButton_clicked\0on_btnSelectObrazec_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_WidgetTwoPanels[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
     112,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  574,    2, 0x06 /* Public */,
       3,    1,  575,    2, 0x06 /* Public */,
       5,    1,  578,    2, 0x06 /* Public */,
       7,    1,  581,    2, 0x06 /* Public */,
       9,    1,  584,    2, 0x06 /* Public */,
      11,    1,  587,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      12,    0,  590,    2, 0x08 /* Private */,
      13,    0,  591,    2, 0x08 /* Private */,
      14,    0,  592,    2, 0x08 /* Private */,
      15,    0,  593,    2, 0x08 /* Private */,
      16,    0,  594,    2, 0x08 /* Private */,
      17,    0,  595,    2, 0x08 /* Private */,
      18,    0,  596,    2, 0x08 /* Private */,
      19,    0,  597,    2, 0x08 /* Private */,
      20,    0,  598,    2, 0x08 /* Private */,
      21,    0,  599,    2, 0x08 /* Private */,
      22,    0,  600,    2, 0x08 /* Private */,
      23,    0,  601,    2, 0x08 /* Private */,
      24,    0,  602,    2, 0x08 /* Private */,
      25,    0,  603,    2, 0x08 /* Private */,
      26,    0,  604,    2, 0x08 /* Private */,
      27,    0,  605,    2, 0x08 /* Private */,
      28,    0,  606,    2, 0x08 /* Private */,
      29,    0,  607,    2, 0x08 /* Private */,
      30,    0,  608,    2, 0x08 /* Private */,
      31,    0,  609,    2, 0x08 /* Private */,
      32,    0,  610,    2, 0x08 /* Private */,
      33,    0,  611,    2, 0x08 /* Private */,
      33,    2,  612,    2, 0x08 /* Private */,
      37,    0,  617,    2, 0x08 /* Private */,
      38,    0,  618,    2, 0x08 /* Private */,
      39,    0,  619,    2, 0x08 /* Private */,
      40,    0,  620,    2, 0x08 /* Private */,
      41,    0,  621,    2, 0x08 /* Private */,
      42,    0,  622,    2, 0x08 /* Private */,
      43,    0,  623,    2, 0x08 /* Private */,
      44,    0,  624,    2, 0x08 /* Private */,
      45,    0,  625,    2, 0x08 /* Private */,
      46,    0,  626,    2, 0x08 /* Private */,
      47,    0,  627,    2, 0x08 /* Private */,
      48,    0,  628,    2, 0x08 /* Private */,
      49,    0,  629,    2, 0x08 /* Private */,
      50,    0,  630,    2, 0x08 /* Private */,
      51,    0,  631,    2, 0x08 /* Private */,
      52,    0,  632,    2, 0x08 /* Private */,
      53,    0,  633,    2, 0x08 /* Private */,
      54,    0,  634,    2, 0x08 /* Private */,
      55,    0,  635,    2, 0x08 /* Private */,
      56,    0,  636,    2, 0x08 /* Private */,
      57,    0,  637,    2, 0x08 /* Private */,
      58,    0,  638,    2, 0x08 /* Private */,
      59,    0,  639,    2, 0x08 /* Private */,
      60,    0,  640,    2, 0x08 /* Private */,
      61,    0,  641,    2, 0x08 /* Private */,
      62,    0,  642,    2, 0x08 /* Private */,
      63,    0,  643,    2, 0x08 /* Private */,
      64,    0,  644,    2, 0x08 /* Private */,
      65,    0,  645,    2, 0x08 /* Private */,
      66,    0,  646,    2, 0x08 /* Private */,
      67,    0,  647,    2, 0x08 /* Private */,
      68,    0,  648,    2, 0x08 /* Private */,
      69,    0,  649,    2, 0x08 /* Private */,
      70,    0,  650,    2, 0x08 /* Private */,
      71,    0,  651,    2, 0x08 /* Private */,
      72,    0,  652,    2, 0x08 /* Private */,
      73,    0,  653,    2, 0x08 /* Private */,
      74,    0,  654,    2, 0x08 /* Private */,
      75,    0,  655,    2, 0x08 /* Private */,
      76,    0,  656,    2, 0x08 /* Private */,
      77,    0,  657,    2, 0x08 /* Private */,
      78,    0,  658,    2, 0x08 /* Private */,
      79,    0,  659,    2, 0x08 /* Private */,
      80,    0,  660,    2, 0x08 /* Private */,
      81,    0,  661,    2, 0x08 /* Private */,
      82,    0,  662,    2, 0x08 /* Private */,
      83,    0,  663,    2, 0x08 /* Private */,
      84,    0,  664,    2, 0x08 /* Private */,
      85,    0,  665,    2, 0x08 /* Private */,
      86,    0,  666,    2, 0x08 /* Private */,
      87,    0,  667,    2, 0x08 /* Private */,
      88,    0,  668,    2, 0x08 /* Private */,
      89,    0,  669,    2, 0x08 /* Private */,
      90,    0,  670,    2, 0x08 /* Private */,
      91,    0,  671,    2, 0x08 /* Private */,
      92,    0,  672,    2, 0x08 /* Private */,
      93,    0,  673,    2, 0x08 /* Private */,
      94,    0,  674,    2, 0x08 /* Private */,
      95,    0,  675,    2, 0x08 /* Private */,
      96,    0,  676,    2, 0x08 /* Private */,
      97,    0,  677,    2, 0x08 /* Private */,
      98,    0,  678,    2, 0x08 /* Private */,
      99,    0,  679,    2, 0x08 /* Private */,
     100,    0,  680,    2, 0x08 /* Private */,
     101,    0,  681,    2, 0x08 /* Private */,
     102,    0,  682,    2, 0x08 /* Private */,
     103,    0,  683,    2, 0x08 /* Private */,
     104,    0,  684,    2, 0x08 /* Private */,
     105,    0,  685,    2, 0x08 /* Private */,
     106,    0,  686,    2, 0x08 /* Private */,
     107,    0,  687,    2, 0x08 /* Private */,
     108,    0,  688,    2, 0x08 /* Private */,
     109,    0,  689,    2, 0x08 /* Private */,
     110,    0,  690,    2, 0x08 /* Private */,
     111,    0,  691,    2, 0x08 /* Private */,
     112,    0,  692,    2, 0x08 /* Private */,
     113,    0,  693,    2, 0x08 /* Private */,
     114,    0,  694,    2, 0x08 /* Private */,
     115,    0,  695,    2, 0x08 /* Private */,
     116,    0,  696,    2, 0x08 /* Private */,
     117,    0,  697,    2, 0x08 /* Private */,
     118,    0,  698,    2, 0x08 /* Private */,
     119,    0,  699,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    2,
    QMetaType::Void, 0x80000000 | 6,    2,
    QMetaType::Void, 0x80000000 | 8,    2,
    QMetaType::Void, 0x80000000 | 10,    2,
    QMetaType::Void, 0x80000000 | 10,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 34, 0x80000000 | 34,   35,   36,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void WidgetTwoPanels::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<WidgetTwoPanels *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->SignalCurrentChanged(); break;
        case 1: _t->SignalCurrChangedToObject((*reinterpret_cast< const TDBTableRecordObject(*)>(_a[1]))); break;
        case 2: _t->SignalCurrChangedToSkvazhina((*reinterpret_cast< const TDBTableRecordSkvazhina(*)>(_a[1]))); break;
        case 3: _t->SignalCurrChangedToProba((*reinterpret_cast< const TDBTableRecordProba(*)>(_a[1]))); break;
        case 4: _t->SignalCurrChangedToObrazec((*reinterpret_cast< const TDBTableRecordObrazec(*)>(_a[1]))); break;
        case 5: _t->SignalObrazecSelectedByButton((*reinterpret_cast< const TDBTableRecordObrazec(*)>(_a[1]))); break;
        case 6: _t->SlotOnDataBaseStatusChanged(); break;
        case 7: _t->SlotOnMainTreeSelectChanged(); break;
        case 8: _t->SlotObjectAdd(); break;
        case 9: _t->SlotObjectDel(); break;
        case 10: _t->SlotObjectEdit(); break;
        case 11: _t->SlotObjectView(); break;
        case 12: _t->SlotSkvazhinaAdd(); break;
        case 13: _t->SlotSkvazhinaDel(); break;
        case 14: _t->SlotSkvazhinaEdit(); break;
        case 15: _t->SlotSkvazhinaView(); break;
        case 16: _t->SlotProbaAdd(); break;
        case 17: _t->SlotProbaDel(); break;
        case 18: _t->SlotProbaEdit(); break;
        case 19: _t->SlotProbaView(); break;
        case 20: _t->SlotTableViewObjectsSelectionChanged(); break;
        case 21: _t->SlotTableViewSkvazhinaSelectionChanged(); break;
        case 22: _t->SlotTableViewProbaSelectionChanged(); break;
        case 23: _t->SlotProbaOfObjectCurrentChanged(); break;
        case 24: _t->ProbaOfObjectButtonsShowHide(); break;
        case 25: _t->SlotProbaOfSkvazhinaCurrentChanged(); break;
        case 26: _t->ProbaOfSkvazhinaButtonsShowHide(); break;
        case 27: _t->SlotProbaDataCurrentChanged(); break;
        case 28: _t->SlotProbaDataCurrentChanged((*reinterpret_cast< const QModelIndex(*)>(_a[1])),(*reinterpret_cast< const QModelIndex(*)>(_a[2]))); break;
        case 29: _t->ProbaDataButtonsShowHide(); break;
        case 30: _t->SetColumnUnionsInProbaDataTable(); break;
        case 31: _t->SlotPRS3_NonCombined_Hide(); break;
        case 32: _t->SlotPRS3_NonCombined_Show(); break;
        case 33: _t->SlotProbaDataContextMenu(); break;
        case 34: _t->SlotProbaDataDoubleClickAction(); break;
        case 35: _t->SlotImportDataOfExperiment_Prs3(); break;
        case 36: _t->SlotDeleteDataOfExperiment_Prs3(); break;
        case 37: _t->SlotViewDataOfExperiment_Prs3(); break;
        case 38: _t->SlotCorrectDataOfExperiment_Prs3(); break;
        case 39: _t->SlotImportDataOfExperiment_Cmprs(); break;
        case 40: _t->SlotDeleteDataOfExperiment_Cmprs(); break;
        case 41: _t->SlotViewDataOfExperiment_Cmprs(); break;
        case 42: _t->SlotCorrectDataOfExperiment_Cmprs(); break;
        case 43: _t->SlotImportDataOfExperiment_Shear(); break;
        case 44: _t->SlotDeleteDataOfExperiment_Shear(); break;
        case 45: _t->SlotViewDataOfExperiment_Shear(); break;
        case 46: _t->SlotCorrectDataOfExperiment_Shear(); break;
        case 47: _t->SlotImportDataOfExperiment_FrozenCmprs(); break;
        case 48: _t->SlotDeleteDataOfExperiment_FrozenCmprs(); break;
        case 49: _t->SlotViewDataOfExperiment_FrozenCmprs(); break;
        case 50: _t->SlotCorrectDataOfExperiment_FrozenCmprs(); break;
        case 51: _t->SlotImportDataOfExperiment_Slump(); break;
        case 52: _t->SlotDeleteDataOfExperiment_Slump(); break;
        case 53: _t->SlotViewDataOfExperiment_Slump(); break;
        case 54: _t->SlotCorrectDataOfExperiment_Slump(); break;
        case 55: _t->SlotMakeProcessOfExperiment_Prs3_All(); break;
        case 56: _t->SlotViewProcessOfExperiment_Prs3_All(); break;
        case 57: _t->SlotCorrectProcessOfExperiment_Prs3_All(); break;
        case 58: _t->SlotDeleteProcessOfExperiment_Prs3_All(); break;
        case 59: _t->SlotMakeProcessOfExperiment_Cmprs(); break;
        case 60: _t->SlotViewProcessOfExperiment_Cmprs(); break;
        case 61: _t->SlotCorrectProcessOfExperiment_Cmprs(); break;
        case 62: _t->SlotDeleteProcessOfExperiment_Cmprs(); break;
        case 63: _t->SlotMakeProcessOfExperiment_Shear(); break;
        case 64: _t->SlotViewProcessOfExperiment_Shear(); break;
        case 65: _t->SlotCorrectProcessOfExperiment_Shear(); break;
        case 66: _t->SlotDeleteProcessOfExperiment_Shear(); break;
        case 67: _t->SlotMakeProcessOfExperiment_FrozenCmprs(); break;
        case 68: _t->SlotViewProcessOfExperiment_FrozenCmprs(); break;
        case 69: _t->SlotCorrectProcessOfExperiment_FrozenCmprs(); break;
        case 70: _t->SlotDeleteProcessOfExperiment_FrozenCmprs(); break;
        case 71: _t->SlotMakeProcessOfExperiment_Slump(); break;
        case 72: _t->SlotViewProcessOfExperiment_Slump(); break;
        case 73: _t->SlotCorrectProcessOfExperiment_Slump(); break;
        case 74: _t->SlotDeleteProcessOfExperiment_Slump(); break;
        case 75: _t->SlotDeleteReportOfProcess_Prs3_All(); break;
        case 76: _t->SlotMakeReportOfProcess_Prs3_All(); break;
        case 77: _t->SlotEditReportOfProcess_Prs3_All(); break;
        case 78: _t->SlotViewReportOfProcess_Prs3_All(); break;
        case 79: _t->SlotDeleteReportOfProcess_Cmprs(); break;
        case 80: _t->SlotMakeReportOfProcess_Cmprs(); break;
        case 81: _t->SlotEditReportOfProcess_Cmprs(); break;
        case 82: _t->SlotViewReportOfProcess_Cmprs(); break;
        case 83: _t->SlotDeleteReportOfProcess_Shear(); break;
        case 84: _t->SlotMakeReportOfProcess_Shear(); break;
        case 85: _t->SlotEditReportOfProcess_Shear(); break;
        case 86: _t->SlotViewReportOfProcess_Shear(); break;
        case 87: _t->SlotDeleteReportOfProcess_FrozenCmprs(); break;
        case 88: _t->SlotMakeReportOfProcess_FrozenCmprs(); break;
        case 89: _t->SlotEditReportOfProcess_FrozenCmprs(); break;
        case 90: _t->SlotViewReportOfProcess_FrozenCmprs(); break;
        case 91: _t->SlotDeleteReportOfProcess_Slump(); break;
        case 92: _t->SlotMakeReportOfProcess_Slump(); break;
        case 93: _t->SlotEditReportOfProcess_Slump(); break;
        case 94: _t->SlotViewReportOfProcess_Slump(); break;
        case 95: _t->on_btnObrazecAdd_3_clicked(); break;
        case 96: _t->on_btnObrazecEdit_3_clicked(); break;
        case 97: _t->on_btnObrazecDel_3_clicked(); break;
        case 98: _t->on_btnProbaDataSave_clicked(); break;
        case 99: _t->on_btnProbaDataCancel_clicked(); break;
        case 100: _t->on_btnProbaOfObjectSave_clicked(); break;
        case 101: _t->on_btnProbaOfObjectCancel_clicked(); break;
        case 102: _t->on_btnProbaOfSkvazhinaSave_clicked(); break;
        case 103: _t->on_btnProbaOfSkvazhinaCancel_clicked(); break;
        case 104: _t->on_btnTest01_clicked(); break;
        case 105: _t->on_btnTest02_clicked(); break;
        case 106: _t->on_btnTest03_clicked(); break;
        case 107: _t->on_btnTest04_clicked(); break;
        case 108: _t->on_btnTest05_clicked(); break;
        case 109: _t->on_btnTest06_clicked(); break;
        case 110: _t->on_pushButton_clicked(); break;
        case 111: _t->on_btnSelectObrazec_clicked(); break;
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
        case 5:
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
            using _t = void (WidgetTwoPanels::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalCurrentChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (WidgetTwoPanels::*)(const TDBTableRecordObject & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalCurrChangedToObject)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (WidgetTwoPanels::*)(const TDBTableRecordSkvazhina & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalCurrChangedToSkvazhina)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (WidgetTwoPanels::*)(const TDBTableRecordProba & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalCurrChangedToProba)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (WidgetTwoPanels::*)(const TDBTableRecordObrazec & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalCurrChangedToObrazec)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (WidgetTwoPanels::*)(const TDBTableRecordObrazec & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&WidgetTwoPanels::SignalObrazecSelectedByButton)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject WidgetTwoPanels::staticMetaObject = { {
    QMetaObject::SuperData::link<QSplitter::staticMetaObject>(),
    qt_meta_stringdata_WidgetTwoPanels.data,
    qt_meta_data_WidgetTwoPanels,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *WidgetTwoPanels::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *WidgetTwoPanels::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_WidgetTwoPanels.stringdata0))
        return static_cast<void*>(this);
    return QSplitter::qt_metacast(_clname);
}

int WidgetTwoPanels::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QSplitter::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 112)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 112;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 112)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 112;
    }
    return _id;
}

// SIGNAL 0
void WidgetTwoPanels::SignalCurrentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void WidgetTwoPanels::SignalCurrChangedToObject(const TDBTableRecordObject & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void WidgetTwoPanels::SignalCurrChangedToSkvazhina(const TDBTableRecordSkvazhina & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void WidgetTwoPanels::SignalCurrChangedToProba(const TDBTableRecordProba & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void WidgetTwoPanels::SignalCurrChangedToObrazec(const TDBTableRecordObrazec & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void WidgetTwoPanels::SignalObrazecSelectedByButton(const TDBTableRecordObrazec & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE

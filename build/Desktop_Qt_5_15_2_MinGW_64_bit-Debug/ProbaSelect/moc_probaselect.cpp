/****************************************************************************
** Meta object code from reading C++ file 'probaselect.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../ProbaSelect/SRC/probaselect.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/qplugin.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'probaselect.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_ProbaSelect_t {
    QByteArrayData data[1];
    char stringdata0[12];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_ProbaSelect_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_ProbaSelect_t qt_meta_stringdata_ProbaSelect = {
    {
QT_MOC_LITERAL(0, 0, 11) // "ProbaSelect"

    },
    "ProbaSelect"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_ProbaSelect[] = {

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

void ProbaSelect::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    Q_UNUSED(_o);
    Q_UNUSED(_id);
    Q_UNUSED(_c);
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject ProbaSelect::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ProbaSelect.data,
    qt_meta_data_ProbaSelect,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *ProbaSelect::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ProbaSelect::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ProbaSelect.stringdata0))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "ProbaSelectPluginInterface"))
        return static_cast< ProbaSelectPluginInterface*>(this);
    if (!strcmp(_clname, "com.ProgressGeo.Plugin.ProbaSelectPluginInterface/0.1"))
        return static_cast< ProbaSelectPluginInterface*>(this);
    return QObject::qt_metacast(_clname);
}

int ProbaSelect::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    return _id;
}

QT_PLUGIN_METADATA_SECTION
static constexpr unsigned char qt_pluginMetaData[] = {
    'Q', 'T', 'M', 'E', 'T', 'A', 'D', 'A', 'T', 'A', ' ', '!',
    // metadata version, Qt version, architectural requirements
    0, QT_VERSION_MAJOR, QT_VERSION_MINOR, qPluginArchRequirements(),
    0xbf, 
    // "IID"
    0x02,  0x78,  0x2f,  'P',  'r',  'o',  'g',  'r', 
    'e',  's',  's',  'G',  'e',  'o',  '.',  'L', 
    'i',  'g',  'a',  'S',  'o',  'f',  't',  '.', 
    'P',  'r',  'o',  'b',  'a',  'S',  'e',  'l', 
    'e',  'c',  't',  'P',  'l',  'u',  'g',  'i', 
    'n',  'I',  'n',  't',  'e',  'r',  'f',  'a', 
    'c',  'e', 
    // "className"
    0x03,  0x6b,  'P',  'r',  'o',  'b',  'a',  'S', 
    'e',  'l',  'e',  'c',  't', 
    // "MetaData"
    0x04,  0xa3,  0x65,  'D',  'e',  's',  'c',  'r', 
    0x78,  0x26,  'S',  'e',  'l',  'e',  'c',  't', 
    ' ',  't',  'h',  'e',  ' ',  'p',  'r',  'o', 
    'b',  'a',  ' ',  'e',  'l',  'e',  'm',  'e', 
    'n',  't',  ' ',  'f',  'r',  'o',  'm',  ' ', 
    'd',  'a',  't',  'a',  'b',  'a',  's',  'e', 
    0x64,  'N',  'a',  'm',  'e',  0x71,  'P',  'r', 
    'o',  'b',  'a',  'S',  'e',  'l',  'e',  'c', 
    't',  'P',  'l',  'u',  'g',  'i',  'n',  0x67, 
    'V',  'e',  'r',  's',  'i',  'o',  'n',  0x63, 
    '0',  '.',  '1', 
    0xff, 
};
QT_MOC_EXPORT_PLUGIN(ProbaSelect, ProbaSelect)

QT_WARNING_POP
QT_END_MOC_NAMESPACE

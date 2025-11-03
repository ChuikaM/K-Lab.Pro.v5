#-------------------------------------------------
#
# Project created by QtCreator 2019-10-15T10:29:56
#
#-------------------------------------------------

QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4) {
    QT += widgets
    DEFINES += HAVE_QT5
}

CONFIG -= debug_and_release debug_and_release_target

TARGET = qt_template
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

# Признак того, что это тестовое приложение
# (в частности, по этому признаку для приложения могут
# быть открыты некоторые приватные методы классов)
DEFINES += IT_IS_TESTING

CONFIG(debug, debug|release){
    BUILD_SUB_PATH = QT5_DEBUG
}else{
    BUILD_SUB_PATH = QT5_RELEASE
}

BUILD_PATH = $${_PRO_FILE_PWD_}/../../BLD
RCC_DIR = $${BUILD_PATH}/RCC/$${BUILD_SUB_PATH}
UI_DIR  = $${BUILD_PATH}/UI/$${BUILD_SUB_PATH}
MOC_DIR = $${BUILD_PATH}/MOC/$${BUILD_SUB_PATH}
OBJECTS_DIR = $${BUILD_PATH}/OBJ/$${BUILD_SUB_PATH}

SOURCES += \
    ../../SRC/main.cpp \
    ../../SRC/mainwindow.cpp \
    ../../../../DataManager/SRC/database.cpp \
    ../../../../DataManager/SRC/datatablestruct.cpp \
    ../../../../EXTLIB/DesignPatterns/property_container.cpp \
    ../../../../DataManager/SRC/debug_cfg.cpp

HEADERS  += \
    ../../SRC/mainwindow.h \
    ../../SRC/version.h \
    ../../../../DataManager/SRC/database.h \
    ../../../../DataManager/SRC/datasignals.h \
    ../../../../DataManager/SRC/datatablestruct.h \
    ../../../../EXTLIB/math_methods/void_value_work.h \
    ../../../../EXTLIB/DesignPatterns/property_container.h \
    ../../../../DataManager/SRC/debug_cfg.h

FORMS    += \
    ../../SRC/mainwindow.ui

INCLUDEPATH += ../../SRC \
               ../../../../DataManager/SRC \
               ../../../../EXTLIB/math_methods \
               ../../../../EXTLIB/DesignPatterns
DEPENDPATH  += ../../SRC \
               ../../../../DataManager/SRC \
               ../../../../EXTLIB/math_methods \
               ../../../../EXTLIB/DesignPatterns

win32 {
RC_FILE += ../../SRC/appinfo.rc
LIBS += -lsetupapi
}

RESOURCES += \
    ../../SRC/res.qrc


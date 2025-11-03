#-------------------------------------------------
#
# Project created by QtCreator 2019-09-26T10:47:29
#
#-------------------------------------------------

QT       += core gui widgets sql printsupport xml axcontainer

VERSION_MAJOR = 0
VERSION_MINOR = 1
VERSION_BUILD=$$system(git rev-list HEAD --count)

DEFINES += PLUGIN_VERSION_NO=$$VERSION_MAJOR
DEFINES += PLUGIN_SUBVERSION_NO=$$VERSION_MINOR
DEFINES += PLUGIN_VERSION_BUILD=$$VERSION_BUILD

TARGET = ReportTemplateEdit
TEMPLATE = app

greaterThan (QT_MAJOR_VERSION, 4): QT += widgets
greaterThan (QT_MAJOR_VERSION, 4): DEFINES += HAVE_QT5

CONFIG(debug, debug|release){
    BUILD_FLAG = debug
#    BUILD_SUB_PATH = DEBUG
}else{
    BUILD_FLAG = release
#    BUILD_SUB_PATH = RELEASE
}
CONFIG -= debug_and_release debug_and_release_target
#CONFIG -= debug_and_release_target
#CONFIG += debug_and_release_target

#BUILD_PATH = $${_PRO_FILE_PWD_}/../BUILDS/$${BUILD_SUB_PATH}
#RCC_DIR = $${BUILD_PATH}/RCC/
#UI_DIR  = $${BUILD_PATH}/UI/
#MOC_DIR = $${BUILD_PATH}/MOC/
#OBJECTS_DIR = $${BUILD_PATH}/OBJ/

#template_edit.commands   = $(COPY_FILE) \"$$shell_path($$PWD\\..\\BIN\\$${BUILD_SUB_PATH}\\ReportTemplateEdit.exe)\" \"$$shell_path($$PWD\\..\\..\\..\\BIN\\$${BUILD_SUB_PATH})\"
#template_edit1.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\BIN\\$${BUILD_SUB_PATH}\\ReportTemplateEdit.exe)\" \"$$shell_path($$PWD\\..\\..\\..\\..\\PLUGINS\\DataManager\\BIN\\$${BUILD_SUB_PATH})\"
#first.depends  = $(first) template_edit template_edit1
#export(first.depends)
#export(template_edit.commands)
#export(template_edit1.commands)
#QMAKE_EXTRA_TARGETS += first template_edit template_edit1

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

EXE_PATH = $$OUT_PWD/$${TARGET}.exe
EXE_PATH_DST = $$OUT_PWD/../klabpro/$${TARGET}.exe
win32 {
    EXE_PATH ~= s,/,\\,g
    EXE_PATH_DST ~= s,/,\\,g
    message($$EXE_PATH $$EXE_PATH_DST)
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$EXE_PATH) $$quote($$EXE_PATH_DST)
}
# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    ./SRC/main.cpp       \
    ./SRC/mainwindow.cpp \
    ../DataManager/SRC/reportparams.cpp

HEADERS  += \
    ./SRC/mainwindow.h  \
    ../DataManager/SRC/reportparams.h \
    ../EXTLIB/DesignPatterns/property_container.h \
    ../EXTLIB/math_methods/void_value_work.h

FORMS += \
    ./SRC/mainwindow.ui

INCLUDEPATH += \
    ./SRC               \
    ../EXTLIB/math_methods \
    ../EXTLIB/DesignPatterns    \
    ../DataManager/SRC

DEPENDPATH += \
    ./SRC               \

RESOURCES += \
    ../DataManager/SRC/pics.qrc \
    ./SRC/styles.qrc \
    ./SRC/icons.qrc

win32 {
RC_FILE += ../DataManager/SRC/appinfo.rc
}

QMAKE_CXXFLAGS += -std=c++11
DEFINES += HAVE_C11

LOCAL_CFLAGS += -Wno-unused-function

#DISTFILES += \
#    ../../../SRC/PICS/graph_prepare_08.png

DISTFILES += \
    test_diagramm.uml


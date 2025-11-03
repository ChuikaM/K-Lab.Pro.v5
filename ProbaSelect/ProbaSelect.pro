#-------------------------------------------------
#
# Project created by QtCreator 2018-02-12T16:50:05
#
#-------------------------------------------------

QT       += widgets sql

TARGET = ProbaSelect
TEMPLATE = lib

CONFIG(debug, debug|release){
    BUILD_FLAG = debug
#    BUILD_SUB_PATH = DEBUG
}else{
    BUILD_FLAG = release
#    BUILD_SUB_PATH = RELEASE
}
CONFIG -= debug_and_release debug_and_release_target

DEFINES += PROBASELECT_LIBRARY

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DLL_PATH = $$OUT_PWD/$${TARGET}.dll
DLL_PATH_DST = $$OUT_PWD/../klabpro/$${TARGET}.dll
win32 {
    DLL_PATH ~= s,/,\\,g
    DLL_PATH_DST ~= s,/,\\,g
    message($$DLL_PATH $$DLL_PATH_DST)
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$DLL_PATH) $$quote($$DLL_PATH_DST)
}


# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

#CONFIG (release, debug|release):DLLDESTDIR = ../../../PLUGINS/ProbaSelect/RELEASE
#CONFIG (debug  , debug|release):DLLDESTDIR = ../../../PLUGINS/ProbaSelect/DEBUG

SOURCES += \
            ./SRC/probaselect.cpp \
            ./SRC/dbtreemodel.cpp \
            ./SRC/dm.cpp \
            ./SRC/database.cpp \
            ./SRC/dialogonerecobjects.cpp \
            ./SRC/dialogonerecobrazec.cpp \
            ./SRC/dialogonerecproba.cpp \
            ./SRC/dialogonerecskvazhina.cpp \
            ./SRC/widgettreeview.cpp \
            ./SRC/widgettreebuttons.cpp \
            ./SRC/widgettreefilter.cpp

HEADERS +=\
            ./SRC/probaselect_interface.h \
            ./SRC/probaselect.h \
            ./SRC/dbtablestruct.h \
            ./SRC/dbsignals.h \
            ./SRC/dbtreemodel.h \
            ./SRC/dm.h \
            ./SRC/database.h \
            ./SRC/dialogonerecobjects.h \
            ./SRC/dialogonerecobrazec.h \
            ./SRC/dialogonerecproba.h \
            ./SRC/dialogonerecskvazhina.h \
            ./SRC/widgettreeview.h \
            ./SRC/widgettreebuttons.h \
            ./SRC/widgettreefilter.h

unix {
    target.path = /usr/lib
    INSTALLS += target
}

INCLUDEPATH +=  ./SRC

DEPENDPATH  +=  ./SRC

RESOURCES += \
                ./SRC/pics.qrc

FORMS += \
            ./SRC/dialogonerecobjects.ui \
            ./SRC/dialogonerecobrazec.ui \
            ./SRC/dialogonerecproba.ui \
            ./SRC/dialogonerecskvazhina.ui \
            ./SRC/widgettreeview.ui \
            ./SRC/widgettreebuttons.ui \
            ./SRC/widgettreefilter.ui

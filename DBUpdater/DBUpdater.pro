#-------------------------------------------------
#
# Project created by QtCreator 2019-02-18T12:37:34
#
#-------------------------------------------------

QT       += core gui sql widgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = DBUpdater
TEMPLATE = lib

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


CONFIG(debug, debug|release){
    BUILD_FLAG = debug
#    BUILD_SUB_PATH = DEBUG
    DEFINES += IS_DEBUG
}else{
    BUILD_FLAG = release
#    BUILD_SUB_PATH = RELEASE
    DEFINES += IS_RELEASE
}
CONFIG -= debug_and_release debug_and_release_target


DLL_PATH = $$OUT_PWD/$${TARGET}.dll
DLL_PATH_DST = $$OUT_PWD/../klabpro/$${TARGET}.dll
win32 {
    DLL_PATH ~= s,/,\\,g
    DLL_PATH_DST ~= s,/,\\,g
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$DLL_PATH) $$quote($$DLL_PATH_DST)
}


#CONFIG -= debug_and_release_target
#CONFIG += debug_and_release_target

#BUILD_PATH = $${_PRO_FILE_PWD_}/../BUILDS/$${BUILD_SUB_PATH}
#RCC_DIR = $${BUILD_PATH}/RCC/
#UI_DIR  = $${BUILD_PATH}/UI/
#MOC_DIR = $${BUILD_PATH}/MOC/
#OBJECTS_DIR = $${BUILD_PATH}/OBJ/



SOURCES +=\
    ./SRC/main.cpp \
    ./SRC/mainwindow.cpp \
    ./SRC/database.cpp

HEADERS  += \
    ./SRC/mainwindow.h \
    ./SRC/database.h

FORMS    += \
    ./SRC/mainwindow.ui

#-------------------------------------------------
#
# Project created by QtCreator 2019-07-29T10:44:37
#
#-------------------------------------------------

QT       += core gui axcontainer

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Test_FindAnomalyDeviatedPoints
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS \
           HAVE_C11

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += main.cpp\
        mainwindow.cpp \
               ../../../DataManager/SRC/experiment_data.cpp \
               ../../../EXTLIB/DATAFILE/DATAFILE.C \
               ../../../EXTLIB/ZIP/unzip.cpp \
               ../../../EXTLIB/ZIP/zip.cpp \
               ../../../EXTLIB/ZIP/zipglobal.cpp \
               ../../../EXTLIB/math_methods/math_methods.cpp

HEADERS  += mainwindow.h \
               ../../../DataManager/SRC/experiment_data.h \
               ../../../EXTLIB/DATAFILE/DATAFILE.H \
               ../../../EXTLIB/ZIP/unzip.h \
               ../../../EXTLIB/ZIP/unzip_p.h \
               ../../../EXTLIB/ZIP/zip.h \
               ../../../EXTLIB/ZIP/zip_p.h \
               ../../../EXTLIB/ZIP/zipentry_p.h \
               ../../../EXTLIB/ZIP/zipglobal.h \
               ../../../EXTLIB/math_methods/math_methods.h

RESOURCES += \
               ../../../DataManager/SRC/pics.qrc

FORMS    += mainwindow.ui

INCLUDEPATH += ../../../DataManager/SRC/ \
               ../../../EXTLIB/DATAFILE/ \
               ../../../EXTLIB/ZIP/ \
               ../../../EXTLIB/math_methods/ \
               ./


DEPENDPATH  += ../../../DataManager/SRC/ \
               ../../../EXTLIB/DATAFILE/ \
               ../../../EXTLIB/ZIP/ \
               ../../../EXTLIB/math_methods/ \
               ./

LIBS += -lz

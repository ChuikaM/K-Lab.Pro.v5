#-------------------------------------------------
#
# Project created by QtCreator 2018-03-19T16:42:49
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ExpDataImportTest
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += main.cpp\
        mainwindow.cpp \
    dialogimport0.cpp \
    dm.cpp \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv.cpp \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_dialog.cpp \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_readsaveparams.cpp \
    physicalunits.cpp \
    dialogdataenter.cpp \
    dialogdataenter_done.cpp \
    dialogdataenter_abort.cpp \
    dialogdataenter_overwrite.cpp \
    dialogtestmain_proba.cpp

HEADERS  += mainwindow.h \
    ../../ProbaSelect/SRC/probaselect_interface.h \
    dialogimport0.h \
    dm.h \
    triaxialcompression.h \
    experiment_metadata.h \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv.h \
    interface_import_triaxialcompression.h \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_types.h \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_dialog.h \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_readsaveparams.h \
    physicalunits.h \
    dialogdataenter.h \
    dialogdataenter_done.h \
    dialogdataenter_abort.h \
    dialogdataenter_overwrite.h \
    dialogtestmain_proba.h

FORMS    += mainwindow.ui \
    dialogimport0.ui \
    IMPORT_TRIAXIAL_COMPRESSION/CSV/import_triaxialcompression_csv_dialog.ui \
    dialogdataenter.ui \
    dialogdataenter_done.ui \
    dialogdataenter_abort.ui \
    dialogdataenter_overwrite.ui \
    dialogtestmain_proba.ui

INCLUDEPATH += ../../ProbaSelect/SRC \
               ./IMPORT_TRIAXIAL_COMPRESSION/CSV/

DEPENDPATH  += ../../ProbaSelect/SRC \
               ./IMPORT_TRIAXIAL_COMPRESSION/CSV/

RESOURCES += \
    pics.qrc

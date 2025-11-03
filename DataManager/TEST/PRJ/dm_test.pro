#-------------------------------------------------
#
# Project created by QtCreator 2018-02-12T18:14:50
#
#-------------------------------------------------

QT       += core gui sql printsupport xml
greaterThan (QT_MAJOR_VERSION, 4): QT += widgets
greaterThan (QT_MAJOR_VERSION, 4): DEFINES += HAVE_QT5

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ProbaSelectCall
TEMPLATE = app

CONFIG(debug, debug|release) {
    BUILD_FLAG = debug
    DEFINES += IS_DEBUG
} else {
    BUILD_FLAG = release
    DEFINES += IS_RELEASE
}
DESTDIR = ../../../TESTBIN/$${BUILD_FLAG}

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
    ../SRC/dbdialogobjects.cpp \
    ../SRC/dbdialogskvazhini.cpp \
    ../SRC/main.cpp \
    ../SRC/mainwindow.cpp

HEADERS  += \
    ../SRC/dbdialogobjects.h \
    ../SRC/dbdialogskvazhini.h \
    ../SRC/mainwindow.h \
    ../../SRC/datamanager_interface.h

FORMS    += \
    ../SRC/dbdialogobjects.ui \
    ../SRC/dbdialogskvazhini.ui \
    ../SRC/mainwindow.ui \
    ../SRC/tempdialog.ui

INCLUDEPATH += ../SRC \
               ../../SRC \
               ../../../EXTLIB/QgebComplexTableView

DEPENDPATH  += ../SRC \
               ../../SRC \
               ../../../EXTLIB/QgebComplexTableView

RESOURCES += \
    ../SRC/pics.qrc

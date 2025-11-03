#-------------------------------------------------
#
# Project created by QtCreator 2019-10-15T10:29:56
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG -= debug_and_release debug_and_release_target

TARGET = liga_data_convert
TEMPLATE = app

DEFINES += QT_DEPRECATED_WARNINGS

#CONFIG(debug, debug|release){
#    BUILD_SUB_PATH = QT5_DEBUG
#}else{
#    BUILD_SUB_PATH = QT5_RELEASE
#}

#BUILD_PATH = $${_PRO_FILE_PWD_}/../../BLD
#RCC_DIR = $${BUILD_PATH}/RCC/$${BUILD_SUB_PATH}
#UI_DIR  = $${BUILD_PATH}/UI/$${BUILD_SUB_PATH}
#MOC_DIR = $${BUILD_PATH}/MOC/$${BUILD_SUB_PATH}
#OBJECTS_DIR = $${BUILD_PATH}/OBJ/$${BUILD_SUB_PATH}


#doc_copy0.target    = $$OUT_PWD\\DOC
#doc_copy0.commands  = $(MKDIR) \"$$shell_path($$OUT_PWD\\DOC)\"
#doc_copy1.target    = $$OUT_PWD\\DOC\\IMAGES
#doc_copy1.commands  = $(MKDIR) \"$$shell_path($$OUT_PWD\\DOC\\IMAGES)\"
#doc_copy2.target    = $$OUT_PWD\\DOC\\index.html
#doc_copy2.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\..\\DOC\\index.html)\"  \"$$shell_path($$OUT_PWD\\DOC)\"
#doc_copy2.depends   = doc_copy0
#doc_copy3.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\..\\DOC\\IMAGES\\*.*)\" \"$$shell_path($$OUT_PWD\\DOC\\IMAGES)\"
#first.depends  = $(first) doc_copy0 doc_copy1 doc_copy2 doc_copy3
##first.depends  = $(first) doc_copy0 doc_copy1 doc_copy2
#export(first.depends)
#export(doc_copy0.commands)
#export(doc_copy1.commands)
#export(doc_copy2.commands)
#export(doc_copy3.commands)
#QMAKE_EXTRA_TARGETS += first doc_copy0 doc_copy1 doc_copy2 doc_copy3
##QMAKE_EXTRA_TARGETS += first doc_copy0 doc_copy1 doc_copy2




SOURCES += \
    ./SRC/main.cpp \
    ./SRC/mainwindow.cpp \
    ./SRC/dlg_experimentproperties.cpp \
    ../EXTLIB/ZIP/unzip.cpp \
    ../EXTLIB/ZIP/zip.cpp \
    ../EXTLIB/ZIP/zipglobal.cpp \
    ../EXTLIB/DATAFILE/DATAFILE.C \
    ../EXTLIB/math_methods/math_methods.cpp \
#    ../DataManager/SRC/basestruct.cpp \
    ../DataManager/SRC/datatablestruct.cpp \
    ../DataManager/SRC/experiment_data.cpp \
#    ./SRC/datatablestruct.cpp \
#    ./SRC/experiment_data.cpp \
#    ../DataManager/SRC/basestruct.cpp

HEADERS  += \
    ./SRC/mainwindow.h \
    ./SRC/version.h \
    ./SRC/dlg_experimentproperties.h \
    ../EXTLIB/ZIP/unzip.h \
    ../EXTLIB/ZIP/zip.h \
    ../EXTLIB/ZIP/zipglobal.h \
    ../EXTLIB/DATAFILE/DATAFILE.H \
    ../EXTLIB/math_methods/math_methods.h \
    ../EXTLIB/ZIP/unzip_p.h \
    ../EXTLIB/ZIP/zip_p.h \
    ../EXTLIB/DesignPatterns/property_container.h \
    ../DataManager/SRC/basestruct.h \
    ../DataManager/SRC/datatablestruct.h \
    ../DataManager/SRC/experiment_data.h
#    ./SRC/datatablestruct.h \
#    ./SRC/experiment_data.h
#    ../DataManager/SRC/basestruct.h

FORMS    += \
    ./SRC/mainwindow.ui \
    ./SRC/dlg_experimentproperties.ui

#INCLUDEPATH += $$PWD/../Minibus
#DEPENDPATH += $$PWD/../Minibus

INCLUDEPATH += \
               ./SRC \
               ../DataManager/SRC     \
               ../EXTLIB/ZIP \
               ../EXTLIB/DATAFILE \
               ../EXTLIB/math_methods \
               ../EXTLIB/DesignPatterns

DEPENDPATH  += \
               ./SRC \
               ../DataManager/SRC     \
               ../EXTLIB/ZIP          \
               ../EXTLIB/DATAFILE     \
               ../EXTLIB/math_methods \
               ../EXTLIB/DesignPatterns

LIBS += -lz

QMAKE_CXXFLAGS += -std=c++11
DEFINES += HAVE_C11

win32 {
RC_FILE += ./SRC/appinfo.rc
LIBS += -lsetupapi
}

RESOURCES += \
    ./SRC/res.qrc


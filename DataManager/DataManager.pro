#-------------------------------------------------
#
# Project created by QtCreator 2018-02-12T16:50:05
#
#-------------------------------------------------

QT       += core gui widgets sql printsupport xml axcontainer

# Версия 0.2 поддерживает работу с базами данных, имеющими структуру v1.X и v2.0
VERSION_MAJOR = 0
VERSION_MINOR = 2
#message($${PWD})
#message($${OUT_PWD})
#exists($${PWD}) {
#    message("exist")
#} else {
#    message("not exist")
#}
VERSION_BUILD=$$system(git rev-list HEAD --count)

#DEFINES += PLUGIN_VERSION_NO=\\\"$$VERSION_MAJOR\\\"
#DEFINES += PLUGIN_SUBVERSION_NO=\\\"$$VERSION_MINOR\\\"
#DEFINES += PLUGIN_VERSION_BUILD=\\\"$$VERSION_BUILD\\\"
DEFINES += PLUGIN_VERSION_NO=$$VERSION_MAJOR
DEFINES += PLUGIN_SUBVERSION_NO=$$VERSION_MINOR
DEFINES += PLUGIN_VERSION_BUILD=$$VERSION_BUILD

TARGET = DataManager
TEMPLATE = lib

DLL_PATH = $$OUT_PWD/$${TARGET}.dll
DLL_PATH_DST = $$OUT_PWD/../klabpro/$${TARGET}.dll
win32 {
    DLL_PATH ~= s,/,\\,g
    DLL_PATH_DST ~= s,/,\\,g
    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$DLL_PATH) $$quote($$DLL_PATH_DST)
}


#DESTDIR = ../klabpro/$${DESTDIR}
#QMAKE_POST_LINK += cp ./DataManager.dll ../klabpro/DataManager.dll
#DESTDIR += .


#target.path = ../$$TARGET
#INSTALLS += target

# using shell_path() to correct path depending on platform
# escaping quotes and backslashes for file paths
#datamanager_interface.commands = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\datamanager_interface.*)\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#first.depends = $(first) datamanager_interface
#export(first.depends)
#export(datamanager_interface.commands)
#QMAKE_EXTRA_TARGETS += first datamanager_interface

#message (-----------------------------------------------)
#PREP = ../SRC/database.cpp
PREP_FLAGS      = -std=gnu++11 -DPREP_FOR_DOC -DUNICODE -DKLABPRO_VERSION_NO=0 -DKLABPRO_SUBVERSION_NO=1  \
                    -DKLABPRO_VERSION_BUILD=67 -DCHECK_SOFTWARE_REGISTRATION -DHAVE_QT5 -DIS_DEBUG         \
                    -DQT_DEPRECATED_WARNINGS -DQT_QML_DEBUG -DQT_WIDGETS_LIB -DQT_GUI_LIB -DQT_SQL_LIB      \
                    -DQT_CORE_LIB -DQT_NEEDS_QMAIN

QT_HEADERS_PATH =   \
#QT_HEADERS_PATH = -I. -I..\PLUGINS\DataManager  \
                    -I.\SRC   \
#                    -I.$${PWD}/../EXTLIB/qnumpadspinbox  \
#                    -I.\EXTLIB\SoftwareRegistration\_DISTRIBUTIVE   \
                    -I.\EXTLIB\math_methods   \
                    -I.\EXTLIB\DesignPatterns
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include        \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include\QtWidgets \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include\QtGui   \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include\QtANGLE \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include\QtSql   \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\include\QtCore \
#                    -I.\BUILDS\DEBUG\MOC \
#                    -I.\BUILDS\DEBUG\UI \
#                    -IC:\Qt\Qt5.8.0\5.8\mingw53_32\mkspecs\win32-g++
message (-----------------------------------------------)
#PATH_KLABPRO_PROJECT = $$absolute_path($${PWD}/..)


#message($${QT_HEADERS_PATH})


greaterThan (QT_MAJOR_VERSION, 4): QT += widgets
greaterThan (QT_MAJOR_VERSION, 4): DEFINES += HAVE_QT5
greaterThan (QT_MAJOR_VERSION, 5): DEFINES += HAVE_QT6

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
#CONFIG -= debug_and_release_target
#CONFIG += debug_and_release_target

#win32: DLLDESTDIR = $${_PRO_FILE_PWD_}/../../PLUGINS/DataManager/BIN/$${BUILD_SUB_PATH}

#BUILD_PATH = $${_PRO_FILE_PWD_}/../BUILDS/$${BUILD_SUB_PATH}
#RCC_DIR = $${BUILD_PATH}/RCC/
#UI_DIR  = $${BUILD_PATH}/UI/
#MOC_DIR = $${BUILD_PATH}/MOC/
#OBJECTS_DIR = $${BUILD_PATH}/OBJ/

DEFINES += DATAMANAGER_LIBRARY

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

DEFINES += IT_IS_UI_PROTOTYPE


# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

#CONFIG (release, debug|release):DLLDESTDIR = ../../../PLUGINS/ProbaSelect/RELEASE
#CONFIG (debug  , debug|release):DLLDESTDIR = ../../../PLUGINS/ProbaSelect/DEBUG

SOURCES += \
    ./../EXTLIB/ZIP/unzip.cpp \
    ./../EXTLIB/ZIP/zip.cpp \
    ./../EXTLIB/ZIP/zipglobal.cpp \
    ./../EXTLIB/DATAFILE/DATAFILE.C \
    ./../EXTLIB/QgebComplexTableView/qgebcomplextableview.cpp \
    ./../EXTLIB/TableViewStyle/Style.cpp \
    ./../EXTLIB/qcustomplot/qcpdocumentobject.cpp \
    ./../EXTLIB/qcustomplot/qcustomplot.cpp \
    ./../EXTLIB/math_methods/math_methods.cpp \
    ./../EXTLIB/qnumpadspinbox/qnumpadspinbox.cpp \
    ./../EXTLIB/DesignPatterns/property_container.cpp \
    ./../EXTLIB/qlineview/qlineview.cpp \
    ./SRC/datamanager.cpp \
    ./SRC/database.cpp \
    ./SRC/datatreemodel.cpp \
    ./SRC/widgettreeview.cpp \
    ./SRC/widgettreebuttons.cpp \
    ./SRC/widgettreefilter.cpp \
    ./SRC/probadatamodel.cpp \
    ./SRC/widgettwopanels.cpp \
    ./SRC/probaofobjectmodel.cpp \
    ./SRC/probaofskvazhinamodel.cpp \
    ./SRC/experiment_data.cpp \
    ./SRC/datatablestruct.cpp \
    ./SRC/report.cpp \
    ./SRC/reportparamsdialog.cpp \
    ./SRC/reportparamsgruntparamnamedialog.cpp \
#    ./SRC/reportparamsdialog_v2.cpp \
    ./SRC/reportparams.cpp \
    ./SRC/dlg_experimentcmprs.cpp \
    ./SRC/dlg_experimentprs3.cpp \
    ./SRC/dlg_metadataprs3_sigma3question.cpp \
    ./SRC/dlg_onerecobjects.cpp \
    ./SRC/dlg_onerecobrazec.cpp \
    ./SRC/dlg_onerecproba.cpp \
    ./SRC/dlg_onerecskvazhina.cpp \
    ./SRC/dlg_processcmprs.cpp \
    ./SRC/dlg_processprs3cu.cpp \
    ./SRC/dlg_processprs3fce.cpp \
    ./SRC/dlg_treeelementselect.cpp \
    ./SRC/dlg_processhear.cpp \
    ./SRC/dlg_experimentdataprepareconfig.cpp \
    ./SRC/dlg_reportparamsvalueformat.cpp \
    ./SRC/dlg_reportparamsfileformat.cpp \
    ./SRC/dlg_report_template_edit_msword.cpp \
    ./SRC/dlg_exp_fromtable_cmprs.cpp \
    ./SRC/dlg_experimentshear.cpp \
    ./SRC/dlg_processprs3enu.cpp \
    ./SRC/dlg_processprs3e50.cpp \
    ./SRC/reportparamsdialog_v3.cpp \
    ./SRC/dlg_processprs3eur.cpp \
    ./SRC/dlg_processprs3dilatan.cpp \
    ./SRC/dlg_experimentfrozencmprs.cpp \
    ./SRC/dlg_processfrozencmprs.cpp \
    ./SRC/dlg_processcmprs2.cpp \
    ./SRC/dlg_cfg_process_cmprs.cpp \
    ./SRC/dlg_experimentslump.cpp \
    ./SRC/dlg_processslump.cpp \
    ./SRC/dlg_experiment_scaleparams.cpp \
    ./SRC/experiment_type_data_SLUMP.cpp \
    ./SRC/dlg_processslump_curvetypeselect.cpp \
    ./SRC/debug_cfg.cpp \
    ./SRC/dialog.cpp \
    ./SRC/dlg_processcmprs_intervals.cpp \
    ./SRC/mkdlggoodlinesetting1.cpp \
    dialog_importsummarytable.cpp

#   ../../SRC/probaselect.cpp \

HEADERS += \
    ./../EXTLIB/ZIP/unzip.h \
    ./../EXTLIB/ZIP/unzip_p.h \
    ./../EXTLIB/ZIP/zip.h \
    ./../EXTLIB/ZIP/zip_p.h \
    ./../EXTLIB/ZIP/zipentry_p.h \
    ./../EXTLIB/ZIP/zipglobal.h \
    ./../EXTLIB/DATAFILE/DATAFILE.H \
    ./../EXTLIB/QgebComplexTableView/qgebcomplextableview.h \
    ./../EXTLIB/TableViewStyle/Style.h \
    ./../EXTLIB/qcustomplot/qcpdocumentobject.h \
    ./../EXTLIB/qcustomplot/qcustomplot.h \
    ./../EXTLIB/math_methods/math_methods.h \
    ./../EXTLIB/DesignPatterns/property_container.h \
    ./../EXTLIB/math_methods/void_value_work.h \
    ./../EXTLIB/qnumpadspinbox/qnumpadspinbox.h \
    ./../EXTLIB/qlineview/qlineview.h \
    ./SRC/datamanager.h \
    ./SRC/database.h \
    ./SRC/datasignals.h \
    ./SRC/datatablestruct.h \
    ./SRC/datatreemodel.h \
    ./SRC/widgettreeview.h \
    ./SRC/widgettreebuttons.h \
    ./SRC/widgettreefilter.h \
    ./SRC/datamanager_interface.h \
    ./SRC/experiment_data.h \
    ./SRC/probadatamodel.h \
    ./SRC/widgettwopanels.h \
    ./SRC/probaofobjectmodel.h \
    ./SRC/probaofskvazhinamodel.h \
    ./SRC/version.h \
    ./SRC/report.h \
    ./SRC/reportparamsdialog.h \
    ./SRC/reportparamsgruntparamnamedialog.h \
    ./SRC/reportparams.h \
#    ./SRC/reportparamsdialog_v2.h \
    ./SRC/dlg_experimentcmprs.h \
    ./SRC/dlg_experimentprs3.h \
    ./SRC/dlg_metadataprs3_sigma3question.h \
    ./SRC/dlg_onerecobjects.h \
    ./SRC/dlg_onerecobrazec.h \
    ./SRC/dlg_onerecproba.h \
    ./SRC/dlg_onerecskvazhina.h \
    ./SRC/dlg_processcmprs.h \
    ./SRC/dlg_processprs3cu.h \
    ./SRC/dlg_processprs3fce.h \
    ./SRC/dlg_treeelementselect.h \
    ./SRC/dlg_processhear.h \
    ./SRC/dlg_experimentdataprepareconfig.h \
#    ./SRC/SoftwareRegistration/softwareregistration.h \
    ./SRC/dlg_reportparamsvalueformat.h \
    ./SRC/dlg_reportparamsfileformat.h \
    ./SRC/dlg_report_template_edit_msword.h \
    ./SRC/msoffice_vba.h \
    ./SRC/dlg_exp_fromtable_cmprs.h \
    ./SRC/dlg_experimentshear.h \
    ./SRC/dlg_processprs3enu.h \
    ./SRC/dlg_processprs3e50.h \
    ./SRC/reportparamsdialog_v3.h \
    ./SRC/dlg_processprs3eur.h \
    ./SRC/dlg_processprs3dilatan.h \
    ./SRC/dlg_experimentfrozencmprs.h \
    ./SRC/dlg_processfrozencmprs.h \
    ./SRC/dlg_processcmprs2.h \
    ./SRC/dlg_cfg_process_cmprs.h \
    ./SRC/programm_options.h \
    ./SRC/dlg_experimentslump.h \
    ./SRC/dlg_processslump.h \
    ./SRC/dlg_experiment_scaleparams.h \
    ./SRC/experiment_type_names.h \
    ./SRC/experiment_type_data_SLUMP.h \
    ./SRC/dlg_processslump_curvetypeselect.h \
    ./SRC/debug_cfg.h \
    ./SRC/basestruct.h \
    ./SRC/basesignals.h \
    ./SRC/dialog.h \
    ./SRC/mkdlggoodlinesetting1.h   \
    ./SRC/dlg_processcmprs_intervals.h \
    dialog_importsummarytable.h


#   ../SRC/probaselect_interface.h \
#   ../SRC/probaselect.h \

unix {
    target.path = /usr/lib
    INSTALLS += target
}
win32 {
RC_FILE += ./SRC/appinfo.rc
}



INCLUDEPATH +=  ../SRC \
                ../EXTLIB/ZIP \
                ../EXTLIB/DATAFILE \
                ../EXTLIB/QgebComplexTableView \
                ../EXTLIB/TableViewStyle \
                ../EXTLIB/qcustomplot \
                ../EXTLIB/math_methods \
                ../EXTLIB/qnumpadspinbox \
                ../EXTLIB/qlineview \
                ../EXTLIB/DesignPatterns
#               ../EXTLIB/SoftwareRegistration/_DISTRIBUTIVE \

DEPENDPATH  +=  ../SRC \
                ../EXTLIB/ZIP \
                ../EXTLIB/DATAFILE \
                ../EXTLIB/QgebComplexTableView \
                ../EXTLIB/TableViewStyle \
                ../EXTLIB/qcustomplot \
                ../EXTLIB/math_methods \
                ../EXTLIB/qnumpadspinbox \
                ../EXTLIB/qlineview \
                ../EXTLIB/DesignPatterns
#               ../EXTLIB/SoftwareRegistration/_DISTRIBUTIVE \

RESOURCES += \
    $${PWD}/SRC/pics.qrc
#    ./../SRC/pics.qrc
#   ./../../../LIGA/SRC/pics.qrc

FORMS += \
    SRC/dialog.ui \
    SRC/mkdlggoodlinesetting1.ui \
    \
    ./SRC/widgettreeview.ui \
    ./SRC/widgettreebuttons.ui \
    ./SRC/widgettreefilter.ui \
    ./SRC/widgettwopanels.ui \
    ./SRC/reportparamsdialog.ui \
    ./SRC/reportparamsgruntparamnamedialog.ui \
#    ./SRC/reportparamsdialog_v2.ui \
    ./SRC/dlg_experimentcmprs.ui \
    ./SRC/dlg_experimentprs3.ui \
    ./SRC/dlg_metadataprs3_sigma3question.ui \
    ./SRC/dlg_onerecobjects.ui \
    ./SRC/dlg_onerecobrazec.ui \
    ./SRC/dlg_onerecproba.ui \
    ./SRC/dlg_onerecskvazhina.ui \
    ./SRC/dlg_processcmprs.ui \
    ./SRC/dlg_processprs3cu.ui \
    ./SRC/dlg_processprs3fce.ui \
    ./SRC/dlg_treeelementselect.ui \
    ./SRC/dlg_processhear.ui \
    ./SRC/dlg_experimentdataprepareconfig.ui \
    ./SRC/dlg_reportparamsvalueformat.ui \
    ./SRC/dlg_reportparamsfileformat.ui \
    ./SRC/dlg_report_template_edit_msword.ui \
    ./SRC/dlg_exp_fromtable_cmprs.ui \
    ./SRC/dlg_experimentshear.ui \
    ./SRC/dlg_processprs3enu.ui \
    ./SRC/dlg_processprs3e50.ui \
    ./SRC/reportparamsdialog_v3.ui \
    ./SRC/dlg_processprs3eur.ui \
    ./SRC/dlg_processprs3dilatan.ui \
    ./SRC/dlg_experimentfrozencmprs.ui \
    ./SRC/dlg_processfrozencmprs.ui \
    ./SRC/dlg_processcmprs2.ui \
    ./SRC/dlg_cfg_process_cmprs.ui \
    ./SRC/dlg_experimentslump.ui \
    ./SRC/dlg_processslump.ui \
    ./SRC/dlg_experiment_scaleparams.ui \
    ./SRC/dlg_processslump_curvetypeselect.ui \
    ./SRC/dlg_processcmprs_intervals.ui \
    ./SRC/mk_dlggoodlinesetting.ui  \
    dialog_importsummarytable.ui

LIBS += -lz

QMAKE_CXXFLAGS += -std=c++11
DEFINES += HAVE_C11

LOCAL_CFLAGS += -Wno-unused-function

DISTFILES += \
    ./SRC/PICS/graph_prepare_08.png

win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
else:unix:!macx: LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
INCLUDEPATH += $${PWD}/../SoftwareRegistration/SRC/
DEPENDPATH += $${PWD}/../SoftwareRegistration/SRC/


#SUBDIRS = TemplateEdit_Prs3_MSWord
#TemplateEdit_Prs3_MSWord.file = TemplateEdit_Prs3_MSWord.pro

# ------------------------------------------
# Дополнительные действия при сборке проекта
# ------------------------------------------

## Копирование h-файлов plugin-а

#datamanager_interface.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\datamanager_interface.h)\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#datamanager_addheader1.commands = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\basestruct.h           )\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#datamanager_addheader2.commands = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\basesignals.h          )\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#datamanager_json.commands = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\datamanager_interface.json)\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#datamanager_addheader3.commands = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\reportparams.h         )\" \"$$shell_path($$PWD\\..\\..\\PLUGINS\\DataManager)\"
#prep.commands = g++ -E -P -C $$PREP_FLAGS $$QT_HEADERS_PATH ../SRC/database.cpp -o ../DOC/database.cpp.ii    #команда

## Копирование пакета документации

#PLUGIN_DOC_DIR = $$DLLDESTDIR\\DOC


#doc_mkdir000.target    = $${PLUGIN_DOC_DIR}
#doc_mkdir000.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR})\"
## создание поддиректории DOC/GOST в выходной директории
#doc_mkdir100.target    = $${PLUGIN_DOC_DIR}\\GOST
#doc_mkdir100.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST)\"
## создание поддиректории DOC/USERS_MANUAL в выходной директории
#doc_mkdir200.target    = $${PLUGIN_DOC_DIR}\\USERS_MANUAL
#doc_mkdir200.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL)\"

## создание поддиректории DOC/GOST/HTML в выходной директории
#doc_mkdir110.target    = $${PLUGIN_DOC_DIR}\\GOST\\HTML
#doc_mkdir110.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML)\"
## создание поддиректории DOC/GOST/PDF в выходной директории
#doc_mkdir120.target    = $${PLUGIN_DOC_DIR}\\GOST\\PDF
#doc_mkdir120.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\PDF)\"
## создание поддиректории DOC/USERS_MANUAL/HTML в выходной директории
#doc_mkdir210.target    = $${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML
#doc_mkdir210.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML)\"
## создание поддиректории DOC/USERS_MANUAL/PDF в выходной директории
#doc_mkdir220.target    = $${PLUGIN_DOC_DIR}\\USERS_MANUAL\\PDF
#doc_mkdir220.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\PDF)\"

## создание поддиректории DOC/GOST/HTML/GOST_12248.4-2020_files в выходной директории
#doc_mkdir111.target    = $${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_12248.4-2020_files
#doc_mkdir111.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_12248.4-2020_files)\"
## создание поддиректории DOC/GOST/HTML/GOST_23161-2012_files в выходной директории
#doc_mkdir112.target    = $${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_23161-2012_files
#doc_mkdir112.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_23161-2012_files)\"
## создание поддиректории DOC/USERS_MANUAL/HTML/ProcessCmprs в выходной директории
#doc_mkdir211.target    = $${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessCmprs
#doc_mkdir211.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessCmprs)\"
## создание поддиректории DOC/USERS_MANUAL/HTML/ProcessSlump в выходной директории
#doc_mkdir212.target    = $${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessSlump
#doc_mkdir212.commands  = $(MKDIR) \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessSlump)\"

## копирование документов из исходной поддиректории DOC/GOST/HTML в поддиректорию DOC/GOST/HTML выходной директории
#doc_copy110.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\GOST\\HTML\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML)\"
#doc_copy110.depends   = doc_mkdir110
## копирование документов из исходной поддиректории DOC/GOST/PDF в поддиректорию DOC/GOST/PDF выходной директории
#doc_copy120.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\GOST\\PDF\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\PDF)\"
#doc_copy120.depends   = doc_mkdir120
## копирование документов из исходной поддиректории DOC/USERS_MANUAL/HTML в поддиректорию DOC/USERS_MANUAL/HTML выходной директории
#doc_copy210.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\USERS_MANUAL\\HTML\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML)\"
#doc_copy210.depends   = doc_mkdir210
## копирование документов из исходной поддиректории DOC/USERS_MANUAL/PDF в поддиректорию DOC/USERS_MANUAL/PDF выходной директории
#doc_copy220.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\USERS_MANUAL\\PDF\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\PDF)\"
#doc_copy220.depends   = doc_mkdir220

## копирование документов из исходной поддиректории DOC/GOST/HTML/GOST_12248.4-2020_files в поддиректорию DOC/GOST/HTML/GOST_12248.4-2020_files выходной директории
#doc_copy111.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\GOST\\HTML\\GOST_12248.4-2020_files\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_12248.4-2020_files)\"
#doc_copy111.depends   = doc_mkdir111
## копирование документов из исходной поддиректории DOC/GOST/HTML/GOST_23161-2012_files в поддиректорию DOC/GOST/HTML/GOST_23161-2012_files выходной директории
#doc_copy112.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\GOST\\HTML\\GOST_23161-2012_files\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\GOST\\HTML\\GOST_23161-2012_files)\"
#doc_copy112.depends   = doc_mkdir112
## копирование документов из исходной поддиректории DOC/USERS_MANUAL/HTML/ProcessCmprs в поддиректорию DOC/USERS_MANUAL/HTML/ProcessCmprs выходной директории
#doc_copy211.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\USERS_MANUAL\\HTML\\ProcessCmprs\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessCmprs)\"
#doc_copy211.depends   = doc_mkdir211
## копирование документов из исходной поддиректории DOC/USERS_MANUAL/HTML/ProcessSlump в поддиректорию DOC/USERS_MANUAL/HTML/ProcessSlump выходной директории
#doc_copy212.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\DOC\\USERS_MANUAL\\HTML\\ProcessSlump\\*.*)\" \"$$shell_path($${PLUGIN_DOC_DIR}\\USERS_MANUAL\\HTML\\ProcessSlump)\"
#doc_copy212.depends   = doc_mkdir212



### применение дополнительных действий

##first.depends  = $(first)    datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_addheader3 prep \
##first.depends  = $(first)    datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_addheader3 \
#first.depends  = $(first)    datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_json \
#                             doc_mkdir000 doc_mkdir100 doc_mkdir200 \
#                             doc_mkdir110 doc_mkdir120 \
#                             doc_mkdir210 doc_mkdir220 \
#                             doc_mkdir111 \
#                             doc_mkdir112 \
#                             doc_mkdir211 \
#                             doc_mkdir212 \
#                             doc_copy000  doc_copy100  doc_copy200 \
#                             doc_copy110  doc_copy120  \
#                             doc_copy210 doc_copy220 \
#                             doc_copy111  \
#                             doc_copy112  \
#                             doc_copy211  \
#                             doc_copy212

#export(first.depends)
#export(datamanager_interface.commands)
#export(datamanager_addheader1.commands)
#export(datamanager_addheader2.commands)
##export(datamanager_addheader3.commands)
#export(datamanager_json.commands)
##export(prep.commands)
#export(doc_mkdir000.commands)
#export(doc_mkdir100.commands)
#export(doc_mkdir200.commands)
#export(doc_mkdir110.commands)
#export(doc_mkdir120.commands)
#export(doc_mkdir210.commands)
#export(doc_mkdir220.commands)
#export(doc_mkdir111.commands)
#export(doc_mkdir112.commands)
#export(doc_mkdir211.commands)
#export(doc_mkdir212.commands)
#export(doc_copy000.commands)
#export(doc_copy100.commands)
#export(doc_copy200.commands)
#export(doc_copy110.commands)
#export(doc_copy120.commands)
#export(doc_copy210.commands)
#export(doc_copy220.commands)
#export(doc_copy111.commands)
#export(doc_copy112.commands)
#export(doc_copy211.commands)
#export(doc_copy212.commands)

##QMAKE_EXTRA_TARGETS += first datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_addheader3 prep \
##QMAKE_EXTRA_TARGETS += first datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_addheader3 \
#QMAKE_EXTRA_TARGETS += first datamanager_interface datamanager_addheader1 datamanager_addheader2 datamanager_json \
#                             doc_mkdir000 doc_mkdir100 doc_mkdir200 \
#                             doc_mkdir110 doc_mkdir120 \
#                             doc_mkdir210 doc_mkdir220 \
#                             doc_mkdir111 \
#                             doc_mkdir112 \
#                             doc_mkdir211 \
#                             doc_mkdir212 \
#                             doc_copy000  doc_copy100  doc_copy200 \
#                             doc_copy110  doc_copy120  \
#                             doc_copy210  doc_copy220 \
#                             doc_copy111  \
#                             doc_copy112  \
#                             doc_copy211  \
#                             doc_copy212


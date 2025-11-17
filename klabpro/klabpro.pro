#-------------------------------------------------
#
# Project created by QtCreator 2018-10-10T12:50:02
#
#-------------------------------------------------

QT       += core gui sql

VERSION_MAJOR = 0
VERSION_MINOR = 1
VERSION_BUILD=$$system(git rev-list HEAD --count)

message($$VERSION_BUILD)

#DEFINES += KLABPRO_VERSION_NO=\\\"$$VERSION_MAJOR\\\"
#DEFINES += KLABPRO_SUBVERSION_NO=\\\"$$VERSION_MINOR\\\"
#DEFINES += KLABPRO_VERSION_BUILD=\\\"$$VERSION_BUILD\\\"
DEFINES += KLABPRO_VERSION_NO=$$VERSION_MAJOR
DEFINES += KLABPRO_SUBVERSION_NO=$$VERSION_MINOR
DEFINES += KLABPRO_VERSION_BUILD=$$VERSION_BUILD

TARGET = K-Lab.Pro
TEMPLATE = app

#PATH_MAINPROC_PRO = $${PWD}
#PATH_KLABPRO_PROJECT = $$absolute_path($$PATH_MAINPROC_PRO/..)
#message ("KLABPRO FILE PRO")


# !!!ATT!!! uncomment if you need to check the
#           registration of the program
DEFINES += CHECK_SOFTWARE_REGISTRATION

greaterThan (QT_MAJOR_VERSION, 4): QT += widgets
greaterThan (QT_MAJOR_VERSION, 4): DEFINES += HAVE_QT5

CONFIG(debug, debug|release){
    BUILD_FLAG = debug
    DEFINES += IS_DEBUG
}else{
    BUILD_FLAG = release
    DEFINES += IS_RELEASE
}
CONFIG -= debug_and_release debug_and_release_target
#CONFIG -= debug_and_release_target
#CONFIG += debug_and_release_target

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
    ./SRC/main.cpp \
    ./SRC/mainwindow.cpp \
    ./SRC/toolbarwidget.cpp \
    ./SRC/dlgsettings.cpp \
    ./SRC/dlguseragreement.cpp \
    $${PWD}/../EXTLIB/qnumpadspinbox/qnumpadspinbox.cpp \
    $${PWD}/../EXTLIB/LogHelper/log_helper.cpp

HEADERS  += \
    ./SRC/mainwindow.h \
    ./SRC/toolbarwidget.h \
    ./SRC/dlgsettings.h \
    ./SRC/dlguseragreement.h \
    $${PWD}/../EXTLIB/qnumpadspinbox/qnumpadspinbox.h \
    ./SoftwareRegistration/softwareregistration.h \
    $${PWD}/../EXTLIB/LogHelper/log_helper.h \
    $${PWD}/../EXTLIB/LogHelper/log_helper_cfg.h

FORMS    += \
    ./SRC/mainwindow.ui \
    ./SRC/tempdialog.ui \
    ./SRC/toolbarwidget.ui \
    ./SRC/dlgsettings.ui \
    ./SRC/dlguseragreement.ui

RESOURCES += \
    ./SRC/pics.qrc \
    ./SRC/styles.qrc

INCLUDEPATH +=  \
#               ./SRC/ \
#                $${PWD}/../EXTLIB/qnumpadspinbox \
#               ./EXTLIB/math_methods \
#               ./EXTLIB/DesignPatterns \
                $${PWD}/../EXTLIB/LogHelper


#DEPENDPATH  += \
##DEPENDPATH  += .\PLUGINS/DataManager \
#               ./SRC/ \
#               ./EXTLIB/qnumpadspinbox
#               ./EXTLIB/LogHelper

win32 {
RC_FILE += $${PWD}/SRC/appinfo.rc
LIBS += -lsetupapi
#LIBS += -lsetupapi -lwsock32 -lws2_32
}



win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../DataManager -lDataManager
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../DataManager -lDataManager
else:unix:!macx: LIBS += -L$$OUT_PWD/../DataManager/ -lDataManager
INCLUDEPATH += $${PWD}/../DataManager/SRC
DEPENDPATH  += $${PWD}/../DataManager/SRC


win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
else:unix:!macx: LIBS += -L$$OUT_PWD/../SoftwareRegistration/ -lSoftwareRegistration
INCLUDEPATH += $${PWD}/../SoftwareRegistration/SRC
DEPENDPATH  += $${PWD}/../SoftwareRegistration/SRC


DISTFILES += \
    ./DataManager/SRC/PICS/graph_prepare_07a.png \
    ./SRC/icons/add.png \
    ./SRC/icons/add-scheme.png \
    ./SRC/icons/arrow-down.png \
    ./SRC/icons/arrow-up.png \
    ./SRC/icons/compression.png \
    ./SRC/icons/device_medium.png \
    ./SRC/icons/device_small.png \
    ./SRC/icons/down_bar.png \
    ./SRC/icons/down_nobar.png \
    ./SRC/icons/edit.png \
    ./SRC/icons/folder-open.png \
    ./SRC/icons/gauge.png \
    ./SRC/icons/hole.png \
    ./SRC/icons/nextstep.png \
    ./SRC/icons/open-excel.png \
    ./SRC/icons/pause.png \
    ./SRC/icons/point.png \
    ./SRC/icons/record.png \
    ./SRC/icons/remove.png \
    ./SRC/icons/remove-scheme.png \
    ./SRC/icons/spin-down.png \
    ./SRC/icons/spin-up.png \
    ./SRC/icons/start.png \
    ./SRC/icons/stop.png \
    ./SRC/icons/triaxial.png \
    ./SRC/icons/up_bar.png \
    ./SRC/icons/up_nobar.png \
    ./SRC/icons/x.png \
    ./SRC/icons/progressgeo_logo.ico \
    ./SRC/PICS/splitter-horizontal.png


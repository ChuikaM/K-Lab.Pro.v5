#-------------------------------------------------
#
# Project created by QtCreator 2019-01-31T11:25:12
#
#-------------------------------------------------

QT       += widgets

TARGET = SoftwareRegistration
TEMPLATE = lib
CONFIG += staticlib

CONFIG(debug, debug|release){
    BUILD_FLAG = debug
#    BUILD_SUB_PATH = DEBUG
}else{
    BUILD_FLAG = release
#    BUILD_SUB_PATH = RELEASE
}
CONFIG -= debug_and_release debug_and_release_target
#CONFIG -= debug_and_release_target
#CONFIG -= debug_and_release_target
#CONFIG += debug_and_release_target

#BUILD_PATH = $${_PRO_FILE_PWD_}/../BUILDS/$${BUILD_SUB_PATH}
#RCC_DIR = $${BUILD_PATH}/RCC/
#UI_DIR  = $${BUILD_PATH}/UI/
#MOC_DIR = $${BUILD_PATH}/MOC/
#OBJECTS_DIR = $${BUILD_PATH}/OBJ/


#datamanager_interface.commands  = $(COPY_FILE) \"$$shell_path($$PWD\\..\\SRC\\softwareregistration.h                    )\" \"$$shell_path($$PWD\\..\\_DISTRIBUTIVE)\"
#datamanager_bin.commands        = $(COPY_FILE) \"$$shell_path($$PWD\\..\\BIN_$${BUILD_SUB_PATH}\\libSoftwareRegistration.a)\" \"$$shell_path($$PWD\\..\\_DISTRIBUTIVE\\$${BUILD_SUB_PATH})\"
#first.depends  = $(first) datamanager_interface datamanager_bin
#export(first.depends)
#export(datamanager_interface.commands)
#export(datamanager_bin.commands)
#QMAKE_EXTRA_TARGETS += first datamanager_interface datamanager_bin


# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

#DLL_PATH = $$OUT_PWD/$${TARGET}.dll
#DLL_PATH_DST = $$OUT_PWD/../klabpro/$${TARGET}.dll
#win32 {
#    DLL_PATH ~= s,/,\\,g
#    DLL_PATH_DST ~= s,/,\\,g
#    message($$DLL_PATH $$DLL_PATH_DST)
#    QMAKE_POST_LINK += $$QMAKE_COPY $$quote($$DLL_PATH) $$quote($$DLL_PATH_DST)
#}

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ./SRC/crypter.cpp \
    ./SRC/diskid32.cpp \
    ./SRC/registrationdialog.cpp \
    ./SRC/softwareregistration.cpp

HEADERS += \
    ./SRC/crypter.h \
    ./SRC/registrationdialog.h \
    ./SRC/softwareregistration.h
unix {
    target.path = /usr/lib
    INSTALLS += target
}

FORMS += \
    ./SRC/registrationdialog.ui

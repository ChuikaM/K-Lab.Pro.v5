TEMPLATE = subdirs

CONFIG += ordered \
    qt





SUBDIRS += \
        SoftwareRegistration \
        ProbaSelect \
        ReportTemplateEdit \
        DataManager \
	DBUpdater \
        klabpro \
        DataConverter

#    EXTRA_BINFILES += \
#        $${THIRDPARTY_PATH}/glib-2.0/win32/bin/libgmodule-2.0.dll
#    EXTRA_BINFILES_WIN = $${EXTRA_BINFILES}
#    EXTRA_BINFILES_WIN ~= s,/,\\,g
#        DESTDIR_WIN = $${DESTDIR}
#    DESTDIR_WIN ~= s,/,\\,g
#    for(FILE,EXTRA_BINFILES_WIN){
#                QMAKE_POST_LINK +=$$quote(cmd /c copy /y $${FILE} $${DESTDIR_WIN}$$escape_expand(\n\t))
#    }




#QMAKE_POST_LINK += cp ./DataManager/DataManager.dll ../klabpro/DataManager.dll


#target.path = ../klabpro/$$OUT_PWD
#INSTALLS += target

#INCLUDEPATH += $$PWD/../DBUpdater
#DEPENDPATH += $$PWD/../DBUpdater

#win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Minibus/release/libMinibus.a
#else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../Minibus/debug/libMinibus.a
#else:unix:!macx: PRE_TARGETDEPS += $$OUT_PWD/../Minibus/libMinibus.a

# Это определение приводит к выводу в программный лог не только
# важных и критических отладочных сообщений, но и тех, которые
# формируются через qDebug
#DEFINES += QT_DEBUG

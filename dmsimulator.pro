TEMPLATE 	  = app
TARGET 		  = dmsimulator

QMAKE_ORIG_TARGET = $(TARGET)

RESOURCES         = dmsimulator.qrc
TRANSLATIONS      = dmsimulator_zh_CN.ts

#commin pri
include($(CPS_ROOT)/CPS/compile/cps_common.pri)
QT           += xml
unix {
     CONFIG(debug, debug|release) {
	LIBS += -lACEd
    LIBS += -lapplicationd
    LIBS += -ldatabased
     }else {
	LIBS += -lACE
	LIBS += -lapplication
    LIBS += -ldatabase
     }
}

win32 {	
#	CONFIG		+= console

	RC_FILE	 	 = dmsimulator.rc       

	CONFIG(debug, debug|release) {
		QMAKE_POST_LINK = $$QMAKE_COPY debug\\*.exe $(CPS_ENV)\\bin
	        LIBS += ACEd.lib 
			LIBS += libapplicationd.lib
			LIBS += libdatabased.lib
	}
	else{
		QMAKE_POST_LINK = $$QMAKE_COPY release\\*.exe $(CPS_ENV)\\bin
	        LIBS += ACE.lib 
			LIBS += libapplication.lib 
			LIBS += libdatabase.lib
	}
}


#install
{
	target.path=$$(CPS_ENV)/bin
	INSTALLS += target
}

HEADERS += main.h CSimulator.h COmsApp.h highlighter.h variantdelegate.h

SOURCES += main.cpp CSimulator.cpp COmsApp.cpp highlighter.cpp variantdelegate.cpp


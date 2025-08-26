QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    Month.cpp \
    Date.cpp \
    CalendarData.cpp \
    secondwindow.cpp \
    Event.cpp

HEADERS += \
    mainwindow.h \
    Month.h \
    Date.h \
    CalendarData.h \
    secondwindow.h \
    Event.h \
    ClickableLabel.h

FORMS += \
    mainwindow.ui \
    secondwindow.ui

RESOURCES += resource.qrc

# Windows executable icon
RC_FILE = appicon.rc

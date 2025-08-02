QT       += core gui widgets sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    dashboardwindow.cpp \
    userprofile.cpp \
    group.cpp \
    user.cpp \
    balancecalculator.cpp \
    addexpensedialog.cpp

HEADERS += \
    mainwindow.h \
    dashboardwindow.h \
    userprofile.h \
    group.h \
    user.h \
    balancecalculator.h \
    addexpensedialog.h

FORMS += \
    mainwindow.ui \
    dashboardwindow.ui \
    addexpensedialog.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

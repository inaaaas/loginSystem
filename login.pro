QT += widgets
CONFIG += c++17 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = 'your target'
SOURCES += \
    ApplicationController.cpp \
    LoginWindow.cpp \
    Page.cpp \
    SignUpWindow.cpp \
    main.cpp \
    mainDraw.cpp

HEADERS += \
    ApplicationController.h \
    LoginWindow.h \
    Page.h \
    SignUpWindow.h

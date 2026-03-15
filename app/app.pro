QT       += core gui widgets sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET   = addressbook
TEMPLATE = app

CONFIG  += c++17
CONFIG  -= app_bundle

# Treat warnings as errors for clean code
QMAKE_CXXFLAGS += -Wall -Wextra -Wpedantic

INCLUDEPATH += $$PWD/../include

HEADERS += \
    $$PWD/../include/contact.h          \
    $$PWD/../include/validator.h        \
    $$PWD/../include/databasemanager.h  \
    $$PWD/../include/contactdialog.h    \
    $$PWD/../include/mainwindow.h

SOURCES += \
    $$PWD/../src/main.cpp           \
    $$PWD/../src/validator.cpp      \
    $$PWD/../src/databasemanager.cpp \
    $$PWD/../src/contactdialog.cpp  \
    $$PWD/../src/mainwindow.cpp

# Installation rule (optional, for packaging)
target.path = /usr/local/bin
INSTALLS   += target

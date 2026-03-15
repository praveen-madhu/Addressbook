QT      += core sql testlib
QT      -= gui

TARGET   = addressbook_tests
TEMPLATE = app

CONFIG  += c++17 console
CONFIG  -= app_bundle

QMAKE_CXXFLAGS += -Wall -Wextra -Wpedantic

INCLUDEPATH += \
    $$PWD/../include \
    $$PWD

# main_test.cpp directly #includes tst_validator.cpp and tst_databasemanager.cpp
# (single-binary multi-suite pattern).  Only compile what isn't pulled in that way.
SOURCES += \
    $$PWD/main_test.cpp              \
    $$PWD/../src/validator.cpp       \
    $$PWD/../src/databasemanager.cpp

HEADERS += \
    $$PWD/../include/contact.h          \
    $$PWD/../include/validator.h        \
    $$PWD/../include/databasemanager.h

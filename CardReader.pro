QT -= gui
QT += dbus network

CONFIG += c++11 console
CONFIG -= app_bundle

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

LIBS += -lpcsclite
INCLUDEPATH += /usr/include/PCSC
LIBS += -lssl -lcrypto
INCLUDEPATH += /usr/include/openssl

SOURCES += \
        cardreader.cpp \
        cardreaderadaptor.cpp \
        main.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    cardreader.h \
    cardreaderadaptor.h

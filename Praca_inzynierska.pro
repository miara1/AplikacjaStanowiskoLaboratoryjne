QT       += core gui charts widgets serialport multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += core gui charts widgets serialport

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/EdycjaZdjecia.cpp \
    src/Kamera.cpp \
    src/LoadingWindow.cpp \
    src/MenadzerWykresow.cpp \
    src/SerieDynamiczne.cpp \
    src/SerieStatyczne.cpp \
    src/StylWykresu.cpp \
    src/checkbox.cpp \
    src/danesensorow.cpp \
    src/kolory.cpp \
    src/main.cpp \
    src/mainwindow.cpp \
    src/platforma.cpp \
    src/serialport.cpp \
    src/zapiszotworz.cpp

HEADERS += \
    inc/EdycjaZdjecia.hh \
    inc/Kamera.hh \
    inc/LoadingWindow.hh \
    inc/MenadzerWykresow.hh \
    inc/SerieDynamiczne.hh \
    inc/SerieStatyczne.hh \
    inc/StylWykresu.hh \
    inc/checkbox.hh \
    inc/danesensorow.hh \
    inc/define.hh \
    inc/kolory.hh \
    inc/mainwindow.hh \
    inc/platforma.hh \
    inc/serialport.hh \
    inc/zapiszotworz.hh

FORMS += \
    ui/mainwindow.ui

TRANSLATIONS += \
    Praca_inzynierska_en_GB.ts \
    Praca_inzynierska_pl_PL.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res/resources.qrc

DISTFILES += \
    plugin/funkcjaGaussa.so \
    plugin/funkcjaSchodkowa.so \
    plugin/funkcjaSinusoidalna.so \
    plugin/funkcjaTrojkatna.so \
    plugin/funkcjaWykladnicza.so

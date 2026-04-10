#ifndef STYLWYKRESU_H
#define STYLWYKRESU_H

#include <QObject>
#include <QChart>
#include <QColor>
#include <QFont>
#include "inc/kolory.hh"
#include <QVector>
#include <QLineSeries>
#include <QScatterSeries>
#include "checkbox.hh"
#include "SerieDynamiczne.hh"
#include "define.hh"
#include <QPushButton>
#include <QComboBox>
#include <QColorDialog>
#include <QPainter>
#include "SerieStatyczne.hh"


class StylWykresu : public QObject
{
    Q_OBJECT

public:
    StylWykresu(QObject* parent = nullptr, QFrame *ramkaEdycjiStylu = nullptr,
                QVector<SerieDynamiczne::SerieCheckBoxType>* wektorSerieDynam = nullptr,
                QVector<SerieStatyczne::DaneSeriiType>* wektorSerieStat = nullptr);

    void ustawStylOsi(QChart* chart, const QColor& kolor, const QFont& font);
    void ustawStylTla(QChart* chart, const QColor& kolor);
    void ustawWlasnyKolorSeriiDynamicznej(QLineSeries* seria, const QColor& kolor);
    void ustawDomyslnyKolorSeriiDynamicznej(SerieDynamiczne::SerieCheckBoxType* serieCheckBox);
    void ustawWlasnykolorSeriiStatycznej(QScatterSeries* seria, const QColor& kolor);
    bool ustawDomyslnyKolorSeriiStatycznej(QScatterSeries* seria);
    void inicjujPrzyciskiFrame();

public:

    void obslugaPrzyciskuZmianyKoloruDynam(QPushButton* ptrBtnKolorSeriaDynam);
    void obslugaComboGruboscDynam(QComboBox* ptrComboGruboscDynam);
    void obslugaComboStylLiniiDynam(QComboBox* ptrComboStylLiniiDynam);

    QPixmap pokolorujPixmap(const QPixmap &pixmap, const QColor &color);
    void UstawStylOsi(QAbstractSeries *seria);
private:

    Kolory kolory;
    QVector<QColor> wKolory;
    QFrame *ptrRamkaEdycjiStylu;
    QVector<SerieDynamiczne::SerieCheckBoxType>* ptrWektorSerieCheckBox;
    QVector<SerieStatyczne::DaneSeriiType>* ptrWektorDaneSerii;
};

#endif // STYLWYKRESU_H


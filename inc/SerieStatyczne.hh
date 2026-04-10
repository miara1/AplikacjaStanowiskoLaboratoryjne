#ifndef SERIESTATYCZNE_H
#define SERIESTATYCZNE_H

#include <QObject>
#include <QScatterSeries>
#include <QChart>
#include <QMessageBox>
#include <QValueAxis>
#include <QBoxPlotSeries>
#include <QBoxSet>

#include "define.hh"

class SerieStatyczne : public QObject
{
    Q_OBJECT

    struct DaneSerii {
        QScatterSeries* seria;
        QBoxPlotSeries* seriaBledow;
        QVector<QBoxSet*> wBledyPunktow;
        QVector<qreal> wPaskiBledow;
        QMap<int, QString> informacjeOPunktach;
        QVector<QVector<double>> wartosciInformacjeOPunktach;

        //konstruktor
        DaneSerii(QScatterSeries* seria = nullptr,
                  QBoxPlotSeries* seriaBledow = nullptr,
                  QVector<qreal> paskiBledow = {},
                  QMap<int, QString> informacje = {},
                  QVector<QBoxSet*> bledyPunktow = {},
                  QVector<QVector<double>> wartosciInformacjeOPunktach = {})
            : seria(seria),seriaBledow(seriaBledow), wPaskiBledow(paskiBledow),
            informacjeOPunktach(informacje),
            wBledyPunktow(bledyPunktow),
            wartosciInformacjeOPunktach(wartosciInformacjeOPunktach){} };

    QVector<DaneSerii> wSerie;
    int indexSeriiStatycznych; // Indeks bieżącej serii
    QChart* ptrChartStatyczna;
    float poprzedniYRoznic = 0;

    QScatterSeries* seriaRoznic = nullptr;


    void inicjujSerie();
    QObject* ptrParent;

public:
    explicit SerieStatyczne(QObject *parent = nullptr, QChart* chartStatyczna = nullptr);
    QScatterSeries* dodajPunktStatyczna(int index_serii = -1, QPointF punkt = QPointF(), QString informacjeOPomiarze = QString(), int najmniejsza = -1 ,
                                        int najwieksza = -1, double odchylenieSredniokwadratowe = -1 );
    QScatterSeries* dodajPunktStatyczna(QPointF punkt = QPointF(), QString informacjeOPomiarze = QString(), int najmniejsza = -1 , int najwieksza = -1,
                                        double odchylenieSredniokwadratowe = -1);
    int usunPunktStatyczna();
    void dodajBladStatyczna(int x, int y, int najmniejsza, int najwieksza, QBoxPlotSeries* boxPlotSeries);
    QVector<DaneSerii> getWSerie() const { return wSerie; }

    int getIndexSeriiStatycznych() const;
    bool inkrementujIndexSeriiStatycznych();

    using DaneSeriiType = DaneSerii; // możliwość używania SerieCheckBox jako typu

    QVector<DaneSerii>* getPtrWDaneSerii(){ return &wSerie; }

    void aktywujSerieRoznic();

    QScatterSeries *getSeriaRoznic() const;
    void setSeriaRoznic(QScatterSeries *newSeriaRoznic);

    void dodajPunktSeriaRoznic(float x, float y);
    void dodajOsieSeriaRoznic(QValueAxis *osX, QValueAxis *osY);
    void usunOstatniZSeriiRoznic();

    void zmienOpisyNaAngielski();
    void zmienOpisyNaPolski();
signals:
};

#endif // SERIESTATYCZNE_H

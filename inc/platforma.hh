#ifndef PLATFORMA_HH
#define PLATFORMA_HH

#include <QString>
#include <cmath>
#include <QRadialGradient>
#include <QDebug>
#include <QVector>
#include <QImage>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPainter>
#include <algorithm>
#include <QWidget>
#include <QLibrary>
#include <QFileDialog>
#include "define.hh"
#include "danesensorow.hh"

#define ROZMIAR_TAB 300

#define POLOZENIE_CX_CZUJNIK_1 100
#define POLOZENIE_CX_CZUJNIK_2 300
#define POLOZENIE_CX_CZUJNIK_3 100
#define POLOZENIE_CX_CZUJNIK_4 300
#define POLOZENIE_CY_CZUJNIK_1 100
#define POLOZENIE_CY_CZUJNIK_2 100
#define POLOZENIE_CY_CZUJNIK_3 300
#define POLOZENIE_CY_CZUJNIK_4 300


class Platforma: public QWidget
{
    QVector<QRadialGradient> vGradienty;
    QImage* obrazWizualizacjiPlatformy;
    QGraphicsScene *ptrScena;
    float SigmaC1 = 0.0;
    float SigmaC2 = 0.0;
    float SigmaC3 = 0.0;
    float SigmaC4 = 0.0;
    int kanalAlfa = 100;

    double tabGradientCzujnik1[ROZMIAR_TAB][ROZMIAR_TAB];
public:
    Platforma(QWidget *parent);
    QRadialGradient generuj_gradient(double sigma, double cx, double cy, QGraphicsScene *scena);
    double funkcja_gaussa(double x, double mu, double sigma);
    double funkcja_gaussa_tab(int x, int y, int x0, int y0, double sigma);
    void wylicz_tablice_z_gaussem(double** tablica, double sigma);
    void narysuj_funkcje_gaussa(int startX, int startY, QGraphicsScene *scena);
    void aktualizujSigmy(float sigmaC1, float sigmaC2, float sigmaC3, float sigmaC4);

    double (*ptrWyliczEkstrapolowaneObciazenie)(double, double, double);
    char* (*ptrPluginRozpoznawanieGestow)();

    void wczytajPluginRozpoznawaniaGestow();


    virtual void paintEvent( QPaintEvent * event );
    void wyczyscScene(QGraphicsScene *scena);

    bool zaladujFunkcjeZPluginu(const QString &sciezkaDoPluginu);

public:

    void setKanalAlfa(int &wartosc){ kanalAlfa = wartosc; }
    QVector<QRadialGradient> get_vGradienty(){ return vGradienty; }
    QRadialGradient get_Gradient_by_index(int index){ return vGradienty[index]; }
    QGraphicsScene *getPtrScena() const;
};

#endif // PLATFORMA_HH

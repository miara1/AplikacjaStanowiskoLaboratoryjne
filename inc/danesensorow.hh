#ifndef DANESENSOROW_HH
#define DANESENSOROW_HH

#include <QObject>
#include <inc/serialport.hh>
#include <QVector>
#include <QByteArray>
#include <QDebug>

class DaneSensorow : public QObject
{
    Q_OBJECT
    int S1, S2, S3, S4, S5, S6;
    int crc;
    QVector<int> wPomiaryDynamiczne;
public:
    explicit DaneSensorow(QObject *parent = nullptr);

    quint16 obliczCRC16(const QByteArray &data);

    int get_odczyt_czujnik_S1(){return S1;}
    int get_odczyt_czujnik_S2(){return S2;}
    int get_odczyt_czujnik_S3(){return S3;}
    int get_odczyt_czujnik_S4(){return S4;}
    int get_odczyt_czujnik_S5(){return S5;}
    int get_odczyt_czujnik_S6(){return S6;}



signals:
    void aktualizuj_S1_S4(int s1, int s2, int s3, int s4);
    void aktualizuj_S5(int s5);
    void aktualizuj_S6(int s6);
    void wyswietl_pomiar_dynamiczny(QVector<int> wPomiaryDynamiczne, int rozmiarWektora);
public slots:
    void czytaj_dane_ramki(QByteArray ramka);
    void czytajDaneRamkiDynamicznejT(const QByteArray &ramka);
    void czytajDaneRamkiDynamicznejX(const QByteArray &ramka);
    void czytajDaneRamkiStatycznej(const QByteArray &ramka);
    void czytajDaneRamkiMatrycy(const QByteArray &ramka);

};

#endif // DANESENSOROW_HH

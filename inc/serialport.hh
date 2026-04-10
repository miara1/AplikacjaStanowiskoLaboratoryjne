#ifndef SERIALPORT_HH
#define SERIALPORT_HH

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QDebug>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include "define.hh"


class Serialport : public QObject
{
    Q_OBJECT

    QSerialPort *portSz;
    QString nazwaPortu;
    QByteArray ramka = "";
    static const int rozmiarCRC = 2; // Można ustawić rozmiar CRC na stałe
    int liczbaPomiarow = 0;          // Przechowuje liczbę pomiarów dla dynamicznej ramki
    int potrzebnaDlugoscRamki = 0;    // Docelowa długość ramki dla dynamicznej ramki

    char idAktualnejRamki = 'A';

public:

    explicit Serialport(QObject *parent = nullptr);
    ~Serialport();

    void znajdz_porty();
    void dodajPortyMenubar(QMenu *serialMenu);
    bool polacz();

    QSerialPort *getPortSz(){return portSz;}
    QString getPortName(){return portSz->portName();}
    void czytaj_dane();
    void nadajDane(const QByteArray &dane = "", const uint16_t &wartoscArg = 0, const uint16_t &progPomiaru = 0, const uint16_t &wartoscArg2 = 0);

    QByteArray sprawdz_koniec_linii(QByteArray dane);
    QByteArray getPelnaRamka(){return ramka;}

    void emitujSprawdzStanPolaczenia(){emit sprawdzStanPolaczenia();}

    QByteArray dodajCRC(QByteArray ramkaUrzadzenia);

public slots:
    void polaczPonownie();

signals:
    void sprawdzStanPolaczenia();
    void odebranoPelnaRamke(QByteArray ramka);
    void odebranoPelnaRamkeStatyczna(const QByteArray &ramka);
    void odebranoPelnaRamkeDynamicznaT(const QByteArray &ramka);
    void odebranoPelnaRamkeDynamicznaX(const QByteArray &ramka);
    void odebranoPelnaRamkaMatryca(const QByteArray &ramka);
};

#endif // SERIALPORT_HH

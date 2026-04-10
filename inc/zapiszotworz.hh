#ifndef ZAPISZOTWORZ_HH
#define ZAPISZOTWORZ_HH

#include <QObject>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QVector>
#include "SerieDynamiczne.hh"
#include "SerieStatyczne.hh"


class ZapiszOtworz : public QObject
{
    Q_OBJECT

    QVector<QScatterSeries*> doZapisu_VpunktyCharakStatyczna;
    QString currentFilePath;  // Przechowywanie ścieżki do pliku
    SerieStatyczne* stat;
    SerieDynamiczne* dynam;


public:
    explicit ZapiszOtworz(QObject *parent = nullptr);

    void otworz(QScatterSeries* series, QVector<QLineSeries*> &serieDynamiczne);

    using Dynam = SerieDynamiczne::SerieCheckBoxType;
    using Stat = SerieStatyczne::DaneSeriiType;



signals:


public slots:

    void zapiszJako(const QVector<Dynam>& wSerieDynamCz1, const QVector<Dynam>& wSerieDynamCz2,
                     const QVector<Stat>& wSerieStatCz1, const QVector<Stat>& wSerieStatCz2);

    void zapisz_do_pliku(const QVector<Dynam>& wSerieDynamCz1, const QVector<Dynam>& wSerieDynamCz2,
                         const QVector<Stat>& wSerieStatCz1, const QVector<Stat>& wSerieStatCz2);

    void zapisz(const QVector<Dynam>& wSerieDynamCz1, const QVector<Dynam>& wSerieDynamCz2,
                const QVector<Stat>& wSerieStatCz1, const QVector<Stat>& wSerieStatCz2);

};

#endif // ZAPISZOTWORZ_HH

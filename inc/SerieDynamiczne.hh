#ifndef SERIEDYNAMICZNE_H
#define SERIEDYNAMICZNE_H

#include <QObject>
#include <QLineSeries>
#include <QAbstractSeries>
#include <QVector>
#include <QPen>
#include <QVector>
#include <QLabel>
#include <QWidget>
#include "checkbox.hh"
#include <QSpacerItem>
#include "define.hh"
//#include "AbstractSerieBazowe.hh"

class SerieDynamiczne : public QObject
{
    Q_OBJECT

    struct SerieCheckBox
    {
        QLineSeries* seria;
        CheckBox* checkBox;
        int index;
        float grubosc;
        bool czyPogrubiona;
    };

    QVector<QLineSeries*> wSerie;
    QVector<SerieCheckBox> wSerieCheckBox;
    QLineSeries* kliknietaSeria = nullptr;
    QWidget* ptrWidgetCheckBox;



public:
    SerieDynamiczne(QWidget* widgetCheckBox, QObject* parent = nullptr);
    ~SerieDynamiczne();

    using SerieCheckBoxType = SerieCheckBox; // możliwość używania SerieCheckBox jako typu

    void setGrubosc(SerieCheckBoxType* sCheckBox, float nowaGrubosc) { sCheckBox->grubosc = nowaGrubosc; }


    int getWSerieSize(){return wSerie.size();}
    QVector<QLineSeries*> getWSerie() const {return wSerie;}
    void pokazUkryjSerie(bool stan, int id); // SerieDynamiczne
    QVector<SerieDynamiczne::SerieCheckBox>& getWSerieCheckBox() {
        return wSerieCheckBox;
    }

    QVector<SerieDynamiczne::SerieCheckBox>* getptrWSerieCheckBox() {
        return &wSerieCheckBox;
    }


    SerieCheckBox utworzNowaSerieDynamiczna();

    void usunSerie(QLineSeries* seria);


    void ustawKolor(QLineSeries* seria, const QColor& kolor);

    QLineSeries* pobierzAktualnaSeria() const;

    void dodajCheckBoxDoLayout(CheckBox* checkBox);

    SerieCheckBox* znajdzStruktureDlaSerii(QLineSeries* seria);

    void zmienNazweSerii( const QString &arg );


public slots:

    void ustawGrubosc(QLineSeries* seria, float grubosc);

signals:
    void seriaZmieniona(QLineSeries* seria);

};

#endif // SERIEDYNAMICZNE_H


#ifndef MENADZERWYKRESOW_HH
#define MENADZERWYKRESOW_HH

#include <QObject>
#include <QChart>
#include <QChartView>
#include <QLineSeries>
#include <QVector>
#include <QScatterSeries>
#include <QAbstractSeries>
#include <QLabel>
#include <QVBoxLayout>
#include <QCursor>
#include <QLineEdit>
#include <QCursor>
#include <QToolTip>
#include <QBoxPlotSeries>
#include <QBoxSet>
#include <QTime>
#include <QCategoryAxis>

#include "inc/SerieStatyczne.hh"
#include "inc/SerieDynamiczne.hh"
#include "inc/StylWykresu.hh"
#include "inc/kolory.hh"
#include "inc/define.hh"


    class MenadzerWykresow : public QObject
{
    Q_OBJECT

public:
    //explicit MenadzerWykresow(QObject* parent = nullptr, QLabel* najechanieNaSerie = nullptr);
    explicit MenadzerWykresow(QWidget* widgetStatyczny, QWidget* widgetDynamiczny, QWidget* widgetCheckBox, QFrame* frameEdycjaStylu, QFrame* frameOddzielenie, QObject* parent = nullptr);
    ~MenadzerWykresow() {}


    void ustawStylWykresu(const QColor& kolorTla, const QColor& kolorOsi, const QFont& fontOsi, QChart* wykres);
    void dodajSerieDynamiczna(const QVector<int>& wPomiaryDynamiczne);
    inline void zmienNazweSeriiDynamicznej( const QString &arg ) { serieDynamiczne->zmienNazweSerii( arg ); }

    //statyczne
    void dodajPunktSerieStatyczna(int index_serii = -1, QPointF punkt = QPointF(), QString informacjeOPomiarze = QString(), int najmniejsza = -1,
                                  int najwieksza = -1, double odchylenieSredniokwadratowe = -1);
    void dodajPunktSerieStatyczna(QPointF punkt = QPointF(), QString informacjeOPomiarze = QString(), int najmniejsza = -1 , int najwieksza = -1,
                                  double odchylenieSredniokwadratowe = -1);
    int usunPunktStatyczna();
    void inkrementujIndexSeriiStatycznych();
    void resetujPomiarStatyczny();



    void ustawZakresOsi(float czasMax, float minY, float maxY);
    SerieStatyczne *getSerieStatyczne() const;

    SerieDynamiczne *getSerieDynamiczne() const;

    void aktywujSerieRoznic();
    void dodajPunktSeriaRoznic(float x, float y);
    void dodajOsieSeriaRoznic(QValueAxis *osX, QValueAxis *osY);

    void usunOstatniZSeriiRoznic();

    void zmienTytulDynam(QString nowyTytul, QString osX, QString osY);
    void zmienTytulStat(QString nowyTytul, QString osX, QString osY);

    void zmienOpisyStatNaAngielski(){ serieStatyczne->zmienOpisyNaAngielski(); }
    void zmienOpisyStatNaPolski(){ serieStatyczne->zmienOpisyNaPolski(); }

    void aktualizujWartosciXSeriiDynam();
private:
    QWidget *parentWidget; // Wskaźnik na widget, który ma być kontekstem

    QChart* wykresStatyczny;
    QChartView* widokStatyczny;

    QChart* wykresDynamiczny;
    QChartView* widokDynamiczny;

    SerieStatyczne *serieStatyczne;  // Zarządza serią danych statycznych
    SerieDynamiczne *serieDynamiczne;  // Zarządza serią danych dynamicznych
    StylWykresu* stylWykresu;


    void inicjalizujWykresStatyczny(QWidget* widget, const QString& tytul);
    void inicjalizujWykresDynamiczny(QWidget* widget, const QString& tytul);

    void zresetujPogrubienieSeriiDynamicznych(QLineSeries* lineSeries);

    void wczytajWartosciSeriiDynamicznej(const QVector<int>& wektorPomiarow, QLineSeries* seria);

    QLabel *lblNajechanieNaSerie; //Label sie pokazuje po najechaniu na serie

    QFrame* ptrFrameEdycjaStylu;
    QFrame* ptrFrameOddzielenie;

    void ustawWartosciFrameWybranejSerii(SerieDynamiczne::SerieCheckBoxType* structSerie);

    QWidget* ptrWidgetCharStatyczna;

    int inkrStatPomoc = 0;


signals:
    void seriaKliknieta(QAbstractSeries* seria);
    void seriaNajechana(const QString &text, const QPoint &pos);

private slots:

    void gdySeriaNajechana(const QPointF &wspolrzedne,  bool czyNajechane);
    void obslugaKliknieciaSerii(const QPointF &punktKlikniety);
    void wczytajStanPogrubieniaSerii(QLineSeries* seria, bool czyPogrubiona);
    void dostosujOsie();
};

#endif // MENADZERWYKRESOW_HH

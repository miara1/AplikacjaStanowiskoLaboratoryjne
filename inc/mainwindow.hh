#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include <QMainWindow>
#include <QChart>
#include <QLineSeries>
#include <QChartView>
#include <QHBoxLayout>
#include <QPainter>
#include <QPixmap>
#include <QFont>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QBrush>
#include <QGraphicsRectItem>
#include "inc/checkbox.hh"
#include "inc/platforma.hh"
#include "inc/serialport.hh"
#include "inc/danesensorow.hh"
#include <random>
#include <QtMath>
#include <QTimer>
#include "inc/zapiszotworz.hh"
#include "inc/MenadzerWykresow.hh"
#include "define.hh"
#include <QColorDialog>
#include "Kamera.hh"
#include "inc/EdycjaZdjecia.hh"
#include <QAbstractScrollArea>
#include <QToolButton>
#include <QIcon>
#include <QLabel>
#include <QTranslator>

#define INDEX_TAB_CZUJNIK1  0
#define INDEX_TAB_CZUJNIK2  1
#define INDEX_TAB_PLATFORMA 2




QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void ustaw_layout_wykresu(QWidget* widget_wykres, QChartView* chart_view);
    void ustaw_layout_check_box(QWidget* widget_check_box);
    void inicjuj_obraz_platformy();
    void polacz_sloty_z_sygnalem_najechanieNaSerie();
    void inicjalizuj_statusbar();
    void inicjuj_widocznosc_widgetow();

    void nalozNakladkeNaVideo(QVideoWidget* videoWidget);
    //EdycjaZdjecia* getWidokZdjecia() { return widokZdjecia; }

    QString pixmapToBase64(const QPixmap &pixmap);
    void polaczSlotyZSygnalami();
    void InicjujIkonyPrzyciskow();
    void dodajNaWykresPomiarDynamCz2(QVector<int> wPomiaryDynamiczne);
public slots:
    void pokazKlatke(const QImage &klatka);

private slots:

    void on_tabOknoUzytkowe_currentChanged(int index);

    void on_btnCzujnik1_clicked();

    void on_btnCzujnik2_clicked();

    void on_btnPlatforma_clicked();

    void aktualizujNajechanieNaSerie(const QString &text, const QPoint &pos);

    void on_btnPlatformaWyb_clicked();

    void aktualizuj_stan_polaczenia();

    void on_btnCharStatycznaCz1_clicked();

    void on_btnCharDynamicznaCz1_clicked();

    void on_btnWykPomiarStCz1_clicked();

    void on_btnWykresStatZBledamiCz1_clicked();

    void on_btnUsunOstatniPomiarCz1_clicked();

    void on_btnKoniecPomiaru_clicked();

    void dodajNaWykresPomiarDynamCz1(QVector<int> wPomiaryDynamiczne);

    void on_btnPomiarBezCzasuCz1_toggled(bool checked);

    void ustawWidocznoscFrame(bool widocznosc);

    void zaktualizujUiDlaKliknietejSerii(qreal grubosc, const QColor &kolor);

    void on_btnKamera_toggled(bool checked);

    void aktualizujSigmyPlatformy(int S1, int S2, int S3, int S4);

    void on_btnPrzyblizZdjecie_clicked();

    void on_btnOddalZdjecie_clicked();

    void on_btnPrzechwycObrazPlatforma_clicked();

    void on_lineEditNazwaSeriiDynam_textEdited(const QString &arg1);

    void on_btnOdNowaStatycznaCz1_clicked();

    void on_btnZaladujPlugin_clicked();

    void on_scrollBarKanalAlpha_valueChanged(int value);

    void on_btnWykonujPomiarDynamCz1_toggled(bool checked);

    void on_btnCharDynamicznaCz2_clicked();

    void on_btnCharStatycznaCz2_clicked();

    void on_btnPomiarBezCzasuCz2_toggled(bool checked);

    void on_btnWykonujPomiarDynamCz2_toggled(bool checked);

    void on_btnWykPomiarStCz2_clicked();

    void on_btnUsunOstatniPomiarCz2_clicked();

    void on_btnKoniecPomiaruCz2_clicked();

    void on_btnOdNowaStatycznaCz2_clicked();

    void on_btnWykresStatZBledamiCz2_clicked();

    void on_btnKontrolaGestow_clicked();

private:
    Ui::MainWindow *ui;

    QLabel *najechanieNaSerieMain;
    QLabel *prostyLabel;
    QLabel *labelStanPolaczenia;

    QGraphicsScene *scenaPlatforma;
    QGraphicsScene *scenaDebug;

    Serialport portSzeregowy;
    DaneSensorow daneSensorow;

    ZapiszOtworz *zapiszOtworz;

    MenadzerWykresow* menadzerWykresuCz5;
    MenadzerWykresow* menadzerWykresuCz6;

    Kamera* kamera;
    Platforma* platforma;

    EdycjaZdjecia *widokZdjecia = nullptr;
    QGraphicsView *overlayView = nullptr; // Nakładka na obraz z kamery

    QLabel *iconLabel = nullptr;
    QLabel *textLabel = nullptr;
    QWidget *statusWidget = nullptr; // Widżet statusu

    StylWykresu* doKolorowania = new StylWykresu(this);

    QTranslator translator;


private:

    void wczytajPluginyDoComboBox();

protected:
    void showEvent(QShowEvent *event) override {
        QMainWindow::showEvent(event);

        // Uzyskaj pozycję okna względem pulpitu
        QPoint windowPosition = this->pos();
        int x = windowPosition.x();
        int y = windowPosition.y();

        qDebug() << "Pozycja okna: " << x << ", " << y;
    }

signals:
    void sygnalPrzeslijScatterSeriesCz1(QVector<QScatterSeries*> signalVpunktyCharakStatyczna);
};
#endif // MAINWINDOW_HH

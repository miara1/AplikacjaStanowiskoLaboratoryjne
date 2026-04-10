#include "../inc/mainwindow.hh"
#include "ui_mainwindow.h"
#include <QDebug>
#include <unistd.h>
#include <QTimer>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , najechanieNaSerieMain(new QLabel(this))
    , prostyLabel(new QLabel(this))
    , labelStanPolaczenia(new QLabel(this))
    , scenaPlatforma(new QGraphicsScene(this))
    , scenaDebug(new QGraphicsScene(this))
    , zapiszOtworz(new ZapiszOtworz(this))
{
    //Ustawianie nazwy okna
    setWindowTitle(tr("Praca inżynierska"));

    ui->setupUi(this);
    menadzerWykresuCz5 = new MenadzerWykresow(ui->widgetCharStatycznaCz1, ui->widgetWykres1, ui->scrollAreaWidgetContentsWykres1,
                                              ui->frameEdytujSerieDynamCz1, ui->frameOddzielenie2, this);

    menadzerWykresuCz6 = new MenadzerWykresow(ui->widgetCharStatycznaCz2,ui->widgetWykresCz2,ui->scrollAreaWidgetContentsWykresCz2,
                                              ui->frameEdytujSerieDynamCz2, ui->frameOddzielenie2Cz2, this);

    polaczSlotyZSygnalami();

    // emitujSprawdzStanPolaczenia powiazane jest ze slotami w mainwindow. Dlatego najpierw łaczymy sloty z sygnałami
    portSzeregowy.emitujSprawdzStanPolaczenia();

    wczytajPluginyDoComboBox();



    inicjalizuj_statusbar();
    portSzeregowy.dodajPortyMenubar(ui->menuCOM);

    // Połączenie sygnału ze slotem wykresu 1 i 2
    polacz_sloty_z_sygnalem_najechanieNaSerie();

    inicjuj_obraz_platformy();
    inicjuj_widocznosc_widgetow();
    InicjujIkonyPrzyciskow();

    // Ustawienie walidatora dla QLineEdit
    QIntValidator *validatorInt = new QIntValidator(3, 100, this);
    QDoubleValidator *validatorDouble = new QDoubleValidator(0.1,3.0,2,this);

    validatorDouble->setNotation(QDoubleValidator::StandardNotation);
    ui->lineEditCzasPomiedzyPomiaramiCz1->setValidator(validatorDouble);
    ui->lineEditCzasPomiedzyPomiaramiCz1->setMaxLength(3);

    ui->lineEditIloscPomiarowNaSerieCz1->setValidator(validatorInt);



    QWidget* widgetKameraZSzyba = ui->widgetKameraZSzyba;
    platforma = new Platforma(widgetKameraZSzyba);
    kamera = new Kamera(widgetKameraZSzyba);

    // Pobranie wskaźnika na videoWidget
    QVideoWidget *videoWidget = kamera->getVideoWidget();

    if (!videoWidget) {
        qDebug() << "videoWidget jest nullptr!";
        return;
    }

    kamera->wylaczKamere();
    qDebug() << "videoWidget został dodany do widgetKamera i pokazany.";
    kamera->ustawZoom(1.0);

    qDebug() << "Tworzę obiekt Platforma";

    qDebug() << "Obiekt Platforma został utworzony";


    QVBoxLayout *layoutKameraZSzyba = new QVBoxLayout(widgetKameraZSzyba);
    widgetKameraZSzyba->setLayout(layoutKameraZSzyba);
    platforma->setMinimumSize(400, 400);
    kamera->setMinimumSize(400, 400);

    widgetKameraZSzyba->setVisible(true);

    connect(kamera, &Kamera::emitujKlatke, this, &MainWindow::pokazKlatke);

}


MainWindow::~MainWindow()
{
    delete ui;
}
/*****************************************************************************************************/


//Ustawianie layoutow


void MainWindow::ustaw_layout_wykresu(QWidget* widget_wykres, QChartView* chart_view)
{
    QVBoxLayout *layout_wykres1 = new QVBoxLayout(widget_wykres);
    layout_wykres1->addWidget(chart_view);
    //widget_wykres->setLayout(layout_wykres1); // Jeśli layout nie został już ustawiony w Qt Designer
}


void MainWindow::ustaw_layout_check_box(QWidget* widget_check_box)
{
    QHBoxLayout *layout_check_box1 = new QHBoxLayout(widget_check_box);
    widget_check_box->setLayout(layout_check_box1);
}
/*****************************************************************************************************/


//Inicjalizacje zakladki, najechania na serie, obrazu platformy, status bar

void MainWindow::inicjuj_obraz_platformy()
{
    QPixmap platformaSily(":/new/platforma_sily/Zdjecie_platformy_z_kreskami_200px.png");
    ui->labelZdjeciPlatformy->setPixmap(platformaSily);

    //ustaw Czujnik 1 na pogrubione
    QFont fontBtnCzujnik1 = ui->btnCzujnik1->font();
    fontBtnCzujnik1.setBold(true);
    ui->btnCzujnik1->setFont(fontBtnCzujnik1);
}

void MainWindow::inicjalizuj_statusbar()
{
    ui->statusbar->addPermanentWidget(ui->labelStatusPolaczenia,1);
}

void MainWindow::inicjuj_widocznosc_widgetow()
{
    //Czujnik1

    ui->widgetCharStatycznaCz1->setVisible(false);
    ui->widgetWykres1->setVisible(false);
    ui->scrollArea->setVisible(false);
    ui->frameNapisPomiary->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn->setVisible(false);
    ui->frameBtnCharakterystykaStatyczna->setVisible(false);
    ui->btnOdNowaStatycznaCz1->setEnabled(false);
    ui->btnKoniecPomiaru->setEnabled(false);
    ui->btnUsunOstatniPomiarCz1->setEnabled(false);
    ui->scrollBarKanalAlpha->setVisible(false);
    ui->frameAlfaZoomInout->setVisible(false);
    ui->btnPrzyblizZdjecie->setVisible(false);
    ui->btnOddalZdjecie->setVisible(false);
    ui->labelKanalAlfa->setVisible(false);
    ui->btnPrzechwycObrazPlatforma->setEnabled(false);
    ui->frameProgressBarStCz1->setVisible(false);
    ui->frameEdytujSerieDynamCz1->setVisible(false);
    ui->frameOddzielenie2->setVisible(false);
    ui->frameDynamBezUstCzasuCz1->setVisible(false);

    //Czujnik2

    ui->widgetCharStatycznaCz2->setVisible(false);
    ui->widgetWykresCz2->setVisible(false);
    ui->scrollAreaCz2->setVisible(false);
    ui->frameNapisPomiaryCz2->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn2->setVisible(false);
    ui->frameBtnCharakterystykaStatycznaCz2->setVisible(false);
    ui->btnOdNowaStatycznaCz2->setEnabled(false);
    ui->btnKoniecPomiaruCz2->setEnabled(false);
    ui->btnUsunOstatniPomiarCz2->setEnabled(false);
    ui->frameProgressBarStCz2->setVisible(false);
    ui->frameEdytujSerieDynamCz2->setVisible(false);
    ui->frameOddzielenie2Cz2->setVisible(false);
}


void MainWindow::InicjujIkonyPrzyciskow()
{
    /**************************************
     *
     *
     *                KAMERA
     *
     *
     **************************************/
    ui->btnKamera->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnPrzechwycObrazPlatforma->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnPlatformaWyb->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnZaladujPlugin->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnZaladujPlugin->setIcon(QIcon(":/new/platforma_sily/function1.png"));
    ui->btnKontrolaGestow->setIcon(QIcon(":/new/platforma_sily/control-center.png"));
    ui->btnKontrolaGestow->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);



    /**************************************
     *
     *
     *                CZUJNIK 1
     *
     *
     **************************************/
    ui->btnCharStatycznaCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnCharStatycznaCz1->setIcon(QIcon(":/new/platforma_sily/scattergraph.png"));
    ui->btnCharDynamicznaCz1->setIcon(QIcon(":/new/platforma_sily/numbers2.png"));
    ui->btnCharDynamicznaCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykonujPomiarDynamCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnPomiarBezCzasuCz1->setToolButtonStyle((Qt::ToolButtonTextUnderIcon));
    ui->btnOdNowaStatycznaCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykPomiarStCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykPomiarStCz1->setIcon(QIcon(":/new/platforma_sily/unit.png"));
    ui->btnWykresStatZBledamiCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykresStatZBledamiCz1->setIcon(QIcon(":/new/platforma_sily/errorBar.png"));
    ui->btnKoniecPomiaru->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnUsunOstatniPomiarCz1->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);


    QPixmap pixmap1(":/new/platforma_sily/ciaglaLinia.png");
    QPixmap pixmap2(":/new/platforma_sily/liniaPrzerywana.png");
    QPixmap pixmap3(":/new/platforma_sily/liniaKropkowana.png");
    QPixmap pixmap4(":/new/platforma_sily/liniaKreskaKropka.png");
    QPixmap pixmap5(":/new/platforma_sily/liniaKreskaKropkaKropka.png");


    // Zmień ich kolor na np. niebieski
    QColor color = QColor(80, 80, 80, 255);
    ui->comboBoxStyl->setItemIcon(0, QIcon(doKolorowania->pokolorujPixmap(pixmap1, color)));
    ui->comboBoxStyl->setItemIcon(1, QIcon(doKolorowania->pokolorujPixmap(pixmap2, color)));
    ui->comboBoxStyl->setItemIcon(2, QIcon(doKolorowania->pokolorujPixmap(pixmap3, color)));
    ui->comboBoxStyl->setItemIcon(3, QIcon(doKolorowania->pokolorujPixmap(pixmap4, color)));
    ui->comboBoxStyl->setItemIcon(4, QIcon(doKolorowania->pokolorujPixmap(pixmap5, color)));



    /**************************************
     *
     *
     *                CZUJNIK 2
     *
     *
     **************************************/
    ui->btnCharStatycznaCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnCharStatycznaCz2->setIcon(QIcon(":/new/platforma_sily/scattergraph.png"));
    ui->btnCharDynamicznaCz2->setIcon(QIcon(":/new/platforma_sily/numbers2.png"));
    ui->btnCharDynamicznaCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykonujPomiarDynamCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnPomiarBezCzasuCz2->setToolButtonStyle((Qt::ToolButtonTextUnderIcon));
    ui->btnOdNowaStatycznaCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykPomiarStCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykPomiarStCz2->setIcon(QIcon(":/new/platforma_sily/unit.png"));
    ui->btnWykresStatZBledamiCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnWykresStatZBledamiCz2->setIcon(QIcon(":/new/platforma_sily/errorBar.png"));
    ui->btnKoniecPomiaruCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    ui->btnUsunOstatniPomiarCz2->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    ui->comboBoxStylCz2->setItemIcon(0, QIcon(doKolorowania->pokolorujPixmap(pixmap1, color)));
    ui->comboBoxStylCz2->setItemIcon(1, QIcon(doKolorowania->pokolorujPixmap(pixmap2, color)));
    ui->comboBoxStylCz2->setItemIcon(2, QIcon(doKolorowania->pokolorujPixmap(pixmap3, color)));
    ui->comboBoxStylCz2->setItemIcon(3, QIcon(doKolorowania->pokolorujPixmap(pixmap4, color)));
    ui->comboBoxStylCz2->setItemIcon(4, QIcon(doKolorowania->pokolorujPixmap(pixmap5, color)));

}
/*****************************************************************************************************/


// Aktualizacja stanu polaczenia i najechania na serie


void MainWindow::aktualizuj_stan_polaczenia()
{
    if (portSzeregowy.getPortSz()->isOpen())
    {
        // Pobierz ikonę "user-available" z systemowego motywu
        QPixmap pixmap = QIcon::fromTheme("user-available").pixmap(16, 16);

        // Ustaw ikonę i tekst (ikona po prawej, wyrównana do dołu)
        QString iconHtml = QString(
                               tr("Połączono: %1  <img src='data:image/png;base64,%2' style='vertical-align: bottom;'>"))
                               .arg(portSzeregowy.getPortName(), QString(pixmapToBase64(pixmap)));
        ui->labelStatusPolaczenia->setText(iconHtml);
    }
    else
    {
        // Pobierz ikonę "user-offline" z systemowego motywu
        QPixmap pixmap = QIcon::fromTheme("user-offline").pixmap(16, 16);

        // Ustaw ikonę i tekst (ikona po prawej, wyrównana do dołu)
        QString iconHtml = QString(
                               tr("Nie połączono  <img src='data:image/png;base64,%1' style='vertical-align: bottom;'>"))
                               .arg(QString(pixmapToBase64(pixmap)));
        ui->labelStatusPolaczenia->setText(iconHtml);
    }

    // Wyrównanie QLabel do prawej strony
    ui->labelStatusPolaczenia->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
}



QString MainWindow::pixmapToBase64(const QPixmap &pixmap)
{
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG"); // Zapis pixmapy jako PNG
    return QString::fromLatin1(byteArray.toBase64().data());
}

void MainWindow::aktualizujNajechanieNaSerie(const QString &text, const QPoint &pos)
{
    if (!text.isEmpty()) {
        najechanieNaSerieMain->setText(text);
        najechanieNaSerieMain->move(pos);
        najechanieNaSerieMain->adjustSize();
        najechanieNaSerieMain->raise();
        najechanieNaSerieMain->setVisible(true);
    } else {
        najechanieNaSerieMain->setVisible(false);
    }
}
/*****************************************************************************************************/


// Laczenie sygnalu ze slotem

void MainWindow::polaczSlotyZSygnalami()
{
    //laczenie sygnalow do portu szeregowego i czytania danych ramki
    connect(&portSzeregowy,&Serialport::sprawdzStanPolaczenia,this,&MainWindow::aktualizuj_stan_polaczenia);
    connect(&portSzeregowy, &Serialport::odebranoPelnaRamke,&daneSensorow, &DaneSensorow::czytaj_dane_ramki);
    connect(&portSzeregowy, &Serialport::odebranoPelnaRamkeDynamicznaT,&daneSensorow, &DaneSensorow::czytajDaneRamkiDynamicznejT);
    connect(&portSzeregowy, &Serialport::odebranoPelnaRamkeDynamicznaX,&daneSensorow, &DaneSensorow::czytajDaneRamkiDynamicznejX);
    connect(&portSzeregowy, &Serialport::odebranoPelnaRamkeStatyczna,&daneSensorow, &DaneSensorow::czytajDaneRamkiStatycznej);
    connect(&portSzeregowy, &Serialport::odebranoPelnaRamkaMatryca,&daneSensorow, &DaneSensorow::czytajDaneRamkiMatrycy);
    connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);
    connect(ui->actionPolczaponownie, &QAction::triggered, &portSzeregowy, &Serialport::polaczPonownie);
    connect(ui->actionWczytaj_pluginy, &QAction::triggered, this, &MainWindow::wczytajPluginyDoComboBox);

    //laczenie zapisu i laczenie otwierania
    connect(ui->actionZapiszJako, &QAction::triggered, this, [this]() {
        QVector<SerieDynamiczne::SerieCheckBoxType> wSerieDynamCz1 = menadzerWykresuCz5->getSerieDynamiczne()->getWSerieCheckBox();  // Pobierz punkty
        QVector<SerieDynamiczne::SerieCheckBoxType> wSerieDynamCz2 = menadzerWykresuCz6->getSerieDynamiczne()->getWSerieCheckBox();
        QVector<SerieStatyczne::DaneSeriiType> wSerieStatCz1 = menadzerWykresuCz5->getSerieStatyczne()->getWSerie();
        QVector<SerieStatyczne::DaneSeriiType> wSerieStatCz2 = menadzerWykresuCz6->getSerieStatyczne()->getWSerie();

        if (zapiszOtworz != nullptr) {
            zapiszOtworz->zapiszJako(wSerieDynamCz1, wSerieDynamCz2, wSerieStatCz1, wSerieStatCz2);  // Przekaż punkty do "Zapisz jako"
        }
    });

    connect(ui->actionZapisz, &QAction::triggered, this, [this]() {
        QVector<SerieDynamiczne::SerieCheckBoxType> wSerieDynamCz1 = menadzerWykresuCz5->getSerieDynamiczne()->getWSerieCheckBox();  // Pobierz punkty
        QVector<SerieDynamiczne::SerieCheckBoxType> wSerieDynamCz2 = menadzerWykresuCz6->getSerieDynamiczne()->getWSerieCheckBox();
        QVector<SerieStatyczne::DaneSeriiType> wSerieStatCz1 = menadzerWykresuCz5->getSerieStatyczne()->getWSerie();
        QVector<SerieStatyczne::DaneSeriiType> wSerieStatCz2 = menadzerWykresuCz6->getSerieStatyczne()->getWSerie();

        if (zapiszOtworz != nullptr) {
            zapiszOtworz->zapisz(wSerieDynamCz1, wSerieDynamCz2, wSerieStatCz1, wSerieStatCz2);  // Przekaż punkty do "Zapisz"
        }
    });

    connect(ui->actionPolski, &QAction::triggered, this, [this](){
        qApp->removeTranslator(&translator);
        translator.load(":/i18n/Praca_inzynierska_pl_PL");
        qApp->installTranslator(&translator);

        menadzerWykresuCz5->zmienTytulDynam(TYTUL_WYKRES_DYNAMICZNY, OPIS_OS_X_DYNAM, OPIS_OS_Y);
        menadzerWykresuCz5->zmienTytulStat(TYTUL_WYKRES_STATYCZNY, OPIS_OS_X_STAT, OPIS_OS_Y);
        menadzerWykresuCz6->zmienTytulDynam(TYTUL_WYKRES_DYNAMICZNY, OPIS_OS_X_DYNAM, OPIS_OS_Y);
        menadzerWykresuCz6->zmienTytulStat(TYTUL_WYKRES_STATYCZNY, OPIS_OS_X_STAT, OPIS_OS_Y);

        menadzerWykresuCz5->zmienOpisyStatNaPolski();
        menadzerWykresuCz6->zmienOpisyStatNaPolski();

        ui->retranslateUi(this);
    });

    connect(ui->actionAngielski, &QAction::triggered, this, [this](){
        qApp->removeTranslator(&translator);
        translator.load(":/i18n/Praca_inzynierska_en_GB");
        qApp->installTranslator(&translator);

        menadzerWykresuCz5->zmienTytulDynam(TYTUL_WYKRES_DYNAMICZNY_ANG, OPIS_OS_X_DYNAM_ANG, OPIS_OS_Y_ANG);
        menadzerWykresuCz5->zmienTytulStat(TYTUL_WYKRES_STATYCZNY_ANG, OPIS_OS_X_STAT_ANG, OPIS_OS_Y_ANG);
        menadzerWykresuCz6->zmienTytulDynam(TYTUL_WYKRES_DYNAMICZNY_ANG, OPIS_OS_X_DYNAM_ANG, OPIS_OS_Y_ANG);
        menadzerWykresuCz6->zmienTytulStat(TYTUL_WYKRES_STATYCZNY_ANG, OPIS_OS_X_STAT_ANG, OPIS_OS_Y_ANG);

        menadzerWykresuCz5->zmienOpisyStatNaAngielski();
        menadzerWykresuCz6->zmienOpisyStatNaAngielski();

        ui->retranslateUi(this);
    });
}


void MainWindow::polacz_sloty_z_sygnalem_najechanieNaSerie()
{
    connect(menadzerWykresuCz5, &MenadzerWykresow::seriaNajechana, this, &MainWindow::aktualizujNajechanieNaSerie);
    connect(menadzerWykresuCz6, &MenadzerWykresow::seriaNajechana, this, &MainWindow::aktualizujNajechanieNaSerie);
}
/*****************************************************************************************************/


// Obsluga nawigacji po aplikacji


void MainWindow::on_tabOknoUzytkowe_currentChanged(int index)
{
    QFont fontBtnPlatforma = ui->btnPlatforma->font();
    QFont fontBtnCzujnik1 = ui->btnCzujnik1->font();
    QFont fontBtnCzujnik2 = ui->btnCzujnik2->font();

    switch(index)
    {
    case 0:
        //Platforma
        fontBtnPlatforma.setBold(false);
        ui->btnPlatforma->setFont(fontBtnPlatforma);

        //Czujnik 1
        fontBtnCzujnik1.setBold(true);
        ui->btnCzujnik1->setFont(fontBtnCzujnik1);

        //Czujnik 2
        fontBtnCzujnik2.setBold(false);
        ui->btnCzujnik2->setFont(fontBtnCzujnik2);

        disconnect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);

        break;
    case 1:
        //Platforma
        fontBtnPlatforma.setBold(false);
        ui->btnPlatforma->setFont(fontBtnPlatforma);

        //Czujnik 1
        fontBtnCzujnik1.setBold(false);
        ui->btnCzujnik1->setFont(fontBtnCzujnik1);

        //Czujnik 2
        fontBtnCzujnik2.setBold(true);
        ui->btnCzujnik2->setFont(fontBtnCzujnik2);

        disconnect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);
        break;
    case 2:
        //Platforma
        fontBtnPlatforma.setBold(true);
        ui->btnPlatforma->setFont(fontBtnPlatforma);

        //Czujnik 1
        fontBtnCzujnik1.setBold(false);
        ui->btnCzujnik1->setFont(fontBtnCzujnik1);

        //Czujnik 2
        fontBtnCzujnik2.setBold(false);
        ui->btnCzujnik2->setFont(fontBtnCzujnik2);

        connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);
        break;
    default:
        break;
    }
}

void MainWindow::on_btnCzujnik1_clicked()
{
    ui->tabOknoUzytkowe->setCurrentIndex(INDEX_TAB_CZUJNIK1);
}

void MainWindow::on_btnCzujnik2_clicked()
{
    ui->tabOknoUzytkowe->setCurrentIndex(INDEX_TAB_CZUJNIK2);
}

void MainWindow::on_btnPlatforma_clicked()
{
    ui->tabOknoUzytkowe->setCurrentIndex(INDEX_TAB_PLATFORMA);
}

/*****************************************************************************************************/


// Przyciski od wykonywania i usuwania pomiarow dla charakterystyki statycznej

/**************************************
*
*
*                CZUJNIK 1
*
*
**************************************/
void MainWindow::on_btnWykPomiarStCz1_clicked()
{
    // Pobieramy wartości z pól
    int ciezar = ui->comboBoxWyborCiezaru->currentText().toInt();
    int iloscPomiarow = ui->lineEditIloscPomiarowNaSerieCz1->text().toInt();
    qDebug()<<"Ciezar: " << ciezar << " iloscPomiarow: " << iloscPomiarow;
    QString czasPomiedzyPomiarami = ui->lineEditCzasPomiedzyPomiaramiCz1->text();

    // Zamiana przecinka na kropkę, aby zrobic double
    double czasPomiedzyPomiaramiDouble = czasPomiedzyPomiarami.replace(',', '.').toDouble();

    // Sprawdzanie, czy ilość pomiarów jest większa niż 3
    if (iloscPomiarow < 3) {
        qDebug() << "Muszą być conajmniej 3 pomiary.";
        QMessageBox::warning(this, tr("Uwaga!"), tr("Ilość pomiarów musi wynosić conajmniej 3."));
        return;
    }
    portSzeregowy.nadajDane(WYKONAJ_POMIAR_STATYCZNY_CZ1);



    // Tablica do przechowywania wyników pomiarów
    QVector<int> pomiary;
    //pomiary.resize(iloscPomiarow);
    int aktualnyPomiar = 0;

    double suma = 0;
    double sumaKwadratow = 0;

    // Ustawienie paska postępu
    ui->prgBarPomiarStatCz1->setMinimum(0);
    ui->prgBarPomiarStatCz1->setMaximum(iloscPomiarow);
    ui->prgBarPomiarStatCz1->setValue(0);
    ui->prgBarPomiarStatCz1->setFormat(QString(tr("%1 z %2")).arg(aktualnyPomiar).arg(iloscPomiarow));
    ui->frameProgressBarStCz1->setVisible(true);
    ui->frameProgressBarStCz1->setVisible(true);

    // Tworzenie timera do wykonywania pomiarów
    QTimer *timer = new QTimer(this);

    // Połączenie timera z lambda funkcją do zbierania danych i wykonywania obliczeń
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        // Wykonywanie pojedynczego pomiarus
        int y = daneSensorow.get_odczyt_czujnik_S5(); // Odczyt z czujnika
        pomiary.append(y);

        qDebug() << "Pomiar" << (aktualnyPomiar + 1) << ":" << y;

        // Zwiększenie licznika pomiarów
        aktualnyPomiar++;

        // Aktualizacja paska postępu
        ui->prgBarPomiarStatCz1->setValue(aktualnyPomiar);
        ui->prgBarPomiarStatCz1->setFormat(QString(tr("%1 z %2")).arg(aktualnyPomiar).arg(iloscPomiarow));

        // Sprawdzenie, czy osiągnięto wymaganą liczbę pomiarów
        if (aktualnyPomiar >= iloscPomiarow) {
            qDebug()<<"Timer stop!";
            // Zatrzymanie timera, gdy osiągnięto wymaganą liczbę pomiarów
            timer->stop();
            timer->deleteLater();

            ui->frameProgressBarStCz1->setVisible(false);

            // Obliczanie średniej arytmetycznej

            for (int y : pomiary) {
                suma += y;
            }
            double srednia = suma / iloscPomiarow;

            // Obliczanie odchylenia standardowego

            for (int y : pomiary) {
                sumaKwadratow += qPow(y - srednia, 2);
            }
            double odchylenieStandardowe = qSqrt(sumaKwadratow / iloscPomiarow);

            // Znajdowanie najmniejszej i największej wartości
            int najmniejsza = *std::min_element(pomiary.begin(), pomiary.end());
            int najwieksza = *std::max_element(pomiary.begin(), pomiary.end());

            // Tworzenie ciągu tekstowego do wyświetlenia w QMessageBox
            QString wynik = tr("Wszystkie pomiary:\n");
            for (int i = 0; i < pomiary.size(); ++i) {
                wynik += QString(tr("Pomiar %1: %2\n")).arg(i + 1).arg(pomiary[i]);
            }

            // Dodanie obliczonych wartości
            wynik += QString(tr("\nŚrednia wartość Y: %1\n")).arg(srednia);
            wynik += QString(tr("Odchylenie średniokwadratowe: %1\n")).arg(odchylenieStandardowe);
            wynik += QString(tr("Najmniejsza wartość Y: %1\n")).arg(najmniejsza);
            wynik += QString(tr("Największa wartość Y: %1\n")).arg(najwieksza);

            QPointF punkt(ciezar, srednia);

            menadzerWykresuCz5->dodajPunktSerieStatyczna(punkt, wynik, najmniejsza, najwieksza, odchylenieStandardowe);
            menadzerWykresuCz5->dodajPunktSeriaRoznic(punkt.x(),punkt.y());
            menadzerWykresuCz5->dodajPunktSeriaRoznic(punkt.x(),punkt.y());

            int iloscPomiarow = menadzerWykresuCz5->getSerieStatyczne()->getWSerie().at(INDEX_WYKRES_STAT_ROSNACY).seria->points().count();

            ui->btnOdNowaStatycznaCz1->setEnabled(true);
            if(iloscPomiarow>=MINIMUM_POMIAROW_STATYCZNYCH_ROSNACO)ui->btnKoniecPomiaru->setEnabled(true);
            ui->btnUsunOstatniPomiarCz1->setEnabled(true);
        }
    });

    // Uruchomienie timera do wykonywania pomiarów co określoną ilość czasu
    timer->start(czasPomiedzyPomiaramiDouble * 1000); // Konwersja czasu na milisekundy
}

void MainWindow::on_btnWykresStatZBledamiCz1_clicked()
{
    qDebug()<<"Nie ma błędu narazie";
}

void MainWindow::on_btnKoniecPomiaru_clicked()
{
    menadzerWykresuCz5->inkrementujIndexSeriiStatycznych();
    menadzerWykresuCz5->aktywujSerieRoznic();
    ui->btnUsunOstatniPomiarCz1->setEnabled(false);
    ui->btnKoniecPomiaru->setEnabled(false);
}

void MainWindow::on_btnUsunOstatniPomiarCz1_clicked()
{    if( menadzerWykresuCz5->usunPunktStatyczna() == 2 ) { ui->btnUsunOstatniPomiarCz1->setEnabled(false);
                                                            ui->btnOdNowaStatycznaCz1->setEnabled(false);
                                                            ui->btnKoniecPomiaru->setEnabled(false);    }
    menadzerWykresuCz5->usunOstatniZSeriiRoznic();
    menadzerWykresuCz5->usunOstatniZSeriiRoznic();
}

void MainWindow::on_btnOdNowaStatycznaCz1_clicked()
{
    menadzerWykresuCz5->resetujPomiarStatyczny();
    ui->btnOdNowaStatycznaCz1->setEnabled(false);
    ui->btnKoniecPomiaru->setEnabled(false);
    ui->btnUsunOstatniPomiarCz1->setEnabled(false);
    ui->frameProgressBarStCz1->setVisible(false);

}


/**************************************
*
*
*                CZUJNIK 2
*
*
**************************************/
void MainWindow::on_btnWykPomiarStCz2_clicked()
{
    qDebug()<<"Wykonaj pomiar stat cz1";
    // Pobieramy wartości z pól
    int ciezar = ui->comboBoxWyborCiezaruCz2->currentText().toInt();
    int iloscPomiarow = ui->lineEditIloscPomiarowNaSerieCz2->text().toInt();
    qDebug()<<"Ciezar: " << ciezar << " iloscPomiarow: " << iloscPomiarow;
    QString czasPomiedzyPomiarami = ui->lineEditCzasPomiedzyPomiaramiCz2->text();

    // Zamiana przecinka na kropkę, aby zrobic double
    double czasPomiedzyPomiaramiDouble = czasPomiedzyPomiarami.replace(',', '.').toDouble();

    // Sprawdzanie, czy ilość pomiarów jest większa niż 3
    if (iloscPomiarow < 3) {
        qDebug() << "Muszą być conajmniej 3 pomiary.";
        QMessageBox::warning(this, tr("Uwaga!"), tr("Ilość pomiarów musi wynosić conajmniej 3."));
        return;
    }
    portSzeregowy.nadajDane(WYKONAJ_POMIAR_STATYCZNY_CZ2);



    // Tablica do przechowywania wyników pomiarów
    QVector<int> pomiary;
    //pomiary.resize(iloscPomiarow);
    int aktualnyPomiar = 0;

    double suma = 0;
    double sumaKwadratow = 0;

    // Ustawienie paska postępu
    ui->prgBarPomiarStatCz2->setMinimum(0);
    ui->prgBarPomiarStatCz2->setMaximum(iloscPomiarow);
    ui->prgBarPomiarStatCz2->setValue(0);
    ui->prgBarPomiarStatCz2->setFormat(QString(tr("%1 z %2")).arg(aktualnyPomiar).arg(iloscPomiarow));
    ui->frameProgressBarStCz2->setVisible(true);
    ui->frameProgressBarStCz2->setVisible(true);

    // Tworzenie timera do wykonywania pomiarów
    QTimer *timer = new QTimer(this);

    // Połączenie timera z lambda funkcją do zbierania danych i wykonywania obliczeń
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        // Wykonywanie pojedynczego pomiarus
        int y = daneSensorow.get_odczyt_czujnik_S6(); // Odczyt z czujnika
        pomiary.append(y);

        qDebug() << "Pomiar" << (aktualnyPomiar + 1) << ":" << y;

        // Zwiększenie licznika pomiarów
        aktualnyPomiar++;

        // Aktualizacja paska postępu
        ui->prgBarPomiarStatCz2->setValue(aktualnyPomiar);
        ui->prgBarPomiarStatCz2->setFormat(QString(tr("%1 z %2")).arg(aktualnyPomiar).arg(iloscPomiarow));

        // Sprawdzenie, czy osiągnięto wymaganą liczbę pomiarów
        if (aktualnyPomiar >= iloscPomiarow) {
            qDebug()<<"Timer stop!";
            // Zatrzymanie timera, gdy osiągnięto wymaganą liczbę pomiarów
            timer->stop();
            timer->deleteLater();

            ui->frameProgressBarStCz2->setVisible(false);

            // Obliczanie średniej arytmetycznej

            for (int y : pomiary) {
                suma += y;
            }
            double srednia = suma / iloscPomiarow;

            // Obliczanie odchylenia standardowego

            for (int y : pomiary) {
                sumaKwadratow += qPow(y - srednia, 2);
            }
            double odchylenieStandardowe = qSqrt(sumaKwadratow / iloscPomiarow);

            // Znajdowanie najmniejszej i największej wartości
            int najmniejsza = *std::min_element(pomiary.begin(), pomiary.end());
            int najwieksza = *std::max_element(pomiary.begin(), pomiary.end());

            // Tworzenie ciągu tekstowego do wyświetlenia w QMessageBox
            QString wynik = tr("Wszystkie pomiary:\n");
            for (int i = 0; i < pomiary.size(); ++i) {
                wynik += QString(tr("Pomiar %1: %2\n")).arg(i + 1).arg(pomiary[i]);
            }

            // Dodanie obliczonych wartości
            wynik += QString(tr("\nŚrednia wartość Y: %1\n")).arg(srednia);
            wynik += QString(tr("Odchylenie średniokwadratowe: %1\n")).arg(odchylenieStandardowe);
            wynik += QString(tr("Najmniejsza wartość Y: %1\n")).arg(najmniejsza);
            wynik += QString(tr("Największa wartość Y: %1\n")).arg(najwieksza);

            QPointF punkt(ciezar, srednia);
            // float roznice = menadzerWykresuCz6->getSerieStatyczne()->getSeriaRoznic()->at(0);

            menadzerWykresuCz6->dodajPunktSerieStatyczna(punkt, wynik, najmniejsza, najwieksza, odchylenieStandardowe);
            menadzerWykresuCz6->dodajPunktSeriaRoznic(punkt.x(), punkt.y());
            menadzerWykresuCz6->dodajPunktSeriaRoznic(punkt.x(), punkt.y());


            int iloscPomiarow = menadzerWykresuCz6->getSerieStatyczne()->getWSerie().at(INDEX_WYKRES_STAT_ROSNACY).seria->points().count();

            ui->btnOdNowaStatycznaCz2->setEnabled(true);
            if(iloscPomiarow>=MINIMUM_POMIAROW_STATYCZNYCH_ROSNACO)ui->btnKoniecPomiaruCz2->setEnabled(true);
            ui->btnUsunOstatniPomiarCz2->setEnabled(true);
        }
    });

    // Uruchomienie timera do wykonywania pomiarów co określoną ilość czasu
    timer->start(czasPomiedzyPomiaramiDouble * 1000); // Konwersja czasu na milisekundy
}

void MainWindow::on_btnWykresStatZBledamiCz2_clicked()
{
    qDebug()<<"Nie ma błędów na razie";
}

void MainWindow::on_btnKoniecPomiaruCz2_clicked()
{
    menadzerWykresuCz6->inkrementujIndexSeriiStatycznych();
    menadzerWykresuCz6->aktywujSerieRoznic();
    ui->btnUsunOstatniPomiarCz2->setEnabled(false);
    ui->btnKoniecPomiaruCz2->setEnabled(false);
}

void MainWindow::on_btnUsunOstatniPomiarCz2_clicked()
{    if( menadzerWykresuCz6->usunPunktStatyczna() == 2 ) { ui->btnUsunOstatniPomiarCz2->setEnabled(false);
        ui->btnOdNowaStatycznaCz2->setEnabled(false);
        ui->btnKoniecPomiaruCz2->setEnabled(false);    }
    menadzerWykresuCz6->usunOstatniZSeriiRoznic();
    menadzerWykresuCz6->usunOstatniZSeriiRoznic();
}

void MainWindow::on_btnOdNowaStatycznaCz2_clicked()
{
    menadzerWykresuCz6->resetujPomiarStatyczny();
    menadzerWykresuCz6->aktywujSerieRoznic();
    ui->btnOdNowaStatycznaCz2->setEnabled(false);
    ui->btnKoniecPomiaruCz2->setEnabled(false);
    ui->btnUsunOstatniPomiarCz2->setEnabled(false);
    ui->frameProgressBarStCz2->setVisible(false);


}
/****************************************************************************************************/


// Odbieranie i przetwarzanie danych dla pomiarów dynamicznych



/**************************************
*
*
*                CZUJNIK 1
*
*
**************************************/
void MainWindow::dodajNaWykresPomiarDynamCz1(QVector<int> wPomiaryDynamiczne)
{
    menadzerWykresuCz5->dodajSerieDynamiczna(wPomiaryDynamiczne);
    ui->btnWykonujPomiarDynamCz1->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->btnWykonujPomiarDynamCz1->setChecked(false);

}

void MainWindow::on_btnWykonujPomiarDynamCz1_toggled(bool checked)
{
    if (checked)
    {
        uint32_t czasPomiaru;
        uint32_t progPomiaru;

        // Podajemy wartosci w mikrosekundach
        if ((ui->lineEditCzasPomiaruDynamCz1->text() != "") &&
            (ui->lineEditProgPomiaruDynamCz1->text() != ""))
        {
        czasPomiaru = (ui->lineEditCzasPomiaruDynamCz1->text().toFloat())*1000;
        progPomiaru = ui->lineEditProgPomiaruDynamCz1->text().toInt();
        } else {
            QMessageBox::information(this,tr("Informacja"),tr("Nie podano wartości progu lub czasu pomiaru"));
            ui->btnWykonujPomiarDynamCz1->setChecked(false);
            disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
            return;
        }
        ui->btnWykonujPomiarDynamCz1->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
        connect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
        portSzeregowy.nadajDane(WYKONAJ_POMIAR_DYNAMICZNY_T_CZ1, czasPomiaru, progPomiaru);
    } else {
        disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
        ui->btnWykonujPomiarDynamCz1->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}


void MainWindow::on_btnPomiarBezCzasuCz1_toggled(bool checked)
{
    if (checked)
    {

        if ((ui->lineEditMinimalneZmianyCz1->text() == "") ||
            (ui->lineEditLiczbaPomiarowDynamCz1->text() == "") ||
            ui->lineEditProgPomiaruDynamCz1->text() == "")
        {
            QMessageBox::information(this,tr("Informacja"),tr("Nie podano wartości parametrów pomiaru"));
            ui->btnPomiarBezCzasuCz1->setChecked(false);
            disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
            return;
        }

        connect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
        ui->btnPomiarBezCzasuCz1->setIcon(style()->standardIcon(QStyle::SP_MediaStop));

        uint16_t progPomiaru = ui->lineEditProgPomiaruDynamCz1->text().toInt();
        uint16_t minimalnaWartoscZmian = ui->lineEditMinimalneZmianyCz1->text().toInt();
        uint16_t liczbaProbek = ui->lineEditLiczbaPomiarowDynamCz1->text().toInt();

        portSzeregowy.nadajDane(WYKONAJ_POMIAR_DYNAMICZNY_X_CZ1, minimalnaWartoscZmian, progPomiaru, liczbaProbek);
    } else {

        disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz1);
        ui->btnPomiarBezCzasuCz1->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}





/**************************************
*
*
*                CZUJNIK 2
*
*
**************************************/
void MainWindow::dodajNaWykresPomiarDynamCz2(QVector<int> wPomiaryDynamiczne)
{
    menadzerWykresuCz6->dodajSerieDynamiczna(wPomiaryDynamiczne);
    ui->btnWykonujPomiarDynamCz2->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    ui->btnWykonujPomiarDynamCz2->setChecked(false);
}

void MainWindow::on_btnWykonujPomiarDynamCz2_toggled(bool checked)
{
    if (checked)
    {
        uint32_t czasPomiaru;
        uint32_t progPomiaru;

        // Podajemy wartosci w mikrosekundach
        if ((ui->lineEditCzasPomiaruDynamCz2->text() != "") &&
            (ui->lineEditProgPomiaruDynamCz2->text() != ""))
        {
            czasPomiaru = (ui->lineEditCzasPomiaruDynamCz2->text().toFloat())*1000;
            progPomiaru = ui->lineEditProgPomiaruDynamCz2->text().toInt();
        } else {
            QMessageBox::information(this,tr("Informacja"),tr("Nie podano wartości progu lub czasu pomiaru"));
            ui->btnWykonujPomiarDynamCz2->setChecked(false);
            disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz2);
            return;
        }
        ui->btnWykonujPomiarDynamCz2->setIcon(style()->standardIcon(QStyle::SP_MediaStop));
        connect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz2);
        portSzeregowy.nadajDane(WYKONAJ_POMIAR_DYNAMICZNY_T_CZ2, czasPomiaru, progPomiaru);
    } else {
        disconnect(&daneSensorow, &DaneSensorow::wyswietl_pomiar_dynamiczny, this, &MainWindow::dodajNaWykresPomiarDynamCz2);
        ui->btnWykonujPomiarDynamCz2->setIcon(style()->standardIcon(QStyle::SP_MediaPlay));
    }
}


void MainWindow::on_btnPomiarBezCzasuCz2_toggled(bool checked)
{
    if (checked)
    {
        uint16_t progPomiaru = ui->lineEditProgPomiaruDynamCz2->text().toInt();
        portSzeregowy.nadajDane(WYKONAJ_POMIAR_DYNAMICZNY_X_CZ2, BRAK_WARTOSCI, progPomiaru);
    }
}

/*****************************************************************************************************/


// Funkcje do pokazywania i znikania charakterystyk dynamicznych i statycznych


/*******************************************
 *
 *
 *          CZUJNIK 1
 *
 *
 *******************************************/

// Pokazujemy owczesnie zainicjowana charakterystyke statyczna
void MainWindow::on_btnCharStatycznaCz1_clicked()
{
    //Tymczasowo usuwamy widget pierwszego wykresu i dajemy scroll area
    ui->widgetWykres1->setVisible(false);
    ui->widgetCharStatycznaCz1->setVisible(true);
    ui->scrollArea->setVisible(false);
    ui->frameNapisPomiary->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn->setVisible(false);
    ui->frameBtnCharakterystykaStatyczna->setVisible(true);
    ui->frameEdytujSerieDynamCz1->setVisible(false);
    ui->frameOddzielenie2->setVisible(false);

    portSzeregowy.nadajDane(WYKONAJ_POMIAR_STATYCZNY_CZ1);
}

// Pokazujemy owczesnie zainicjowana charakterystyke dynamiczna
void MainWindow::on_btnCharDynamicznaCz1_clicked()
{
    //Tymczasowo usuwamy widget drugiego wykresu i dajemy scroll area
    ui->widgetWykres1->setVisible(true);
    ui->widgetCharStatycznaCz1->setVisible(false);
    ui->scrollArea->setVisible(true);
    ui->frameNapisPomiary->setVisible(true);
    ui->frameBtnCharakterystykaStatyczna->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn->setVisible(true);

}


/*******************************************
 *
 *
 *          CZUJNIK 2
 *
 *
 *******************************************/

void MainWindow::on_btnCharStatycznaCz2_clicked()
{
    //Tymczasowo usuwamy widget pierwszego wykresu i dajemy scroll area
    ui->widgetWykresCz2->setVisible(false);
    ui->widgetCharStatycznaCz2->setVisible(true);
    ui->scrollAreaCz2->setVisible(false);
    ui->frameNapisPomiaryCz2->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn2->setVisible(false);
    ui->frameBtnCharakterystykaStatycznaCz2->setVisible(true);
    ui->frameEdytujSerieDynamCz2->setVisible(false);
    ui->frameOddzielenie2Cz2->setVisible(false);

    portSzeregowy.nadajDane(WYKONAJ_POMIAR_STATYCZNY_CZ2);
}

void MainWindow::on_btnCharDynamicznaCz2_clicked()
{
    ui->widgetWykresCz2->setVisible(true);
    ui->widgetCharStatycznaCz2->setVisible(false);
    ui->scrollAreaCz2->setVisible(true);
    ui->frameNapisPomiaryCz2->setVisible(true);
    ui->frameBtnCharakterystykaStatycznaCz2->setVisible(false);
    ui->frameBtnCharakterystykaDynamiczn2->setVisible(true);
}
/*****************************************************************************************************/


// Obluga platformy oraz dynamiki jej rozmiaru


void MainWindow::on_btnPlatformaWyb_clicked()
{
    portSzeregowy.nadajDane(WYKONAJ_POMIAR_DLA_MATRYCY);
}

//Edycja wyglądu serii na wykresie


void MainWindow::ustawWidocznoscFrame(bool widocznosc)
{
    ui->frameEdytujSerieDynamCz1->setVisible(widocznosc);
    ui->frameOddzielenie2->setVisible(widocznosc);
}


void MainWindow::zaktualizujUiDlaKliknietejSerii(qreal grubosc, const QColor &kolor)
{
    // Zaktualizuj comboBox grubości serii
    ui->comboBoxGruboscSeriiCz1->setCurrentText(QString::number(grubosc, 'f', 1));

    // Zaktualizuj kolor przycisku
    ui->btnKolorSeriaDynamCz1->setStyleSheet(QString("background-color: %1;").arg(kolor.name()));
}

/*****************************************************************************************************/


//Kamery i widgetPlatforma


void MainWindow::on_btnKamera_toggled(bool checked)
{

    ui->scrollBarKanalAlpha->setVisible(true);
    ui->btnPrzyblizZdjecie->setVisible(true);
    ui->btnOddalZdjecie->setVisible(true);
    ui->labelKanalAlfa->setVisible(true);
    ui->frameAlfaZoomInout->setVisible(true);
    ui->btnPrzechwycObrazPlatforma->setEnabled(true);
    if(checked)
    {
        connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);
        kamera->wlaczKamere();
    } else {
        disconnect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4,this, &MainWindow::aktualizujSigmyPlatformy);
        kamera->wylaczKamere();
    }
}

void MainWindow::aktualizujSigmyPlatformy(int S1, int S2, int S3, int S4)
{
    float sigmaS1 = static_cast<float>(S1) / 4095.0f;
    float sigmaS2 = static_cast<float>(S2) / 4095.0f;
    float sigmaS3 = static_cast<float>(S3) / 4095.0f;
    float sigmaS4 = static_cast<float>(S4) / 4095.0f;

    platforma->aktualizujSigmy(sigmaS1, sigmaS2, sigmaS3, sigmaS4);
}

void MainWindow::pokazKlatke(const QImage &image)
{

    if (!widokZdjecia) {
        // Tworzenie widoku EdycjaZdjecia do wyświetlania obrazu
        widokZdjecia = new EdycjaZdjecia(ui->widgetKameraZSzyba);
        widokZdjecia->setGeometry(ui->widgetKameraZSzyba->rect());
        widokZdjecia->show();

        // Tworzenie QGraphicsView jako nakładki
        QGraphicsScene *scene = platforma->getPtrScena();
        if (scene == nullptr) {
            qDebug() << "Scena jest nullptr!";
            return;
        }

        overlayView = new QGraphicsView(scene, ui->widgetKameraZSzyba);
        overlayView->setStyleSheet("background: transparent; border: none;");
        overlayView->setAttribute(Qt::WA_TransparentForMouseEvents);
        overlayView->setAttribute(Qt::WA_TranslucentBackground);
        overlayView->setFrameStyle(QFrame::NoFrame);
        overlayView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        overlayView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        overlayView->setGeometry(ui->widgetKameraZSzyba->rect());
        overlayView->raise();
        overlayView->show();
    }

    // Aktualizacja obrazu w EdycjaZdjecia
    if (!image.isNull()) {
        widokZdjecia->setZdjecie(image);
    }

    // Dopasowanie widoków do rozmiaru ui->widgetKameraZSzyba
    widokZdjecia->setGeometry(ui->widgetKameraZSzyba->rect());
    overlayView->setGeometry(ui->widgetKameraZSzyba->rect());
}


void MainWindow::on_btnPrzyblizZdjecie_clicked()
{
    if (widokZdjecia) {
        const double krokSkalowania = 1.15; // Przybliżanie
        widokZdjecia->scale(krokSkalowania, krokSkalowania);
    } else {
        qDebug() << "Brak widoku zdjęcia!";
    }
}



void MainWindow::on_btnOddalZdjecie_clicked()
{
    if (widokZdjecia) {
        const double krokSkalowania = 1.15; // Oddalanie
        widokZdjecia->scale(1.0 / krokSkalowania, 1.0 / krokSkalowania);
    } else {
        qDebug() << "Brak widoku zdjęcia!";
    }
}

void MainWindow::on_btnPrzechwycObrazPlatforma_clicked()
{
    qDebug() << "Kliknieto PrzychwycObraz";
    disconnect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4, this, &MainWindow::aktualizujSigmyPlatformy);
    kamera->wylaczKamere();

    // Pobranie obrazów jako QImage
    QImage zdjecieWidok = widokZdjecia ? widokZdjecia->pobierzZdjeciePrzyblizone() : QImage();
    QImage zdjecieScena;
    QImage zdjecieWidget = ui->widgetKameraZSzyba->grab().toImage();

    if (platforma->getPtrScena()) {
        QSize size = platforma->getPtrScena()->sceneRect().size().toSize();
        zdjecieScena = QImage(size, QImage::Format_ARGB32);
        zdjecieScena.fill(Qt::white);

        QPainter painter(&zdjecieScena);
        platforma->getPtrScena()->render(&painter);
        painter.end();
    }

    if (zdjecieWidok.isNull() && zdjecieScena.isNull() && zdjecieWidget.isNull()) {
        QMessageBox::warning(this, tr("Błąd"), tr("Brak obrazów do zapisania."));
        connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4, this, &MainWindow::aktualizujSigmyPlatformy);
        kamera->wlaczKamere();
        return;
    }

    // Tworzenie okna dialogowego
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Wybierz obraz do zapisania"));
    dialog.setModal(true);

    QHBoxLayout *mainLayout = new QHBoxLayout(&dialog); // Główny layout poziomy

    // Funkcja do tworzenia sekcji z obrazem i przyciskiem
    auto createImageSection = [](const QImage &image, const QString &labelText, QImage &selectedImage, QDialog &dialog) {
        QWidget *imageWidget = new QWidget();
        QVBoxLayout *layout = new QVBoxLayout(imageWidget);

        QLabel *label = new QLabel(labelText);
        label->setAlignment(Qt::AlignCenter);

        QLabel *preview = new QLabel();
        preview->setPixmap(QPixmap::fromImage(image).scaled(200, 200, Qt::KeepAspectRatio));
        preview->setAlignment(Qt::AlignCenter);

        QPushButton *button = new QPushButton(tr("Zapisz ten obraz"));

        layout->addWidget(label);
        layout->addWidget(preview);
        layout->addWidget(button);

        QObject::connect(button, &QPushButton::clicked, [&]() {
            selectedImage = image;
            dialog.accept();
        });

        return imageWidget;
    };

    QImage selectedImage;

    // Dodawanie obrazów do głównego layoutu
    if (!zdjecieWidok.isNull()) {
        mainLayout->addWidget(createImageSection(zdjecieWidok, tr("Obraz z kamery:"), selectedImage, dialog));
    }
    if (!zdjecieScena.isNull()) {
        mainLayout->addWidget(createImageSection(zdjecieScena, tr("Obraz  wizualizacji matrycy:"), selectedImage, dialog));
    }
    if (!zdjecieWidget.isNull()) {
        mainLayout->addWidget(createImageSection(zdjecieWidget, tr("Obraz kamery z widokiem matrycy:"), selectedImage, dialog));
    }

    // Wyświetlenie dialogu
    if (dialog.exec() != QDialog::Accepted || selectedImage.isNull()) {
        connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4, this, &MainWindow::aktualizujSigmyPlatformy);
        kamera->wlaczKamere();
        return; // Anulowano wybór lub brak obrazu
    }

    QString filePath = QFileDialog::getSaveFileName(this, tr("Zapisz obraz"), QString(),
                                                    tr("Obrazy (*.png *.jpg *.bmp)"));
    if (filePath.isEmpty()) {
        QMessageBox::information(this, tr("Anulowano"), tr("Nie wybrano lokalizacji do zapisu."));
        connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4, this, &MainWindow::aktualizujSigmyPlatformy);
        kamera->wlaczKamere();
        return;
    }

    // Dodanie domyślnego rozszerzebackground-color: #f0f0f0; /* Opcjonalnie: kolor tła */nia, jeśli użytkownik go nie podał
    if (!filePath.endsWith(".png", Qt::CaseInsensitive) &&
        !filePath.endsWith(".jpg", Qt::CaseInsensitive) &&
        !filePath.endsWith(".bmp", Qt::CaseInsensitive)) {
        filePath += ".png"; // Domyślnie dodajemy rozszerzenie PNG
    }

    if (!selectedImage.save(filePath)) {
        QMessageBox::critical(this, tr("Błąd zapisu"), tr("Nie udało się zapisać obrazu."));
    } else {
        QMessageBox::information(this, tr("Sukces"), tr("Obraz zapisano pomyślnie!"));
    }

    connect(&daneSensorow, &DaneSensorow::aktualizuj_S1_S4, this, &MainWindow::aktualizujSigmyPlatformy);
    kamera->wlaczKamere();
}

void MainWindow::on_lineEditNazwaSeriiDynam_textEdited(const QString &arg1)
{
    menadzerWykresuCz5->zmienNazweSeriiDynamicznej(arg1);
}


void MainWindow::on_btnZaladujPlugin_clicked()
{
    QString nazwaPluginu = ui->comboBoxFunkcjaDoGradienuPlatforma->currentText();
    platforma->zaladujFunkcjeZPluginu(nazwaPluginu);
}

void MainWindow::wczytajPluginyDoComboBox()
{
    QList<QString> nazwyPluginow;
    QDir katalog(SCIEZKA_FOLDERU_PLUGIN);

    if (!katalog.exists()) {
        qDebug() << "Katalog nie istnieje:" << SCIEZKA_FOLDERU_PLUGIN;
        return;
    }

    QStringList filtry;
    filtry << "*.so";
    QFileInfoList listaPlikow = katalog.entryInfoList(filtry, QDir::Files);

    for (const QFileInfo &plik : listaPlikow) {
        if (plik.fileName().endsWith(".so")) {
            QString nazwa = plik.completeBaseName(); // Usuwa rozszerzenie .so
            nazwyPluginow.append(nazwa);
        }
    }
    ui->comboBoxFunkcjaDoGradienuPlatforma->clear();
    for ( auto nazwa : nazwyPluginow )
    {
        ui->comboBoxFunkcjaDoGradienuPlatforma->addItem(nazwa);
    }
}




void MainWindow::on_scrollBarKanalAlpha_valueChanged(int value)
{
    platforma->setKanalAlfa(value);
}


void MainWindow::on_btnKontrolaGestow_clicked()
{
    platforma->wczytajPluginRozpoznawaniaGestow();
}


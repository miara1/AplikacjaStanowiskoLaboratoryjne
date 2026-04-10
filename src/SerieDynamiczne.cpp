#include "../inc/SerieDynamiczne.hh"

SerieDynamiczne::SerieDynamiczne(QWidget* widgetCheckBox, QObject* parent)
    : QObject(parent)
{
    // Przypisujemy wskaźnik na widgetCheckBox i ustawiamy layout jeśli nie ma
    ptrWidgetCheckBox = widgetCheckBox;

    // Jeśli
    if (!ptrWidgetCheckBox->layout()) {
        QHBoxLayout* layout = new QHBoxLayout(ptrWidgetCheckBox);
        ptrWidgetCheckBox->setLayout(layout);
    }
}



SerieDynamiczne::~SerieDynamiczne()
{
    // Nic do usunięcia, seria zostanie zniszczona przez wykres.
}




SerieDynamiczne::SerieCheckBoxType SerieDynamiczne::utworzNowaSerieDynamiczna()
{
    // Tworzenie nowej serii
    QLineSeries* nowaSeria = new QLineSeries(this);

    QString domyslnaNazwaSerii = QString(tr("Seria dynamiczna %1")).arg(wSerieCheckBox.size()+1);
    nowaSeria->setName(domyslnaNazwaSerii);

    // Tworzenie checkboxa powiązanego z serią
    CheckBox* nowyCheckBox = new CheckBox(nowaSeria);

    // Dodanie checkboxa do layoutu za pomocą funkcji pomocniczej
    dodajCheckBoxDoLayout(nowyCheckBox);

    // Utworzenie struktury
    int index = wSerieCheckBox.size(); // Indeks nowej serii
    SerieCheckBox nowyElement = { nowaSeria, nowyCheckBox, index, DOMYSLNA_GRUBOSC_LINE_SERIES, NIE_POGRUBIONA };

    // Dodanie do wektora
    wSerieCheckBox.push_back(nowyElement);

    return nowyElement;
}


void SerieDynamiczne::usunSerie(QLineSeries* seria)
{
    for (int i = 0; i < wSerieCheckBox.size(); ++i) {
        if (wSerieCheckBox[i].seria == seria) {
            QHBoxLayout* layout = qobject_cast<QHBoxLayout*>(ptrWidgetCheckBox->layout());
            if (layout) {
                layout->removeWidget(wSerieCheckBox[i].checkBox);
            }

            delete wSerieCheckBox[i].seria;
            delete wSerieCheckBox[i].checkBox;
            wSerieCheckBox.removeAt(i);

            break;
        }
    }
}

void SerieDynamiczne::ustawGrubosc(QLineSeries* seria, float grubosc)
{
    // Znajdź serię w wektorze i ustaw jej grubość
    for (auto& element : wSerieCheckBox) {
        if (element.seria == seria) {
            element.czyPogrubiona = !element.czyPogrubiona;
            element.grubosc = grubosc;

            qDebug()<<"ustawilem grubosc" << grubosc;
            break;
        }
    }
}

void SerieDynamiczne::ustawKolor(QLineSeries* seria, const QColor& kolor)
{
    // Znajdź serię w wektorze i ustaw jej kolor
    for (auto& element : wSerieCheckBox) {
        if (element.seria == seria) {
            QPen pen = seria->pen();
            pen.setColor(kolor);
            seria->setPen(pen);

            // Opcjonalnie: aktualizacja koloru checkboxa
            element.checkBox->aktualizujKolor(kolor);

            emit seriaZmieniona(seria);
            break;
        }
    }
}

QLineSeries* SerieDynamiczne::pobierzAktualnaSeria() const
{
    return kliknietaSeria;
}



void SerieDynamiczne::dodajCheckBoxDoLayout(CheckBox* checkBox)
{
    QHBoxLayout* layout = qobject_cast<QHBoxLayout*>(ptrWidgetCheckBox->layout());
    if (!layout) {
        qDebug() << "Brak layoutu w ptrWidgetCheckBox!";
        return;
    }

    // Usuń istniejący spacer, jeśli istnieje
    QSpacerItem* spacer = nullptr;
    if (layout->count() > 0 && layout->itemAt(layout->count() - 1)->spacerItem()) {
        qDebug() << "Usuwam istniejący spacer";
        spacer = layout->takeAt(layout->count() - 1)->spacerItem();
    } else {
        qDebug() << "Brak istniejącego spacera";
    }

    // Dodaj checkboxa do layoutu
    layout->setAlignment(checkBox, Qt::AlignLeft); // Wyrównanie checkboxa do lewej strony
    checkBox->setSizePolicy(QSizePolicy::Minimum,QSizePolicy::Fixed);
    checkBox->setMinimumSize(150, 30); // Minimalna szerokość i wysokość

    layout->addWidget(checkBox);
    layout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));

}

SerieDynamiczne::SerieCheckBox *SerieDynamiczne::znajdzStruktureDlaSerii(QLineSeries *seria)
{
    for (auto& struktura : wSerieCheckBox) {
        if (struktura.seria == seria) {
            return &struktura;
        }
    }
    return nullptr; // Jeśli nie znaleziono struktury dla podanej serii
}

void SerieDynamiczne::zmienNazweSerii( const QString &arg )
{
    for( auto struktura : wSerieCheckBox )
    {
        if( struktura.czyPogrubiona)
        {
            struktura.seria->setName(arg);
            struktura.checkBox->zmienNapis(arg);
        }
    }
}

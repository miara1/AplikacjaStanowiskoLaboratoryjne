#include "../inc/checkbox.hh"

CheckBox::CheckBox(QLineSeries* seria)
    : QWidget{ nullptr }
    , ptrSeria{seria}
    , czySeriaPogrubiona{ false }
{
    kolory = fKolory.get_wektor_kolorow();

    // Tworzenie głównego checkboxa dla serii
    mainCheckBox = new QCheckBox(QString("%1").arg(seria->name()), this);
    mainCheckBox->setChecked(true); // Domyślnie widoczna seria
    mainCheckBox->setStyleSheet("font-family: \"Segoe UI\";\
    font-size: 12pt;\
    font-weight: 500;\
    color: #333333;");

    // Podłączenie sygnału do zmiany widoczności serii
    connect(mainCheckBox, &QCheckBox::toggled, this, &CheckBox::onCheckBoxToggled);
}

CheckBox::~CheckBox()
{
}
void CheckBox::onCheckBoxToggled(bool checked)
{
    if ( ptrSeria )
    {
        ptrSeria->setVisible(checked); // Ustaw widoczność serii
        emit dostosujOsie();
        //qDebug() << "Widoczność serii" << ptrSeria->name() << ":" << (checked ? "widoczna" : "ukryta");
    }

    if ( czySeriaPogrubiona )
    {
        czySeriaPogrubiona = !czySeriaPogrubiona;
        zmienInfoStanPogrubieniaSerii(czySeriaPogrubiona);
        QPen pen = ptrSeria->pen();
        float nowaGrubosc = pen.widthF() - 2.0;
        pen.setWidthF(nowaGrubosc);

        // Ustaw zaktualizowany QPen z powrotem w serii
        ptrSeria->setPen(pen);
        emit zmienionoInfoPogrubienieSeriiCheckBox(ptrSeria, czySeriaPogrubiona);
    }


}

void CheckBox::aktualizujKolor(const QColor& kolor)
{
    // Znajdź główny checkbox (jeśli jest tylko jeden w layout)
        if (mainCheckBox) {
            mainCheckBox->setStyleSheet(QString("QCheckBox { color: %1; }").arg(kolor.name()));
            //qDebug()<<"\tAktualizujKolor: Ustawilem kolor checkboxa1111";
        }
}

void CheckBox::zmienInfoStanPogrubieniaSerii(bool czyPogrubiona)
{
    czySeriaPogrubiona = czyPogrubiona;

    // Ustaw styl na podstawie stanu
    if (czySeriaPogrubiona) {
        setStyleSheet("font-weight: bold;"); // Pogrubiona czcionka
    } else {
        setStyleSheet("font-weight: normal;"); // Normalna czcionka
    }
}

void CheckBox::zmienNapis(const QString &arg)
{
    mainCheckBox->setText(arg);
}



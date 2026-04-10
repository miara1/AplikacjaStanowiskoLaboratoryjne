#ifndef CHECKBOX_HH
#define CHECKBOX_HH

#include <QCheckBox>
#include <QSpacerItem>
#include <QHBoxLayout>
#include <QWidget>
#include <QLineSeries>
#include "inc/kolory.hh"

class CheckBox : public QWidget
{
    Q_OBJECT

    //QVector<QCheckBox*> checkBoxes;
    QVector<QColor> kolory;
    Kolory fKolory;
    QLineSeries* ptrSeria;
    QCheckBox* mainCheckBox; // Przechowuje wskaźnik do checkboxa

    bool czySeriaPogrubiona;

public:
    CheckBox(QLineSeries* seria);
    ~CheckBox();

    void odznacz_wszystkie_check_boxy();
    void aktualizujKolor(const QColor &kolor);
    void zmienInfoStanPogrubieniaSerii(bool czyPogrubiona);
    void zmienNapis( const QString &arg );
    //void zmienKolorNapisu(QColor &kolor);

public slots:
    void onCheckBoxToggled(bool checked);

signals:
    void zmienionoInfoPogrubienieSeriiCheckBox(QLineSeries* seria, bool czyPogrubiona);
    void dostosujOsie();

};

#endif // CHECKBOX_HH

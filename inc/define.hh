#ifndef DEFINE_HH
#define DEFINE_HH

#define WYKONAJ_POMIAR_STATYCZNY_CZ1    "S C5 "
#define WYKONAJ_POMIAR_STATYCZNY_CZ2    "S C6 "
#define WYKONAJ_POMIAR_DYNAMICZNY_T_CZ1   "D C5 T "
#define WYKONAJ_POMIAR_DYNAMICZNY_T_CZ2   "D C6 T "
#define WYKONAJ_POMIAR_DYNAMICZNY_X_CZ1   "D C5 X "
#define WYKONAJ_POMIAR_DYNAMICZNY_X_CZ2   "D C6 X "
#define WYKONAJ_POMIAR_DLA_MATRYCY    "M "
#define BRAK_WARTOSCI 0


#define INDEX_WYKRES_DYNAMICZNY 0
#define INDEX_WYKRES_STATYCZNY  1
#define INDEX_WYKRES_1  0
#define INDEX_WYKRES_2  1
#define INDEX_WYKRES_STAT_ROSNACY     0
#define INDEX_WYKRES_STAT_MALEJACY    1
#define INDEX_WYKRES_STAT_ROZNICA     2


#define INDEX_MIN_PKT_STAT  0
#define INDEX_MAX_PKT_STAT  1
#define INDEX_ODCHYLENIE_PKT_STAT 2
#define INDEX_ROZNICA_STAT 3


#define TYTUL_WYKRESU_STATYCZNEGO_CZ1 "Badanie charakterystyki statycznej dla czujnika 5"
#define TYTUL_WYKRESU_STATYCZNEGO_CZ2 "Badanie charakterystyki statycznej dla czujnika 6"
#define TYTUL_WYKRESU_DYNAMICZNEGO_CZ1 "Badanie charakterystyki dynamicznej dla czujnika 5"
#define TYTUL_WYKRESU_DYNAMICZNEGO_CZ2 "Badanie charakterystyki dynamicznej dla czujnika 6"

#define TYTUL_WYKRES_STATYCZNY "Charakterystyka statyczna"
#define TYTUL_WYKRES_DYNAMICZNY "Charakterystyka dynamiczna"
#define TYTUL_WYKRES_STATYCZNY_ANG "Static characteristics"
#define TYTUL_WYKRES_DYNAMICZNY_ANG "Dynamic characteristics"

#define OPIS_OS_X_DYNAM "Czas [ms]"
#define OPIS_OS_X_STAT "Masa [g]"
#define OPIS_OS_Y "Wartość ADC [12bit]"
#define OPIS_OS_X_DYNAM_ANG "Time [ms]"
#define OPIS_OS_X_STAT_ANG "Mass [g]"
#define OPIS_OS_Y_ANG "ADC value [12bit]"
#define OPIS_OS_Y_ROZNICE "Różnica ADC [12bit]"
#define OPIS_OS_Y_ROZNICE_ANG "ADC difference [12bit]"

#define NAZWA_SERIA_ROZNIC_ANG "ADC value difference"
#define NAZWA_SERIA_OBCIAZANIA_ANG "Loading"
#define NAZWA_SERIA_ODCIAZANIA_ANG "Unloading"

#define NAZWA_SERIA_ROZNIC "Różnica wartości ADC"
#define NAZWA_SERIA_OBCIAZANIA "Obciążanie"
#define NAZWA_SERIA_ODCIAZANIA "Odciążanie"


// Tutaj zakomentować niepotrzebne
#define NAZWA_KAMERY "Microsoft® LifeCam Studio(TM):"
// #define NAZWA_KAMERY "HP Wide Vision HD: HP Wide Visi"

#define DOMYSLNA_GRUBOSC_LINE_SERIES 1.0
#define NIE_POGRUBIONA false
#define POGRUBIONA true


#define INDEX_LINIA_CIAGLA 0
#define INDEX_LINIA_PRZERYWANA 1
#define INDEX_LINIA_KROPKOWANA 2
#define INDEX_LINIA_KRESKA_KROPKA 3
#define INDEX_LINIA_KRESKA_PRODWOJNA_KROPKA 4


#define INTERWAL_BOX_PLOT 5
#define MAX_OSI_X_STATYCZNA 600

#define MINIMUM_POMIAROW_STATYCZNYCH_ROSNACO 3


#define ID_MIKROKONTROLERA "usb-STMicroelectronics_STM32_STLink_066EFF313331464257054007-if02"

#define SCIEZKA_FOLDERU_PLUGIN "../../plugin/"
#define DOMYSLNY_PLUGIN   "funkcjaGaussa"

#endif // DEFINE_HH

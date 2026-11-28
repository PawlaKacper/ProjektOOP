#ifndef PLANSZA
#define PLANSZA

#include "jednostki.h"

class Plansza
{
private:
    enum StanKomorki{
        MINA,
        STATEK,
        BAZOWA,
        ZATOPIONY,
        TRAFIONY,
        PUDLO
    };
    struct Komorka{
        StanKomorki stan;
        Jednostka* obiekt;
    };
    const int wymiary_[2];
    Komorka **komorki;
    Jednostka** jednostki;
    int liczbaJednostek;
    int liczbaZapisanychJednostek;

public:
    int szerokosc();
    int wysokosc();
    void wyswietl();
    void dodajJednostke(Jednostka* j);
    //int getKomorki(int x, int y);
    Plansza();
    Plansza(int xdim, int ydim, int Min, int Statek);
    ~Plansza();
};

#endif
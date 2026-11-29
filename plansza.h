#ifndef PLANSZA
#define PLANSZA

#include "jednostki.h"
enum StanKomorki{
        MINA,
        STATEK,
        ZATOPIONY,
        TRAFIONY,
        BAZOWA,
        PUDLO
};

class Plansza
{
private:
    
    struct Komorka{
        StanKomorki stan_;
        Jednostka* obiekt_;
    };
    const int wymiary_[2];
    Komorka **komorki_;
    Jednostka** jednostki_;
    int liczbaJednostek_;
    int liczbaZapisanychJednostek_;

public:
    int szerokosc();
    int wysokosc();
    void strzal(int x, int y);
    void wyswietl();
    void dodajJednostke(Jednostka* j);
    StanKomorki getKomorka(int x, int y);
    //int getKomorki(int x, int y);
    Plansza();
    Plansza(int xdim, int ydim, int Min, int Statki);
    ~Plansza();
};

#endif
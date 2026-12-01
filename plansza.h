#ifndef PLANSZA
#define PLANSZA

#include "jednostki.h"
#include <string.h>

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
    struct OPKomorka{
        int koordy[2];
        Jednostka* jednostka;
    };
    const int wymiary_[2];
    Komorka **komorki_;
    Jednostka** jednostki_;
    OPKomorka* ciasneKomorki_;
    int lCiasnychKomorek;
    int liczbaJednostek_;
    int liczbaZapisanychJednostek_;

public:
    int szerokosc();
    int wysokosc();
    bool strzal(int x, int y);
    void wyswietl();
    void dodajJednostke(Jednostka* jednostka);
    bool czyPrzegrana();
    int ileZapisanychJednostek() const;
    void dodajCiasnaKomorke(Jednostka* jednostka);
    Jednostka* getJednostki(int i) const;
    StanKomorki getKomorka(int x, int y);
    //int getKomorki(int x, int y);
    Plansza();
    Plansza(int xdim, int ydim, int Min, int Statki);
    ~Plansza();
};

#endif
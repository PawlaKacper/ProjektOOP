#ifndef PLANSZA
#define PLANSZA

class Plansza
{
private:
    const int wymiary_[2];
    int **komorki;

public:
    int szerokosc();
    int wysokosc();
    void wyswietl();
    int getKomorki(int x, int y);
    Plansza();
    Plansza(int xdim, int ydim);
    ~Plansza();
};

class Statek
{
private:
    float stanKadluba_;
    int liczbaGrodzi_;
    int straconeGrodzie_;

public:
    float getKadlub();
    int getGrodzie();
    int getStracone();
};

#endif
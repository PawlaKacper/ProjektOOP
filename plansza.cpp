#include "plansza.h"
#include "jednostki.h"
#include <iostream>

using namespace std;

Plansza::Plansza() : Plansza(10,10,4,5)
{
}

Plansza::Plansza(int xdim, int ydim, int Min, int Statek) : wymiary_{xdim, ydim}, jednostki(nullptr), liczbaJednostek(0)
{
    komorki = new Komorka *[ydim];
    for (int i = 0; i < ydim; i++)
    {
        komorki[i] = new Komorka[xdim];
        for (int j = 0; j < xdim; j++)
        {
            komorki[i][j].stan = BAZOWA;
            komorki[i][j].obiekt = nullptr;
        }
    }
    liczbaJednostek = Min + ((Statek*(Statek+1)*(Statek+2))/6);
    liczbaZapisanychJednostek =0;
    jednostki = new Jednostka*[liczbaJednostek];
    for(int i = 0; i < liczbaJednostek; i++){
        jednostki[i] = nullptr;
    }

}

Plansza::~Plansza()
{
    for (int i = 0; i < wymiary_[0]; i++)
    {
        delete[] komorki[i];
    }
    delete[] komorki;

    for (int i = 0; i < wymiary_[0]; i++)
    {
        delete[] jednostki[i];
    }
    delete[] jednostki;
}

int Plansza::szerokosc()
{
    return wymiary_[0];
}

int Plansza::wysokosc()
{
    return wymiary_[1];
}

void Plansza::dodajJednostke(Jednostka* j){

    jednostki[liczbaZapisanychJednostek] = j;
    liczbaZapisanychJednostek++;

    int x = j->getPozycjaX(0);
    int y = j->getPozycjaY(0);

    komorki[y][x].stan = static_cast<StanKomorki>(j->getTyp());
    komorki[y][x].obiekt = j;
}

void Plansza::wyswietl()
{
    for (int wiersz = -1; wiersz < wymiary_[1]; wiersz++)
    {
        for (int kol = -1; kol < wymiary_[0]; kol++)
        {
            if (wiersz < 0 && kol < 0)
            {
                cout << "  ";
                if (wymiary_[1] > 9 && wiersz < 9)
                    cout << " ";
            }
            if (wiersz < 0 && kol >= 0)
            {
                if (wymiary_[0] > 9 && kol < 9)
                    cout << " ";
                cout << kol + 1 << " ";
            }
            if (wiersz >= 0 && kol < 0)
            {
                cout << wiersz + 1 << " ";
                if (wymiary_[1] > 9 && wiersz < 9)
                    cout << " ";
            }
            if (wiersz >= 0 && kol >= 0)
            {
                if (wymiary_[0] > 9)
                    cout << " ";
                switch(komorki[wiersz][kol].stan){
                    case BAZOWA:
                        cout << "O ";
                        break;
                    case TRAFIONY:
                        cout << "x ";
                        break;
                    case ZATOPIONY:
                        cout << "X ";
                        break;
                    case STATEK:
                        cout << "# ";
                        break;
                    case MINA:
                        cout << "g ";
                        break;
                    case PUDLO:
                        cout << "* ";
                        break;
                    default:
                        cout << "? ";
                        break;
                }
            }
        }
        cout << endl;
    }
}

// int Plansza::getKomorki(int x, int y)
// {
//     return komorki[x][y];
// }




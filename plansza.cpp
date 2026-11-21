#include "plansza.h"
#include <iostream>
#include <math.h>

using namespace std;

Plansza::Plansza() : wymiary_{10, 10}
{
}

Plansza::Plansza(int xdim, int ydim) : wymiary_{xdim, ydim}
{
    komorki = new int *[ydim];
    for (int i = 0; i < ydim; i++)
    {
        komorki[i] = new int[xdim];
        for (int j = 0; j < xdim; j++)
        {
            komorki[i][j] = 4;
        }
    }
}

Plansza::~Plansza()
{
    for (int i = 0; i < wymiary_[0]; i++)
    {
        delete[] komorki[i];
    }
    delete[] komorki;
}

int Plansza::szerokosc()
{
    return wymiary_[0];
}

int Plansza::wysokosc()
{
    return wymiary_[1];
}

int Plansza::getKomorki(int x, int y)
{
    return komorki[x][y];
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
                // cout << "O ";
                if (komorki[wiersz][kol] == 1) // wyswietlamy status komórki O-bazowo, X-zatopiony, x-trafiony, #-pudło, E-error
                {
                    cout << "O ";
                }
                else if (komorki[wiersz][kol] == 2)
                {
                    cout << "X ";
                }
                else if (komorki[wiersz][kol] == 3)
                {
                    cout << "x ";
                }
                else if (komorki[wiersz][kol] == 4)
                {
                    cout << "# ";
                }
                else
                {
                    cout << "E ";
                }
            }
        }
        cout << endl;
    }
}
#include "plansza.h"
#include "jednostki.h"
#include <iostream>
#include <string.h>
#include <conio.h>

using namespace std;

Plansza::Plansza() : Plansza(10, 10, 4, 5)
{
}

Plansza::Plansza(int xdim, int ydim, int Min, int Statki) : wymiary_{xdim, ydim}, komorki_(nullptr), jednostki_(nullptr), liczbaZapisanychJednostek_(0), lCiasnychKomorek(0), liczbaJednostek_(Min + Statki), incognitoMode(false)
{
    komorki_ = new Komorka *[ydim];
    for (int i = 0; i < ydim; i++)
    {
        komorki_[i] = new Komorka[xdim];
        for (int j = 0; j < xdim; j++)
        {
            komorki_[i][j].stan_ = BAZOWA;
            komorki_[i][j].obiekt_ = nullptr;
        }
    }
    jednostki_ = new Jednostka *[liczbaJednostek_];
    for (int i = 0; i < liczbaJednostek_; i++)
    {
        jednostki_[i] = nullptr;
    }
    ciasneKomorki_ = nullptr;
    incognitoMode = false;
}

Plansza::~Plansza()
{
    for (int i = 0; i < wymiary_[1]; i++)
    {
        delete[] komorki_[i];
    }
    delete[] komorki_;

    for (int i = 0; i < liczbaZapisanychJednostek_; i++)
    {
        delete jednostki_[i];
    }
    delete[] jednostki_;
    delete[] ciasneKomorki_;
    cout << "." << endl;
}

bool Plansza::czyPrzegrana()
{
    for (int i = 0; i < liczbaZapisanychJednostek_; i++)
    {
        if (jednostki_[i]->getTyp() == Jednostka::Typ::STATEK)
        {
            for (int j = 0; j < jednostki_[i]->getRozmiar(); j++)
            {
                if (jednostki_[i]->getStan(j) != Jednostka::Stan::ZATOPIONY)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

int Plansza::szerokosc()
{
    return wymiary_[0];
}

int Plansza::wysokosc()
{
    return wymiary_[1];
}

int Plansza::ileZapisanychJednostek() const
{
    return liczbaZapisanychJednostek_;
}

Jednostka *Plansza::getJednostki(int i) const
{
    if (i < 0 || i >= liczbaZapisanychJednostek_)
        return nullptr;

    return jednostki_[i];
}

bool Plansza::czyCosWOkolicy(Jednostka *jednostka)
{

    if (jednostka == nullptr)
    {
        return true;
    }

    int xPos = jednostka->getPozycjaX(0);
    int yPos = jednostka->getPozycjaY(0);

    if (xPos < 0 || yPos < 0 || xPos >= wymiary_[0] || yPos >= wymiary_[1])
    {
        return true;
    }

    if (static_cast<StanKomorki>(jednostka->getTyp()) == STATEK)
    {
        int rozmiarJednostki = jednostka->getRozmiar();
        Orientacja orientacja = jednostka->getOrientacja();

        int koniecX = xPos + (orientacja == POZIOM ? rozmiarJednostki - 1 : 0);
        int koniecY = yPos + (orientacja == PION ? rozmiarJednostki - 1 : 0);

        if (koniecX >= wymiary_[0] || koniecY >= wymiary_[1])
        {
            return true;
        }
        // max() i min() zabezpieczają przed wyjściem poza zakres tablicy
        int xMin = max(0, xPos - 1);
        int yMin = max(0, yPos - 1);

        int xMax = (orientacja == POZIOM) ? xPos + rozmiarJednostki : xPos + 1;
        int yMax = (orientacja == PION) ? yPos + rozmiarJednostki : yPos + 1;

        xMax = min(xMax, wymiary_[0] - 1);
        yMax = min(yMax, wymiary_[1] - 1);

        for (int i = xMin; i <= xMax; i++)
        {
            for (int j = yMin; j <= yMax; j++)
            {
                if (komorki_[j][i].stan_ == STATEK)
                {
                    return true;
                }
                // else if(komorki_[j][i].stan_ == MINA){

                //}
                for (int g = 0; g < lCiasnychKomorek; g++)
                {
                    // cout << "xS:" << ciasneKomorki_[g].koordy[0] << "    yS:" << ciasneKomorki_[g].koordy[1] << endl;
                    // cout << "x:" << i << "    y:" << j << endl;
                    if (ciasneKomorki_[g].koordy[0] == i && ciasneKomorki_[g].koordy[1] == j)
                    {
                        return true;
                    }
                }
            }
        }
    }
    else if (static_cast<StanKomorki>(jednostka->getTyp()) == MINA)
    {
        if (xPos < 0 || xPos >= wymiary_[0] || yPos < 0 || yPos >= wymiary_[1])
        {
            return true;
        }
        if (komorki_[yPos][xPos].stan_ == MINA)
        {
            return true;
        }
    }

    return false;
}

bool Plansza::dodajJednostke(Jednostka *jednostka)
{

    if (jednostka == nullptr)
    {
        return false;
    }

    if (liczbaZapisanychJednostek_ >= liczbaJednostek_)
    {
        delete jednostka;
        return false;
    }

    if (czyCosWOkolicy(jednostka))
    { // sprawdzamy czy mozna wgle polozyc te jednostke
        delete jednostka;
        return false; // info że cos jest nie tak i user ma podac inne koordy
    }

    jednostki_[liczbaZapisanychJednostek_] = jednostka;
    liczbaZapisanychJednostek_++;

    int x = jednostka->getPozycjaX(0);
    int y = jednostka->getPozycjaY(0);

    if (jednostka->getTyp() == Jednostka::Typ::STATEK)
    {

        for (int i = 0; i < jednostka->getRozmiar(); i++)
        { // przejezzdzamy po wszystkich grodziach i sprawdzamy czy nie ma min
            if (jednostka->getOrientacja() == PION)
            {
                if (komorki_[y + i][x].stan_ == MINA)
                {
                    dodajCiasnaKomorke(jednostka, x, y + i);
                }
                else
                {
                    komorki_[y + i][x].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
                    komorki_[y + i][x].obiekt_ = jednostka;
                }
            }
            if (jednostka->getOrientacja() == POZIOM)
            {
                if (komorki_[y][x + i].stan_ == MINA)
                {
                    dodajCiasnaKomorke(jednostka, x + i, y);
                }
                else
                {
                    komorki_[y][x + i].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
                    komorki_[y][x + i].obiekt_ = jednostka;
                }
            }
        }
    }
    else if (jednostka->getTyp() == Jednostka::Typ::MINA)
    { // Wyzej sprawdzone ze nic nie zawadza a miny sa kladzone pierwsze wiec tylko przypisuje do komorki

        komorki_[y][x].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
        komorki_[y][x].obiekt_ = jednostka;
    }

    if (liczbaJednostek_ == liczbaZapisanychJednostek_)
    {
        for (int i = 0; i < lCiasnychKomorek; i++)
        {
            strzal(ciasneKomorki_[i].koordy[0] + 1, ciasneKomorki_[i].koordy[1] + 1);
        }
    }

    return true;
    /////////////    /\nowe     \/stare
    //////DO WWYDUCENIA CALA METODA MUSZE DAC ZEBY SIE LADNIE DZIELIC ODRAZU CYZ TO STATEK CZY MINA!!!!!!

    // komorki_[y][x].obiekt_ = jednostka;

    // if(komorki_[y][x].stan_ == STATEK){
    //     for(int i=1; i < jednostka->getRozmiar(); i++){///caly ten for przekopiowany do nowej wersji już
    //         if(jednostka->getOrientacja() == PION){
    //             if(komorki_[y+i][x].stan_ == MINA){//ten sam if co wyzej
    //                 komorki_[y+i][x].stan_ = TRAFIONY;
    //             }else{
    //                 komorki_[y+i][x].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
    //             }
    //             komorki_[y+i][x].obiekt_ = jednostka;
    //         }
    //         if(jednostka->getOrientacja() == POZIOM){
    //             if(komorki_[y][x+i].stan_ == MINA){//ten sam if co wyzej
    //                 komorki_[y][x+i].stan_ = TRAFIONY;
    //             }else{
    //                 komorki_[y][x+i].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
    //             }
    //             komorki_[y][x+i].obiekt_ = jednostka;
    //         }
    //     }
    // }
}

void Plansza::dodajCiasnaKomorke(Jednostka *jednostka, int x, int y)
{

    OPKomorka *temp = new OPKomorka[lCiasnychKomorek + 1];

    for (int i = 0; i < lCiasnychKomorek; i++)
    {
        temp[i] = ciasneKomorki_[i];
    }

    delete[] ciasneKomorki_;

    ciasneKomorki_ = temp;

    ciasneKomorki_[lCiasnychKomorek].jednostka = jednostka;
    ciasneKomorki_[lCiasnychKomorek].koordy[0] = x;
    ciasneKomorki_[lCiasnychKomorek].koordy[1] = y;

    lCiasnychKomorek++;
}

StanKomorki Plansza::getKomorka(int x, int y)
{
    return komorki_[y - 1][x - 1].stan_;
}

bool Plansza::strzal(int x, int y)
{

    if (x < 1 || x > wymiary_[0] || y < 1 || y > wymiary_[1])
    { // wykrycie strzalu poza plansze
        return false;
    }
    if (komorki_[y - 1][x - 1].stan_ == TRAFIONY || komorki_[y - 1][x - 1].stan_ == ZATOPIONY || komorki_[y - 1][x - 1].stan_ == PUDLO)
    {
        return false;
    }
    int koordGlowy, rozmiar;
    bool jestZatopiony = true;
    bool czyPodmianka = false;
    int xPodm, yPodm;
    Komorka &komorka = komorki_[y - 1][x - 1];

    if (komorka.stan_ == STATEK)
    {

        komorka.stan_ = TRAFIONY;

        Jednostka *statek = komorka.obiekt_;
        int idStanuJednostki;

        if (statek->getOrientacja() == PION)
        {
            koordGlowy = statek->getPozycjaY(0);
            idStanuJednostki = (y - 1) - koordGlowy;
        }
        else
        {
            koordGlowy = statek->getPozycjaX(0);
            idStanuJednostki = (x - 1) - koordGlowy;
        }

        statek->setStan(idStanuJednostki, Jednostka::Stan::USZKODZONY); // trafioną grodź zmieniamy na uszkodzoną

        rozmiar = statek->getRozmiar(); // pętlą sprawdzamy czy cały statek jest uszkodzony jesli tak to całego robimy ZATOPIONY
        for (int i = 0; i < rozmiar; i++)
        {
            if (statek->getStan(i) == Jednostka::Stan::CALY)
            { //
                jestZatopiony = false;
                break;
            }
        }
        if (jestZatopiony)
        {
            for (int i = 0; i < rozmiar; i++)
            {
                komorki_[statek->getPozycjaY(i)][statek->getPozycjaX(i)].stan_ = ZATOPIONY;
                statek->setStan(i, Jednostka::Stan::ZATOPIONY);
            }
        }
    }
    else if (komorka.stan_ == MINA)
    {

        for (int i = 0; i < lCiasnychKomorek; i++)
        {
            if (ciasneKomorki_[i].koordy[0] == x - 1 && ciasneKomorki_[i].koordy[1] == y - 1)
            {
                komorka.stan_ = STATEK;
                komorka.obiekt_ = ciasneKomorki_[i].jednostka;
                czyPodmianka = true;
                xPodm = ciasneKomorki_[i].koordy[0] + 1;
                yPodm = ciasneKomorki_[i].koordy[1] + 1;
            }
        }

        if (komorka.stan_ == MINA)
        {
            komorka.stan_ = PUDLO;
        }

        for (int i = -1; i <= 1; i++)
        {
            for (int j = -1; j <= 1; j++)
            {
                if (i != 0 || j != 0)
                {
                    strzal(x + i, y + j);
                }
            }
        }
        if (czyPodmianka)
        {
            strzal(xPodm, yPodm);
        }
    }
    else
    {
        if (komorka.stan_ == BAZOWA)
        {
            komorka.stan_ = PUDLO;
        }
    }
    return true;
}

void Plansza::wyswietl(bool incognitoMode)
{
    for (int wiersz = -1; wiersz < wymiary_[1]; wiersz++)
    {
        for (int kol = -1; kol < wymiary_[0]; kol++)
        {
            cout << "\033[30;100m";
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
                    cout << "\033[97;104m" << " " << "\033[0m";
                switch (komorki_[wiersz][kol].stan_)
                {
                case BAZOWA:
                    cout << "\033[97;104m" << "O " << "\033[0m";
                    break;
                case TRAFIONY:
                    cout << "x " << "\033[0m";
                    ;
                    break;
                case ZATOPIONY:
                    cout << "\033[31;48;5;58m" << "X " << "\033[0m";
                    ;
                    break;
                case STATEK:
                    if (incognitoMode)
                    {
                        cout << "\033[97;104m" << "O " << "\033[0m";
                    }
                    else
                    {
                        cout << "\033[43m" << "# " << "\033[0m";
                        ;
                    }
                    break;
                case MINA:
                    if (!incognitoMode)
                    {
                        cout << "\033[97;104m" << "O " << "\033[0m";
                    }
                    else
                    {
                        cout << "g " << "\033[0m";
                        ;
                    }
                    break;
                case PUDLO:
                    cout << "* " << "\033[0m";
                    ;
                    break;
                default:
                    cout << "? " << "\033[0m";
                    ;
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

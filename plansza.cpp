#include "plansza.h"
#include "jednostki.h"
#include <iostream>

using namespace std;

Plansza::Plansza() : Plansza(10,10,4,5)
{
}

Plansza::Plansza(int xdim, int ydim, int Min, int Statki) : wymiary_{xdim, ydim}, jednostki_(nullptr), liczbaJednostek_(0)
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
    liczbaJednostek_ = Min + Statki;
    liczbaZapisanychJednostek_ = 0;
    jednostki_ = new Jednostka*[liczbaJednostek_];
    for(int i = 0; i < liczbaJednostek_; i++){
        jednostki_[i] = nullptr;
    }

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
        delete[] jednostki_[i];
    }
    delete[] jednostki_;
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

    jednostki_[liczbaZapisanychJednostek_] = j;
    liczbaZapisanychJednostek_++;

    int x = j->getPozycjaX(0);
    int y = j->getPozycjaY(0);

    if(komorki_[y][x].stan_ == MINA){//jak polozymy statek na minie to odrazu ustawiamy status na trafiony
        komorki_[y][x].stan_ = TRAFIONY;
    }else{
        komorki_[y][x].stan_ = static_cast<StanKomorki>(j->getTyp());
    }
    komorki_[y][x].obiekt_ = j;
    if(komorki_[y][x].stan_ == STATEK){
        for(int i=1; i < j->getRozmiar(); i++){
            if(j->getOrienacja() == PION){
                if(komorki_[y+i][x].stan_ == MINA){//ten sam if co wyzej
                    komorki_[y+i][x].stan_ = TRAFIONY;
                }else{
                    komorki_[y+i][x].stan_ = static_cast<StanKomorki>(j->getTyp());
                }
                komorki_[y+i][x].obiekt_ = j;
            }
            if(j->getOrienacja() == POZIOM){
                if(komorki_[y][x+i].stan_ == MINA){//ten sam if co wyzej
                    komorki_[y][x+i].stan_ = TRAFIONY;
                }else{
                    komorki_[y][x+i].stan_ = static_cast<StanKomorki>(j->getTyp());
                }
                komorki_[y][x+i].obiekt_ = j;
            }
        }
    }
}

StanKomorki Plansza::getKomorka(int x, int y){
    return komorki_[y-1][x-1].stan_;
}

void Plansza::strzal(int x, int y){
    int idStanuJednostki, koordGlowy, rozmiar;
    bool jestZatopiony = true;
    if(komorki_[y-1][x-1].stan_ == STATEK){
        komorki_[y-1][x-1].stan_ = TRAFIONY;
        if(komorki_[y-1][x-1].obiekt_->getOrienacja() == PION){
            koordGlowy = komorki_[y-1][x-1].obiekt_->getPozycjaY(0);
            idStanuJednostki = (y-1) - koordGlowy ;
            
        }else{
            koordGlowy = komorki_[y-1][x-1].obiekt_->getPozycjaX(0);
            idStanuJednostki = (x-1) - koordGlowy ;
        }

        komorki_[y-1][x-1].obiekt_->setStan(idStanuJednostki, Jednostka::Stan::USZKODZONY); //trafioną grodź zmieniamy na uszkodzoną

        rozmiar = komorki_[y-1][x-1].obiekt_->getRozmiar(); //pętlą sprawdzamy czy cały statek jest uszkodzony jesli tak to całego robimy ZATOPIONY
        for(int i = 0; i< rozmiar; i++ ){
            if(komorki_[y-1][x-1].obiekt_->getStan(i) == Jednostka::Stan::CALY){//
                jestZatopiony = false;
            }
        }
        if(jestZatopiony){
            for(int i = 0; i<rozmiar; i++){
                komorki_[y-1][x-1].obiekt_->setStan(i, Jednostka::Stan::ZATOPIONY);
            }
        }
    }
    else{
        if(komorki_[y-1][x-1].stan_ == BAZOWA){
            komorki_[y-1][x-1].stan_ = PUDLO;
        }
    }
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
                switch(komorki_[wiersz][kol].stan_){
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




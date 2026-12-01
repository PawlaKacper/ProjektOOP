#include "plansza.h"
#include "jednostki.h"
#include <iostream>
#include <string.h>
#include <conio.h>

using namespace std;

Plansza::Plansza() : Plansza(10,10,4,5)
{
}

Plansza::Plansza(int xdim, int ydim, int Min, int Statki):wymiary_{xdim, ydim}, jednostki_(nullptr), liczbaJednostek_(0), lCiasnychKomorek(0)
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
    ciasneKomorki_ = nullptr;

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

    delete[] ciasneKomorki_;
}

bool Plansza::czyPrzegrana(){
    for(int i =0; i<liczbaJednostek_; i++){
        if(jednostki_[i]->getTyp() == Jednostka::Typ::STATEK && jednostki_[i]->getStan(0) != Jednostka::Stan::ZATOPIONY){
            return false;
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

int Plansza::ileZapisanychJednostek() const{
    return liczbaZapisanychJednostek_;
}

Jednostka* Plansza::getJednostki(int i) const {
    if(i < 0 || i >= liczbaZapisanychJednostek_)
        return nullptr;

    return jednostki_[i];
}

void Plansza::dodajJednostke(Jednostka* jednostka){//////DO WWYDUCENIA CALA METODA MUSZE DAC ZEBY SIE LADNIE DZIELIC ODRAZU CYZ TO STATEK CZY MINA!!!!!!

    jednostki_[liczbaZapisanychJednostek_] = jednostka;
    liczbaZapisanychJednostek_++;

    int x = jednostka->getPozycjaX(0);
    int y = jednostka->getPozycjaY(0);

//////DO WWYDUCENIA CALA METODA MUSZE DAC ZEBY SIE LADNIE DZIELIC ODRAZU CYZ TO STATEK CZY MINA!!!!!!
    if(komorki_[y][x].stan_ == MINA){//jak polozymy statek na minie to odrazu ustawiamy status na trafiony
        if(jednostka->getTyp() != Jednostka::Typ::MINA){
            OPKomorka* temp = new OPKomorka[++lCiasnychKomorek];
            for(int i = 0; i < lCiasnychKomorek-1; i++){
                temp[i] = ciasneKomorki_[i];
            }
            delete[] ciasneKomorki_;
            ciasneKomorki_ = temp;
            ciasneKomorki_[lCiasnychKomorek-1].jednostka = jednostka;
            ciasneKomorki_[lCiasnychKomorek-1].koordy[0] = x;
            ciasneKomorki_[lCiasnychKomorek-1].koordy[0] = y;
        }  
    }else{
        komorki_[y][x].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
    }


    komorki_[y][x].obiekt_ = jednostka;


    if(komorki_[y][x].stan_ == STATEK){
        for(int i=1; i < jednostka->getRozmiar(); i++){
            if(j->getOrienacja() == PION){
                if(komorki_[y+i][x].stan_ == MINA){//ten sam if co wyzej
                    komorki_[y+i][x].stan_ = TRAFIONY;
                }else{
                    komorki_[y+i][x].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
                }
                komorki_[y+i][x].obiekt_ = jednostka;
            }
            if(jednostka->getOrienacja() == POZIOM){
                if(komorki_[y][x+i].stan_ == MINA){//ten sam if co wyzej
                    komorki_[y][x+i].stan_ = TRAFIONY;
                }else{
                    komorki_[y][x+i].stan_ = static_cast<StanKomorki>(jednostka->getTyp());
                }
                komorki_[y][x+i].obiekt_ = jednostka;
            }
        }
    }
}

StanKomorki Plansza::getKomorka(int x, int y){
    return komorki_[y-1][x-1].stan_;
}

bool Plansza::strzal(int x, int y){
    
    if(x < 1 || x > wymiary_[0] || y < 1 || y > wymiary_[1]){//wykrycie strzalu poza plansze
        return false;
    }

    int koordGlowy, rozmiar;
    bool jestZatopiony = true;

    Komorka& komorka = komorki_[y-1][x-1];

    if(komorka.stan_ == STATEK){

        komorka.stan_ = TRAFIONY;

        Jednostka* statek = komorka.obiekt_;
        int idStanuJednostki;

        if(statek->getOrienacja() == PION){
            koordGlowy = statek->getPozycjaY(0);
            idStanuJednostki = (y-1) - koordGlowy;
            
        }else{
            koordGlowy = statek->getPozycjaX(0);
            idStanuJednostki = (x-1) - koordGlowy ;
        }

        statek->setStan(idStanuJednostki, Jednostka::Stan::USZKODZONY); //trafioną grodź zmieniamy na uszkodzoną

        rozmiar = statek->getRozmiar(); //pętlą sprawdzamy czy cały statek jest uszkodzony jesli tak to całego robimy ZATOPIONY
        for(int i = 0; i< rozmiar; i++ ){
            if(statek->getStan(i) == Jednostka::Stan::CALY){//
                jestZatopiony = false;
                break;
            }
        }
        if(jestZatopiony){
            for(int i = 0; i<rozmiar; i++){
                komorki_[statek->getPozycjaY(i)][statek->getPozycjaX(i)].stan_ = ZATOPIONY;
                statek->setStan(i, Jednostka::Stan::ZATOPIONY);
            }
        }
    }
    else if(komorka.stan_ == MINA){
        komorka.stan_ = PUDLO;
        komorka.obiekt_->setStan(0,Jednostka::Stan::ZATOPIONY);
        for(int i = -1; i <= 1; i++){
            for(int j = -1; j<= 1 ; j++){
                if(i!=0 || j !=0){
                    strzal(x+i, y+j);
                }
            }
        }
        
    }
    else{
        if(komorka.stan_ == BAZOWA){
            komorka.stan_ = PUDLO;
        }
    }
    return czyPrzegrana();
}

void Plansza::wyswietl()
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
                    cout << "\033[97;104m" << " "<< "\033[0m";
                switch(komorki_[wiersz][kol].stan_){
                    case BAZOWA:
                        cout << "\033[97;104m" << "O " << "\033[0m";
                        break;
                    case TRAFIONY:
                        cout << "x "<< "\033[0m";;
                        break;
                    case ZATOPIONY:
                        cout << "\033[31;48;5;58m"  << "X "<< "\033[0m";;
                        break;
                    case STATEK:
                        cout << "\033[43m" << "# "<< "\033[0m";;
                        break;
                    case MINA:
                        cout << "g "<< "\033[0m";;
                        break;
                    case PUDLO:
                        cout << "* "<< "\033[0m";;
                        break;
                    default:
                        cout << "? "<< "\033[0m";;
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




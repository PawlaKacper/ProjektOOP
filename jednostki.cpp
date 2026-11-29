#include "jednostki.h"
#include <iostream>

using namespace std;

Jednostka::Jednostka(int x, int y, int rozmiar){
    rozmiar_ = rozmiar;
    pozycje_ = new Pozycja[rozmiar];
    stan_ = new Stan[rozmiar];
    for(int i=0; i<rozmiar; i++){
        stan_[i] = CALY;
        pozycje_[i] = {x,y};
    }
    
}

int Jednostka::getPozycjaX(int n){
    return pozycje_[n].x;
}

int Jednostka::getPozycjaY(int n){
    return pozycje_[n].y;
}

Jednostka::Stan Jednostka::getStan(int n) const{
    return stan_[n];
}

void Jednostka::setStan(int n, Jednostka::Stan stan){
    stan_[n] = stan;
}

Jednostka::~Jednostka(){
    delete[] pozycje_;
}

int Jednostka::getRozmiar(){
    return rozmiar_;
}

Mina::Mina(int x, int y) : Jednostka(x, y, 1){
}

Mina::Typ Mina::getTyp() const{
    return MINA;
}

Orientacja Mina::getOrienacja() const{
    return PUNKT;
}

Statek::Statek(int x, int y, int rozmiar, Orientacja orientacja) : Jednostka(x, y, rozmiar){
    orientacja_ = orientacja;
    for(int i =0; i<rozmiar; i++){

    }
}

Statek::Typ Statek::getTyp() const{
    return STATEK;
}

Orientacja Statek::getOrienacja() const{
    return orientacja_;
}

void Statek::zmienOrientacje(){
    orientacja_ = (orientacja_ == PION) ? POZIOM : PION;        
}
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

int Jednostka::getPozycjaX(int n){//Przedział 0...xSize-1
    return pozycje_[n].x;
}

int Jednostka::getPozycjaY(int n){//Przedział 0...ySize-1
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
    delete[] stan_;
}

int Jednostka::getRozmiar(){
    return rozmiar_;
}

void Jednostka::setPozycja(int x, int y, int n){
    pozycje_[n] = {x,y};
}

Mina::Mina(int x, int y) : Jednostka(x, y, 1){
}

Mina::Typ Mina::getTyp() const{
    return MINA;
}

Orientacja Mina::getOrientacja() const{
    return PUNKT;
}

Statek::Statek(int x, int y, int rozmiar, Orientacja orientacja) : Jednostka(x, y, rozmiar){
    orientacja_ = orientacja;
    for(int i = 0; i<rozmiar; i++){
        if(orientacja == POZIOM){
            setPozycja(x+i,y,i);
            continue;
        }
        setPozycja(x,y+i,i);
    }
}

Statek::Typ Statek::getTyp() const{
    return STATEK;
}

Orientacja Statek::getOrientacja() const{
    return orientacja_;
}

void Statek::zmienOrientacje(){
    orientacja_ = (orientacja_ == PION) ? POZIOM : PION;        
}
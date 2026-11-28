#include "jednostki.h"
#include <iostream>

using namespace std;

Jednostka::Jednostka(int x, int y, int rozmiar){
    rozmiar_ = rozmiar;
    pozycje = new Pozycja[rozmiar];
    for(int i = 0; i<rozmiar; i++){
        pozycje[i] = {x,y};
    }
    stan = CALY;
}

int Jednostka::getPozycjaX(int n){
    return pozycje[n].x;
}

int Jednostka::getPozycjaY(int n){
    return pozycje[n].y;
}

Jednostka::~Jednostka(){
    delete[] pozycje;
}

int Jednostka::getRozmiar(){
    return rozmiar_;
}

Mina::Mina(int x, int y) : Jednostka(x, y, 1){}

Mina::Typ Mina::getTyp() const{
    return MINA;
}


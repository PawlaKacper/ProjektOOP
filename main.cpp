#include <iostream>
#include "plansza.h"
#include "jednostki.h"
#include <cstdlib>
#include <math.h>

using namespace std;

int maksStatek(int Pole);

int main()
{
    //system("mode con: cols=200 lines=50");
    int xSize, ySize, x, y;
    do{
        cout << "Podaj szerokosc i wysokosc planszy (5-25):";
        cin >> xSize;
        cin >> ySize;
    }while(!(xSize>=5 && xSize<=25 && ySize >=5 && ySize<=25));
    

    int liczbaMin = floor((xSize*ySize)/24);
    cout << "Liczba Min: " << liczbaMin << endl;
    int najwiekszyStatek = maksStatek(xSize*ySize);
    cout << "Maks Statek: " << najwiekszyStatek << "-kratkowy"<< endl;


    Plansza player(xSize, ySize, liczbaMin, najwiekszyStatek);
    Plansza bot(xSize, ySize, liczbaMin, najwiekszyStatek);

    
    for(int i=0; i < liczbaMin; i++){
        do{
        system("cls");
        player.wyswietl();
        cout << "\nPodaj koordy " << i+1 << " miny:";
        cin >> x;
        cin >> y;
        }while(x< 1 || x > xSize || y< 1 || y > ySize);
        player.dodajJednostke(new Mina(x-1,y-1));
    }

    system("cls");

    
    player.wyswietl();

    return 0;
}

int maksStatek(int Pole){
    int zgadywanaWielkosc = 1;
    int sumaZajetychKomorek;
    while(true){
        sumaZajetychKomorek = zgadywanaWielkosc*(zgadywanaWielkosc+1)*(zgadywanaWielkosc+2)/6;
        if(sumaZajetychKomorek > Pole*0.4){
            if(sumaZajetychKomorek > Pole*0.45){
                return zgadywanaWielkosc-1;
            }
            return zgadywanaWielkosc;
        }
        zgadywanaWielkosc++;
    }

}
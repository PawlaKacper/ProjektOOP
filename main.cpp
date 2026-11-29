#include <iostream>
#include "plansza.h"
#include "jednostki.h"
#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <math.h>

using namespace std;

int maksStatek(int Pole);
bool czyCosWOkolicy(int x, int y, int statek, int xPlansza, int yPlansza, Orientacja orientacja, Plansza* p);

int main()
{
    //inicjalizacja planszy i 'randomizera'
    srand(time(0));
    int xSize, ySize;
    do{
        std::cout << "Podaj szerokosc i wysokosc planszy (5-25):";
        cin >> xSize;
        cin >> ySize;
    }while(!(xSize>=5 && xSize<=25 && ySize >=5 && ySize<=25));
    
    //wyliczanie liczby min i statków
    int liczbaMin = ceil((xSize*ySize)/24);
    std::cout << "Liczba Min: " << liczbaMin << endl;
    int najwiekszyStatek = maksStatek(xSize*ySize);
    std::cout << "Maks Statek: " << najwiekszyStatek << "-kratkowy"<< endl;
    int liczbaStatkow = ceil(najwiekszyStatek * (najwiekszyStatek+1) /2);

    //tworzenie plansz
    Plansza player(xSize, ySize, liczbaMin, liczbaStatkow);
    Plansza bot(xSize, ySize, liczbaMin, liczbaStatkow);


    int x,y; //zmienne jakimi posluguje sie do umieszczania statkow,min, strzelania;
    
    
    //wczytywanie od użytkownika polożenia min
    system("cls");
    for(int i=1; i <= liczbaMin; i++){
        do{
        player.wyswietl();
        std::cout << "\nPodaj koordy " << i << " miny:";
        cin >> x;
        cin >> y;
        }while(x< 1 || x > xSize || y< 1 || y > ySize);

        system("cls");
        bot.dodajJednostke(new Mina(x-1,y-1));
    }


    //wczytywanie od użytkownika położenia statków
    Orientacja orientacja = POZIOM;
    int lStatkow=0, lStatkowProg=1;
    int aktualnaWielkoscStatku = najwiekszyStatek-lStatkowProg+1;
    system("cls");
    for(int i=1; i <= liczbaStatkow; i++){//petla az nie wpisze wszystkich statków
        while(true){//petla az nie poda dobrych koordów 
        
            
            player.wyswietl();

            //wyswietlam jaki statek bedzie teraz postawiony na planszy
            std::cout << "\nAktualny statek:\n";
            aktualnaWielkoscStatku = najwiekszyStatek-lStatkowProg+1;
            for(int i=0; i < aktualnaWielkoscStatku ; i++){
                if(orientacja == POZIOM){
                    if(i==0)
                        std::cout <<"    ";
                    std::cout <<"#";
                }else{
                    std::cout<<"    #\n";
                }
            }

            //wczytuje koordy lub obracanie
            std::cout << "\n\nPodaj koordy(SPACJA) " << i << " statku lub obroc(R):";
            int klawisz = _getch();
            if(klawisz == 'r'){
                orientacja = (orientacja == POZIOM) ? PION : POZIOM;
            }
            else if(klawisz == ' '){
                cout << "\nPodaj koordy:";
                cin >> x;
                cin >> y;
                if(x>=1 && x <= xSize && y>=1 && y <= ySize ){
                    if(!czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &player)){
                        break;
                    }
                }
            }

            system("cls");
        }
        
        system("cls");
        player.dodajJednostke(new Statek(x-1,y-1,aktualnaWielkoscStatku ,orientacja));
            lStatkow++;
            if(lStatkow == lStatkowProg){
                lStatkow = 0;
                lStatkowProg++;    
            }
    }
    
    //bot kladzie graczowi miny;
    for(int i=1; i <= liczbaMin; i++){
        
        x = rand() % xSize + 1;
        y = rand() % ySize + 1;

        player.dodajJednostke(new Mina(x-1,y-1));
    }
    
    //bot kladzie statki
    lStatkow=0, lStatkowProg=1;
    aktualnaWielkoscStatku = najwiekszyStatek-lStatkowProg+1;
    cout << "Kladziemy Statki!\n";
    Sleep(1000);
    
    for(int i=1; i <= liczbaStatkow; i++){
        int lProb = 0;
        while(true){
            
            lProb++;
            aktualnaWielkoscStatku = najwiekszyStatek-lStatkowProg+1;
            
            //wczytuje koordy lub obracanie
            if(lProb < xSize*ySize*2){
            orientacja = (rand()%2) ? PION : POZIOM;
            x = rand() % xSize + 1;
            y = rand() % ySize + 1;
            }
            else{//jesli przekroczy liczbe prob to jazda wszystkie kratki pokolei i potem obracamy i znow jazda wszystkie kratki
                for(int j=1; j<=xSize; j++){
                    for(int g=1; g<=ySize; g++){
                        x = j;
                        y = g;
                        if(!czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                            j = xSize + 1;
                            g = ySize + 1;
                        }
                    }
                }
                if(czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                    orientacja = (orientacja == PION) ? POZIOM : PION;
                    for(int j=1; j<=xSize; j++){
                        for(int g=1; g<=ySize; g++){
                            x = j;
                            y = g;
                            if(!czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                                j = xSize + 1;
                                g = ySize + 1;
                            }
                        }
                    }
                }
            }
            if(!czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                break;
            }
        }
        
        bot.dodajJednostke(new Statek(x-1,y-1,aktualnaWielkoscStatku ,orientacja));
            lStatkow++;
            if(lStatkow == lStatkowProg){
                lStatkow = 0;
                lStatkowProg++;    
            }
    }
    cout << "Polozylismy Statki!\n";
    Sleep(1000);

    system("cls");
    cout << "Player: \n\n";   
    player.wyswietl();
    cout << "Bot: \n\n";
    bot.wyswietl();

    cout << "\nPodaj koordy do strzału:";
    cin >> x;
    cin >> y;
    bot.strzal(x,y);
    system("cls");
    bot.wyswietl();
    cout << "\nPodaj koordy do strzału:";
    cin >> x;
    cin >> y;
    bot.strzal(x,y);
    system("cls");
    bot.wyswietl();
    cout << "\nPodaj koordy do strzału:";
    cin >> x;
    cin >> y;
    bot.strzal(x,y);
    system("cls");
    bot.wyswietl();

    std::cout << "iughneiurgejrgejiogr";
    return 0;
}

int maksStatek(int Pole){
    int zgadywanaWielkosc = 1;
    int sumaZajetychKomorek;
    while(true){
        sumaZajetychKomorek = zgadywanaWielkosc*(zgadywanaWielkosc+1)*(zgadywanaWielkosc+2)/6;
        if(sumaZajetychKomorek > Pole*0.3){
            if(sumaZajetychKomorek > Pole*0.35){
                return zgadywanaWielkosc-1;
            }
            return zgadywanaWielkosc;
        }
        zgadywanaWielkosc++;
    }

}

bool czyCosWOkolicy(int x, int y,int statek, int xPlansza, int yPlansza, Orientacja orientacja, Plansza* p){
    
    int koniecX = x + (orientacja == POZIOM ? statek - 1 : 0);
    int koniecY = y + (orientacja == PION ? statek - 1 : 0);

    if(koniecX > xPlansza || koniecY > yPlansza){
        return true;
    }
    int xMin = max(1, x-1);
    int yMin = max(1, y-1);

    int xMax = (orientacja == POZIOM) ? x+statek : x + 1;
    int yMax = (orientacja == PION) ? y+statek : y+1;

    xMax = min(xMax, xPlansza);
    yMax = min(yMax, yPlansza);

    for(int j=xMin; j <= xMax; j++){
        for(int g=yMin; g <= yMax; g++){
            if(p->getKomorka(j,g) == STATEK){
                return true;
                
            }
        }
    }
    return false;
}


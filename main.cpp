#include <iostream>
#include "plansza.h"
#include "jednostki.h"
#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <ctime>
#include <math.h>

using namespace std;

// int maksStatek(int Pole);
int maksStatek(int x, int y);
int miejsceNaStatki(int x, int nty = 1);
// bool czyCosWOkolicy(int x, int y, int statek, int xPlansza, int yPlansza, Orientacja orientacja, Plansza* p);

int main()
{
    // Zmieniamy na wieksza czcionkę
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 24;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);

    // inicjalizacja planszy i 'randomizera'
    srand(time(0));
    cout << miejsceNaStatki(5);
    int xSize, ySize;
    do
    {
        std::cout << "Podaj szerokosc i wysokosc planszy (5-25):";
        cin >> xSize;
        cin >> ySize;
    } while (!(xSize >= 5 && xSize <= 25 && ySize >= 5 && ySize <= 25));

    // obliczenie liczby min i statków
    int liczbaMin = ceil((xSize * ySize / 24));
    std::cout << "Liczba Min: " << liczbaMin << endl;
    // int najwiekszyStatek = maksStatek(xSize*ySize);
    int najwiekszyStatek = maksStatek(xSize, ySize);
    std::cout << "Maks Statek: " << najwiekszyStatek << "-kratkowy" << endl;
    int liczbaStatkow = ceil(najwiekszyStatek * (najwiekszyStatek + 1) / 2);

    // tworzenie plansz
    Plansza player(xSize, ySize, liczbaMin, liczbaStatkow);
    Plansza bot(xSize, ySize, liczbaMin, liczbaStatkow);

    cout << "MIN:" << liczbaMin << "   Statkow:" << liczbaStatkow << endl;
    //_getch();
    int x, y; // zmienne do pobierania koordynatów od usera i bota;

    // wczytywanie od użytkownika polożenia min
    system("cls");
    for (int i = 1; i <= liczbaMin; i++)
    {
        do
        {
            cout << "Plansza dla przeciwnika:\n";
            bool incognitoMode = true;
            bot.wyswietl(incognitoMode);
            std::cout << "\nPodaj koordy " << i << " z " << liczbaMin << " min:";
            cin >> y;
            cin >> x;
            if (!bot.dodajJednostke(new Mina(x - 1, y - 1)))
            { // jak nie uda sie postawic jednostki no to petla az wkoncu stworzymy
                x = -1;
            }
            // for(int j=0; j < i; j++){
            //     if(bot.ileZapisanychJednostek() > j){ //sprawdzamy kazda mine czy ona nie lezy w tym miejscu w ktorym akurat my chcemy postawic mine
            //         Jednostka* potencjalnaMina = bot.getJednostki(j);
            //         int xJednostki = potencjalnaMina->getPozycjaX(0) + 1;
            //         int yJednostki = potencjalnaMina->getPozycjaY(0) + 1;
            //         if(potencjalnaMina->getTyp() == Jednostka::Typ::MINA && xJednostki == x && yJednostki == y){
            //              x = -1;
            //         }
            //     }
            // }
            system("cls");
        } while (x < 1 || x > xSize || y < 1 || y > ySize);
    }

    // bot kladzie miny
    for (int i = 1; i <= liczbaMin; i++)
    {
        while (true)
        {
            x = rand() % xSize + 1;
            y = rand() % ySize + 1;
            if (player.dodajJednostke(new Mina(x - 1, y - 1)))
            {
                break;
            }
            // for(int j=0; j < i; j++){
            //     if(bot.ileZapisanychJednostek() > j){
            //         Jednostka* potencjalnaMina = bot.getJednostki(j);
            //         int xJednostki = potencjalnaMina->getPozycjaX(0) + 1;
            //         int yJednostki = potencjalnaMina->getPozycjaY(0) + 1;
            //         if(potencjalnaMina->getTyp() == Jednostka::Typ::MINA && xJednostki == x && yJednostki == y){
            //             x = -1;
            //         }
            //     }
            // }
        }
    }

    // wczytywanie od użytkownika położenia statków
    Orientacja orientacja = POZIOM;
    int lStatkowDanegoRozmiaru = 0, lStatkowProg = 1;
    int aktualnaWielkoscStatku = najwiekszyStatek - lStatkowProg + 1;
    system("cls");
    for (int i = 1; i <= liczbaStatkow; i++)
    { // petla az nie wpisze wszystkich statków
        while (true)
        { // petla az nie poda dobrych koordów

            system("cls");
            cout << "Twoja plansza:\n";
            bool incognitoMode = false;
            player.wyswietl(incognitoMode);

            // wyswietlam jaki statek bedzie teraz postawiony na planszy
            std::cout << "\nAktualny statek:\n";
            aktualnaWielkoscStatku = najwiekszyStatek - lStatkowProg + 1;
            for (int i = 0; i < aktualnaWielkoscStatku; i++)
            {
                if (orientacja == POZIOM)
                {
                    if (i == 0)
                        std::cout << "    ";
                    if (i == 0)
                    {
                        std::cout << "\033[96m" << "#" << "\033[0m";
                    }
                    else
                    {
                        std::cout << "\033[31m" << "#" << "\033[0m";
                    }
                    if (i == aktualnaWielkoscStatku - 1)
                        cout << endl;
                }
                else
                {
                    if (i == 0)
                    {
                        std::cout << "    " << "\033[96m" << "#" << "\033[0m";
                    }
                    else
                    {
                        std::cout << "\033[31m" << "    #" << "\033[0m";
                    }
                    if (i != aktualnaWielkoscStatku - 1)
                    {
                        std::cout << "\n";
                    }
                }
            }

            // wczytuje koordy lub obracanie
            std::cout << "\n\nPodaj koordy(SPACJA) " << i << " z " << liczbaStatkow << " statkow lub obroc(R):";
            int klawisz = _getch();

            if (klawisz == 'r')
            {
                orientacja = (orientacja == POZIOM) ? PION : POZIOM;
            }
            else if (klawisz == ' ')
            {

                cout << "\nPodaj koordy:";
                cin >> y;
                cin >> x;

                if (player.dodajJednostke(new Statek(x - 1, y - 1, aktualnaWielkoscStatku, orientacja)))
                {
                    break;
                }
            }
        }

        system("cls");

        lStatkowDanegoRozmiaru++;
        if (lStatkowDanegoRozmiaru == lStatkowProg)
        {
            lStatkowDanegoRozmiaru = 0;
            lStatkowProg++;
        }
    }

    // bot kladzie statki
    lStatkowDanegoRozmiaru = 0, lStatkowProg = 1;
    aktualnaWielkoscStatku = najwiekszyStatek - lStatkowProg + 1;
    cout << "Kladziemy Statki!\n";
    Sleep(400);
    for (int i = 1; i <= liczbaStatkow; i++)
    {
        int lProb = 0; // Zabezpieczenie przed infinite zapetleniem
        bool postawiony = false;
        while (!postawiony)
        {

            lProb++;
            aktualnaWielkoscStatku = najwiekszyStatek - lStatkowProg + 1;

            // wczytuje koordy i obracanie
            if (lProb < xSize * ySize * 2)
            {
                orientacja = (rand() % 2) ? PION : POZIOM;
                x = rand() % xSize + 1;
                y = rand() % ySize + 1;
            }
            else
            { // jesli przekroczy liczbe prob to jazda wszystkie kratki pokolei i potem obracamy i znow jazda wszystkie kratki az wkoncu gdzies wsadzi ten statek
                for (int j = 1; j <= xSize && !postawiony; j++)
                {
                    for (int g = 1; g <= ySize && !postawiony; g++)
                    {
                        x = j;
                        y = g;

                        if (bot.dodajJednostke(new Statek(x - 1, y - 1, aktualnaWielkoscStatku, POZIOM)))
                        {
                            postawiony = true;
                        }
                        if (!postawiony)
                        {
                            if (bot.dodajJednostke(new Statek(x - 1, y - 1, aktualnaWielkoscStatku, PION)))
                            {
                                postawiony = true;
                            }
                        }
                    }
                }
                // if(czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                //     orientacja = (orientacja == PION) ? POZIOM : PION;
                //     for(int j=1; j<=xSize; j++){
                //         for(int g=1; g<=ySize; g++){
                //             x = j;
                //             y = g;
                //             if(!czyCosWOkolicy(x, y, aktualnaWielkoscStatku, xSize, ySize, orientacja, &bot)){
                //                 j = xSize + 1;
                //                 g = ySize + 1;
                //             }
                //         }
                //     }
                // }
            }
            if (!postawiony)
            {
                if (bot.dodajJednostke(new Statek(x - 1, y - 1, aktualnaWielkoscStatku, PION)))
                {
                    postawiony = true;
                }
            }
        }

        lStatkowDanegoRozmiaru++;
        if (lStatkowDanegoRozmiaru == lStatkowProg)
        {
            lStatkowDanegoRozmiaru = 0;
            lStatkowProg++;
        }
    }

    cout << "Polozylismy Statki!\n";
    Sleep(300);

    // wyswietlam efekt po wprowadzeniu pozycji
    system("cls");
    cout << "Player: \n\n";
    bool incognitoMode = false;
    player.wyswietl(incognitoMode);
    cout << "Bot: \n\n";
    incognitoMode = true;
    bot.wyswietl(incognitoMode);

    cout << "\nPlansze ulozone! (nacisnij dowolny przycisk)\n";
    _getch();

    bool loopActive = true;
    while (loopActive)
    {

        // bot strzela
        bool botStrzelil = false;
        int lProb = 0;
        while (!botStrzelil)
        {
            lProb++;

            if (lProb < xSize * ySize * 2)
            {
                x = rand() % xSize + 1;
                y = rand() % ySize + 1;
            }
            else
            { // jesli przekroczy liczbe prob to jazda wszystkie kratki pokolei i potem obracamy i znow jazda wszystkie kratki az wkoncu gdzies wsadzi ten statek
                for (int j = 1; j <= xSize && !botStrzelil; j++)
                {
                    for (int g = 1; g <= ySize && !botStrzelil; g++)
                    {
                        x = j;
                        y = g;
                        if (player.strzal(x, y))
                        {
                            botStrzelil = true;
                        }
                    }
                }
            }
            if (!botStrzelil)
            {
                if (player.strzal(x, y))
                {
                    botStrzelil = true;
                }
            }
        }
        if (player.czyPrzegrana())
        {
            system("cls");
            cout << "Player: \n\n";
            bool incognitoMode = true;
            player.wyswietl(incognitoMode);
            cout << "Bot: \n\n";
            incognitoMode = false;
            bot.wyswietl(incognitoMode);
            cout << "\n\nKONIEC GRY!\nBot wygral.";
            break;
        }

        system("cls");
        cout << "Player: \n\n";
        bool incognitoMode = false;
        player.wyswietl(incognitoMode);
        cout << "Bot: \n\n";
        incognitoMode = true;
        bot.wyswietl(incognitoMode);

        cout << "\nPodaj koordy do strzału:";
        cin >> y;
        cin >> x;

        bot.strzal(x, y);

        if (bot.czyPrzegrana())
        {
            system("cls");
            cout << "Player: \n\n";
            bool incognitoMode = false;
            player.wyswietl(incognitoMode);
            cout << "Bot: \n\n";
            incognitoMode = true;
            bot.wyswietl(incognitoMode);
            cout << "\n\nKONIEC GRY!\nPlayer wygral.";
            break;
        }
    }

    // cout << "iughneiurgejrgejiogr";
    _getch();
    return 0;
}

int maksStatek(int x, int y)
{
    int maks = (x + y) / 2;
    while (maks >= 2)
    {
        int miejsceNa1Masztowce = x * y - miejsceNaStatki(maks);
        if (miejsceNa1Masztowce > (maks - 1) * 3)
        {
            return maks;
        }
        maks--;
    }
    return 2;
}
// int maksStatek(int Pole){
//     int zgadywanaWielkosc = 1;
//     while(true){
//         int sumaZajetychKomorek = zgadywanaWielkosc*(zgadywanaWielkosc+1)*(zgadywanaWielkosc+2)/6;
//         if(sumaZajetychKomorek > Pole*0.3){
//             if(sumaZajetychKomorek > Pole*0.35){
//                 int komorkiNa1Masztowce = Pole - miejsceNaStatki(zgadywanaWielkosc-1);
//                 //if(ceil(komorkiNa1Masztowce / 3) < (zgadywanaWielkosc-1)){ //Sprawdzam czy da rade nie zmiescic statkow na planszy
//                  //   return zgadywanaWielkosc-2;
//                 //}
//                 return zgadywanaWielkosc-1;
//             }
//             return zgadywanaWielkosc;
//         }
//         zgadywanaWielkosc++;
//     }
// }

int miejsceNaStatki(int x, int nty)
{
    if (x == 2)
    {
        return (2 + 2) * 3 * nty;
    }
    return (x + 2) * 3 * nty + miejsceNaStatki(x - 1, nty + 1);
}

// bool czyCosWOkolicy(int x, int y,int statek, int xPlansza, int yPlansza, Orientacja orientacja, Plansza* p){

//     int koniecX = x + (orientacja == POZIOM ? statek - 1 : 0);
//     int koniecY = y + (orientacja == PION ? statek - 1 : 0);

//     if(koniecX > xPlansza || koniecY > yPlansza){
//         return true;
//     }
//     int xMin = max(1, x-1);
//     int yMin = max(1, y-1);

//     int xMax = (orientacja == POZIOM) ? x+statek : x + 1;
//     int yMax = (orientacja == PION) ? y+statek : y+1;

//     xMax = min(xMax, xPlansza);
//     yMax = min(yMax, yPlansza);

//     for(int j=xMin; j <= xMax; j++){
//         for(int g=yMin; g <= yMax; g++){
//             if(p->getKomorka(j,g) == STATEK){
//                 return true;

//             }
//         }
//     }
//     return false;
// }

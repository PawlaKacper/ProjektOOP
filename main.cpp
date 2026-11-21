#include <iostream>
#include "plansza.h"
#include <math.h>

using namespace std;

int main()
{
    int x = 13, y = 19;
    Plansza p(x, y);

    cout << p.szerokosc() << endl;
    cout << p.wysokosc() << endl;
    p.wyswietl();

    return 0;
}
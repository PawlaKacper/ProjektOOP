## Diagram klas (UML)

```mermaid
classDiagram
    class Jednostka {
        <<abstract>>
        -int rozmiar_
        -Stan* stan_
        -Pozycja* pozycje_
        +int getRozmiar()
        +void setStan(int n, Stan stan)
        +Stan getStan(int n) const
        +virtual Typ getTyp() const
        +int getPozycjaX(int n)
        +int getPozycjaY(int n)
        +void setPozycja(int x, int y, int n)
        +virtual Orientacja getOrientacja() const
        +virtual ~Jednostka()
        +Jednostka(int x, int y, int rozmiar)
    }

    class Statek {
        -Orientacja orientacja_
        +Statek(int x, int y, int rozmiar, Orientacja orientacja)
        +Typ getTyp() const
        +Orientacja getOrientacja() const
        +void zmienOrientacje()
    }

    class Mina {
        +Mina(int x, int y)
        +Orientacja getOrientacja() const
        +Typ getTyp() const
    }

    class Plansza {
        -bool incognitoMode
        -const int wymiary_[2]
        -Komorka** komorki_
        -Jednostka** jednostki_
        -OPKomorka* ciasneKomorki_
        -int lCiasnychKomorek
        -int liczbaJednostek_
        -int liczbaZapisanychJednostek_
        +int szerokosc()
        +int wysokosc()
        +bool strzal(int x, int y)
        +void wyswietl(bool incognitoMode)
        +bool dodajJednostke(Jednostka* jednostka)
        +bool czyPrzegrana()
        +bool czyCosWOkolicy(Jednostka* jednostka)
        +int ileZapisanychJednostek() const
        +void dodajCiasnaKomorke(Jednostka* jednostka, int x, int y)
        +Jednostka* getJednostki(int i) const
        +StanKomorki getKomorka(int x, int y)
        +Plansza()
        +Plansza(int xdim, int ydim, int Min, int Statki)
        +~Plansza()
    }

    class Orientacja {
        <<enumeration>>
        PION
        POZIOM
        PUNKT
    }

    class StanKomorki {
        <<enumeration>>
        MINA
        STATEK
        ZATOPIONY
        TRAFIONY
        BAZOWA
        PUDLO
    }

    class Stan {
        <<enumeration>>
        CALY
        USZKODZONY
        ZATOPIONY
    }

    class Typ {
        <<enumeration>>
        MINA
        STATEK
    }

    Jednostka <|-- Statek
    Jednostka <|-- Mina
    Plansza "1" o-- "0..*" Jednostka : przechowuje
    Jednostka ..> Orientacja : używa
    Plansza ..> StanKomorki : używa
    Jednostka ..> Stan : używa
    Jednostka ..> Typ : używa
```

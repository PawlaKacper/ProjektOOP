#ifndef JEDNOSTKI
#define JEDNOSTKI

enum Orientacja{
    PION,
    POZIOM,
    PUNKT
};


class Jednostka
{
    public:
        enum Stan{
            CALY,
            USZKODZONY,
            ZATOPIONY
        };
        enum Typ{
            MINA,
            STATEK
        };

    private:
        //float stanKadluba_;
        struct Pozycja{
            int x;
            int y;
        };
        
        int rozmiar_;
        Stan* stan_;
        Pozycja *pozycje_;

    public:
        //float getKadlub();
        int getRozmiar();
        void setStan(int n, Jednostka::Stan stan);
        Stan getStan(int n) const;
        virtual Typ getTyp() const = 0; 
        int getPozycjaX(int n);
        int getPozycjaY(int n);
        void setPozycja(int x, int y, int n);
        virtual Orientacja getOrientacja() const = 0;
        virtual ~Jednostka();
        Jednostka(int x, int y, int rozmiar);
};

class Mina:public Jednostka{
    public:
        Mina(int x, int y);
        Orientacja getOrientacja() const override;
        Typ getTyp() const override;
};

class Statek:public Jednostka{
    private:
        Orientacja orientacja_;

    public:
        Statek(int x, int y, int rozmiar, Orientacja orientacja);
        Typ getTyp() const override;
        Orientacja getOrientacja() const override;
        void zmienOrientacje();
};

#endif
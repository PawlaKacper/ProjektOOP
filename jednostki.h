#ifndef JEDNOSTKI
#define JEDNOSTKI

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
        Stan stan;
        Pozycja *pozycje;

    public:
        //float getKadlub();
        int getRozmiar();
        Stan getStan() const;
        virtual Typ getTyp() const = 0; 
        int getPozycjaX(int n);
        int getPozycjaY(int n);
        ~Jednostka();
        Jednostka(int x, int y, int rozmiar);
};

class Mina:public Jednostka{
    public:
        Mina(int x, int y);
        Typ getTyp() const override;
};

#endif
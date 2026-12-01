
#include <iostream>
#include <string>
using namespace std;

enum TipRestaurant { CLASIC = 1, PREMIUM = 2 };

class Restaurant {
private:
    const int idRestaurant;
    string denumire;
    TipRestaurant tipRestaurant;
    int nrPreparate;
    float* preturiPreparate;

public:
    static int nrRestaurante;
    Restaurant() : idRestaurant(++nrRestaurante) {
        this->denumire = "Necunoscut";
        this->tipRestaurant = CLASIC;
        this->nrPreparate = 0;
        this->preturiPreparate = nullptr;
    }

    Restaurant(string denumire, TipRestaurant tipRestaurant,
        int nrPreparate, const float* preturiPreparate)
        : idRestaurant(++nrRestaurante) {

        this->denumire = denumire;
        this->tipRestaurant = tipRestaurant;

        if (nrPreparate > 0 && preturiPreparate != nullptr) {
            this->nrPreparate = nrPreparate;
            this->preturiPreparate = new float[nrPreparate];

            for (int i = 0; i < nrPreparate; i++) {
                this->preturiPreparate[i] = preturiPreparate[i];
            }
        }
        else {
            this->nrPreparate = 0;
            this->preturiPreparate = nullptr;
        }
    }
    Restaurant(const Restaurant& copie)
        : idRestaurant(++nrRestaurante) {

        this->denumire = copie.denumire;
        this->tipRestaurant = copie.tipRestaurant;

        if (copie.nrPreparate > 0 && copie.preturiPreparate != nullptr) {
            this->nrPreparate = copie.nrPreparate;
            this->preturiPreparate = new float[this->nrPreparate];

            for (int i = 0; i < this->nrPreparate; i++) {
                this->preturiPreparate[i] = copie.preturiPreparate[i];
            }
        }
        else {
            this->nrPreparate = 0;
            this->preturiPreparate = nullptr;
        }
    }

    ~Restaurant() {
        delete[] this->preturiPreparate;
    }

    int getIdRestaurant() const {
        return this->idRestaurant;
    }

    void setPreturiPreparate(int nrNou, const float* preturiNoi) {
        if (nrNou > 0 && preturiNoi != nullptr) {

            float* copie = new float[nrNou];

            for (int i = 0; i < nrNou; i++) {
                copie[i] = preturiNoi[i];
            }

            delete[] this->preturiPreparate;

            this->preturiPreparate = copie;
            this->nrPreparate = nrNou;
        }
    }

    Restaurant& operator=(const Restaurant& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrPreparate > 0 && copie.preturiPreparate != nullptr) {
                vectorNou = new float[copie.nrPreparate];

                for (int i = 0; i < copie.nrPreparate; i++) {
                    vectorNou[i] = copie.preturiPreparate[i];
                }
            }

            delete[] this->preturiPreparate;

            this->preturiPreparate = vectorNou;
            this->nrPreparate = vectorNou != nullptr ? copie.nrPreparate : 0;
            this->denumire = copie.denumire;
            this->tipRestaurant = copie.tipRestaurant;
        }

        return *this;
    }

    bool operator<(const Restaurant& r) const {
        return this->nrPreparate < r.nrPreparate;
    }

    void afisare() const {
        cout << "ID restaurant: " << this->idRestaurant << endl;
        cout << "Denumire: " << this->denumire << endl;
        cout << "Tip restaurant: "
            << (this->tipRestaurant == PREMIUM ? "PREMIUM" : "CLASIC")
            << endl;
        cout << "Numar preparate: " << this->nrPreparate << endl;

        for (int i = 0; i < this->nrPreparate; i++) {
            cout << "Pret preparat " << i + 1 << ": "
                << this->preturiPreparate[i] << " lei" << endl;
        }

        cout << endl;
    }
};

int Restaurant::nrRestaurante = 0;

int main() {

    Restaurant r1;
    r1.afisare();
    float preturi[] = { 35.5f, 48.0f, 62.9f };
    Restaurant r2("La Bunica", PREMIUM, 3, preturi);
    r2.afisare();
    Restaurant r3(r2);
    r3.afisare();
    cout << "GET ID: " << r2.getIdRestaurant() << endl;

    float preturiNoi[] = { 40.0f, 55.5f };
    r2.setPreturiPreparate(2, preturiNoi);
    cout << "Dupa SET:" << endl;
    r2.afisare();

    if (r2 < r3) {
        cout << "r2 are mai putine preparate decat r3." << endl;
    }
    else {
        cout << "r2 NU are mai putine preparate decat r3." << endl;
    }

    r1 = r2;
    cout << "Dupa operatorul =:" << endl;
    r1.afisare();

    cout << "Numar restaurante construite: "
        << Restaurant::nrRestaurante << endl;
    return 0;
}

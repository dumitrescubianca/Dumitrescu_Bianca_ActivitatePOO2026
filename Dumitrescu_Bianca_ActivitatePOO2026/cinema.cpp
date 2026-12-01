
#include <iostream>
#include <string>
using namespace std;

enum Categorie { NORMAL = 1, VIP = 2 };

class Cinema {
private:
    const int codCinema;
    string denumire;
    Categorie categorie;
    int nrSali;
    float* incasari;

public:
    static int nrCinematografe;

    Cinema() : codCinema(++nrCinematografe) {
        this->denumire = "Necunoscut";
        this->categorie = NORMAL;
        this->nrSali = 0;
        this->incasari = nullptr;
    }

    Cinema(string denumire, Categorie categorie,
        int nrSali, const float* incasari)
        : codCinema(++nrCinematografe) {

        this->denumire = denumire;
        this->categorie = categorie;

        if (nrSali > 0 && incasari != nullptr) {
            this->nrSali = nrSali;
            this->incasari = new float[nrSali];

            for (int i = 0; i < nrSali; i++) {
                this->incasari[i] = incasari[i];
            }
        }
        else {
            this->nrSali = 0;
            this->incasari = nullptr;
        }
    }

    Cinema(const Cinema& copie)
        : codCinema(++nrCinematografe) {

        this->denumire = copie.denumire;
        this->categorie = copie.categorie;
        this->nrSali = copie.nrSali;

        if (copie.nrSali > 0 && copie.incasari != nullptr) {
            this->incasari = new float[this->nrSali];

            for (int i = 0; i < this->nrSali; i++) {
                this->incasari[i] = copie.incasari[i];
            }
        }
        else {
            this->nrSali = 0;
            this->incasari = nullptr;
        }
    }

    ~Cinema() {
        delete[] this->incasari;
    }
    int getCodCinema() const {
        return this->codCinema;
    }
    void setIncasari(int nrNou, const float* valoriNoi) {
        if (nrNou > 0 && valoriNoi != nullptr) {

            float* copie = new float[nrNou];

            for (int i = 0; i < nrNou; i++) {
                copie[i] = valoriNoi[i];
            }

            delete[] this->incasari;

            this->incasari = copie;
            this->nrSali = nrNou;
        }
    }

    Cinema& operator=(const Cinema& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrSali > 0 && copie.incasari != nullptr) {
                vectorNou = new float[copie.nrSali];

                for (int i = 0; i < copie.nrSali; i++) {
                    vectorNou[i] = copie.incasari[i];
                }
            }

            delete[] this->incasari;

            this->incasari = vectorNou;
            this->nrSali = vectorNou != nullptr ? copie.nrSali : 0;
            this->denumire = copie.denumire;
            this->categorie = copie.categorie;
        }

        return *this;
    }

    bool operator<(const Cinema& c) const {
        return this->nrSali < c.nrSali;
    }
    void afisare() const {
        cout << "Cod cinema: " << this->codCinema << endl;
        cout << "Denumire: " << this->denumire << endl;
        cout << "Categorie: "
            << (this->categorie == VIP ? "VIP" : "NORMAL")
            << endl;
        cout << "Numar sali: " << this->nrSali << endl;

        for (int i = 0; i < this->nrSali; i++) {
            cout << "Incasari sala " << i + 1 << ": "
                << this->incasari[i] << " lei" << endl;
        }

        cout << endl;
    }
};

int Cinema::nrCinematografe = 0;

int main() {
    Cinema c1;
    c1.afisare();
    float incasari[] = { 1200.5f, 2300.0f, 1800.5f };
    Cinema c2("Cinema City", VIP, 3, incasari);
    c2.afisare();
    Cinema c3(c2);
    c3.afisare();
    cout << "GET cod: " << c2.getCodCinema() << endl;
    float incasariNoi[] = { 3000.0f, 4000.0f };

    c2.setIncasari(2, incasariNoi);
    cout << "Dupa SET:" << endl;
    c2.afisare();

    if (c2 < c3) {
        cout << "c2 are mai putine sali decat c3." << endl;
    }
    else {
        cout << "c2 nu are mai putine sali decat c3." << endl;
    }

    c1 = c2;

    cout << "Dupa operatorul =:" << endl;
    c1.afisare();

    cout << "Numar cinematografe construite: "
        << Cinema::nrCinematografe << endl;
    return 0;
}

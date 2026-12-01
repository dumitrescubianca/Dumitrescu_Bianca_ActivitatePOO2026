
#include <iostream>
#include <string>
using namespace std;

enum TipSalon { STANDARD = 1, PREMIUM = 2 };

class SalonAuto {
private:
    const int idSalon;
    string denumire;
    TipSalon tipSalon;
    int nrMasini;
    float* preturiMasini;

public:
    static int nrSaloane;

    SalonAuto() : idSalon(++nrSaloane) {
        this->denumire = "Necunoscut";
        this->tipSalon = STANDARD;
        this->nrMasini = 0;
        this->preturiMasini = nullptr;
    }

    SalonAuto(string denumire, TipSalon tipSalon,
        int nrMasini, const float* preturiMasini)
        : idSalon(++nrSaloane) {

        this->denumire = denumire;
        this->tipSalon = tipSalon;

        if (nrMasini > 0 && preturiMasini != nullptr) {
            this->nrMasini = nrMasini;
            this->preturiMasini = new float[nrMasini];

            for (int i = 0; i < nrMasini; i++) {
                this->preturiMasini[i] = preturiMasini[i];
            }
        }
        else {
            this->nrMasini = 0;
            this->preturiMasini = nullptr;
        }
    }

    SalonAuto(const SalonAuto& copie) : idSalon(++nrSaloane) {

        this->denumire = copie.denumire;
        this->tipSalon = copie.tipSalon;

        if (copie.nrMasini > 0 && copie.preturiMasini != nullptr) {
            this->nrMasini = copie.nrMasini;
            this->preturiMasini = new float[this->nrMasini];

            for (int i = 0; i < this->nrMasini; i++) {
                this->preturiMasini[i] = copie.preturiMasini[i];
            }
        }
        else {
            this->nrMasini = 0;
            this->preturiMasini = nullptr;
        }
    }

    ~SalonAuto() {
        delete[] this->preturiMasini;
    }
    int getIdSalon() const {
        return this->idSalon;
    }

    void setPreturiMasini(int nrNou, const float* preturiNoi) {
        if (nrNou > 0 && preturiNoi != nullptr) {

            float* copie = new float[nrNou];

            for (int i = 0; i < nrNou; i++) {
                copie[i] = preturiNoi[i];
            }

            delete[] this->preturiMasini;

            this->preturiMasini = copie;
            this->nrMasini = nrNou;
        }
    }

 
    bool operator<(const SalonAuto& altSalon) const {
        return this->nrMasini < altSalon.nrMasini;
    }

    SalonAuto& operator=(const SalonAuto& copie) {
        if (this != &copie) {

            float* vectorNou = nullptr;

            if (copie.nrMasini > 0 && copie.preturiMasini != nullptr) {
                vectorNou = new float[copie.nrMasini];

                for (int i = 0; i < copie.nrMasini; i++) {
                    vectorNou[i] = copie.preturiMasini[i];
                }
            }

            delete[] this->preturiMasini;

            this->preturiMasini = vectorNou;
            this->nrMasini = (vectorNou != nullptr) ? copie.nrMasini : 0;
            this->denumire = copie.denumire;
            this->tipSalon = copie.tipSalon;
        }

        return *this;
    }

    void afisare() const {
        cout << "ID salon: " << this->idSalon << endl;
        cout << "Denumire: " << this->denumire << endl;
        cout << "Tip salon: "
            << (this->tipSalon == PREMIUM ? "PREMIUM" : "STANDARD")
            << endl;
        cout << "Numar masini: " << this->nrMasini << endl;

        for (int i = 0; i < this->nrMasini; i++) {
            cout << "Pret masina " << i + 1 << ": "
                << this->preturiMasini[i] << " lei" << endl;
        }

        cout << endl;
    }
};

int SalonAuto::nrSaloane = 0;

int main() {

    SalonAuto s1;
    cout << "Constructor implicit:" << endl;
    s1.afisare();
    float preturi[] = { 15000.0f, 22000.0f, 35000.0f };

    SalonAuto s2("Auto Premium", PREMIUM, 3, preturi);
    cout << "Constructor cu parametri:" << endl;
    s2.afisare();

    SalonAuto s3(s2);
    cout << "Constructor de copiere:" << endl;
    s3.afisare();

    cout << "GET ID salon: " << s2.getIdSalon() << endl;
    float preturiNoi[] = { 18000.0f, 25000.0f };
    s2.setPreturiMasini(2, preturiNoi);
    cout << endl << "Dupa SET:" << endl;
    s2.afisare();

    if (s2 < s3) {
        cout << "s2 are mai putine masini decat s3" << endl;
    }
    else {
        cout << "s3 are mai putine masini decat s2" << endl;
    }

    s1 = s2;
    cout << endl << "Dupa operatorul =:" << endl;
    s1.afisare();

    cout << "Numar saloane construite: " << SalonAuto::nrSaloane << endl;
    return 0;
}

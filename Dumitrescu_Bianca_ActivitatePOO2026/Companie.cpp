#include <iostream>
#include <string>
#include <cstring>

using namespace std;

class Companie {
private:
	char* numeCompanie;
	const int idCompanie;
	float cifraDeAfaceri;

public:
	Companie() :idCompanie(1) {
		this->numeCompanie = new char[strlen("Necunoscut") + 1];
		strcpy_s(this->numeCompanie, strlen("Necunoscut") + 1, "Necunoscut");
		this->cifraDeAfaceri = 0;
	}

	Companie(const char* nume) :idCompanie(1) {
		if (nume != nullptr) {
			this->numeCompanie = new char[strlen(nume) + 1];
			strcpy_s(this->numeCompanie, strlen(nume) + 1, nume);

		}
		else {
			this->numeCompanie = nullptr;
		}
	}
	void afisare() {
		cout << "ID:" << this->idCompanie << endl;
		cout << "Nume companie:" << (this->numeCompanie != nullptr ? this->numeCompanie : "necunoscut") << endl;
		cout << "Cifra de afaceri:" << this->cifraDeAfaceri << endl;
	}

};
int main() {
	Companie c1;
	c1.afisare();
	Companie c2("Golden Protect");
	c2.afisare();
	return 0;

}
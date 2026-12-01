#include <iostream>
#include <string>
#include <cstring>

using namespace std;

class spalatorie {
private:
	const int cod;
	string localitate;
	int nrServicii;
	float* tarif;

public:
	spalatorie() :cod(1) {
		this->localitate = "pitesti";
		this->nrServicii = 0;
		this->tarif = nullptr;
	}

	spalatorie(int cod, string localitate, int nrServicii, float* tarif) : cod(cod) {
		this->localitate = localitate;
		if (nrServicii > 0 && tarif != nullptr) {
			this->nrServicii = nrServicii;
			this->tarif = new float[nrServicii];
			for (int i = 0;i < nrServicii;i++) {
				this->tarif[i] = tarif[i];
			}
		}
		else {
			this->nrServicii = 0;
			this->tarif = nullptr;
		}
	}
	~spalatorie() {
		delete[] this->tarif;
	}

	int getCod() const {
		rn this->cod;
	}

	void setTarif()

};
int main() {
	spalatorie s1;
	float tarif[] = { 12.0f,11.6f,98.2f };
	spalatorie s2(20, "pitesti", 3, tarif);
	cout << "Cod spalatorie:" << s2.getCod() << endl;

		return 0;
}
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

class Firme {
private:
	const int id;
	string nume;
	int nrProduse;
	float* produse;
	double pret;
	
public:
	Firme(int _id) :id(_id) {
		this->nume = "-";
		this->nrProduse = 0;
		this->produse = nullptr;
		this->pret = 0;
	}


	Firme(int _id, string _nume, int _nrProduse, float* _produse, double _pret) :id(_id) {
		this->nume = _nume;
		if (_nrProduse > 0 && _produse != nullptr) {
			this->nrProduse = _nrProduse;
			this->produse = new float[this->nrProduse];
			for (int i = 0;i < this->nrProduse;i++) {
				this->produse[i] = _produse[i];
			}
		}
		else {
			this->nrProduse = 0;
			this->produse = nullptr;
		}
		this->pret = _pret;
	}



	Firme(const Firme& f) :id(f.id) {
		this->nume = f.nume;
		if (f.nrProduse > 0 && f.produse != nullptr) {
			this->nrProduse = f.nrProduse;
			this->produse = new float[this->nrProduse];
			for (int i = 0;i < this->nrProduse;i++) {
				this->produse[i] = f.produse[i];
			}
		}
		else {
			this->nrProduse = 0;
			this->produse = nullptr;
		}
		this->pret = f.pret;
	}



	Firme& operator=(const Firme& f) {
		if (this != &f) {
			this->nume = f.nume;
			if (this->produse != nullptr) {
				delete[] this->produse;
				this->produse = nullptr;
			}
			if (f.nrProduse > 0 && f.produse != nullptr) {
				this->nrProduse = f.nrProduse;
				this->produse = new float[this->nrProduse];
				for (int i = 0;i < this->nrProduse;i++) {
					this->produse[i] = f.produse[i];
				}
			}
			else {
				this->nrProduse = 0;
				this->produse = nullptr;
			}
			this->pret = f.pret;
		}
		return *this;


	}



	~Firme() {
		if (this->produse != nullptr) {
			delete[] this->produse;
			this->produse = nullptr;
		}
	}



	float operator[](int index) {
		if (index >= 0 && index < this->nrProduse) {
			return produse[index];
		}
		else return 0;

	}


	Firme& operator+=(float cantitateNoua) {
		//daca avem deja cantitatea asta, o incrementam
		bool gasit = false;
		for (int i = 0;i < this->nrProduse;i++) {
			if (this->produse[i] == cantitateNoua) {
				this->produse[i] += cantitateNoua;
				gasit = true;
			}
		}
		if (gasit == false) {
			float* produsNou = new float[this->nrProduse + 1];
			for (int i = 0;i < this->nrProduse;i++) {
				produsNou[i] = this->produse[i];
			}
			produsNou[this->nrProduse] = cantitateNoua;

			delete[] this->produse;
			this->produse = produsNou;
			this->nrProduse++;
		}

		return *this;
	}

	friend ostream& operator<<(ostream& out, const Firme& f);
};

ostream& operator<<(ostream& out, const Firme& f) {
	out << "\nId client: " << f.id;
	out << "\nNume client: " << f.nume;
	out << "\nNumar produse: " << f.nrProduse;
	out << "\nCantitati produse: ";
	for (int i = 0;i < f.nrProduse;i++) {
		out << f.produse[i] << " ";
	}
	out << "\nPret comanda: " << f.pret << endl;


	return out;
	
}

int main()
{
	Firme f1(1);
	//cout << f1;

	float v[] = { 4,5,2,7,1,5 };
	Firme f2(2, "Negru Narcisa", 6, v, 1050.7);
	cout << f2;

	//cout << "\n" << f2[4] << endl;

	f2 += 5;
	cout << f2;


	return 0;
}
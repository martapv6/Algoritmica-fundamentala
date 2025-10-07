#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <climits> // Pentru INT_MAX

using namespace std;

// Structură pentru celule care conține linia, coloana și costul acumulat până la acea celulă
struct Celula {
    int linie, coloana, cost;
    // Constructor pentru a inițializa structura
    Celula(int l, int c, int costCurent) : linie(l), coloana(c), cost(costCurent) {}
    // Suprascrierea operatorului `>` pentru coada prioritară (ordonează după cost minim)
    bool operator>(const Celula& other) const {
        return cost > other.cost;
    }
};

// Direcțiile posibile pentru deplasare: Nord, Sud, Vest, Est
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// Variabile globale
int n, m, pl, pc, cl, cc; // Dimensiuni matrice, poziția printului și castelului
vector<vector<int>> matrice; // Matricea care conține tipurile de copaci din Padurea Magică

// Funcție pentru verificarea validității unei poziții în matrice
bool esteValid(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < m; // Poziția trebuie să fie în limitele matricei
}

// Funcție BFS modificată pentru a calcula costul minim (diamantele)
int bfsCostMinim() {
    // Inițializăm o matrice pentru a ține costurile minime pentru fiecare celulă
    vector<vector<int>> costuri(n, vector<int>(m, INT_MAX));
    // Coada prioritară pentru explorarea celulelor în funcție de costul minim
    priority_queue<Celula, vector<Celula>, greater<Celula>> coada;

    // Adăugăm celula de pornire (poziția printului) în coadă
    coada.push(Celula(pl, pc, 0));
    costuri[pl][pc] = 0; // Costul pentru celula inițială este 0

    // Atât timp cât avem celule în coadă
    while (!coada.empty()) {
        Celula curent = coada.top(); // Preluăm celula cu cost minim
        coada.pop();

        int l = curent.linie;
        int c = curent.coloana;
        int cost = curent.cost;

        // Dacă am ajuns la castel, returnăm costul minim
        if (l == cl && c == cc) {
            return cost;
        }

        // Explorăm toate cele patru direcții posibile
        for (int d = 0; d < 4; ++d) {
            int nl = l + dx[d]; // Calculăm linia vecină
            int nc = c + dy[d]; // Calculăm coloana vecină

            // Verificăm dacă poziția vecină este validă
            if (esteValid(nl, nc)) {
                // Calculăm costul pentru deplasare
                int costNou = cost + (matrice[l][c] != matrice[nl][nc] ? 1 : 0);
                // Dacă am găsit un drum mai ieftin spre vecin, îl actualizăm
                if (costNou < costuri[nl][nc]) {
                    costuri[nl][nc] = costNou;
                    coada.push(Celula(nl, nc, costNou)); // Adăugăm vecinul în coadă
                }
            }
        }
    }

    // Dacă nu există drum către castel, returnăm -1
    return -1;
}

int main() {
    ifstream fin("padure.in"); // Fișier de intrare
    ofstream fout("padure.out"); // Fișier de ieșire

    // Verificăm dacă fișierele sunt deschise corect
    if (!fin || !fout) {
        cerr << "Eroare la deschiderea fișierelor!\n";
        return 1;
    }

    // Citim datele de intrare
    fin >> n >> m >> pl >> pc >> cl >> cc;

    // Redimensionăm matricea și citim valorile din fișier
    matrice.assign(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            fin >> matrice[i][j];
        }
    }

    // Convertim coordonatele de la indexare 1 la indexare 0
    pl--, pc--, cl--, cc--;

    // Calculăm costul minim folosind BFS modificat
    int costMinim = bfsCostMinim();

    // Scriem rezultatul în fișier
    fout << costMinim << "\n";

    // Închidem fișierele
    fin.close();
    fout.close();

    return 0;
}

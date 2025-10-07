#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <algorithm>

using namespace std;
///indexare de la 1

// Funcția pentru construirea listei de adiacență
void construiesteLista(const string& numeFisier, vector<vector<int>>& lista, int& n) {
    ifstream f(numeFisier);
    if (!f) 
    {
        cout << "Eroare la deschiderea fișierului!" << endl;
        return;
    }

    int m;  // Numărul de muchii
    f>>n>>m;  // Citim numărul de noduri și muchii

    lista.resize(n+1);  // Redimensionăm lista pentru n noduri (indexate de la 1)

    int a,b;
    for (int i=1;i<= m;i++) 
    {
        f>>a>>b;
        lista[a].push_back(b);  // Adăugăm b la lista de adiacență a nodului a
       //lista[b].push_back(a);  // Adăugăm a la lista de adiacență a nodului b (graful este neorientat) aici depinde ce graf am
    }
    f.close();
}

// Funcția pentru afișarea listei de adiacență
void afisareLista(const vector<vector<int>>& lista, int n) {
    for (int i=1;i<=n;i++) {
        cout<<"Nodul "<<i<<" este adiacent cu: ";
        for (int j=0;j<lista[i].size();j++) 
            cout<<lista[i][j]<<" ";  // Afișăm fiecare vecin al nodului i
        cout << endl;
    }
}

// Funcția pentru construirea matricei de adiacență
void construiesteMatriceAdiacenta(const string& numeFisier, vector<vector<int>>& matrice, bool orientat) {
    ifstream f(numeFisier);
    if (!f) {
        cout << "Eroare la deschiderea fișierului!" << endl;
        return;
    }

    int n, m;
    f >> n >> m;

    matrice.resize(n + 1, vector<int>(n + 1, 0));  // Redimensionăm pentru indexare de la 1

    for (int i = 0; i < m; ++i) {
        int u, v;
        f>>u>>v;  // Citim deja indexate de la 1

        matrice[u][v] = 1;
        if (!orientat) {
            matrice[v][u] = 1;
        }
    }

    f.close();
}

// Funcția pentru afișarea matricei de adiacență
void afiseazaMatriceAdiacenta(const vector<vector<int>>& matrice) {
    cout << "Matricea de adiacenta este:" << endl;
    for (int i = 1; i < matrice.size(); ++i) {
        for (int j = 1; j < matrice[i].size(); ++j) {
            cout << matrice[i][j] << " ";
        }
        cout << endl;
    }
}
int main() {
    
    vector<vector<int>> matriceAdiacenta;  // Declaram matricea de adiacență
    bool orientat;

    cout << "Introduceti 1 pentru graf orientat sau 0 pentru graf neorientat: ";
    cin>>orientat;

    // Construim matricea de adiacență din fișierul "input.in"
    construiesteMatriceAdiacenta("input.in", matriceAdiacenta, orientat);

    // Afisam matricea de adiacenta
        afiseazaMatriceAdiacenta(matriceAdiacenta);
        int n = matriceAdiacenta.size() - 1;  // Ajustăm dimensiunea pentru noduri indexate de la 1
        

   


    vector<int> parinte(n + 1, -1);
    vector<vector<int>> lista;
    construiesteLista("lista.in", lista, n);
   
   // Afișăm lista de adiacență
    afisareLista(lista, n);

    return 0;
}

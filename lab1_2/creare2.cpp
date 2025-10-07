#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

/* 1) Citire și construire LISTĂ de adiacență din fișier. */
void construiesteLista(const string& numeFisier, vector<vector<int>>& lista, int& n) {
    ifstream f(numeFisier);
    if (!f) {
        cerr << "Eroare la deschiderea fișierului " << numeFisier << "!\n";
        return;
    }

    int m;  // numarul de muchii
    f >> n >> m; 

    // Redimensionăm "lista" pentru a avea n+1 vectori (indexare de la 1)
    lista.assign(n + 1, {});

    // Citim fiecare muchie
    for (int i = 0; i < m; ++i) {
        int a, b;
        f >> a >> b;
        // Adăugăm b la lista de adiacență a nodului a
        lista[a].push_back(b);

        // Dacă graful e neorientat, decomentați linia următoare:
        // lista[b].push_back(a);
    }
    f.close();
}

/* 2) Citire și construire MATRICE de adiacență din fișier. */
void construiesteMatriceAdiacenta(const string& numeFisier,
                                  vector<vector<int>>& matrice,
                                  int& n,
                                  bool orientat) {
    ifstream f(numeFisier);
    if (!f) {
        cerr << "Eroare la deschiderea fișierului " << numeFisier << "!\n";
        return;
    }

    int m;
    f >> n >> m;

    // Redimensionăm matricea n+1 x n+1 (1-based indexing)
    matrice.assign(n + 1, vector<int>(n + 1, 0));

    // Citim fiecare muchie și completăm matricea de adiacență
    for (int i = 0; i < m; ++i) {
        int u, v;
        f >> u >> v;

        matrice[u][v] = 1;           // setăm 1 pe linia u, coloana v
        if (!orientat) {
            matrice[v][u] = 1;       // la graf neorientat, e simetric
        }
    }
    f.close();
}

/* 3a) Conversie: Adjacency List -> Adjacency Matrix */
vector<vector<int>> listaToMatrice(const vector<vector<int>>& lista, int n, bool orientat) {
    // Cream o matrice n+1 x n+1 cu 0
    vector<vector<int>> matrice(n + 1, vector<int>(n + 1, 0));

    // lista[i] conține toți vecinii nodului i
    for (int i = 1; i <= n; ++i) {
        for (int vecin : lista[i]) {
            matrice[i][vecin] = 1;
            if (!orientat) {
                matrice[vecin][i] = 1;
            }
        }
    }
    return matrice;
}

/* 3b) Conversie: Adjacency Matrix -> Adjacency List */
vector<vector<int>> matriceToLista(const vector<vector<int>>& matrice, int n, bool orientat) {
    // Cream o listă de n+1 vectori
    vector<vector<int>> lista(n + 1);

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (matrice[i][j] == 1) {
                lista[i].push_back(j);

                // Daca graful este neorientat, in mod normal, vom gasi si matrice[j][i] = 1,
                // deci nu e nevoie sa adaugam explicit j->i. 
                // Daca vreti sa transformati complet si independent, puteti omite aceasta 
                // duplicare si sa va bazati doar pe citirea matricei[i][j].
            }
        }
    }
    return lista;
}

/* Funcții auxiliare pentru afișare */
void afiseazaLista(const vector<vector<int>>& lista, int n) {
    for (int i = 1; i <= n; ++i) {
        cout << "Nodul " << i << " este adiacent cu: ";
        for (int vecin : lista[i]) {
            cout << vecin << " ";
        }
        cout << "\n";
    }
    cout << endl;
}

void afiseazaMatrice(const vector<vector<int>>& matrice) {
    int n = (int)matrice.size() - 1;  // ultimul index = n
    cout << "Matrice de adiacenta:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            cout << matrice[i][j] << " ";
        }
        cout << "\n";
    }
    cout << endl;
}

int main() {
    // Exemplu de folosire

    cout << "=== Construire LISTA de adiacenta din fisier ===\n";
    vector<vector<int>> lista;
    int nLista;
    // Presupunem ca fisierul 'lista.in' contine: 
    // n, m si apoi m muchii, ex: 5 4\n1 2\n2 3\n2 4\n3 5
    // (Puteti modifica dupa nevoi)
    construiesteLista("lista.in", lista, nLista);

    // Afisam lista citita
    cout << "Lista de adiacenta citita:\n";
    afiseazaLista(lista, nLista);
 
    // Facem conversia la matrice de adiacenta
    bool esteOrientat = false;
    vector<vector<int>> matriceDinLista = listaToMatrice(lista, nLista, esteOrientat);

    cout << "Matrice de adiacenta obtinuta DIN LISTA (convertita in memorie):\n";
    afiseazaMatrice(matriceDinLista);
    
    
    cout << "=== Construire MATRICE de adiacenta din fisier ===\n";
    vector<vector<int>> matriceAd;
    int nMatrice;
    // Presupunem ca fisierul 'matrice.in' contine: 
    // n, m si apoi m muchii, ex: 5 4\n1 2\n2 3\n2 4\n3 5
  
    construiesteMatriceAdiacenta("input.in", matriceAd, nMatrice, esteOrientat);

    // Afisam matricea citita
    cout << "Matrice de adiacenta citita:\n";
    afiseazaMatrice(matriceAd);
    
    // Conversie din matrice in lista
    vector<vector<int>> listaDinMatrice = matriceToLista(matriceAd, nMatrice, esteOrientat);

    cout << "Lista de adiacenta obtinuta DIN MATRICE (convertita in memorie):\n";
    afiseazaLista(listaDinMatrice, nMatrice);
    

    return 0;
}

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <queue>
#include <algorithm> 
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
        lista[b].push_back(a);
    }
    f.close();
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
bool esteBipartit(const vector<vector<int>>& graf, int n, vector<int>& culoare, ofstream& g) {
    queue<int> q;

    for (int i = 1; i <= n; ++i) {
        if (culoare[i] == 0) {  // Nodul nu este încă colorat
            q.push(i);
            culoare[i] = 1;  // Colorăm cu 1

            while (!q.empty()) {
                int nod = q.front();
                q.pop();

                for (int vecin : graf[nod]) {
                    if (culoare[vecin] == 0) { // Nodul nu este încă colorat
                        // Colorăm vecinul cu culoarea opusă
                        culoare[vecin] = 3 - culoare[nod];
                        q.push(vecin);
                    } else if (culoare[vecin] == culoare[nod]) {
                        // Dacă vecinul are aceeași culoare, graful nu este bipartit
                        g << "Graful nu este bipartit!\n";
                        return false;
                    }
                }
            }
        }
    }
    return true;
}
int main() {
    // Exemplu de folosire
    ofstream g("grafbipartit.out");
   
    //g << "=== Construire LISTA de adiacenta din fisier ===\n";
    vector<vector<int>> lista;
    int nLista;
    // Presupunem ca fisierul 'lista.in' contine: 
    // n, m si apoi m muchii, ex: 5 4\n1 2\n2 3\n2 4\n3 5
    // (Puteti modifica dupa nevoi)
    construiesteLista("grafbipartit.in", lista, nLista);

    // Afisam lista citita
   // g << "Lista de adiacenta citita:\n";
    vector<int>culoare (nLista+1,0);

   // afiseazaLista(lista, nLista);
    if (esteBipartit(lista, nLista, culoare, g)) {
        //g << "Graful este bipartit!\n";
      //  g << "Culorile nodurilor (1 sau 2):\n";
        for (int i = 1; i <= nLista; ++i) {
            g   << culoare[i]<<" " ;
        }
    }

    g.close();
    
    
  
    
    

    return 0;
}

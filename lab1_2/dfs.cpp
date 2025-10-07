#include <iostream>
#include <vector>
#include <fstream>
#include <tuple>
using namespace std;

/* Structură pentru lista de adiacență */
vector<vector<int>> lista; // Lista de adiacență
vector<bool> vizitat;      // Vector de noduri vizitate
vector<int> parent;        // Vector pentru părinți
vector<int> discoveryTime, finishTime; // Timpul de descoperire și finalizare
int n, m;                  // Număr de noduri și muchii
int timp = 0;              // Variabilă globală pentru timp
vector<tuple<int, int, string>> arce; // Lista de arce cu tipuri

/* Funcție pentru citirea grafului din fișier */
void citireGraf(const string& numeFisier) {
    ifstream f(numeFisier);
    if (!f) {
        cerr << "Eroare la deschiderea fișierului " << numeFisier << "!\n";
        return;
    }

    f >> n >> m;
    lista.assign(n + 1, {}); // Redimensionăm lista pentru a avea n+1 noduri
    vizitat.assign(n + 1, false); // Toate nodurile sunt inițial nevizitate

    for (int i = 0; i < m; ++i) {
        int x, y;
        f >> x >> y;
        lista[x].push_back(y);
        lista[y].push_back(x); // Graf neorientat
    }

    f.close();
}

/* Funcție DFS */
void dfs(int nod) {
    vizitat[nod] = true;

    for (int vecin : lista[nod]) {
        if (!vizitat[vecin]) {
            dfs(vecin);
        }
        
    }
}

/* Determinarea numărului de componente conexe */
int numaraComponenteConexe() {
    int componenteConexe = 0;

    for (int i = 1; i <= n; ++i) {
        if (!vizitat[i]) {
            ++componenteConexe; // O nouă componentă conexă găsită
            dfs(i);             // Parcurgem componenta conexă curentă
        }
    }

    return componenteConexe;
}

/* DFS modificat pentru a clasifica arcele
Prin folosirea timpului:

Arc de întoarcere:
Dacă nodul vizitat a fost descoperit deja și timpul de descoperire al nodului este mai mic decât al vecinului.
Arc de avansare:
Dacă vecinul este nou descoperit în DFS.
Arc de traversare:
Dacă vecinul a fost deja descoperit și timpul de descoperire este mai mare decât cel curent.

 
void dfs2(int nod) {
    vizitat[nod] = true;
    discoveryTime[nod] = ++timp;

    for (int vecin : lista[nod]) {
        if (!vizitat[vecin]) {
            parent[vecin] = nod;
            arce.push_back({nod, vecin, "avansare"}); // Arc de avansare  Este marcat în timpul primei vizite la un vecin
            dfs(vecin);
        } else if (vecin != parent[nod]) {
            if (discoveryTime[vecin] < discoveryTime[nod]) {
                arce.push_back({nod, vecin, "intoarcere"}); // Arc de întoarcere Reprezintă o muchie care duce la un nod deja descoperit (un strămoș în arborele DFS).
            } else {
                arce.push_back({nod, vecin, "traversare"}); // Arc de traversare  Muchie către un nod deja descoperit, dar care nu este strămoș.
            }
        }
    }

    finishTime[nod] = ++timp;
}
// Dat un graf neorientat (nu neapărat conex), să se verifice dacă graful conține un ciclu
// elementar (nu este aciclic). În caz afirmativ să se afișeze un astfel de ciclu
//Dacă în timpul DFS întâlnim un nod vecin care a fost deja vizitat, dar nu este părintele nodului curent, am identificat un ciclu.

/* DFS pentru detectarea ciclurilor 
vector<int> ciclu;  
bool dfs3(int nod, ofstream &g) {
    vizitat[nod] = true;

    for (int vecin : lista[nod]) {
        if (!vizitat[vecin]) {
            parent[vecin] = nod;
            if (dfs3(vecin, g)) return true;
        } else if (vecin != parent[nod]) {
            // Reconstrucție ciclu
            ciclu.push_back(vecin);
            int current = nod;
            while (current != vecin) {
                ciclu.push_back(current);
                current = parent[current];
            }
            ciclu.push_back(vecin);

            // Afișăm ciclul
            g << "Ciclu detectat:\n";
            for (int nod : ciclu) {
                g << nod << " ";
            }
            g << "\n";

            return true;
        }
    }

    return false;
}
*/
int main() {
    // Citire din fișier
    citireGraf("dfs.in");

    // Calculăm numărul de componente conexe
    int componente = numaraComponenteConexe();

    // Scriem rezultatul în fișierul de ieșire
    ofstream g("dfs.out");
   
  
    g << componente << "\n";
   // dfs3(1, g);
    
   cout << "Numarul de componente conexe: " << componente << "\n";

    return 0;
}

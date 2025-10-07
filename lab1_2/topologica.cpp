#include <iostream>
#include <vector>
#include <fstream>
#include <tuple>
using namespace std;

/* Structură pentru lista de adiacență */
vector<vector<int>> lista; // Lista de adiacență
vector<bool> vizitat;      // Vector de noduri vizitate
vector<int> top;       

int n,m;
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
        else 
        {
            top.push_back(vecin);
        }
        
    }
}

int main() {
    // Citire din fișier
    citireGraf("dfs.in");

    
    // Scriem rezultatul în fișierul de ieșire
    ofstream g("dfs.out");
   
  
   
   dfs(1);
    
   for(int i : top)
     g<<i<<" ";

    return 0;
}

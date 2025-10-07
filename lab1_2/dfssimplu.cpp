#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

/* Structură pentru lista de adiacență */
vector<vector<int>> lista; // Lista de adiacență
vector<bool> vizitat;      // Vector de noduri vizitate
int n, m;                  // Număr de noduri și muchii
vector<int> parent; 
vector<bool> vizitatciclu;      // Vector de noduri vizitate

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
    vizitatciclu.assign(n + 1, false); // Toate nodurile sunt inițial nevizitate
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
// Dat un graf neorientat (nu neapărat conex), să se verifice dacă graful conține un ciclu
// elementar (nu este aciclic). În caz afirmativ să se afișeze un astfel de ciclu
//Dacă în timpul DFS întâlnim un nod vecin care a fost deja vizitat, dar nu este părintele nodului curent, am identificat un ciclu.

//DFS pentru detectarea ciclurilor 

vector<int> ciclu;  
bool dfs3(int nod, ofstream& g) {
    vizitatciclu[nod] = true;

    for (int vecin : lista[nod]) {
        if (!vizitatciclu[vecin]) { // Dacă vecinul nu a fost vizitat
            parent[vecin] = nod;    // Setăm părintele vecinului
            if (dfs3(vecin, g)) {   // Continuăm DFS
                return true;
            }
        } else if (vecin != parent[nod]) { // Dacă vecinul a fost vizitat și nu este părintele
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
            ciclu.clear();

            return true;
        }
    }

    return false; // Nu s-a detectat niciun ciclu
}


int main() {
    // Citire din fișier
    citireGraf("dfs.in");

    // Calculăm numărul de componente conexe
   // int componente = numaraComponenteConexe();

    // Scriem rezultatul în fișierul de ieșire
    ofstream g("dfs.out");
    

   // g << componente << "\n";

   // cout << "Numarul de componente conexe: " << componente << "\n";
    // Detectăm cicluri
    cout<<888;
    g<<8888;
    
    vizitatciclu.assign(n + 1, false); // Resetăm vectorul de noduri vizitate
    parent.assign(n + 1, -1);         // Inițializăm părinții cu -1
    bool cicluGasit = false;

    // Modificăm bucla principală pentru detectarea ciclurilor
 for (int i = 1; i <= n; ++i) {
    if (!vizitatciclu[i]) { // Noduri nevizitate
        if (dfs3(i, g)) {   // Dacă găsim un ciclu
            cicluGasit = true;
            break;
        }
    }
}
    return 0;
}
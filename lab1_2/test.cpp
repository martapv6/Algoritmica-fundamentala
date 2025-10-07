#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <algorithm>

using namespace std;

// Funcția pentru construirea listei de adiacență
void construiesteLista(const string& numeFisier, vector<vector<int>>& lista, int& n) {
    ifstream f(numeFisier);
    

    int m;  // Numărul de muchii
    f >> n >> m;  // Citim numărul de noduri și muchii

    lista.resize(n + 1);  // Redimensionăm lista pentru n noduri (indexate de la 1)

    int a, b;
    for (int i = 1; i <= m; i++) {
        f >> a >> b;
        lista[a].push_back(b);  // Adăugăm b la lista de adiacență a nodului a
       // lista[b].push_back(a);  // Adăugăm a la lista de adiacență a nodului b (graful este neorientat)
    }
    f.close();
}

// Funcție pentru parcurgerea în lățime (BFS) corectă pe grafuri neorientate
void bfs(int s, const vector<vector<int>>& graf, vector<int>& parinte) {
    int n = graf.size();
    vector<bool> vizitat(n, false);  // Vector de vizitare pentru noduri
    queue<int> q;  // Coada pentru BFS

    q.push(s);  // Adăugăm nodul sursă în coadă
    vizitat[s] = true;  // Marcăm nodul sursă ca vizitat
    parinte[s] = -1;  // Nodul sursă nu are părintele

    while (!q.empty()) {
        int nod = q.front();  // Extragem primul nod din coadă
        q.pop();  // Eliminăm nodul din coadă

        // Iterăm prin vecinii nodului curent
        for (int i = 0; i < graf[nod].size(); ++i) {
            int vecin = graf[nod][i];  // Extragem vecinul de la indexul i

            // Dacă vecinul nu a fost vizitat și nu este părintele nodului curent
            if (!vizitat[vecin] && vecin != parinte[nod]) { 
                q.push(vecin);  // Îl adăugăm în coadă
                vizitat[vecin] = true;  // Marcăm vecinul ca vizitat
                parinte[vecin] = nod;  // Setăm părintele vecinului
            }
        }
    }
}



// Funcție pentru a afișa drumul minim de la nodul de start s la nodul x
void afiseazaDrum(int x, const vector<int>& parinte) {
    vector<int> drum;

    // Urmărim părinții pentru a reconstrui drumul
    for (int i = x; i != -1; i = parinte[i]) {
        drum.push_back(i);  // Adăugăm nodul curent în drum
    }

    // Reversăm drumul pentru a-l afișa de la sursă la destinație
    reverse(drum.begin(), drum.end());

    cout << "Drumul minim de la s la x este: ";
    // Afișăm nodurile din drum
    for (size_t i = 0; i < drum.size(); ++i) {
        cout << drum[i] << " ";  // Afișăm fiecare nod din drum
    }
    cout << endl;
}

// Funcția DFS pentru parcurgerea unei componente conexe
void dfs(int nod, const vector<vector<int>>& lista, vector<bool>& vizitat) {
    // Marcam nodul curent ca vizitat
    vizitat[nod] = true;

    // Iterăm prin toți vecinii nodului curent
    for (int i = 0; i < lista[nod].size(); i++) {
        int vecin = lista[nod][i]; // Obținem vecinul de la indexul i în lista de adiacență

        // Verificăm dacă vecinul nu a fost vizitat
        if (!vizitat[vecin]) {
            // Apelăm recursiv DFS pentru a explora vecinul
            dfs(vecin, lista, vizitat);
        }
    }
}
// Funcția DFS pentru a determina și afișa tipurile arcelor
void dfs(int nod, const vector<vector<int>>& lista, vector<bool>& vizitat, vector<int>& parinte) {
    // Marcam nodul curent ca vizitat
    vizitat[nod] = true;

    // Iterăm prin toți vecinii nodului curent
    for (int i = 0; i < lista[nod].size(); i++) {
        int vecin = lista[nod][i]; // Obținem vecinul de la indexul i în lista de adiacență

        // Dacă vecinul nu a fost vizitat, acesta este un arc de avansare
        if (!vizitat[vecin]) {
            parinte[vecin] = nod; // Marcăm părintele pentru nodul vecin
            cout << "Arc de avansare: " << nod << " -> " << vecin << endl;
            dfs(vecin, lista, vizitat, parinte);
        }
        // Dacă vecinul a fost vizitat și nu este părintele nodului curent, este un arc de întoarcere
        else if (vecin != parinte[nod]) {  
            cout << "Arc de intoarcere: " << nod << " -> " << vecin << endl;
        }
    }
}


// Funcția principală care numără componentele conexe
int numaraComponenteConexe(const vector<vector<int>>& lista, int n) {
    vector<bool> vizitat(n + 1, false);
    int componenteConexe = 0;

    for (int i = 1; i <= n; i++) {
        if (!vizitat[i]) {
            componenteConexe++;
            dfs(i, lista, vizitat);
        }
    }

    return componenteConexe;
}

// Funcția main pentru testarea subprogramelor
int main() {
   
    vector<vector<int>> lista;             
    bool orientat;
    int n;

    cout << "Introduceti 1 pentru graf orientat sau 0 pentru graf neorientat: ";
    cin >> orientat;

   

    // Testăm construcția listei de adiacență
    //Construim lista de adiacenta din fisierul 'lista.in'" 
    construiesteLista("lista.in", lista, n);

    // Testăm BFS
    int s, x;
    cout << "Introduceti nodul de start s si nodul destinatie x pentru BFS (indexare de la 1): ";
    cin >> s >> x;

    vector<int> parinte(n + 1, -1);
    bfs(s, lista, parinte);

    if (parinte[x] != -1)
        afiseazaDrum(x, parinte);
    else
        cout << "Nu exista drum de la " << s << " la " << x << endl;

    // Testăm numărarea componentelor conexe
    int componenteConexe = numaraComponenteConexe(lista, n);
    cout << "Numarul de componente conexe in graf: " << componenteConexe << endl;

    // Testăm DFS pentru determinarea tipurilor arcelor
    vector<bool> vizitat(n + 1, false);  // Vector de vizitare pentru noduri
    vector<int> parinte2(n + 1, -1);      // Vector pentru a reține părintele fiecărui nod

    // Pornim DFS de la nodul 1, sau oricare alt nod din componenta sa conexă
    for (int i = 1; i <= n; i++) {
        if (!vizitat[i]) {
            dfs(i, lista, vizitat, parinte2);  // Apelăm DFS pentru a parcurge graful
        }
    }
    return 0;
}
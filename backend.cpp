#include <iostream>
#include <fstream>   // lettura da file
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>

using namespace std;


using GrafoPesato = vector<vector<pair<int, double>>>;   
// è un vettore di vettori: ogni vettore è una lista di adianceza, e ogni suo elemento è una dupla (nodo, peso)
GrafoPesato G;

vector<string> nome;                  // stringa nome del nodo -> identificatore int
unordered_map<string, int> id;        // identificatore int -> stringa nome del nodo
int N;                                // numero di nodi
int M;                                // numero di archi


bool leggiGrafoPesato(const char* nomeFile, bool orientato = false) {
    
    ifstream inputcsv(nomeFile);
    N=M=0;

    // ----------- Checks ----------------

    // Check 1: riesco ad aprirlo?
    if (!inputcsv) {
        cerr << "Errore: impossibile aprire il file.\n";
        return 1;
    }

    // Check 2: tolgo intestazione (chiamata a vuoto)
    string intestazione;
    if (!getline(inputcsv, intestazione)) {
        cerr << "Errore: file vuoto o intestazione mancante.\n";
        return 1;
    }


    // ------------ Read ----------

    string linea;

    // leggi una linea alla volta
    while (getline(inputcsv, linea)) {   
        // cout << linea <<endl;
        M++;   // conta numero di archi

        stringstream lineacsv(linea);   // leggi come fosse un input stream
        string campo;
        int u,v;

        // Nodo 1
        getline(lineacsv, campo, ',');
        if (id.count(campo)==0){
            id[campo]=N++;
            nome.push_back(campo);
            G.emplace_back();  // aggiungi vettore vuoto alla fine (N-esimo vettore della lista di adiacenza)
        }
        u = id[campo];
        // cout << campo << " " << id[campo] << " " << nome[id[campo]] << endl;


        // Nodo 2
        getline(lineacsv, campo, ',');
        if (id.count(campo)==0){
            id[campo]=N++;
            nome.push_back(campo);
            G.emplace_back();  // aggiungi vettore vuoto alla fine (per lista di adiacenaz, che compilo dopo)

        }
        v = id[campo];
        // cout << campo << " " << id[campo] << " " << nome[id[campo]] << endl;

        // Peso
        getline(lineacsv, campo, ',');
        double peso = stod(campo);   // String TO Double


        // Lista di adiancenza
        cout << u << " " << v << " " << peso << endl;
        G[u].push_back({v, peso});
        G[v].push_back({u, peso});
        
    }

    return true;
}




int main(){

    /*
    string nomeFile;

    cout << "Enter the file name: ";
    cin >> nomeFile;

    leggiGrafo(nomeFile);
    */

    leggiGrafoPesato("/home/gea/informatics_lab/laboratorio_reti_studenti/dati/rurale_estratto.csv");
    return 0;
}
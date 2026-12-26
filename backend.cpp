#include <iostream>
#include <fstream>   // lettura da file
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <queue>     // queue per la BFS

using namespace std;

using Arco = pair<int, double>;   // prossimo nodo, peso
using GrafoPesato = vector<vector<Arco>>;   
// è un vettore di vettori: ogni vettore è una lista di adianceza, e ogni suo elemento è una dupla (nodo, peso)
GrafoPesato G;

vector<string> nome;                  // stringa nome del nodo -> identificatore int
unordered_map<string, int> id;        // identificatore int -> stringa nome del nodo
int N;                                // numero di nodi
int M;                                // numero di archi


bool leggiGrafoPesato(const string& nomeFile, bool orientato = false) {
    
    ifstream inputcsv(nomeFile);
    N=M=0;

    // Check: riesco ad aprirlo?
    if (!inputcsv) {
        cerr << "Errore: non riesco ad aprire il file" << nomeFile << endl;
        return 1;
    }

    // Tolgo intestazione (chiamata a vuoto)
    string intestazione;
    getline(inputcsv, intestazione);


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
        G[u].push_back(make_pair(v,peso));  
        G[v].push_back(make_pair(u,peso));  

        
    }

    return true;
}






constexpr int MAXN = 1000;
bool visitato[MAXN];    // non serve, perchè basta la queue??? oppure sì, per controllare???
int distanza_da_s[MAXN];   
int padreBFS[MAXN];

/*** VISITA BFS ***/
void BFS(int s) {
    /* s = starting node (il suo id) */


    // inizializza tutto a non visitato
    for (auto u = 0; u < N; ++u) {
        visitato[u] = false;    
        distanza_da_s[u] = padreBFS[u] = -1;
        }


    queue<int> coda;    
    
    // Nodo di partenza
    visitato[s] = true;
    distanza_da_s[s] = 0;
    padreBFS[s] = s;
    coda.push(s);
    int raggiunti = 1;

    cout << "Ordine visite: " << s << ' ';


    while (!coda.empty()) {

        // guarda il primo elemento
        int u = coda.front();
        coda.pop();

        // guardo tutti i vicini de nodo attuale
        for (const auto& arco : G[u])  {  
            int v = arco.first;      

            if (!visitato[v]) {
                visitato[v] = true;   // lo segno visitato quando lo aggiungo alla coda
                coda.push(v);  
                distanza_da_s[v] = distanza_da_s[u] + 1;
                padreBFS[v] = u;
                raggiunti += 1;
                cout << v << ' ';
                // cout << "(" << u << ", " << v << ")" << endl;    // per stampare gli archi percorsi, non solo i nodi visitati

            }

        }
    } 
    cout << endl << "Nodi raggiunti: " << raggiunti << "  su  " << N << endl;
    cout << "Connesso: " << boolalpha << (raggiunti == N) << endl;

    
    return;

}



int main(){

    string comando;
    string nomeFile;
    string funzione;
    int arg;

    getline(cin, comando);
    stringstream stream_comando(comando);

    getline(stream_comando, funzione, ' ');
    getline(stream_comando, nomeFile, ' ');
    stream_comando >> arg;

    cout << "Funzione: " << funzione << endl;
    cout << "Filename: " << nomeFile << endl;
    cout << "Argomento: " << arg << endl;

    // per ora sto testando il passaggio solo del nome del file e dell'argomento, che sono i più facili
    // dopo, testerò il passaggio anche del nome della funzione (adesso è inuile, qualunque cosa gli passo chiama sempre BFS)
    leggiGrafoPesato(nomeFile);
    BFS(arg);   

    return 0;
}
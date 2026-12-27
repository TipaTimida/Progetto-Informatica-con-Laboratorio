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


bool orientato = false;    // di default, non è orientato (se servità, creerè una funzione per modificarlo)         

void creaGrafoPesato(const string& nomeFile) {
    
    ifstream inputcsv(nomeFile);
    N=M=0;

    // Check: riesco ad aprirlo?
    if (!inputcsv) {
        cerr << "Errore: non riesco ad aprire il file" << nomeFile << endl;
        return;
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
        // cout << u << " " << v << " " << peso << endl;
        G[u].push_back(make_pair(v,peso));  
        G[v].push_back(make_pair(u,peso));  

    }
    // cout << "dimensione: " << N << endl;

    return;
}


void leggiGrafoPesato() {
    int v;
    double peso;

    cout << "dimensione: " << N << endl;
    
    for (int u = 0; u < N; ++u) {
        for (auto it = G[u].begin(); it != G[u].end(); ++it) {
            v = it->first;  
            peso = it->second;
            if (u<v)  // così non stampo gli archi due volte
                cout << u << " " << v << " " << peso << endl;
        }
    }
    return;
}





constexpr int MAXN = 1000;
bool visitato[MAXN];    // non serve, perchè basta la queue??? oppure sì, per controllare???
int distanza_da_s[MAXN];   
int padreBFS[MAXN];
bool connesso;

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
    connesso = (raggiunti == N);

    cout << endl << "Nodi raggiunti: " << raggiunti << "  su  " << N << endl;
    cout << "Connesso: " << boolalpha << connesso << endl;

    
    return;

}



// MODIFICA IL GRAFO


void aggiungiArco(int u, int v, int peso) {
        G[u].push_back(make_pair(v,peso));  
            if (!orientato)
            G[v].push_back(make_pair(u,peso));  
}


void rimuoviArco(int u, int v) {
    // cercalo nella lista di adiacenza di u, e se lo trovi eliminalo (non mi interessa il peso)
    for (auto it = G[u].begin(); it != G[u].end(); ++it) {
        if (it->first == v) {
            G[u].erase(it);
            break;
        }
    }

    if (!orientato) {
        for (auto it = G[v].begin(); it != G[v].end(); ++it) {
            if (it->first == u) {
                G[v].erase(it);
                break;
            }
        }
    }
}











void deleteUnconnected(int& nodoIn, int& nodoOut) {

    BFS(nodoIn);
    
    if (connesso==true)
        return;

    if (distanza_da_s[nodoIn] == -1) {
        cerr << "Errore: i due nodi non sono connessi\n";
        return;
    }

    vector<int> newIndex(N, -1);   // newIndex[vecchio indice]= nuovo indice,    nuovo indice = -1 se è stato rimosso
    vector<string> newNome;      // come nome, ma solo con i nodi tenuti
    int newN=0;

    // Assegna nuovi indici ai nodi da tenere
    for (int old = 0; old < N; ++old) {
        if (distanza_da_s[old] != -1) {
            newIndex[old] = newN++;   // dagli N, poi aumentala
            newNome.push_back(nome[old]);      // rimetti il nome
        }

    }

    // Ricrea da capo un grafo con i nuovi indici.
    GrafoPesato newG(newN);

    // per ogni nodo non cancellato, aggiungi l'arco con tutti gli altri nodi non cancellati    
    for (int oldU = 0; oldU < N; ++oldU) {       
        if (newIndex[oldU] != -1){             

            for (const auto& arco : G[oldU])  {      
                int oldV = arco.first;      
                double peso = arco.second;

                if (newIndex[oldV] != -1)        
                    newG[newIndex[oldU]].push_back({newIndex[oldV], peso});
            }
        }
    }


    // Rebuild the name -> index map.
    unordered_map<string, int> newId;
    for (int i = 0; i < static_cast<int>(newNome.size()); ++i) {
        newId[newNome[i]] = i;
    }

    // Ridammi i uovi indici per i nodi di input e output
    nodoIn = newIndex[nodoIn];
    nodoOut = newIndex[nodoOut];

    // scambia i nomi, senza dover copiare tutto
    G = move(newG);    
    nome = move(newNome);
    id = move(newId);
    N = newN;

    // Ricalcola BFS per il nuovo grafo
    BFS(nodoIn);
    cout << nodoIn << " " << nodoOut << endl;   // ritorna i nuovi nodi
    return;
}




void functionCaller(const string& funzione, const string& args){
    if (funzione=="CREATE")
        creaGrafoPesato(args);  // args è il filename
    else if (funzione=="READ")
        leggiGrafoPesato();
    else if (funzione=="BFS")
        BFS(stoi(args));  // string to integer, it's the starting node
    else if (funzione=="ADD"){
        stringstream input(args);
        int u, v, peso;
        input >> u >> v >> peso;
        aggiungiArco(u, v, peso);
    }
    else if (funzione=="REMOVE"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        rimuoviArco(u, v);
    }
    else if (funzione=="DELETE-UNCONNECTED"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        deleteUnconnected(u, v);
    }
    else
        cerr << "Errore: la funzione  " << funzione << "  non esiste" << endl;
    
    return;

}       

int main(){

    string comando;
    string funzione;
    string args;

    // Ascolta sull'input stream
    while (getline(cin, comando)) {
        stringstream stream_comando(comando);
        getline(stream_comando, funzione, ' ');
        getline(stream_comando >> std::ws, args);  // legge tutto il resto della riga
        functionCaller(funzione, args);

        cout << "__END__\n" << std::flush;   // per far capire al notebook wuando smettere di leggere

    }

    return 0;
}
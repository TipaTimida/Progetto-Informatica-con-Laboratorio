#include <iostream>
#include <fstream>   // lettura da file
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <queue>     // queue per la BFS
#include <random>
#include <chrono>    // per misurare i tempi di esecuzione



using namespace std;

using Arco = pair<int, double>;                          // prossimo nodo, peso
using GrafoPesato = vector<vector<Arco>>;                // è un vettore di vettori: ogni vettore è una lista di adianceza, e ogni suo elemento è una dupla (nodo, peso)
GrafoPesato G;

vector<string> nome;                  // stringa nome del nodo -> identificatore int
unordered_map<string, int> id;        // identificatore int -> stringa nome del nodo

int N;        // numero di nodi (anche isolati)
int dim;      // numero di nodi in uso
int M;        // numero di archi
vector<int> nodiCancellati;

bool orientato = false;    // di default, non è orientato (se servirà, creerò una funzione per modificarlo)         




// ============================== CRONOMETRA ALGORITMI =======================


class Cronometro {
private:
    chrono::high_resolution_clock::time_point inizio;

public:
    Cronometro() {
        inizio = chrono::high_resolution_clock::now();
    }

    ~Cronometro() {
        auto stop = chrono::high_resolution_clock::now();
        auto durata = chrono::duration_cast<chrono::microseconds>(stop - inizio);

        cout << "Durata: " << durata.count() << " microsecondi" << endl;
    }
};


// ============================== MODIFICA GRAFO =======================

int aggiungiNodo(const string& nomeNodo) {
    
    // Se il nome non è già in uso
    if(id.count(nomeNodo)==0){
        id[nomeNodo]=N++;
        nome.push_back(nomeNodo);
        G.emplace_back();  // aggiungi vettore vuoto alla fine (N-esimo vettore della lista di adiacenza)
        dim++;
        // ritorna il suo indice
        return N-1;
    }

    // Se il nome è già in uso
    else {
        cout << "ERRORE: Questo nome è già in uso" << endl;
        return -1;
    }

}



bool aggiungiArco(int u, int v, double peso) {
    // Aggiunge un arco tra u,v (se invece esiste già, non fa niente, NON lo sovrascrive)
    // ritorna true o false se l'ha aggiunte o no

    // Check se l'arco tra u,v esiste già
    for (auto it = G[u].begin(); it != G[u].end(); ++it) {
        if (it->first == v){
            cout << "ERRORE: Arco tra " << u << " e " << v << "  esiste già" << endl;
            return false;
        }
    }

    // Aggiugi arco
    G[u].push_back(make_pair(v,peso));  
        if (!orientato)
        G[v].push_back(make_pair(u,peso));  
    M++;

    return true;
}


void rimuoviArco(int u, int v) {

    bool esiste = false;

    // cercalo nella lista di adiacenza di u, e se lo trovi eliminalo (non mi interessa il peso)
    for (auto it = G[u].begin(); it != G[u].end(); ++it) {
        if (it->first == v) {
            G[u].erase(it);
            esiste=true;
            M--;
            break;
        }
    }

    if (!orientato) {
        for (auto it = G[v].begin(); it != G[v].end(); ++it) {
            if (it->first == u) {
                G[v].erase(it);
                esiste=true;
                break;
            }
        }
    }

    // Controlla se un nodo è diventato isolato, se sì diminuisci la dimensione
    if (G[u].size()==0){
        nodiCancellati.push_back(u);

        dim--;
    }

    if (G[v].size()==0) {
        nodiCancellati.push_back(v);
        dim--;
    }
    

    if (esiste==false)
        cout << "ERRORE: non esiste un arco tra" << u << " e " << v << endl;


    return;
}




void diventaOrientato(){
    // Mi permette di orientato
    orientato = true;
    M*=2;   // conto gli archi in entrambi i versi
    return;
}

void dimensione(){
    cout << dim << endl;
    return;
}

void nodiTotali(){
    cout << N << endl;
    return;
}

void lsNodiCancellati(){
    // Stampa la lista di nodi cancellati durante le semplificazioni (cioè isolati, non più legati a nessun altro)
    for (int u : nodiCancellati)
        cout << u << ' ';
    cout << endl;

    return;
}


void numeroArchi(){
    cout << M << endl;
    return;
}

// =============================== LEGGI GRAFO ===========================



void leggiGrafoPesato() {
    int v;
    double peso;

    for (int u = 0; u < N; ++u) {
        for (auto it = G[u].begin(); it != G[u].end(); ++it) {
            v = it->first;  
            peso = it->second;

            // se è orientato, stampali una volta sola
            if (!orientato){
                if (u<v)  
                    cout << u << " " << v << " " << peso << endl;
            }

            else
                cout << u << " " << v << " " << peso << endl;

        }
    }
    return;

}





// ==================== GENERA GRAFO ===============================


void creaGrafoPesato(const string& nomeFile) {
    
    ifstream inputcsv(nomeFile);
    N=M=dim=0;

    // Check: riesco ad aprirlo?
    if (!inputcsv) {
        cout << "ERRORE: non riesco ad aprire il file" << nomeFile << endl;
        return;
    }

    // Tolgo intestazione (chiamata a vuoto)
    string intestazione;
    getline(inputcsv, intestazione);


    // Leggi una linea alla volta
    string linea;
    while (getline(inputcsv, linea)) { 
        
        stringstream lineacsv(linea);   // leggi come fosse un input stream
        string campo;
        int u,v;

        // Nodo 1
        getline(lineacsv, campo, ',');
        if (id.count(campo)==0)
            u = aggiungiNodo(campo);
        else
            u = id[campo];

        // Nodo 2
        getline(lineacsv, campo, ',');
        if (id.count(campo)==0)
            v = aggiungiNodo(campo);
        else
            v = id[campo];

        // Peso
        getline(lineacsv, campo, ',');
        double peso = stod(campo);      // String TO Double

        aggiungiArco(u,v,peso);
    }

    return;
}




void generaRetePseudocasuale(int n){
// n: numero di archi casuali da aggiungere

    int u;
    int v;
    double peso;

    random_device rd;                // per inizializzare il generatore
    mt19937 gen(rd()); 
    uniform_int_distribution<int> distNodi(0, N-1);             // nodi compresi tra 0 e N
    uniform_real_distribution<double> distPeso(0.0, 1.0);    // pesi compresi tra 0 e 1

    int i = 0;  // lo aumento ogni volta che riesco ad aggiungere un arco

    while (i < n) {   
        u = distNodi(gen);
        v = distNodi(gen);
        peso = distPeso(gen);

        // se l'arco è stato aggiunto correttamente, aumenta il contatore
        if (aggiungiArco(u,v,peso))
            i++; 
    }
    return;
}









// ================= VISITA BFS ====================

constexpr int MAXN = 1000;
bool visitato[MAXN];    // non serve, perchè basta la queue??? oppure sì, per controllare???
int distanza_da_s[MAXN];   
int padreBFS[MAXN];
bool connesso;

void BFS(int s) {
    /* s = starting node (il suo id) */
    
    Cronometro foo;  // un nome a caso, non importa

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

// =========== SEMPLIFICAZIONE COMBINATORIA ==============


void cancellaFoglieScansioniRipetute(int& nodoIn, int& nodoOut){

    Cronometro foo;  // un nome a caso, non importa

    bool ripeti=true;
    while (ripeti){
        ripeti=false;
        for (auto u = 0; u < N; ++u) {

            if (G[u].size() == 1 && u != nodoIn && u!=nodoOut) {
                ripeti=true;
                int v = G[u][0].first;     // unico vicino di u
                rimuoviArco(u, v);
            }
        }   
    }
    return;
}    


void cancellaFoglieCoda(int& nodoIn, int& nodoOut){

    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda;    

    // aggiungo alla coda le foglie non terminali
    for (auto u = 0; u < N; ++u) {
        if (G[u].size() == 1 && u != nodoIn && u!=nodoOut)
            coda.push(u);
        }

    while (!coda.empty()) {
        int u = coda.front();
        coda.pop();

        int v = G[u][0].first;     // unico vicino di u
        rimuoviArco(u, v);
        
        // se v è diventato una foglia, lo aggiungo alla coda
        if (G[v].size() == 1 && v != nodoIn && v != nodoOut)
        coda.push(v);
        }
    
    return;

}    

// =============== ORDINE TOPOLOGICO ============================

void ordineTopologico(){
    
    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda; 
    vector<int> grado(N, 0);  
    vector<int> ordine;                  
    
    // calcolo il grado (numero di archi entranti) di ogni nodo
    for (auto u = 0; u < N; ++u) {
        for (const auto& arco : G[u])  {  
            int v = arco.first;      
            grado[v]++;
        }
    }

    // aggiungo le foglie alla coda 
    // devo anche controllare che queste foglie abbiamo un ramo che parte da loro, sennò solo nodi isolati che non sto usando, non voglio che facciamo parte dell'ordine
    int nodiUsati = 0;
    for (auto u = 0; u < N; ++u) {
        if (grado[u]>0 || G[u].size()!=0){
            ++nodiUsati;
            if (grado[u] == 0)
                coda.push(u);
        }
    }


    while (!coda.empty()) {

        int u = coda.front();
        coda.pop();
        ordine.push_back(u);  // aggiungilo all'ordine

        // diminuisco il grado dei nodi che ricevono un arco da u
        for (const auto& arco : G[u])  {  
            int v = arco.first;      
            grado[v]--;

            // Controllo se è diventato di grado 0
            if (grado[v]==0)
                coda.push(v);
        }

    }
    if (ordine.size() != nodiUsati) {
        cout << "Il grafo contiene un ciclo, non si può ordinare\n";
        return;
    }

    cout << "Ordine topologico: ";
    for (int u : ordine)
        cout << u << ' ';
    cout << endl;

    return; 
}



void disposizioneLivelli(){
    // Simile all'ordinamento normale, ma prima di ricominciare a leggere la coda, aumenta il livello 
       
    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda;
    vector<int> grado(N, 0);  
    vector<vector<int>> livelli;     // ogni vettore contiene tutti i nodi di quel livello                
    
    // calcolo il grado (numero di archi entranti) di ogni nodo
    for (auto u = 0; u < N; ++u) {
        for (const auto& arco : G[u])  {  
            int v = arco.first;      
            grado[v]++;
        }
    }

    // aggiungo le foglie alla coda 
    // devo anche controllare che queste foglie abbiamo un ramo che parte da loro, sennò solo nodi isolati che non sto usando, non voglio che facciamo parte dell'ordine
    int nodiUsati = 0;
    for (auto u = 0; u < N; ++u) {
        if (grado[u]>0 || G[u].size()!=0){
            ++nodiUsati;
            if (grado[u] == 0)
                coda.push(u);
        }
    }

    int visti=0;

    while (!coda.empty()) {
        int nodiNelLivello = coda.size();
        livelli.emplace_back();   // aggiungi un nuovo livello

        for (int i = 0; i < nodiNelLivello; ++i) {
            int u = coda.front();
            coda.pop();
            livelli.back().push_back(u);   // metto il nodo nell'ultimo livello presente
            visti++;

            // diminuisco il grado dei nodi che ricevono un arco da u
            for (const auto& arco : G[u])  {  
                int v = arco.first;      
                grado[v]--;

                // Controllo se è diventato di grado 0
                if (grado[v]==0)
                    coda.push(v);
            }
        }

    }

    if (visti != nodiUsati) {
        cout << "Il grafo contiene un ciclo, non si può ordinare\n";
        return;
    }

    for (int livello = 0; livello < livelli.size(); ++livello) {
        cout << "Livello " << livello << ": ";
        for (int u : livelli[livello])
            cout << u << ' ';
        cout << '\n';
    }

        
    return; 
}



// =============== HANDLER ============================

void functionCaller(const string& funzione, const string& args){
    // Esegue la funzione richiesta

    if (funzione=="CREATE")
        creaGrafoPesato(args);     // args è il filename
    else if (funzione=="READ")
        leggiGrafoPesato();
    else if (funzione=="BFS")
        BFS(stoi(args));           // string to integer, it's the starting node
    else if (funzione=="ADD-ARCO"){
        stringstream input(args);
        int u, v;
        double peso;
        input >> u >> v >> peso;
        aggiungiArco(u, v, peso);
    }
    else if (funzione=="DEL-ARCO"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        rimuoviArco(u, v);
    }
    else if (funzione=="DEL-FOGLIE-SCANSIONI"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        cancellaFoglieScansioniRipetute(u, v);
    }
    else if (funzione=="DEL-FOGLIE-CODA"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        cancellaFoglieCoda(u, v);
    }
    else if (funzione=="ADD-ARCO-RANDOM")
        generaRetePseudocasuale(stoi(args));
    else if (funzione=="ADD-NODO")
        aggiungiNodo(args);
    else if (funzione=="ORIENTA")
        diventaOrientato();
    else if (funzione=="ORDINE-TOPOLOGICO")
        ordineTopologico();
    else if(funzione=="LIVELLI")
        disposizioneLivelli();
    else if (funzione=="DIMENSIONE")
        dimensione();
    else if (funzione=="CONTA-ARCHI")
        numeroArchi();
    else if (funzione=="CONTA-NODI")
        nodiTotali();
    else if (funzione=="NODI-CANCELLATI")
        lsNodiCancellati();


    else
        cout << "ERRORE: la funzione  " << funzione << "  non esiste" << endl;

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
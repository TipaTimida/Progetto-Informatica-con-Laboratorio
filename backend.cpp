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

// Struttura del grafo
using Arco = pair<int, double>;                          // (prossimo nodo, peso)
using GrafoPesato = vector<vector<Arco>>;                // è un vettore di vettori: ogni vettore è una lista di adianceza, e ogni suo elemento è una dupla (nodo, peso)
GrafoPesato G;

// Come individuare un nodo
vector<string> nome;                  // stringa nome del nodo -> identificatore int
unordered_map<string, int> id;        // identificatore int -> stringa nome del nodo
vector<bool> nodoAttivo;             // per ogni id, mi dice true se quel nodo è attivo, false se è cancellato 


// Parametri del grafo
int Ntot;     // numero di nodi (anche isolati/cancellati)
int N;        // numero di nodi attualmente in uso
int M;        // numero di archi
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





// =============================== LEGGI GRAFO ===========================



void getArchi() {
    // Stampa tutti gli archi nella lista di adiacenza
    int v;
    double peso;

    for (int u = 0; u < Ntot; ++u) {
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



void getN(){
    cout << N << endl;
    return;
}

void getNtot(){
    cout << Ntot << endl;
    return;
}


void getM(){
    cout << M << endl;
    return;
}



void getNodiAttivi(){
    // Stampa il vettore nodoAttivo
    for (bool u : nodoAttivo)
        cout << u << ' ';
    cout << endl;

    return;
}


// ============================== MODIFICA GRAFO =======================

int addNodo(const string& nomeNodo) {
    // Aggiunge un nodo al grafico e ritorna il suo indice 
    //   Se il nome scelto è già in uso, non aggiunge niente, ritorna l'indice di quel nodo

    // Se il nome non è già in uso
    if(id.count(nomeNodo)==0){
        id[nomeNodo]=Ntot++;
        nome.push_back(nomeNodo);
        G.emplace_back();  // aggiungi vettore vuoto alla fine (N-esimo vettore della lista di adiacenza)
        N++;
        nodoAttivo.push_back(true);
        // ritorna il suo indice
        return Ntot-1;
    }

    // Se il nome è già in uso
    else {
        cout << "ERRORE: Questo nome è già in uso" << endl;
        return -1;
    }

}

void delNodo(int u){
    // Cancella il nodo con questo id
    nodoAttivo[u]=false;
    N--;

    return;

}

bool addArco(int u, int v, double peso) {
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


void delArco(int u, int v) {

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
    // questo, per ora, funziona solo con i grafi NON orinetati, perchè considera cancellati i nodi che ricevono solo, ma da cui non aprtono archi
    if (G[u].size()==0)
        delNodo(u);

    if (G[v].size()==0)
        delNodo(v);     

    if (esiste==false)
        cout << "ERRORE: non esiste un arco tra" << u << " e " << v << endl;


    return;
}




void setOrientato(){
    // Mi permette di orientato
    orientato = true;
    M*=2;   // conto gli archi in entrambi i versi
    return;
}




void addArcoRandom(int n){
// n: numero di archi casuali da aggiungere

    // Creo una lista dei nodi attivi tra cui scegliere gli estremi dell'arco
    vector<int> nodi;
    for (int u = 0; u < Ntot; ++u) {
        if (nodoAttivo[u])
            nodi.push_back(u);
    }

    int u;
    int v;
    double peso;

    unsigned int seed = 1;
    mt19937 gen(seed); 
    uniform_int_distribution<int> distNodi(0, nodi.size() - 1);            // nodi compresi tra 0 e N
    uniform_real_distribution<double> distPeso(0.0, 1.0);    // pesi compresi tra 0 e 1

    int i = 0;  // lo aumento ogni volta che riesco ad aggiungere un arco

    while (i < n) {   
        int u = nodi[distNodi(gen)];
        int v = nodi[distNodi(gen)];
        peso = distPeso(gen);
        
        // non valgono loop sullo stesso nodo
        if (u == v)
            continue;

        // se l'arco è stato aggiunto correttamente, aumenta il contatore
        if (addArco(u,v,peso))
            i++; 
    }
    
    return;
}





// ==================== GENERA GRAFO ===============================


void creaGrafoPesato(const string& nomeFile) {
    
    ifstream inputcsv(nomeFile);
    Ntot=M=N=0;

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
            u = addNodo(campo);
        else
            u = id[campo];

        // Nodo 2
        getline(lineacsv, campo, ',');
        if (id.count(campo)==0)
            v = addNodo(campo);
        else
            v = id[campo];

        // Peso
        getline(lineacsv, campo, ',');
        double peso = stod(campo);      // String TO Double

        addArco(u,v,peso);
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
    for (auto u = 0; u < Ntot; ++u) {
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


void delFoglieScansioni(int& nodoIn, int& nodoOut){

    Cronometro foo;  // un nome a caso, non importa

    bool ripeti=true;
    while (ripeti){
        ripeti=false;
        for (auto u = 0; u < Ntot; ++u) {

            if (G[u].size() == 1 && u != nodoIn && u!=nodoOut) {
                ripeti=true;
                int v = G[u][0].first;     // unico vicino di u
                delArco(u, v);
            }
        }   
    }
    return;
}    


void delFoglieCoda(int& nodoIn, int& nodoOut){

    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda;    

    // aggiungo alla coda le foglie non terminali
    for (auto u = 0; u < Ntot; ++u) {
        if (G[u].size() == 1 && u != nodoIn && u!=nodoOut)
            coda.push(u);
        }

    while (!coda.empty()) {
        int u = coda.front();
        coda.pop();

        int v = G[u][0].first;     // unico vicino di u
        delArco(u, v);
        
        // se v è diventato una foglia, lo aggiungo alla coda
        if (G[v].size() == 1 && v != nodoIn && v != nodoOut)
        coda.push(v);
        }
    
    return;

}    

// =============== ORDINE TOPOLOGICO =========================

void ordineTopologico(){
    
    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda; 
    vector<int> grado(Ntot, 0);  
    vector<int> ordine;                  
    
    // calcolo il grado entrante (numero di archi entranti) di ogni nodo
    for (auto u = 0; u < Ntot; ++u) {
        for (const auto& arco : G[u])  {  
            int v = arco.first;      
            grado[v]++;
        }
    }

    // aggiungo le foglie alla coda 
    // le foglie sono i nodi senza archi entranti, ma comunque attivi
    for (auto u = 0; u < Ntot; ++u) {
            if (nodoAttivo[u]=true && grado[u] == 0)
                coda.push(u);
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
    if (ordine.size() != N) {
        cout << "Il grafo contiene un ciclo, non si può ordinare\n";
        return;
    }

    cout << "Ordine topologico: ";
    for (int u : ordine)
        cout << u << ' ';
    cout << endl;

    return; 
}



void livelli(){
    // Simile all'ordinamento normale, ma prima di ricominciare a leggere la coda, aumenta il livello 
       
    Cronometro foo;  // un nome a caso, non importa

    queue<int> coda;
    vector<int> grado(Ntot, 0);  
    vector<vector<int>> livelli;     // ogni vettore contiene tutti i nodi di quel livello                
    
    // calcolo il grado (numero di archi entranti) di ogni nodo
    for (auto u = 0; u < Ntot; ++u) {
        for (const auto& arco : G[u])  {  
            int v = arco.first;      
            grado[v]++;
        }
    }


    // aggiungo le foglie alla coda 
    // le foglie sono i nodi senza archi entranti, ma comunque attivi
    for (auto u = 0; u < Ntot; ++u) {
            if (nodoAttivo[u]=true && grado[u] == 0)
                coda.push(u);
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

    if (visti != N) {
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

void callFunction(const string& funzione, const string& args){
    // Esegue la funzione richiesta

    if (funzione=="CREA")
        creaGrafoPesato(args);     // args è il filename

    else if (funzione=="getArchi")
        getArchi();
    else if (funzione=="getN")
        getN();
    else if (funzione=="getM")
        getM();
    else if (funzione=="getNtot")
        getNtot();
    else if (funzione=="getNodiAttivi")
        getNodiAttivi();

    else if (funzione=="addArco"){
        stringstream input(args);
        int u, v;
        double peso;
        input >> u >> v >> peso;
        addArco(u, v, peso);
    }
    else if (funzione=="delArco"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        delArco(u, v);
    }

    else if (funzione=="BFS")
        BFS(stoi(args));           // string to integer, it's the starting node


    else if (funzione=="delFoglieScansioni"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        delFoglieScansioni(u, v);
    }
    else if (funzione=="delFoglieCoda"){
        stringstream input(args);
        int u, v;
        input >> u >> v;
        delFoglieCoda(u, v);
    }
    else if (funzione=="addArcoRandom")
        addArcoRandom(stoi(args));
    else if (funzione=="addNodo")
        addNodo(args);
    else if (funzione=="setOrientato")
        setOrientato();
    else if (funzione=="ordineTopologico")
        ordineTopologico();
    else if(funzione=="livelli")
        livelli();
    else
        cout << "ERRORE: la funzione  " << funzione << "  non esiste" << endl;
    
    cout << "__END__\n" << std::flush;   // per far capire al notebook wuando smettere di leggere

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
        callFunction(funzione, args);


    }

    return 0;
}
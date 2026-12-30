# Progetto Informatica con Laboratorio: <br> Analisi, semplificazione e rappresentazione di reti elettriche

## Layout del progetto

Progetto-Informatica-con-Laboratorio/ <br>
├── README.md  <br>
├── backend.cpp <br>
├── backend <br>
├── frontend.ipynb <br>
└── dati/ <br>
&emsp; &emsp; ├── rurale_estratto.csv  <br>
&emsp; &emsp; └── ... <br>


nota: i dati e il programma compilato non sono caricati nella repository


---

## Backend 

linguaggio: C++ <br>


### Parametri
---

- Struttura del grafo

il grafo G è rappresentato tramite una lista di adiacenza G[u], che contiene gli archi che partono dal nodo u<br>
un elemento della lista di adiacenza è una dupla, con la forma `pair<int, double>`, e contiene (prossimo nodo, peso dell'arco) <br>
quindi il grafo G è un oggetto `vector<vector<pair<int, double>>>`


- Come individuare un nodo

ogni nodo è individuato da un id (numero intero, assegnati in modo consecutivo) e un nome (unico per ogni nodo)<br> 
`vector<string> nome`: vettore di stringhe, l'elemento k-esimo contiene il nome del nodo con id numero k<br> 
`unordered_map<string, int> id`: mappa che ha come chiave il nome di un nodo, e come valore il suo id<br>
`vector<bool> nodoAttivo`: vettore lungo N, per ogni id mi dice true se quel nodo è attivo, false se è cancellato  

- Parametri del grafo

**N**: numero di nodi attualmente nel grafo<br>
**Ntot**: numero di nodi totali, anche quelli cancellati perchè ormai isoalti (cioè, a che numero identificativo è arrivato)<br>
**M**: numero di archi nel grafo<br>
**orientato**: variabile bool, di default è false



### Funzioni
---


"errori" sono le occasioni in cui manda un messaggio di errore <br> 
cioè un messagio su stdout che inizia con "ERROR" 

============= Comunicazione backend e frontend =============

1. main<br>

legge l'input stream, dove riceve le istruzioni dal frontend <br> 
le passa a callFunction<br>
continua a leggere finchè non riceve EOF dal frontend (cioè quando il frontend chiude il processo)  

2. callFunction<br>

legge l'istruzione su cosa eseguire ricevuta dal frontend<br>
chiama la funzione corrispondente, e a seconda di quale è, gli passa i parametri in modo adatto<br>
cioè, separa nei whitespace e trasforma ogni parametro in int o string<br>
errore: la funzione richiesta non esiste

============= Lettura parametri del grafo =============

nota: per leggere le cose devo stamparle su stdout, perchè è lì che legge il frontend

1. getArchi<br>

stampa gli arhi della lista di adiancenza, uno per riga, con struttura "nodo1 nodo2 peso"<br>
se il grafo è non orientato, stampa solo gli archi dove nodo1 ha id minore di nodo2, per evitare di stamparli tutti due volte<br>

2. getN, getNtot, getM

stampato il parametro richiesto (spiegato sopra)

3. getNodiAttivi

stampa il vettore richiesto, con gli elementi separati da un whitespace  

============= Modifica grafo =============


1. addNodo

input: il nome del nodo<br>
output: l'id del nuovo nodo<br>
aggiunge una entry al dizionario `id` e al vettore `nome`, scegliendo come identificatore il minimo intero non ancora non in uso<br>
poi aumenta N e Ntot, e aggiunge true in fondo a nodoAttivo (nell'elemento che si riferisce a questo nodo)<br>
errore: nome del nodo è già in uso

2. delNodo

input: l'id del nodo<br> 
diminuisce N (in numero di nodi attivi)<br>
setta false come valore di quel nodo in nodoAttivo<br>
NOTA!!!: per ora, funziona solo con i grafi NON orinetati, perchè considera cancellati i nodi che ricevono solo, ma da cui non aprtono archi

3. addArco

input: nodo1, nodo2 (i due nodi tra cui fare l'arco)
se non esiste già un arco tra u e v, lo aggiunge alla lista di adiacenza <br>
se esiste già, non lo sovrascrive, dà solo errore<br>
ritorna true o false per indicare se l'arco è stato aggiunto o no<br>
errore: arco già esistente

4. delArco

input: nodo1, nodo2 (i due nodi tra cui cancellare l'arco)
percorre la lista di adiacenza, e se trova un arco tra questi due, lo cancella, qualunque sia il suo peso<br>
poi controlla se qualcuno dei due nodi è rimasto isolato: se sì, lo aggiunge a nodiCancellati e diminusice N<br>
errore: arco non esiste

5. setOrientato

cambia la var orientato a True<br>
e raddoppia M, perchè ora conto gli archi in entrambe le direzioni

6. addArcoRandom  

input: il numero di archi da aggiungere<br>
utilizza uno pseudo-random generator per generare 3 numeri:<br>
2 numeri interi compreso tra 0 e Ntot-1 (cioè gli estremi dell'arco)<br>
1 numero reale compreso tra 0 e 1 (cioè il peso dell'arco)<br>
poi chiama addArco per aggiungere un arco con queste caratteristiche<br>
nota!!!: per ora non controlla che i nodi scelti siano in uso, potrebbe anche sceglierne uno cancellato

============= Genera grafo =============

1. creaGrafoPesato

input: indirizzo di un file CSV, in cui ogni riga ha la forma "nodo;nodo;peso", e la prima riga è un header <br>
crea il grafo con le liste di adiacenza, come spiegato sopra<br>
agisce chiamando le funzioni già definite sopra, addNodo e addArco, per ogni linea del file
errore: il file non si apre / non esiste


============= Visita =============

1. BFS 

input: s, il nodo di partenza per la visita<br>
fa una visita BFS sul grafo, usando una coda che inializzo col nodo s<br>
un nodo è segnato visitato quando lo aggiungo alla coda (così non lo agigungo più)<br>
ad ogni step, prendo il primo nodo della coda e ci appendo tutto i suoi vicini non ancora visitati<br> 
stampa l'ordine dei nodi visitati, gli archi usati, e dice se il grafo è connesso<br> 
inoltre, crea gli array: <br>
`bool visitato`: cioè, se appartiene alla parte connessa a s<br>
`int distanza_da_s`: numero di archi da attraversare, NON è contato il perso degli archi, non mi interessa il cammino più breve<br>
`int padreBFS` : il nodo precedente nel cammino BFS

=========== SEMPLIFICAZIONE COMBINATORIA ==============


1. cancellaFoglieScansioniRipetute 

input: i due nodi terminali nodoIn e nodoOut<br>
cosa fa: trova le foglie non terminali del grafo (cioè esclusi nodoIn e nodoOut)<br>
fai una scansione di tutti i nodi<br> 
se ne trovo uno con lista di adiacenza con un solo elemento, e che non sia un nodo terminale, è una foglia<br>
quindi cancello il suo unico arco, e segno una flag che mi dice di ricominciare la scansione dopo averla finita<br>
cioè, la scansione va ricominciata finchè non la completo senza trovare nessuna nuova foglia<br>
nota!!!: questo funziona solo per grafi non orientati

2. cancellaFoglieCoda<br>  

input: i due nodi terminali nodoIn e nodoOut<br>
cosa fa: trova le foglie non terminali del grafo (cioè esclusi nodoIn e nodoOut)<br>
fa una scansione di tutti i nodi, trova le foglie e le mette in una coda<br> 
prendi la prima foglia dalla coda, cancella il suo arco e controlla se il suo vicino adesso è una foglia: se sì, lo aggiunge alla coda<br>
poi continua con il prossimo elemento della coda, finchè non è vuota
nota!!!: questo funziona solo per grafi non orientati


=========== ORDINE TOPOLOGICO ==============

1. ordineTopologico<br>

calcolo il grado entrante (numero di archi entranti) per ogni nodo, leggendo la lista dia diacenza<br>
creo una coda e ci aggiungo le foglie, cioè i nodi che non hanno archi entranti (ma che sono nodi attivi)<br> 
prendo il primo nodo dalla coda, lo aggiungo all'ordinamento, e abbasso di uno il grado dei suoi vicini (ripeto finchè la coda non è vuota)<br>

2. livelli<br>

dispone i nodi nei livelli<br>
simile all'ordine topologico, ma si segna quanti elementi ci sono all'inizio nella coda, e quelli vanno tutti nel livello 0<br>
dopo aver esaminati tutti questi nodi e acmbiano i gradi dei loro vicini, si segna quanti nodi ci sono adesso nella coda, e questi vanno tutti nel livello 1, eccetera


### Cronometrare gli algoritmi:
---
ho creato una classe Cronometro

- come è fatta:

ha solo 2 metodi<br>
creazione: prende il tempo corrente<br>
distruzione: prende il tempo corrente, gli sottrae quelli di creazione e stampa su stdout il risultato

- come la uso: 

istanzio un oggeto cronoetro all'inizio delle funzioni che voglio cronometrare (cioè gli algoritmi: BFS, riduzione combinatoria, livelli...)<br>
quando la funzione finsice, il cronometro viene distrutto e mi dice il tempo

- eccezione:

la semplificazione elettrica è gestita da python, perchè è lui che comunica quali archi cancellare, dopo aver risolto il sistema<br>
quindi quella è cronometrara dal frontend, non dal backend


## Frontend

linguaggio: python su un Jupyter notebook <br> 

### Funzioni
---

Come implementare i grafi: <br>
Ho creato una classe Grafo, le cui istanze sono processi del backend<br>
i suoi metodi mi permettono di modificare il grafo (comunicando col backend), o di eseguirci operazioni nel frontend, come risolvere il problema lineare associato

Nomi delle funzioni: <br> 
le funzioni per comunciare con c++ hanno i nomi scritti in camelCase anche su python (così hanno lo stesso nome in entrambi i file)<br>
le funzioni che esistono solo su python, tipo quelle per risolvere i problemi lineari, hanno i nomi in snake_case 

=========== Operazioni sul grafo (Comunicazione col backend) ==============


1. `__init__` <br>
input: il file csv col grafo da creare<br >
instaura la connessione col backend, e usa il comando di creazione del grafo<br>

2. close<br> 
chiude il processo (manda EOF a c++)

3. call<br>
input: il comando da eseguire
manda il comando al backend su stdin<br> 
restituisce la risposta ricevuta su stdout, rilevando la presenza del marcatore di fine o di errori<br>

4. comandi per eseguire operazioni sul grafo: <br>
read(), addArco()... sono applicazioni di call() per specifici comandi<br>
le ho scritte per farmi restituire i valori in variabili appropriate (int, bool array) invece che come stringa unica<br> 

=========== Risoluzione sistema lineare associato ==============


1. crea_sistema<br>

1- crea la matrice dei coefficienti L e il vettore dei termini noti b<br>
2- riduce il sistema, mantenendo solo i nodi attivi (cioè, cancella righe e colonne, sennò la matrice L è singolare)<br> 
3- Fissa a zero il potenziale di nodo_out (in modo da fissare una soluzione unica)<br>

2. risolvi_sistema<br>

1- risolve con `np.linalg.solve`<br>
2- ricrea il vettore dei potenziali completo x, mettendo nan ai nodi ai quali, durante le semplificazioni, ho tolto tutti gli archi<br>
3- dà in output voltaggio di ogni nodo e resistenza tra nodi di input e

3. calcola_correnti<br>

input: voltaggio di ogni nodo<br>
dopo aver risolto il sistema, calcola la corrente su ogni arco<br>


=========== Semplificazioni ==============

1. Semplificazione elettrica (classificazione degli archi)<br>
input: x, il vettore dei potenziali<br>
calcolo la corrente su ogni arco, e vedo se è minore di un valore specifico (spiegato nel notebook, una frazione di $I_{in}$)<br>
se sì, quell'arco non ha corente, posso rimuoverlo, quindi usa la funzione rimuoviArco (lo rimuovo direttamnte dal backend)<br>

2. Semplificazione combinatoria<br>
input: nodi di input e output<br>
fa eseguire al backend la cancellazione delle foglie tramite il metodo della coda (spiegato sopra)

=========== Strategie ==============

le due strategie che mi chiede di confrontare<br>

1. Strategia A - diretta

1- sistema completo<br>
2- classificazione archi<br>

2. Strategia B - ibrida

1- semplificazione combinatoria<br>
2- sistema ridotto<br>
3- classificazione archi<br>

3. Confronto grafi

questo non è un metodo della classe grafi, ma prende in input due oggetti di tipo Grafo<br>
legge i due grafi e per ognuno salva gli archi in un set (ignorando il peso)<br>
poi, controlla le intersezioni tra set per vedere se i grafi coincidono: <br>
se sì, dice solo che coincidono<br>
se no, divide gli archi tra quelli in comune, solo nel primo, o solo nel secondo



=========== Ordinamento ==============

1. orienta<br>
nel backend, cambia la variabile ordinato a true (così posso ancellare gli archi in una sola direzione)<br>
calcola la corrente su ogni arco e cancella l'arco nella direzione sbagliata

2. livelli <br>
chiama semplicemente la funzione livelli del c++


3. ordine potenziali<br>
la coordinata di ogni nodo è x[nodo]-x[nodo_out]<br
cioè, sta settanfo a 0 il potenziale di nodo_out


## Comunicazione front e backend


- frontend:<br> 

1- avvia il backend come processo, tramite `subprocess` <br> 
2- invia un comando al backend tramite stdin<br> 
3- legge le righe scritte dal backend su sdout fino al marcatore `__END__`<br>
e le restituisce come lista (ogni riga è un elemento)<br>
ma ,se una riga inizia con ERROR, raise un <br> 
4- ripete dalla 2 finchè non chiudo il canale di stdin, il che manda un EOF al backend

- backend: <br>  

1- il main contiene un ciclo while che legge continuamente stdin<br> 
2- quando riceve qualcosa, lo passa alla funzione callFunction(), che legge il nome della funzione e chiama quella corrispodente, passandogli anche adeguatamente i parametri<br>
se non riconosce il nome della funzione, mi dà un messaggio di errore su cerr<br>
3- prima di ritornare al main, callFnction() manda su stdout il marcatore `__END__`, per segnalare al frontend che ha finito di mandare dati ed è di nuovo in ascolto<br>
4- quando legge EOF su stdin (cioè quando il frontend chiude il canale), il processo termina

- nota: <br>

all'inizio avevo usato `communicate()`, ma poi l'ho sostituito con `.stdin.write(...)`e `flush()`<br>
così la memoria del backend persiste, posso mandare diversi comandi senza dover ricreare il grafo (utile ad esempio per modificare gli archi)<br>


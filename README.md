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
linguaggio: script C++ <br>

1. main<br>
ascolta l'input stream, passa le istruzioni ricevute dal frontend al functionCaller<br>
spiegata meglio alla sezione sulla comunicazione tra backend e frontend

2. functionCaller<br>
identifica dalla mnemonica la funzione da eseguire, le passa i parametri<br>
spiegata meglio alla sezione sulla comunicazione tra backend e frontend
errori: la mnemonica usata non esiste

3. creaGrafoPesato<br>
input: indirizzo di un file CSV, in cui ogni riga ha la forma "nodo;nodo;peso", e la prima riga è un header <br>
cosa fa: crea un grafo con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>` <br> 
ogni dupla contiene un ramo di circuito `(prossimo nodo, resistenza)` <br> 
funzionamento: ogni nodo viene rinominato con un numero intero progressivo <br> 
la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id) <br> 
errori: il file non si apre / non esiste

4. leggiGrafoPesato<br> 
cosa fa: stampa la dimensione nella prima riga, e poi un arco in ogni riga, in modo "nodo1 nodo2 resistenza"<br>
funzionamento: percorre la lista di adiacenza, e stampa solo gli archi dove l'identificatore di nodo1 è minore di quello di nodo2 (per evitare di stamparli due volte nei grafi non orientati)

5. aggiungiArco<br>
input: i due nodi tra cui fare l'arcoz<br>
cosa fa: se non esiste già un arco tra u e v, lo aggiunge alla lista di adiacenza <br>
se esiste già, non lo sovrascrive, dà solo errore<br>
ritorna true o false per indicare se l'arco è stato aggiunto o no<br>
errori: arco già esistente

6. rimuoviArco <br>
input: i due nodi tra cui rimuovere l'arco<br>
cosa fa: rimuove l'arco <br>
funzionamento: percorre la lista di adiacenza, e se trova un arco tra questi due, lo cancella, qualunque sia il suo peso<br>
errore: arco non esiste

7. aggiungiNodo<br>
input: il nome del nodo<br>
cosa fa: aggiunge un nodo al grafo<br>
funzionamento: aggiunge una entry al dizionario e al vettore che mappano nome e identificatore dei nodi, scegliendo come identificatore il minimo intero non ancora non in uso<br>
errore: nome del nodo è già in uso

8. BFS <br> 
input: il nodo da cui partire<br>
cosa fa: crea due vettori, uno con la distanza di ogni nodo dal nodo di partenza, l'altro col predecessore nella BFS <br>
stampa l'ordine delle visite, il numero di nodi raggiunti, e se è connesso <br>
funzionamento: usa una queue, che inizializzo col nodo di partenza <br> 
un nodo viene marcato come visitato quando viene aggiunto alla queue la prima volta (così non lo aggiungo più volte) <br>
ad ogni step, prendo il primo valore dalla queue e ci appendo tutto i suoi vicini non ancora visitati<br> 
nota: NON dà i cammini minimi

9. cancellaFoglieScansioniRipetute <br> 
input: i due nodi terminali nodoIn e nodoOut<br>
cosa fa: trova le foglie non terminali del grafo (cioè esclusi nodoIn e nodoOut)<br>
funzionamento: fai una scansione di tutti i nodi<br> 
se ne trovo uno con lista di adiacenza con un solo elemento, e che non sia un nodo terminale, è una foglia<br>
quindi cancello il suo unico arco, e segno una flag che mi dice di ricominciare la scansione dopo averla finita<br>
cioè, la scansione va ricominciata finchè non la completo senza trovare nessuna nuova foglia

10. cancellaFoglieCoda<br>  
input: i due nodi terminali nodoIn e nodoOut<br>
cosa fa: trova le foglie non terminali del grafo (cioè esclusi nodoIn e nodoOut)<br>
funzionamento: fa una scansione di tutti i nodi, trova le foglie e le mette in una coda<br> 
prendi la prima foglia dalla coda, cancella il suo arco e controlla se il suo vicino adesso è una foglia: se sì, lo aggiunge alla coda<br>
poi continua con il prossimo elemento della coda, finchè non è vuota

11. generaRetePseudocasuale<br>
input: il numero di archi da aggiungere<br>
cosa fa: aggiunge il numero di archi richiesto ad una rete esistente, senza aggiungere altri nodi <br>
funzionamento: usando un generatore pseudocasuale, genera due numeri tra 0 e N-1 (i nodi) e un numero tra 0 e 1 (il peso), seguendo una distribuzione uniforme<br>
controlla se un arco tra questi due nodi esiste già, sennò lo aggiunge<br>

12. diventaOrientato<br>
cambia la variabile orientato da false a true (di default, è false)<br>
così, da ora in poi posso cancellare solo una direzione degli archi<br>

13. ordineTopologico<br>
calcolo il grado (numero di archi entranti) per ogni nodo<br>
creo una coda e ci aggiungo i nodi che non hanno archi entranti, a hanno archi uscenti (cioè le foglie, ma traslasciando i nodi isolati che ho isolato durante le semplificazioni)<br>
prendo il primo nodo dalla coda, lo aggiungo all'ordinamento, e abbasso di uno il grado dei due vicini (ripeto finchè la coda non è vuota)<br>

13. livelli<br>
dispone i nodi nei livelli<br>
simile all'ordine topologico, ma si segna quanti elementi ci sono all'inizio nella coda, e quelli vanno tutti nel livello 0<br>
dopo aver esaminati tutti questi nodi e acmbiano i gradi dei loro vicini, si segna quanti nodi ci sono adesso nella coda, e questi vanno tutti nel livello 1, eccetera

"errori" sono le occasioni in cui manda un messaggio di errore <br> 
cioè un messagio su stdout che inizia con "ERROR" 


#### Cronometrare gli algoritmi:<br>
ho creato una classe Cronometro

come è fatta: <br>
ha solo 2 metodi<br>   
creazione: prende il tempo corrente<br>  
distruzione: prende il tempo corrente, gli sottrae quelli di creazione e stampa su stdout il risultato<br>  

come la uso: <br>
istanzio un oggeto cronoetro all'inizio delle funzioni che voglio cronometrare (cioè gli algoritmi: BFS, riduzione combinatoria, livelli...)<br>
quando la funzione finsice, il cronometro viene distrutto e mi dice il tempo

eccezione:<br>
la semplificazione elettrica è gestita da python, perchè è lui che comunica quali archi cancellare, dopo aver risolto il sistema<br> 
quindi quella è cronometrara dal frontend, non dal backend

---

## Frontend

linguaggio: python su un Jupyter notebook <br> 

come funziona: <br>
Ho creato una classe Grafo, le cui istanze sono processi del backend<br>
i suoi metodi mi permettono di modificare il grafo (comunicando col backend), o di eseguirci operazioni nel frontend, come risolvere il problema lineare associato

1. Operazioni sul grafo (Comunicazione col backend)

- `__init__` <br>
input: il file csv col grafo da creare<br >
instaura la connessione col backend, e usa il comando di creazione del grafo<br>

- close<br> 
chiude il processo

- esegui<br>
input: il comando da eseguire
manda il comando al backend su stdin<br> 
restituisce la risposta ricevuta su stdout, rilevando la presenza del marcatore di fine o di errori<br>

- comandi per eseguire operazioni sul grafo: <br>
read(), addArco()... sono applicazioni di esegui(), per specifici comandi usati spesso

2. Risoluzione sistemi lineari

- risolvi<br>
1- crea la matrice dei coefficienti L e il vettore dei termini noti b<br>
2- Fissa a zero il potenziale di nodo_out (in modo da fissare una soluzione unica)<br>
3- cancella eventuali righe e colonne nulle (causate da semplificazioni effettuate in precedenza), sennò la matrice L è singolare<br>
4- risolve con `np.linalg.solve`<br>
e ricrea il vettore dei potenziali completo x, mettendo nan ai nodi ai quali, durante le semplificazioni, ho tolto tutti gli archi<br>
5- dà in output voltaggio di ogni nodo e resistenza tra nodi di input e

- calcola_correnti<br>
input: voltaggio di ogni nodo<br>
dopo aver risolto il sistema, calcola la corrente su ogni arco<br>

3. Semplificazioni

- Semplificazione elettrica (classificazione degli archi)<br>
input: x, il vettore dei potenziali<br>
calcolo la corrente su ogni arco, e vedo se è minore di un valore specifico (spiegato nel notebook, una frazione di $I_{in}$)<br>
se sì, quell'arco non ha corente, posso rimuoverlo, quindi usa la funzione rimuoviArco (lo rimuovo direttamnte dal backend)<br>

- Semplificazione combinatoria<br>
input: nodi di input e output<br>
fa eseguire al backend la cancellazione delle foglie tramite il metodo della coda (spiegato sopra)

4. Strategie

le due strategie che mi chiede di confrontare<br>
misuro anche il tempo necessatrio, con la librera time()<br>

- Strategia A - diretta

1- sistema completo<br>
2- classificazione archi<br>

- Strategia B - ibrida

1- semplificazione combinatoria<br>
2- sistema ridotto<br>
3- classificazione archi<br>

5. Confronto grafi

questo non è un metodo della classe grafi, ma prende in input due oggetti di tipo Grafo<br>
legge i due grafi e per ognuno salva gli archi in un set (ignorando il peso)<br>
poi, controlla le intersezioni tra set per vedere se i grafi coincidono: <br>
se sì, dice solo che coincidono<br>
se no, divide gli archi tra quelli in comune, solo nel primo, o solo nel secondo


6. Ordinamento<br>

- orienta<br>
nel backend, cambia la variabile ordinato a true (così posso ancellare gli archi in una sola direzione)<br>
calcola la corrente su ogni arco e cancella l'arco nella direzione sbagliata

- ordine potenziali<br>
cla coordinata di ogni nodo è x[nodo]-x[nodo_out]<br
cioè, sta settanfo a 0 il potenziale di nodo_out

---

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
2- quando riceve qualcosa, lo passa alla funzione functionCaller(), che legge la mnemonica e usa la funzione corretta, passandogli anche adeguatamente i parametri<br>
se non riconosce la mnemonica, mi dà un messaggio di errore su cerr<br>
3- quando ritorna al main, prima di ricominciare ad ascoltare l'input, manda su stdout il marcatore `__END__`, per segnalare al frontend che ha finito di mandare dati ed è di nuovo in ascolto
4- quando legge EOF su stdin (cioè quando il frontend chiude il canale), il processo termina

- nota: <br>

all'inizio avevo usato `communicate()`, ma poi l'ho sostituito con `.stdin.write(...)`e `flush()`<br>
così la memoria del backend persiste, posso mandare diversi comandi senza dover ricreare il grafo (utile ad esempio per modificare gli archi)<br>


- Struttura dei comandi

il frontnd manda una mnemonica (ispirata all'assembly) composta da: <br>
1- nome della funzione, in maiuscolo <br> 
2- argomenti, separati da uno spazio <br>  

mnemonica | funzione usata nel backend 
---|---
CREATE <filename> |  creaGrafoPesato
READ | leggiGrafoPesato
DEL-ARCO <nodo1> <nodo2> | rimuoviArco
ADD-ARCO <nodo1> <nodo2> <peso> | aggiungiArco
ADD-ARCO-RANDOM <n> | generaRetePseudocasuale
ADD-NODO <nome> | aggiungiNodo
DEL-FOGLIE-SCANSIONI <nodo_in> <nodo_out> | cancellaFoglieScansioniRipetute
DEL-FOGLIE-CODA <nodo_in> <nodo_out> | cancellaFoglieCoda

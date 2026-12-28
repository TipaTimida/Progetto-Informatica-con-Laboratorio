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
identifica dalla mnemonica la funzione da eseguire e passa i parametri<br>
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


"errori" sono le occasioni in cui manda un messaggio di errore su stderr  

---

## Frontend
linguaggio: python su un Jupyter notebook <br> 
cosa fa: genera le istanze, risolve i sistemi lineari

1. Risoluzione sistema lineare input: il file csv che contiene il circuito da risolvere, e i nodi di input e output <br>
cosa stampa: il voltaggio ad ogni nodo, la resistenza equivalente tra i due nodi <br>
funzionamento: tramite la creazione del grafo, ottengo i dati per costruire la matrice L (spiegato nel notebook) <br>
la riduco fissando a 0 il potenziale del nodo di output <br> 
poi cancello le righe e colonne con tutti 0, sennò la matrice è singolare e non posso risolvere<br>
risolvo con `np.linalg.solve`<br>
infine ricreo il vettore dei potenziali con i nomi originali dei nodi


2. Semplificazione elettrica<br> 
dopo aver risolto il sistema, controlla per ogni arco se il voltaggio due due nodi è uguale<br>
se sì, quell'arco non ha corente, posso rimuoverlo -> cioè modifico le liste di adiacenza nel backend<br>
poi risolvo il nuovo grafo<br>
poi elimino i nodi sconnessi con quello di partenza e risolvo il nuovo grafo<br> test: l'ho provato sul grafo dato come esempio nel testo dell'esame, e funziona

3. Semplificazione combinatoria<br>
per la ricerca delle foglie, ho implementato sia il metodo di scansioni ripetute che della coda<br>
nel notebook è spiegata la complessità di entrambi

---

## Comunicazione front e backend


- frontend:<br> 

1- avvia il backend come processo, tramite `subprocess` <br> 
2- invia un comando al backend tramite stdin<br> 
3- legge le righe scritte dal backend su stdout fino al marcatore `__END__`<br>
e le restituisce come lista (ogni riga è un elemento)<br>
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

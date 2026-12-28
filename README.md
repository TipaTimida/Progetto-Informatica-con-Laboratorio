# Progetto Informatica con Laboratorio: <br> Analisi, semplificazione e rappresentazione di reti elettriche

## Layout del progetto

Progetto-Informatica-con-Laboratorio/ <br>
├── README.md  <br>
├── backend.cpp <br>
├── backend       &emsp; &emsp;   # creato con g++  <br>
├── frontend.ipynb <br>
└── dati/ <br>
&emsp; &emsp; └── rurale_estratto.csv  <br>

nota: i dati non sono caricati nella repository


---

## Backend 
linguaggio: script C++ <br>

1. main<br>
è continuamente in ascolto dell'input stream per istruzioni da parte del frontend

2. functionCaller<br>
a seconda della funzione che voglio eseguire, isola e passa i parametri

3. CREATE = creaGrafoPesato<br>
input: indirizzo di un file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header <br>
cosa crea: crea un grafo con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>` <br> ogni dupla contiene un ramo di circuito `(prossimo nodo, resistenza)`
cosa stampa: l'input file, ma con gli identificatori al posto dei nomi dei nodi, e la dimensione <br>
funzionamento: ogni nodo viene rinominato con un numero intero progressivo <br> la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id) <br> 
test: stampa un file, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi
nota: prima si chiamava LeggiGrafo, gli ho cambiato nome per non confonderlo con LeggiLista

4. READ = leggiGrafo<br>
scrive nell'output stream la dimensione del grafo e stampa ogni arco, leggendo la lista di adiancenza, in modo (nodo1, nodo2, resistenza) 

5. ADD-ARCO = aggiungiArco<br>
aggiunge un arco alla lista di adiacenza
per ora funziona solo con nodi già esistenti
non mi serve ancora, ma già che c'era l'ho aggiunto

6. DEL-ARCO = rimuoviArco<br>
rimuove un arco alla lista di adiacenza

7. BFS = visita BFS <br> 
input: l'identificatore del nodo iniziale  <br>
cosa crea: due vettori, uno con la distanza di ogni nodo dal nodo iniziale, l'altro col predecessore nella BFS <br>
cosa stampa: l'ordine delle visite, il numero di nodi raggiunti, e se è connesso <br>
funzionamento: ho usato una queue <br> 
un nodo viene marcato come visitato quando viene aggiunto alla queue la prima volta (così non lo aggiungo più volte) <br>
nota: NON dà i cammini minimi <br> 
test: eseguilo sul grafo rurale_estratto, deve dire che è connesso

8. DEL-FOGLIE-SCANSIONE: cerca (e poi cancella) le foglie tramite scansioni ripetute<br>
fai una scansione di tutti i nodi<br> 
se ne trovo uno con lista di adiacenza con un solo elemento, e che non sia un nodo terminale, è una foglia<br>
quindi la cancello e segno una flag che mi dice di ricominciare la scansione dopo averla finita<br>
cioè, la scansione av ricominciata finchè non la completo senza trovare nessuna nuova foglia

9. DEL-FOGLIE-CODA: cerca (e poi cancella) le foglie tramite una coda<br>
fai una scansione di tutti i nodi, trova le foglie e mettile in una coda<br> 
prendi la prima foglia dalla coda, cancella il suo arco e controlla se il suo vicino adesso è una foglia: se sì aggiungilo alla coda<br>
poi continua con il prossimo elemento della coda, finchè non è vuota

10. ADD-NODO: aggiunge un nodo al grafo 

11. genera rete pseudocasuale<br>
usando un generatore pseudocasuale, genera due numeri tra 0 e N-1 (i nodi) e un numero tra 0 e 1 (il peso) seguendo una distribuzione uniforme<br>
controlla se un arco tra questi due nodi esiste già, sennò lo aggiunge<br>
prende in input il numero di archi che oglio aggiugnere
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

- frontend: comunica con il backend tramite subprocess<br>
creo una connessione persistente, posso continuare a inviare comandi finchè non la chiudo dal frontend<br> 
ho sostituito  `communicate()` con `.stdin.write(...)`e `flush()`, così la memoria dello script c++ persiste, posso mandare diversi comandi senza dover ricreare il grafo (saà utile in futuro per modificare i suoi archi)<br>
leggo la risposta al miocomando sull'output stream, finchè non vedo uno specifico messagio di chiusura, `___END___`, che significa che la isposta è finita<br>

- backend: è costantemente in ascolto sull'input stream <br>
riceve dal frontend il comando con la funzione da eseguire e gli argomenti <br>
esegue le operazioni richieste, e stampa i risultati su stdout e stderr

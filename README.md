# Progetto Informatica con Laboratorio: <br> Analisi, semplificazione e rappresentazione di reti elettriche

## Layout del progetto

Progetto-Informatica-con-Laboratorio/ <br>
├── README.md  <br>
├── backend.cpp <br>
├── backend       &emsp; &emsp;   # creato con g++  <br>
└── dati/ <br>
&emsp; &emsp; └── rurale_estratto.csv  <br>

nota: i dati non sono caricati nella repository


---

## Backend 
linguaggio: script C++ <br>

1. main
è continuamente in ascolto dell'input stream per istruzioni da parte del frontend

2. functioCaller
a seconda della funzione che voglio eseguire, isola e passa i parametri<br>
prima usavo un dizionario, ma è scomodo perchè ogni funzione richiede parametri diversi

3. CREATE = creaGrafoPesato  
input: indirizzo di un file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header <br>
cosa crea: crea un grafo con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>` <br> ogni dupla contiene un ramo di circuito `(prossimo nodo, resistenza)`
cosa stampa: l'input file, ma con gli identificatori al posto dei nomi dei nodi, e la dimensione <br>
funzionamento: ogni nodo viene rinominato con un numero intero progressivo <br> la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id) <br> 
test: stampa un file, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi
nota: prima si chiamava LeggiGrafo, gli ho cambiato nome per non confonderlo con LeggiLista

4. READ = leggiGrafo
scrive nell'output stream la dimensione del grafo e stampa ogni arco, leggendo la lista di adiancenza, in modo (nodo1, nodo2, resistenza) 

5. BFS = visita BFS <br> 
input: l'identificatore del nodo iniziale  <br>
cosa crea: due vettori, uno con la distanza di ogni nodo dal nodo iniziale, l'altro col predecessore nella BFS <br>
cosa stampa: l'ordine delle visite, il numero di nodi raggiunti, e se è connesso <br>
funzionamento: ho usato una queue <br> 
un nodo viene marcato come visitato quando viene aggiunto alla queue la prima volta (così non lo aggiungo più volte) <br>
nota: NON dà i cammini minimi <br> 
test: eseguilo sul grafo rurale_estratto, deve dire che è connesso


---

## Frontend
linguaggio: python su un Jupyter notebook <br> 
cosa fa: genera le istanze, risolve i sistemi lineari

1. Risoluzione sistema lineare input: il file csv che contiene il circuito da risolvere, e i nodi di input e output <br>
cosa stampa: la resistenza equivalente tra i due nodi <br>
funzionamento: tramite la creazione del grafo, ottengo i dati per costruire la matrice L (spiegato nel notebook) <br>
poi la riduco fissando a 0 il potenziale di un nodo <br>
infine risolvo con `np.linalg.solve`

---

## Comunicazione front e backend

- frontend: comunica con il backend tramite subprocess<br>
creo una connessione persistente, posso continuare a inviare comandi finchè non la chiudo dal frontend<br> 
ho sostituito  `communicate()` con `.stdin.write(...)`e `flush()`, così la memoria dello script c++ persiste, posso mandare diversi comandi senza dover ricreare il grafo (saà utile in futuro per modificare i suoi archi)<br>
leggo la risposta al miocomando sull'output stream, finchè non vedo uno specifico messagio di chiusura, `___END___`, che significa che la isposta è finita<br>

- backend: è costantemente in ascolto sull'input stream <br>
riceve dal frontend il comando con la funzione da eseguire e gli argomenti <br>
esegue le operazioni richieste, e stampa i risultati su stdout e stderr

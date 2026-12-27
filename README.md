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

1. main
è continuamente in ascolto dell'input stream per istruzioni da parte del frontend

2. functioCaller
a seconda della funzione che voglio eseguire, isola e passa i parametri

3. CREATE = creaGrafoPesato  
input: indirizzo di un file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header <br>
cosa crea: crea un grafo con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>` <br> ogni dupla contiene un ramo di circuito `(prossimo nodo, resistenza)`
cosa stampa: l'input file, ma con gli identificatori al posto dei nomi dei nodi, e la dimensione <br>
funzionamento: ogni nodo viene rinominato con un numero intero progressivo <br> la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id) <br> 
test: stampa un file, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi
nota: prima si chiamava LeggiGrafo, gli ho cambiato nome per non confonderlo con LeggiLista

4. READ = leggiGrafo
scrive nell'output stream la dimensione del grafo e stampa ogni arco, leggendo la lista di adiancenza, in modo (nodo1, nodo2, resistenza) 

5. ADD = aggiungiArco
aggiunge un arco alla lista di adiacenza
per ora funziona solo con nodi già esistenti
non mi serve ancora, ma già che c'era l'ho aggiunto

6. REMOVE = rimuoviArco
rimuove un arco alla lista di adiacenza

7. BFS = visita BFS <br> 
input: l'identificatore del nodo iniziale  <br>
cosa crea: due vettori, uno con la distanza di ogni nodo dal nodo iniziale, l'altro col predecessore nella BFS <br>
cosa stampa: l'ordine delle visite, il numero di nodi raggiunti, e se è connesso <br>
funzionamento: ho usato una queue <br> 
un nodo viene marcato come visitato quando viene aggiunto alla queue la prima volta (così non lo aggiungo più volte) <br>
nota: NON dà i cammini minimi <br> 
test: eseguilo sul grafo rurale_estratto, deve dire che è connesso

8. REMOVE-UNCONNECTED = lasci solo la parte di grafico connessa ad un nodo specificato<br>
input: i due nodi di input e output<br>
cosa stampa: i nuovi indici dei nodi di input e output dopo aver eliminato i nodi non connessi<br>
funzionamento: tramite la BFS, trova tutti i nodi connessi a quello di input<br> 
se trova che il grafo è sconnesso, lo ricostruisce da capo, usando solo i nodi connessi<br>
cioè ricrea le liste di adiancenza, le corrispondenze indice-nome, la dimensione del grafo<br>
ho scelto di ricrearlo da capo invece di modificare quello esistente per evitare tanti shift, specialmente nel dizionario che collega nomi e indici


---

## Frontend
linguaggio: python su un Jupyter notebook <br> 
cosa fa: genera le istanze, risolve i sistemi lineari

1. Risoluzione sistema lineare input: il file csv che contiene il circuito da risolvere, e i nodi di input e output <br>
cosa stampa: il voltaggio ad ogni nodo, la resistenza equivalente tra i due nodi <br>
funzionamento: tramite la creazione del grafo, ottengo i dati per costruire la matrice L (spiegato nel notebook) <br>
poi la riduco fissando a 0 il potenziale del nodo di output <br>
infine risolvo con `np.linalg.solve`

2. Semplificazione elettrica<br> 
dopo aver risolto il sistema, controlla per ogni arco se il voltaggio due due nodi è uguale<br>
se sì, quell'arco non ha corente, posso rimuoverlo<br>
poi elimino i nodi sconnessi con quello di partenza e risolvo il nuovo grafo<br> test: l'ho provato sul grafo dato come esempio nel testo dell'esame, e funziona

---

## Comunicazione front e backend

- frontend: comunica con il backend tramite subprocess<br>
creo una connessione persistente, posso continuare a inviare comandi finchè non la chiudo dal frontend<br> 
ho sostituito  `communicate()` con `.stdin.write(...)`e `flush()`, così la memoria dello script c++ persiste, posso mandare diversi comandi senza dover ricreare il grafo (saà utile in futuro per modificare i suoi archi)<br>
leggo la risposta al miocomando sull'output stream, finchè non vedo uno specifico messagio di chiusura, `___END___`, che significa che la isposta è finita<br>

- backend: è costantemente in ascolto sull'input stream <br>
riceve dal frontend il comando con la funzione da eseguire e gli argomenti <br>
esegue le operazioni richieste, e stampa i risultati su stdout e stderr

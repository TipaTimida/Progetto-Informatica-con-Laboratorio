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

1. costruzione grafo (fatto in classe)  
input: indirizzo di un file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header <br>
cosa crea: crea un grafo con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>` <br> ogni dupla contiene un ramo di circuito `(prossimo nodo, resistenza)`
cosa stampa: l'input file, ma con gli identificatori al posto dei nomi dei nodi <br>
funzionamento: ogni nodo viene rinominato con un numero intero progressivo <br> la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id) <br> 
test: stampa un file, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi

2. visita BFS <br> 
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

1. Risoluzione sistema lineare
input: il file csv che contiene il circuito da risolvere, e i nodi di input e output<br>
cosa stampa: la resistenza equivalente tra i due nodi<br>
funzionamento: tramite la creazione del grafo, ottengo i dati per costruire la matrice L (spiegato nel notebook)<br> poi la riduco fissando a 0 il potenziale di un nodo<br>
infine risolvo con `np.linalg.solve`

---

## Comunicazione front e backend

- frontend: creata una funzione call() che si occupa di instaurare la comunicazione, creare e passare il comando, e leggere la risposta <br>
la comunicazione con il backend c++ è gestita con subprocess, e la lettura tramite stdout e stderr <br> 
il comando che manda al backend (ispirato dai comandi in bash) è una stringa in questa forma: "funzione path_file argomento"   

- backend: riceve il comando con funzione da chiamare, file su cui chiamarla e argomento <br> esegue le operazioni richieste, e stampa i risultati su stdout e stderr
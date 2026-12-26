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
linguaggio: script C++
cosa fa: 

1. prendere in input file (fatto in classe)
input: file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header
output: un grafo costruito con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>`, che contiene (prossimo nodo, valore resistenza)  
ogni nodo viene rinominato con un numero intero progressivo
la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id)
test: print un file letto, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi


2. visita BFS
input: l'identificatore del nodo iniziale 
output: crea due vettori, uno con la distanza di ogni nodo dal nodo iniziale, l'altro col predecessore nella BFS
inoltre, stampa l'ordine delle visite, il numero di nodi raggiunti, e mi dice se è connesso
per implementare la BSF ho usato una queue
un nodo viene marcato come visitato quando viene aggiunto alla coda la prima volta, così non lo aggiungo più volte
nota: NON dà i cammini minimi
test: eseguilo sul grafo rurale_estratto, deve dire che è connesso


---

## Frontend
linguaggio: python su un Jupyter notebook
cosa fa: genera le istanze, risolve i sistemi lineari
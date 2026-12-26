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
linguaggio: python su un Jupyter notebook
cosa fa: genera le istanze, risolve i sistemi lineari

---

## Comunicazione front e backend

- frontend: fa partire lo script c++ con subprocess, e legge su stdout e stderr <br>
il comando che manda al backend (ispirato dai comandi in bash) è una stringa in questa forma: "funzione path_file argomento"   

- backend: riceve funzione da chiamare, file su cui chiamarla e argomento <br> esegue le operazioni richieste, e stampa i risultati su stdout e stderr  
IMPORTANTE: <br>
per ora sto testando il passaggio solo del nome del file e dell'argomento, che sono i più facili <br>
dopo, testerò il passaggio anche del nome della funzione (adesso è inuile, qualunque cosa gli passo chiama sempre BFS)

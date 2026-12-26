# Progetto Informatica con Laboratorio
## Analisi, semplificazione e rappresentazione di reti elettriche

---

# Backend 
linguaggio: script C++
cosa fa: 

1. prendere in input file (fatto in classe)
input: file CSV, con ogni riga della forma "nodo;nodo;peso", e la prima riga è un header
output: un grafo costruito con le liste di adiacenza, cioè un oggetto `vector<vector<pair<int, double>>>`, che contiene (prossimo nodo, valore resistenza)  
ogni nodo viene rinominato con un numero intero progressivo
la corrispondenza tra nome originale e identificatore è salvata in un vettore (id -> nome) e una mappa (nome ->id)
test: print un file letto, controlla che i nuovi identificatori dei nodi corrispondano 1 a 1 con i vecchi

---

# Frontend
linguaggio: python su un Jupyter notebook
cosa fa: genera le istanze, risolve i sistemi lineari
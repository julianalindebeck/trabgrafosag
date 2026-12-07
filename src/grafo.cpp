#include <iostream>
#include "grafo.h"

using namespace std;

Grafo::Grafo(int n) {
    this->n = n;

    // cria vértices
    for (int i = 1; i <= n; i++)
        this->nos.emplace_back(i);

    // inicializa matriz com 0s
    this->inicializaMatriz();
}

int Grafo::getN() {
    return this->n;
}

void Grafo::inicializaMatriz() {
    matriz.resize(this->n, vector<int>(this->n, 0));
}

const vector<vector<int>>& Grafo::getMatriz() const {
    return matriz;
}

void Grafo::adicionaAresta(int v, int u) {
    if (v >= 1 && v <= n && u >= 1 && u <= n) {
        int i = v - 1;
        int j = u - 1;

        this->matriz[i][j] = 1;
        this->matriz[j][i] = 1;
    }
}

int Grafo::retornaGrau(int v) {
    int g = 0;

    for (int i = 0; i < this->n; i++) {
        if (this->matriz[v-1][i] == 1) g++;
    }

    return g;
}

// imprime grafo como:
// vértices (1, 2, 3)
// arestas (1 2, 2 3)
void Grafo::imprimeGrafo() {
    imprimeGrafo(cout);
}

void Grafo::imprimeGrafo(ostream& saida) {
    for (int i = 0; i < this->n; i++)
        saida << this->nos[i].getId() << '\n';

    for (int i = 0; i < this->n; i++) {
        for (int j = i + 1; j < this->n; j++) {
            if (this->matriz[i][j] == 1)
                saida << i + 1 << ' ' << j + 1 << '\n';
        }
    }
}

bool Grafo::verificaAresta(int v, int u){
    int i = v - 1;
    int j = u - 1;
    if(matriz[i][j] == 1){
        return true;
    }
    return false;
}
#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include "no.h"

using namespace std;

class Grafo {
    private:
        int n;
        vector<No> nos;
        vector<vector<int>> matriz;
    
    public:
        Grafo(int n);

        int getN();
        
        void inicializaMatriz();

        void adicionaAresta(int v, int u);

        int retornaGrau(int v);

        void imprimeGrafo();
        
        void imprimeGrafo(ostream& saida);

        const vector<vector<int>>& getMatriz() const;

        bool verificaAresta(int v, int u);

};

#endif
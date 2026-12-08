#ifndef SAIDA_H
#define SAIDA_H

#include <string>
#include <vector>
#include "grafo.h"

using namespace std;

void salvaGrafos(
    Grafo& grafoUsado,
    Grafo& resultadoGuloso,
    const vector<Grafo*>& resultadosRandomizados,
    const vector<float>& alfasRandomizados,
    Grafo& resultadoReativo,
    const string& caminho
);

#endif
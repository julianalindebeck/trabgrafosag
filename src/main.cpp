#include <iostream>
#include "grafo.h"
#include "leitor.h"
#include "guloso.h"
#include "guloso_randomizado.h"
#include "guloso_reativo.h"
#include "saida.h"
#include "csv.h"
#include "verificador.h"
#include <chrono>
#include <random>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

// funções auxiliares

int contaArestas(Grafo* grafo) {
    int somaGraus = 0;
    for (int vertice = 1; vertice <= grafo->getN(); vertice++) {
        somaGraus += grafo->retornaGrau(vertice);
    }
    return somaGraus / 2;
}

int contaFolhas(Grafo* grafo) {
    int folhas = 0;
    for (int vertice = 1; vertice <= grafo->getN(); vertice++) {
        if (grafo->retornaGrau(vertice) == 1) {
            folhas++;
        }
    }
    return folhas;
}

void imprimeResumo(const string& nome, Grafo* grafo) {
    cout << nome << "\n";
    cout << "Numero de vertices: " << grafo->getN() << "\n";
    cout << "Numero de arestas: " << contaArestas(grafo) << "\n";
    cout << "Numero de folhas: " << contaFolhas(grafo) << "\n\n";
}

int verificaSolucaoOuFalha(const string& nome, Grafo* grafo, Grafo* solucao, int valorReportado) {
    const ResultadoVerificacao resultado = verificaSolucao(grafo, solucao, valorReportado);

    if (!resultado.viavel || !resultado.verificaObjetivo) {
        throw runtime_error("Verificacao falhou: " + nome);
    }

    cout << "Verificacao " << nome << ": OK\n";
    return resultado.valorObjetivo;
}

int main(int argc, char* argv[]) {
    
    if (argc == 1) {
        cerr << "Informe o arquivo da instancia.\n";
        return 1;
    }

    const string instancia = argv[1];

    unsigned seedBase = argc > 2
        ? static_cast<unsigned>(stoul(argv[2])) : random_device{}();

    unsigned contadorSeed = 0;

    int execucoes = 10;

    // parâmetros para os algoritmos guloso randomizado e reativo
    vector<float> alfasRandomizados;
    vector<float> alfasReativas;
    int iteracoesRandomizado;
    int iteracoesReativas;
    int tamanhoBloco;

    
    // solicita parâmetros
    int quantidadeAlfasRandomizados;

    cout << "Quantos valores de alfa para o guloso randomizado? ";
    cin >> quantidadeAlfasRandomizados;

    if (!cin || quantidadeAlfasRandomizados <= 0) {
        cerr << "Entrada invalida.\n";
        return 1;
    }

    for (int i = 0; i < quantidadeAlfasRandomizados; i++) {
        float alfa;

        cout << "Digite o alfa " << i + 1 << " do randomizado: ";

        if (!(cin >> alfa)) {
            cerr << "Entrada invalida.\n";
            return 1;
        }

        alfasRandomizados.push_back(alfa);
    }

    int quantidadeAlfas;

    cout << "\nQuantos valores de alfa para o guloso reativo? ";
    cin >> quantidadeAlfas;

    if (!cin || quantidadeAlfas <= 0) {
        cerr << "Entrada invalida.\n";
        return 1;
    }

    for (int i = 0; i < quantidadeAlfas; i++) {
        float alfa;

        cout << "Digite o alfa " << i + 1 << " do reativo: ";

        if (!(cin >> alfa)) {
            cerr << "Entrada invalida.\n";
            return 1;
        }

        alfasReativas.push_back(alfa);
    }

    cout << "\nDigite o numero de iteracoes do guloso randomizado: ";
    cin >> iteracoesRandomizado;

    if (!cin || iteracoesRandomizado <= 0) {
        cerr << "Numero de iteracoes invalido.\n";
        return 1;
    }

    cout << "Digite o numero de iteracoes do guloso reativo: ";
    cin >> iteracoesReativas;

    if (!cin || iteracoesReativas <= 0) {
        cerr << "Numero de iteracoes invalido.\n";
        return 1;
    }

    cout << "Digite o tamanho do bloco do guloso reativo: ";
    cin >> tamanhoBloco;

    if (!cin || tamanhoBloco <= 0) {
        cerr << "Tamanho do bloco invalido.\n";
        return 1;
    }


    cout << "Seed base: " << seedBase << "\n\n";

    // carrega grafo da instância
    Grafo g = lerGrafo(instancia);
    int arestasInstancia = contaArestas(&g);
    imprimeResumo("Grafo carregado", &g);

    // guarda as melhores soluções de cada algoritmo
    Grafo* melhorGulosoAG = nullptr;
    vector<Grafo*> melhoresRandomizados;
    Grafo* melhorReativoAG = nullptr;

    // guloso normal
    Guloso* guloso = new Guloso();
    double somaTempoGuloso = 0;
    int melhorGuloso = -1;

    // executa o algoritmo guloso normal várias vezes
    for (int i = 0; i < execucoes; i++) {
        unsigned seed = seedBase + contadorSeed++;

        chrono::steady_clock::time_point inicio = chrono::steady_clock::now();

        Grafo* g2 = guloso->geraAGMaxFolhas(&g);

        double tempoGuloso = chrono::duration<double, milli>(chrono::steady_clock::now() - inicio).count();

        const int folhasGuloso = verificaSolucaoOuFalha("Guloso", &g, g2, contaFolhas(g2));

        somaTempoGuloso += tempoGuloso;

        registraResultado(
            instancia, g.getN(), arestasInstancia,
            "Guloso", "", -1, -1,
            seed, tempoGuloso, folhasGuloso
        );

        if (folhasGuloso > melhorGuloso) {
            melhorGuloso = folhasGuloso;

            delete melhorGulosoAG;
            melhorGulosoAG = g2;
        } else {
            delete g2;
        }
    }

    cout << "Melhor guloso (numero de folhas): " << melhorGuloso << "\n";
    cout << "Tempo medio guloso: " << somaTempoGuloso / execucoes << " ms\n\n";

    // guloso randomizado
    GulosoRandomizado* guloso_randomizado = new GulosoRandomizado();

    for (float alfa : alfasRandomizados) {

        double somaTempoRandomizado = 0;
        double somaFolhasRandomizado = 0;
        int melhorRandomizado = -1;
        Grafo* melhorSolucaoAlfa = nullptr;

        // executa 10 vezes para cada valor de alfa
        for (int i = 0; i < execucoes; i++) {
            unsigned seed = seedBase + contadorSeed++;
            mt19937 generator(seed);

            double mediaRandomizado = 0;

            chrono::steady_clock::time_point inicio = chrono::steady_clock::now();

            Grafo* g3 = guloso_randomizado->geraAGMaxFolhas(
                &g, alfa, iteracoesRandomizado,
                generator, &mediaRandomizado);

            double tempoRandomizado = chrono::duration<double, milli>(
                chrono::steady_clock::now() - inicio).count();

            const int folhasRandomizado = verificaSolucaoOuFalha(
                "Guloso randomizado", &g, g3, contaFolhas(g3));

            somaTempoRandomizado += tempoRandomizado;
            somaFolhasRandomizado += mediaRandomizado;

            registraResultado(
                instancia, g.getN(), arestasInstancia,
                "Guloso randomizado", to_string(alfa),
                iteracoesRandomizado, -1, seed,
                tempoRandomizado, folhasRandomizado, mediaRandomizado
            );

            // guarda a melhor solução deste alfa
            if (folhasRandomizado > melhorRandomizado) {
                melhorRandomizado = folhasRandomizado;

                delete melhorSolucaoAlfa;
                melhorSolucaoAlfa = g3;
            } else {
                delete g3;
            }
        }

        // guarda a melhor solução deste alfa no vetor
        melhoresRandomizados.push_back(melhorSolucaoAlfa);

        cout << "\nRandomizado - alfa " << alfa << "\n";
        cout << "Melhor solucao: " << melhorRandomizado << "\n";
        cout << "Tempo medio: " << somaTempoRandomizado / execucoes << " ms\n";
    }


    // guloso reativo
    GulosoReativo* guloso_reativo = new GulosoReativo();
    double somaTempoReativo = 0;
    double somaFolhasReativas = 0;
    int melhorReativo = -1;
    stringstream alfasReativasTexto;

    for (size_t i = 0; i < alfasReativas.size(); i++) {
        if (i > 0) {
            alfasReativasTexto << ';';
        }
        alfasReativasTexto << alfasReativas[i];
    }

    // executa o algoritmo guloso reativo várias vezes
    for (int i = 0; i < execucoes; i++) {
        unsigned seed = seedBase + contadorSeed++;
        mt19937 generator(seed);

        double mediaReativa = 0;
        float melhorAlfa = 0;

        chrono::steady_clock::time_point inicio = chrono::steady_clock::now();

        Grafo* g4 = guloso_reativo->geraAGMaxFolhas(
            &g, alfasReativas, iteracoesReativas,
            tamanhoBloco, generator, &mediaReativa, &melhorAlfa);

        double tempoReativo = chrono::duration<double, milli>(chrono::steady_clock::now() - inicio).count();

        const int folhasReativo = verificaSolucaoOuFalha("Guloso reativo", &g, g4, contaFolhas(g4));

        somaTempoReativo += tempoReativo;
        somaFolhasReativas += mediaReativa;

        registraResultado(
            instancia, g.getN(), arestasInstancia,
            "Guloso reativo", alfasReativasTexto.str(),
            iteracoesReativas, tamanhoBloco, seed,
            tempoReativo, folhasReativo, mediaReativa, melhorAlfa
        );

        if (folhasReativo > melhorReativo) {
            melhorReativo = folhasReativo;

            delete melhorReativoAG;
            melhorReativoAG = g4;
        } else {
            delete g4;
        }
    }

    cout << "Melhor reativo (numero de folhas): " << melhorReativo << "\n";
    cout << "Tempo medio reativo: " << somaTempoReativo / execucoes << " ms\n";

    // salva as melhores soluções encontradas para cada instancia
    string nomeInstancia = instancia.substr(instancia.find_last_of("/\\") + 1);

    size_t pos = nomeInstancia.find_last_of('.');
    if (pos != string::npos) {
        nomeInstancia = nomeInstancia.substr(0, pos);
    }

    string arquivoSaida = "resultados/saida_" + nomeInstancia + ".txt";

    salvaGrafos(g, *melhorGulosoAG, melhoresRandomizados, alfasRandomizados, *melhorReativoAG, arquivoSaida);

    // libera memória
    delete melhorGulosoAG;
    delete melhorReativoAG;
    delete guloso;
    delete guloso_randomizado;
    delete guloso_reativo;
    for (Grafo* solucao : melhoresRandomizados) {
        delete solucao;
    }

    cout << "\nExperimentos finalizados!\n";
    cout << "Resultados salvos em resultados/resultados.csv\n";
    cout << "Melhores solucoes salvas em " << arquivoSaida << "\n";

    return 0;
}
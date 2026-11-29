#include "Data.h"
#include "ILS_tsp.h"

#include <iostream>
#include <chrono> 
#include <cstdlib>
#include <ctime>

using namespace std;

int main(int argc, char** argv){
    auto start = chrono::high_resolution_clock::now();

    srand(time(NULL));

    auto data = Data(argc, argv[1]);
    data.read();
    size_t n = data.getDimension();

    cout << "Dimension: " << n << endl;

    // Parametros do ILS
    int maxIter = 50;
    int maxIterILS;

    if(n >= 150){
        maxIterILS = n / 2;
    } 
    else{
        maxIterILS = n;
    }

    cout << "\nExecutando ILS para " << n << " cidades..." << endl;

    Solution bestSolution = ILS(data, maxIter, maxIterILS);
    
    cout << "Melhor solucao encontrada: 0 -> ";

    for (int i = 0; i < bestSolution.sequence.size(); i++){
        cout << bestSolution.sequence[i];

        if(i < bestSolution.sequence.size() - 1){
        cout << " -> ";
        }
    }

    cout << endl;

    cout << "Custo da melhor solucao: " << bestSolution.cost << endl;

    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> duration_sec = end - start;
    cout << "\nTempo de execucao: " << duration_sec.count() << " segundos" << endl;

    return 0;
}
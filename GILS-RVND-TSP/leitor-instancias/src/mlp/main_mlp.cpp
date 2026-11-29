#include "Data.h"
#include "ILS_mlp.h"

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono> 

using namespace std;

int main(int argc, char** argv){
    auto start = chrono::high_resolution_clock::now();

    srand(time(NULL));

    auto data = Data(argc, argv[1]);
    data.read();

    size_t n = data.getDimension();
    
    int maxIter = 50;
    int maxIterILS;

    if(n >= 150){
        maxIterILS = n / 2;
    } 
    else{
        maxIterILS = n;
    }

    cout << "Dimension: " << n << endl;

    cout << "\nExecutando ILS para " << n << " cidades..." << endl;

    Solution bestSolution = ILS(data, maxIter, maxIterILS);

    cout << "Melhor solucao encontrada: 0 -> ";

    for (int i = 0; i < (int)n; i++){
        cout << bestSolution.sequence[i] << " -> ";
    }

    cout << bestSolution.sequence[0] << " -> 0" << endl;

    cout << "Custo da melhor solucao: " << bestSolution.cost << endl;

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> duration_sec = end - start;
    cout << "\nTempo de execucao: " << duration_sec.count() << " segundos" << endl;

    return 0;
}
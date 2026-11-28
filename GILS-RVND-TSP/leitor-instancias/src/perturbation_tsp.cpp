#include "perturbation_tsp.h"

#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace std;

Solution perturbacao(const Solution& best, Data& data){
    Solution copia = best;
    int n = copia.sequence.size() - 1;
    
    int maxBlock = max(2, (int)ceil(n / 10.0));
    int tamanho1 = 2 + rand() % (maxBlock - 1);
    int tamanho2 = 2 + rand() % (maxBlock - 1);

    int maxPos1 = n - tamanho1 - tamanho2 - 3;
    int pos1 = 1 + rand() % maxPos1;

    int minPos2 = pos1 + tamanho1 + 1;
    int maxPos2 = n - tamanho2 - 1;
    int pos2 = minPos2 + rand() % (maxPos2 - minPos2 + 1);

    vector<int> bloco1(copia.sequence.begin() + pos1, copia.sequence.begin() + pos1 + tamanho1);
    vector<int> bloco2(copia.sequence.begin() + pos2, copia.sequence.begin() + pos2 + tamanho2);

    vector<int> novaSequencia;
    novaSequencia.insert(novaSequencia.end(), copia.sequence.begin(), copia.sequence.begin() + pos1);
    novaSequencia.insert(novaSequencia.end(), bloco2.begin(), bloco2.end());
    novaSequencia.insert(novaSequencia.end(), copia.sequence.begin() + pos1 + tamanho1, copia.sequence.begin() + pos2);
    novaSequencia.insert(novaSequencia.end(), bloco1.begin(), bloco1.end());
    novaSequencia.insert(novaSequencia.end(), copia.sequence.begin() + pos2 + tamanho2, copia.sequence.end());
    
    copia.sequence = novaSequencia;

    copia.cost = 0.0;
    for (int i = 0; i < n; i++){
        copia.cost += data.getDistance(copia.sequence[i], copia.sequence[i + 1]);
    }
    
    return copia;
}
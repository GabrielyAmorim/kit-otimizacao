#include "perturbation_mlp.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace std;

void updateSubseqPertubacao(Data& data, Solution& s,  vector<vector<Subsequence>>& subseq_matrix, int tam2, int pos1, int pos2){
    int n = s.sequence.size();
    int first = pos1;
    int last = pos2 + tam2 - 1; 

    for(int k = first; k <= last; k++){
        subseq_matrix[k][k].W = (k > 0);
        subseq_matrix[k][k].C = 0;
        subseq_matrix[k][k].T = 0;
        subseq_matrix[k][k].first = s.sequence[k];
        subseq_matrix[k][k].last = s.sequence[k];
    }

    for(int k = 0; k <= last; k++){
        int firstCol = max(k + 1, first);

        for(int m = firstCol; m < n; m++){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m - 1], subseq_matrix[m][m]);
        }
    }

    for(int k = n - 1; k >= first; k--){
        int lastCol = min(k - 1, last);

        for(int m = lastCol; m >= 0; m--){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m + 1], subseq_matrix[m][m]);
        } 
    }   
}

Solution perturbacao(Solution best, Data& data, vector<vector<Subsequence>>& subseq_matrix){
    Solution copia = best;
    int n = copia.sequence.size() - 1;
    
    int maxBlock = max(2, (int)ceil(n / 10.0));
    int tamanho1 = 2 + rand() % (maxBlock - 1);
    int tamanho2 = 2 + rand() % (maxBlock - 1);
    
    int maxPos1 = n - tamanho1 - tamanho2 - 3;
    int pos1 = 1 + rand() % maxPos1;
    
    int minPos2 = pos1 + tamanho1;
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

    updateSubseqPertubacao(data, copia, subseq_matrix, tamanho2, pos1, pos2);

    copia.cost = subseq_matrix[0][copia.sequence.size() - 1].C;

    return copia;
}
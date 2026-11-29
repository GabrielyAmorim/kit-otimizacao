#include "ILS_mlp.h"
#include "subsequence_mlp.h"
#include "construction_mlp.h"
#include "localSearch_mlp.h"
#include "perturbation_mlp.h"

#include <vector>
#include <cstdlib>

using namespace std;

Solution ILS(Data& data, int maxIter, int maxIterIls){
    Solution bestOfAll;
    bestOfAll.cost = 1e9;

    for(int i = 0; i < maxIter; i++){
        int iterIls = 0;

        double alpha = (double)rand() / RAND_MAX;

        Solution s = construcao(data, alpha);
        
        vector<vector<Subsequence>> subseq_matrix(s.sequence.size(), vector<Subsequence>(s.sequence.size()));
        updateAllSubseq(data, s, subseq_matrix);

        s.cost = subseq_matrix[0][s.sequence.size() - 1].C;

        Solution best = s;
        vector<vector<Subsequence>> best_subseq_matrix = subseq_matrix;

        while(iterIls < maxIterIls){
            buscaLocal(s, data, subseq_matrix);
            
            if(s.cost < best.cost){
                best = s;
                best_subseq_matrix = subseq_matrix;
                iterIls = 0;
            }

            subseq_matrix = best_subseq_matrix;

            s = perturbacao(best, data, subseq_matrix);
            
            iterIls++;
        }

        if (best.cost < bestOfAll.cost){
            bestOfAll = best;
        }
    }

    return bestOfAll;
}
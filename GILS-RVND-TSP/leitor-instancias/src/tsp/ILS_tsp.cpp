#include "ILS_tsp.h"
#include "construction_tsp.h"
#include "localSearch_tsp.h"
#include "perturbation_tsp.h"

Solution ILS(Data& data, int maxIter, int maxIterIls){
    Solution bestOfAll;
    bestOfAll.cost = 1e9;

    for(int i = 0; i < maxIter; i++){
        Solution s = construcao(data);

        Solution best = s;
        int iterIls = 0;

        while(iterIls < maxIterIls){
            buscaLocal(s, data);
            
            if(s.cost < best.cost){
                best = s;
                iterIls = 0;
            }

            s = perturbacao(best, data);
            
            iterIls++;
        }

        if (best.cost < bestOfAll.cost){
            bestOfAll = best;
        }
    }

    return bestOfAll;
}
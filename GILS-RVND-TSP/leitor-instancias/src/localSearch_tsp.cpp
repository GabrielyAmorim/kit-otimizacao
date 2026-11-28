#include "localSearch_tsp.h"

#include <cstdlib>
#include <vector>
#include <algorithm>

using namespace std;

bool bestImprovementSwap(Solution& s, Data& data){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i < n - 1; i++){
        for(int j = i + 1; j < n - 1; j++){
            double delta;
            
            if(j == i + 1){
                delta = - data.getDistance(s.sequence[i - 1], s.sequence[i])
                        - data.getDistance(s.sequence[j], s.sequence[j + 1])
                        + data.getDistance(s.sequence[i - 1], s.sequence[j])
                        + data.getDistance(s.sequence[i], s.sequence[j + 1]);
            } 
            else{
                delta = - data.getDistance(s.sequence[i - 1], s.sequence[i])
                        - data.getDistance(s.sequence[i], s.sequence[i + 1])
                        - data.getDistance(s.sequence[j - 1], s.sequence[j])
                        - data.getDistance(s.sequence[j], s.sequence[j + 1])
                        + data.getDistance(s.sequence[j - 1], s.sequence[i])
                        + data.getDistance(s.sequence[i], s.sequence[j + 1])
                        + data.getDistance(s.sequence[i - 1], s.sequence[j])
                        + data.getDistance(s.sequence[j], s.sequence[i + 1]); 
            }                      

            if(delta < bestDelta){
                bestDelta = delta;
                best_i = i;
                best_j = j; 
            }               
        }
    }

     if(bestDelta < 0){
        swap(s.sequence[best_i], s.sequence[best_j]);
        s.cost += bestDelta;
        return true;
    }

    return false;
}

// Remove duas arestas nao adjacentes e reconecta o segmento invertidamente
bool bestImprovement2Opt(Solution& s, Data& data){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i < n - 1; i++){
        for(int j = i + 2; j < n - 1; j++){
            double delta = - data.getDistance(s.sequence[i], s.sequence[i + 1])
                           - data.getDistance(s.sequence[j], s.sequence[j + 1])
                           + data.getDistance(s.sequence[i], s.sequence[j])
                           + data.getDistance(s.sequence[i + 1], s.sequence[j + 1]);

            if(delta < bestDelta){
                bestDelta = delta;
                best_i = i;
                best_j = j;
            }               
        }
    }

    if(bestDelta < 0){
        reverse(s.sequence.begin() + best_i + 1, s.sequence.begin() + best_j + 1);
        s.cost += bestDelta;
        return true;
    }

    return false;
}

// Remove um bloco de tamanho l e insere-o em outra posição
bool bestImprovementOrOpt(Solution& s, Data& data, int l){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i <= n - l - 1; i++){
        for(int j = 1; j < n; j++){
            
            if(j >= i && j <= i + l - 1) continue;
            
            if(j == i - 1 || j == i + l) continue;
            
            double delta = - data.getDistance(s.sequence[i - 1], s.sequence[i])
                           - data.getDistance(s.sequence[i + l - 1], s.sequence[i + l])
                           - data.getDistance(s.sequence[j - 1], s.sequence[j])
                           + data.getDistance(s.sequence[i - 1], s.sequence[i + l])
                           + data.getDistance(s.sequence[j - 1], s.sequence[i])
                           + data.getDistance(s.sequence[i + l - 1], s.sequence[j]);

            if(delta < bestDelta){
                bestDelta = delta;
                best_i = i;
                best_j = j;
            }               
        }
    }

    if(bestDelta < 0){
    
        vector<int> bloco;
        for(int k = 0; k < l; k++){
            bloco.push_back(s.sequence[best_i + k]);
        }

        s.sequence.erase(s.sequence.begin() + best_i, s.sequence.begin() + best_i + l);
        
        int posInsercao;
        if(best_j < best_i){
            posInsercao = best_j;      // Inserir antes
        } 
        else {
            posInsercao = best_j - l;  // Inserir depois
        }
        
        // Insere o bloco
        s.sequence.insert(s.sequence.begin() + posInsercao, bloco.begin(), bloco.end());
        s.cost += bestDelta;
        return true;
    }

    return false;
}

void buscaLocal(Solution& s, Data& data){
    vector<int> NL = {1, 2, 3, 4, 5}; // Neighborhood List
    bool improved = false;

    while(!NL.empty()){
        int v = rand() % NL.size();

        switch(NL[v]){
            case 1:
                improved = bestImprovementSwap(s, data); 
                break;
            case 2:
                improved = bestImprovement2Opt(s, data); 
                break;
            case 3:
                improved = bestImprovementOrOpt(s, data, 1); 
                break;
            case 4:
                improved = bestImprovementOrOpt(s, data, 2);
                break;
            case 5:
                improved = bestImprovementOrOpt(s, data, 3);
                break;           
        }

        if(improved){
            NL = {1, 2, 3, 4, 5};
        } else {
            NL.erase(NL.begin() + v);
        }
    }
}
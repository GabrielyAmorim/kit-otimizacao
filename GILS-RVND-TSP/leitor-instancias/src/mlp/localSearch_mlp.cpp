#include "localSearch_mlp.h"

#include <algorithm>
#include <cstdlib>

using namespace std;

void updateSubseqSwap(Data &data, Solution &s,  vector<vector<Subsequence>> &subseq_matrix, int i, int j){
    int n = s.sequence.size();

    for(int k : {i, j}){
        subseq_matrix[k][k].W = (k > 0);
        subseq_matrix[k][k].C = 0;
        subseq_matrix[k][k].T = 0;
        subseq_matrix[k][k].first = s.sequence[k];
        subseq_matrix[k][k].last = s.sequence[k];
    }

    for(int k = 0; k <= j; k++){
        int firstCol;

        if(k < i){
            firstCol = i;
        }
        else if(k == i){
            firstCol = i + 1;
        }
        else if(k < j){
            firstCol = j;
        }
        else{
            firstCol = j + 1;
        }

        for(int m = firstCol; m < n; m++){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m - 1], subseq_matrix[m][m]);
        }
    }

    for(int k = n - 1; k >= i; k--){
        int lastCol;

        if(k < j){
            lastCol = min(k - 1, i);
        }
        else{
            lastCol = min(k - 1, j);
        }

        for(int m = lastCol; m >= 0; m--){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m + 1], subseq_matrix[m][m]);
        }    
    }

}

bool bestImprovementSwap(Solution& s, Data& data, vector<vector<Subsequence>> &subseq_matrix){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i < n - 1; i++){
        for(int j = i + 1; j < n - 1; j++){
            Subsequence aux1, aux2, aux3, newSolution;
            double delta;
            
            if(j == i + 1){
                aux1 = Subsequence::concatenate(data, subseq_matrix[0][i - 1], subseq_matrix[j][j]);
                aux2 = Subsequence::concatenate(data, aux1, subseq_matrix[i][i]);
                newSolution = Subsequence::concatenate(data, aux2, subseq_matrix[j + 1][n -1]);
                delta = newSolution.C - s.cost;
            } 
            else{
                aux1 = Subsequence::concatenate(data, subseq_matrix[0][i - 1], subseq_matrix[j][j]);
                aux2 = Subsequence::concatenate(data, aux1, subseq_matrix[i + 1][j - 1]);
                aux3 = Subsequence::concatenate(data, subseq_matrix[i][i], subseq_matrix[j + 1][n - 1]);
                newSolution = Subsequence::concatenate(data, aux2, aux3);
                delta = newSolution.C - s.cost;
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

        updateSubseqSwap(data, s, subseq_matrix, best_i, best_j);

        return true;
    }

    return false;
}

void updateSubseq2Opt(Data &data, Solution &s,  vector<vector<Subsequence>> &subseq_matrix, int i, int j){
    int n = s.sequence.size();

    for(int k = i + 1; k <= j; k++){
        subseq_matrix[k][k].W = (k > 0);
        subseq_matrix[k][k].C = 0;
        subseq_matrix[k][k].T = 0;
        subseq_matrix[k][k].first = s.sequence[k];
        subseq_matrix[k][k].last = s.sequence[k];
    }

    for(int k = 0; k <= j; k++){
        int firstCol = max(k + 1, i + 1);

        for(int m = firstCol; m < n; m++){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m - 1], subseq_matrix[m][m]);
        }
    }

    for(int k = n - 1; k >= i + 1; k--){
        int lastCol = min(k - 1, j);

        for(int m = lastCol; m >= 0; m--){
            subseq_matrix[k][m] = Subsequence::concatenate(data, subseq_matrix[k][m + 1], subseq_matrix[m][m]);
        }    
    }
}

bool bestImprovement2Opt(Solution& s, Data& data, vector<vector<Subsequence>> &subseq_matrix){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i < n - 1; i++){
        for(int j = i + 2; j < n - 1; j++){
            Subsequence aux1, newSolution;
            double delta;

            aux1 = Subsequence::concatenate(data, subseq_matrix[0][i], subseq_matrix[j][i + 1]);
            newSolution = Subsequence::concatenate(data, aux1, subseq_matrix[j + 1][n - 1]);
            delta = newSolution.C - s.cost;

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

        updateSubseq2Opt(data, s, subseq_matrix, best_i, best_j);
        
        return true;
    }

    return false;
}

void updateSubseqOrOpt(Data &data, Solution &s,  vector<vector<Subsequence>> &subseq_matrix, int l, int i, int j){
    int n = s.sequence.size();
    int first, last; 

    if(j > i){
        first = i;
        last = j + l - 1;
    }
    else{
        first = j;
        last = i;
    }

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

bool bestImprovementOrOpt(Solution& s, Data& data, vector<vector<Subsequence>> &subseq_matrix, int l){
    double bestDelta = 0.0;
    int best_i = 0, best_j = 0;
    int n = s.sequence.size();

    for(int i = 1; i <= n - 2; i++){
        for(int j = 1; j <= n - l - 1; j++){
            Subsequence aux1, aux2, newSolution;
            double delta;
            
            if(j == i) continue;
            if(j < i && i <= j + l - 1) continue;

            if(j > i){
                aux1 = Subsequence::concatenate(data, subseq_matrix[0][i - 1], subseq_matrix[j][j + l -1]);
                aux2 = Subsequence::concatenate(data, aux1, subseq_matrix[i][j - 1]);
                newSolution = Subsequence::concatenate(data, aux2, subseq_matrix[j + l][n - 1]);
                delta = newSolution.C - s.cost;
            }
            else{
                aux1 = Subsequence::concatenate(data, subseq_matrix[0][j - 1], subseq_matrix[j + l][i]);
                aux2 = Subsequence::concatenate(data, aux1, subseq_matrix[j][j + l -1]);
                newSolution = Subsequence::concatenate(data, aux2, subseq_matrix[i + 1][n - 1]);
                delta = newSolution.C - s.cost;
            }    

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
            bloco.push_back(s.sequence[best_j + k]);
        }

        s.sequence.erase(s.sequence.begin() + best_j, s.sequence.begin() + best_j + l);
        
        int posInsercao;
        if(best_j > best_i){
            posInsercao = best_i;      // Inserir antes
        } 
        else {
            posInsercao = best_i - l + 1;  // Inserir depois
        }
        
        s.sequence.insert(s.sequence.begin() + posInsercao, bloco.begin(), bloco.end());
        s.cost += bestDelta;

        updateSubseqOrOpt(data, s, subseq_matrix, l, best_i, best_j);

        return true;
    }

    return false;
}

void buscaLocal(Solution& s, Data& data, vector<vector<Subsequence>> &subseq_matrix){
    vector<int> NL = {1, 2, 3, 4, 5};
    bool improved = false;

    while(!NL.empty()){
        int v = rand() % NL.size();

        switch(NL[v]){
            case 1:
                improved = bestImprovementSwap(s, data, subseq_matrix); 
                break;
            case 2:
                improved = bestImprovement2Opt(s, data, subseq_matrix); 
                break;
            case 3:
                improved = bestImprovementOrOpt(s, data, subseq_matrix, 1); 
                break;
            case 4:
                improved = bestImprovementOrOpt(s, data, subseq_matrix, 2);
                break;
            case 5:
                improved = bestImprovementOrOpt(s, data, subseq_matrix, 3);
                break;           
        }

        if(improved){
            NL = {1, 2, 3, 4, 5};
        } 
        else{
            NL.erase(NL.begin() + v);
        }
    }
}
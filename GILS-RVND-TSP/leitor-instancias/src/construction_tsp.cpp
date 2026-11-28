#include "construction_tsp.h"
#include "solution_tsp.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace std;

bool ordenaPorCusto(const InsertionInfo &a, const InsertionInfo &b){
    return a.custo < b.custo;
}

vector <InsertionInfo> calcularCustoInsercao(Solution& s, vector<int>& CL, Data& data){
    vector<InsertionInfo> custoInsercao;

    for(int pos = 0; pos < s.sequence.size() - 1; pos++){
        int i = s.sequence[pos];
        int j = s.sequence[pos + 1];

        for(int k : CL){
            InsertionInfo info;
            info.noInserido = k;
            info.arestaRemovida = pos;
            info.custo = data.getDistance(i, k) + data.getDistance(k, j) - data.getDistance(i, j);
            custoInsercao.push_back(info);
        }
    }

    return custoInsercao;
}

Solution construcao(Data& data){
    Solution s;
    vector<int> CL; // Candidate List

    for(int i = 2; i <= data.getDimension(); i++){
        CL.push_back(i);
    }

    random_shuffle(CL.begin(), CL.end());

    s.sequence.push_back(1);
    s.sequence.push_back(CL[0]);
    s.sequence.push_back(CL[1]);
    s.sequence.push_back(CL[2]);
    s.sequence.push_back(1);

    for(int i = 0; i < 3; i++){
        CL.erase(CL.begin());
    }

    while(!CL.empty()){
        vector<InsertionInfo> custoInsercao = calcularCustoInsercao(s, CL, data);

        sort(custoInsercao.begin(), custoInsercao.end(), ordenaPorCusto); 
        
        double alpha = (double)rand() / RAND_MAX; // num entre 0 e 1
        
        int maxSelecionado = (int)ceil(alpha * custoInsercao.size());
        int selecionado = rand() % maxSelecionado;

        int k = custoInsercao[selecionado].noInserido;
        int pos = custoInsercao[selecionado].arestaRemovida + 1;

        s.sequence.insert(s.sequence.begin() + pos, k);    
 
        CL.erase(find(CL.begin(), CL.end(), k));
    }

    s.cost = 0.0;
    for(int i = 0; i < s.sequence.size() - 1; i++){
        s.cost += data.getDistance(s.sequence[i], s.sequence[i + 1]); 
    }

    return s;
}
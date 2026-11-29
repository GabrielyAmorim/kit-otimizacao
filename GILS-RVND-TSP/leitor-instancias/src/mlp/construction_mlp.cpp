#include "construction_mlp.h"

#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace std;

bool ordenaPorDistancia(const Candidato& a, const Candidato& b){
    return a.distancia < b.distancia;
}

Solution construcao(Data& data, double alpha){
    Solution s;
    vector<int> CL;

    vector<Candidato>candidatos;
    vector<Candidato>RCL;

    s.sequence.push_back(1);

    for(int i = 2; i <= data.getDimension(); i++){
        CL.push_back(i);
    }

    while(!CL.empty()){
        candidatos.clear();
        RCL.clear();

        int r = s.sequence.back(); // no atual
        
        for(int k : CL){
            Candidato candidato;
            candidato.no = k;
            candidato.distancia = data.getDistance(r, k);
            candidatos.push_back(candidato);
        }

        sort(candidatos.begin(), candidatos.end(), ordenaPorDistancia);

        int quantidadeRCL = max(1, (int)ceil(alpha * candidatos.size()));
        
        for(int i = 0; i < quantidadeRCL; i++){
            RCL.push_back(candidatos[i]);
        }

        int indiceEscolhido = rand() % RCL.size();
        Candidato c = RCL[indiceEscolhido];

        s.sequence.push_back(c.no);

        CL.erase(find(CL.begin(), CL.end(), c.no));
    }

    s.sequence.push_back(1);
    return s;
}
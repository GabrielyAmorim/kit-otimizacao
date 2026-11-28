#ifndef CONSTRUCTION_TSP_H
#define CONSTRUCTION_TSP_H

#include "solution_tsp.h"
#include "Data.h"

#include <vector>

struct InsertionInfo{
    int noInserido;
    int arestaRemovida;
    double custo;
};

std::vector <InsertionInfo> calcularCustoInsercao(Solution&, std::vector<int>&, Data&);
Solution construcao(Data&);

#endif
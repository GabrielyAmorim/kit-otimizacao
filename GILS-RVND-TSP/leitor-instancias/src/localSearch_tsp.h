#ifndef LOCALSEARCH_TSP_H
#define LOCALSEARCH_TSP_H

#include "solution_tsp.h"
#include "Data.h"

bool bestImprovementSwap(Solution&, Data&);
bool bestImprovement2Opt(Solution&, Data&);
bool bestImprovementOrOpt(Solution&, Data&, int);
void buscaLocal(Solution&, Data&);

#endif
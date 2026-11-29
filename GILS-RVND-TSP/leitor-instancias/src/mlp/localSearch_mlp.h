#ifndef LOCALSEARCH_MLP_H
#define LOCALSEARCH_MLP_H

#include "solution_mlp.h"
#include "subsequence_mlp.h"
#include "Data.h"

#include <vector>

void updateSubseqSwap(Data&, Solution&,  std::vector<std::vector<Subsequence>>&, int, int);
bool bestImprovementSwap(Solution&, Data&, std::vector<std::vector<Subsequence>>&);
void updateSubseq2Opt(Data&, Solution&,  std::vector<std::vector<Subsequence>>&, int, int);
bool bestImprovement2Opt(Solution&, Data&, std::vector<std::vector<Subsequence>>&);
void updateSubseqOrOpt(Data&, Solution&,  std::vector<std::vector<Subsequence>>&, int, int, int);
bool bestImprovementOrOpt(Solution&, Data&, vector<vector<Subsequence>>&, int);
void buscaLocal(Solution&, Data&, std::vector<std::vector<Subsequence>>&);

#endif
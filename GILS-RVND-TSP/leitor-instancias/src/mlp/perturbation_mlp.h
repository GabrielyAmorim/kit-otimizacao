#ifndef PERTURBATION_MLP_H
#define PERTURBATION_MLP_H

#include "Data.h"
#include "solution_mlp.h"
#include "subsequence_mlp.h"

#include <vector>

void updateSubseqPertubacao(Data&, Solution&, std::vector<std::vector<Subsequence>>&, int, int, int);
Solution perturbacao(Solution, Data&, std::vector<std::vector<Subsequence>>&);

#endif
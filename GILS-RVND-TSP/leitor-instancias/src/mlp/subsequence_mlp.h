#ifndef SUBSEQUENCE_TSP_H
#define SUBSEQUENCE_TSP_H

#include "Data.h"
#include "solution_mlp.h"

#include <vector>

struct Subsequence{
    double T, C;
    int W, first, last; 
    inline static Subsequence concatenate(Data &data, Subsequence &sigma_1, Subsequence &sigma_2){
        Subsequence sigma;
        double temp = data.getDistance(sigma_1.last, sigma_2.first);
        sigma.T = sigma_1.T + temp + sigma_2.T;
        sigma.W = sigma_1.W + sigma_2.W;
        sigma.C = sigma_1.C + sigma_2.W * (sigma_1.T + temp) + sigma_2.C;
        sigma.first = sigma_1.first;
        sigma.last = sigma_2.last;

        return sigma;
    }
};

void updateAllSubseq(Data&, Solution&, std::vector<std::vector<Subsequence>>&);

#endif
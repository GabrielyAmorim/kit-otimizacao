#ifndef CONSTRUCTION_MLP_H
#define CONSTRUCTION_MLP_H

#include "solution_mlp.h"
#include "Data.h"

struct Candidato{
        int no;
        double distancia;
    };

Solution construcao(Data&, double);

#endif
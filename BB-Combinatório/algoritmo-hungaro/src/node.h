#ifndef NODE_H
#define NODE_H

#include <vector>
#include <utility>

struct Node{
    std::vector<std::pair<int, int>> forbidden_arcs;
    std::vector<std::vector<int>> subtour;
    double lower_bound; // custo total da solucao do algoritmo hungaro
    int chosen; // indice do menor subtour
    bool feasible; // indica se a solucao do AP_TSP eh viavel
};

#endif
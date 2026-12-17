#include "solve_hungarian.h"

#include "hungarian.h"
#include "subtours.h"

using namespace std;

void solveHungarian(Node& node, Data& data){
	size_t n = data.getDimension();

    double **cost = new double*[n];

    for(int i = 0; i < n; i++){
        cost[i] = new double[n];

        for(int j = 0; j < n; j++){
            cost[i][j] = data.getDistance(i + 1, j + 1);
        }
    }

    for(int i = 0; i < node.forbidden_arcs.size(); i++){

        int origem = node.forbidden_arcs[i].first;
        int destino = node.forbidden_arcs[i].second;

        cost[origem - 1][destino - 1] = 99999999;
    }

    hungarian_problem_t p;
    int mode = HUNGARIAN_MODE_MINIMIZE_COST;

    hungarian_init(&p, cost, n, n, mode);

    double obj_value = hungarian_solve(&p);

    node.lower_bound = obj_value;
    node.subtour = detectSubtours(&p);
    node.chosen = findSmallestSubtour(node.subtour);
    node.feasible = (node.subtour.size() == 1);

    hungarian_free(&p);

    for (int i = 0; i < n; i++) {
        delete [] cost[i];
    }

    delete [] cost;
}
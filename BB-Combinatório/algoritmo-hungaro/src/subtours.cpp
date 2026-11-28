#include "subtours.h"

using namespace std;

vector<vector<int>> detectSubtours(hungarian_problem_t *p) {

    int n = p->num_rows;

    vector<int> proximo(n);
    vector<int> visitado(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (p->assignment[i][j] == HUNGARIAN_ASSIGNED) {
                proximo[i] = j;
            }
        }
    }

    vector<vector<int>> subtours;
    int numeroSubtour = 1;

    for(int i = 0; i < n; i++){

        if(visitado[i] != 0){
            continue;
        }

        vector<int> subtour;
        int atual = i;

        while(visitado[atual] == 0){

            visitado[atual] = numeroSubtour;
            subtour.push_back(atual + 1);

            atual = proximo[atual];
        }

        subtour.push_back(atual + 1);
        subtours.push_back(subtour);

        numeroSubtour++;
    }

    return subtours;
}

int findSmallestSubtour(vector<vector<int>> subtours){
    int menor = 0;

    for(int i = 1; i < subtours.size(); i++){

        if(subtours[i].size() < subtours[menor].size()){
            menor = i;
        }
    }

    return menor;
}
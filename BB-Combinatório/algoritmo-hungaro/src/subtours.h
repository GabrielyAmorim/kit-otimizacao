#ifndef SUBTOURS_H
#define SUBTOURS_H

#include <vector>
#include "hungarian.h"

using namespace std;

vector<vector<int>> detectSubtours(hungarian_problem_t *p);

int findSmallestSubtour(vector<vector<int>> subtours);

#endif

#ifndef SUBTOURS_H
#define SUBTOURS_H

#include "hungarian.h"
#include <vector>

std::vector<std::vector<int>> detectSubtours(hungarian_problem_t *);
int findSmallestSubtour(std::vector<std::vector<int>>);

#endif

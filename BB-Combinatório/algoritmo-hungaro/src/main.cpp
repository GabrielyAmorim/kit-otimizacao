#include <iostream>

#include "Data.h"
#include "hungarian.h"
#include "subtours.h"

using namespace std;

int main(int argc, char** argv) {

	Data data = Data(argc, argv[1]);
	data.read();

	size_t n = data.getDimension();

	double **cost = new double*[n];
	for (int i = 0; i < n; i++){
		cost[i] = new double[n];
		for (int j = 0; j < n; j++){
			cost[i][j] = data.getDistance(i+1,j+1);
		}
	}

	hungarian_problem_t p;
	int mode = HUNGARIAN_MODE_MINIMIZE_COST;
	hungarian_init(&p, cost, n, n, mode); // Carregando o problema

	double obj_value = hungarian_solve(&p);
	cout << "Obj. value: " << obj_value << endl;

	cout << "Assignment" << endl;
	hungarian_print_assignment(&p);

	vector<vector<int>> subtours = detectSubtours(&p);

	cout << "\nSubtours encontrados:" << endl;

	for(int i = 0; i < subtours.size(); i++){
    	for(int j = 0; j < subtours[i].size(); j++){
        	cout << subtours[i][j] << " ";
    	}
    	cout << endl;
	}

	int menor = findSmallestSubtour(subtours);

	cout << "\nMenor subtour: ";
	for(int i = 0; i < subtours[menor].size(); i++){
    	cout << subtours[menor][i] << " ";
	}
	cout << endl;

	hungarian_free(&p);
	for (int i = 0; i < n; i++) delete [] cost[i];
	delete [] cost;

	return 0;
}

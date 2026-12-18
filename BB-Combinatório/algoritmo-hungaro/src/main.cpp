#include <iostream>
#include <list>

#include "Data.h"
#include "hungarian.h"
#include "node.h"
#include "solve_hungarian.h"

using namespace std;

int main(int argc, char** argv) {

	Data data = Data(argc, argv[1]);
	data.read();

	Node root;

	solveHungarian(root, data);

	cout << "Lower Bound: " << root.lower_bound << endl;

	cout << "\nSubtours encontrados:" << endl;

	for(int i = 0; i < root.subtour.size(); i++){
    	for(int j = 0; j < root.subtour[i].size(); j++){
        	cout << root.subtour[i][j] << " ";
    	}
    	cout << endl;
	}

	cout << "\nMenor subtour: ";

	for(int i = 0; i < root.subtour[root.chosen].size(); i++){
    	cout << root.subtour[root.chosen][i] << " ";
	}
	cout << endl;

	list<Node> tree;
	tree.push_back(root);

	while(!tree.empty()){
    	Node node = tree.front();

    	if(!node.feasible){
			vector<int> menorSubtour = node.subtours[node.choosen];

			for(int i = 0; i < menorSubtour.size() - 1; i++){
				Node child;

				child.forbidden_arcs = node.forbidden_arcs;
				pair <int, int> forbidden_arc = {menorSubtour[i], menorSubtour[i + 1]};

				child.forbidden_arcs.push_back(forbidden_arc);

				solveHungarian(child, data);

				tree.push_back(child);

			}
		}

    	tree.pop_front();
	}

	return 0;
}

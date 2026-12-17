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

    	// Explorar o nó selecionado
		cout << "\nExplorando no:" << endl;
    	cout << "Lower Bound: " << node.lower_bound << endl;

    	cout << "Subtours:" << endl;

    	for(int i = 0; i < node.subtour.size(); i++){
        	for(int j = 0; j < node.subtour[i].size(); j++){
            	cout << node.subtour[i][j] << " ";
        	}
        	cout << endl;
    	}

    	tree.pop_front();
	}

	return 0;
}

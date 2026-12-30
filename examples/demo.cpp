// Walks through each data structure in the library and prints the results.
#include "dsa/dsa.h"

int main()
{
	cout.setf(ios::boolalpha);

	cout << "Singly linked list\n  ";
	LList* list = NULL;
	for (long double x : {2, 3, 4, 5})
		LLInsert(list, x, length(list));
	LLDisplay(list);
	cout << "\n  length " << length(list) << ", sum " << sum(list) << ", max " << Max(list)
	     << ", contains 4: " << LLSearch(list, 4) << "\n  deleted " << LLDelete(list, 1) << " -> ";
	LLDisplay(list);

	cout << "\n\nStack\n  push 2, 3, 4 -> ";
	Stack* st = NULL;
	for (long double x : {2, 3, 4})
		push(st, x);
	Display(st);
	cout << "\n  pop " << pop(st) << ", top is now " << peek(st);

	cout << "\n\nQueue\n  enqueue 2, 3, 5 then dequeue " ;
	Queue* q = NULL;
	for (int x : {2, 3, 5})
		enqueue(q, x);
	cout << dequeue(q) << " -> ";
	Display(q);

	cout << "\n\nBinary search tree\n";
	BTree* t = NULL;
	for (long double x : {30, 25, 50, 10, 28, 40, 60})
		BTreeInsert(t, x);
	cout << "  inorder   "; Inorder(t);
	cout << "\n  preorder  "; Preorder(t);
	cout << "\n  postorder "; Postorder(t);
	cout << "\n  contains 28: " << BTreeSearch(t, 28) << ", contains 29: " << BTreeSearch(t, 29);

	cout << "\n\nDiagonal matrix\n";
	Matrix* d = new Matrix;
	double diag[] = {1, 2, 3, 4};
	DSet(d, diag, 4);
	DDisplay(d);

	cout << "\nGraph (adjacency matrix stored as its lower triangle)\n";
	//   1 - 2, 1 - 3, 2 - 4, 3 - 4, 4 - 5
	double adjacency[] = {0,
	                      1, 0,
	                      1, 0, 0,
	                      0, 1, 1, 0,
	                      0, 0, 0, 1, 0};
	Matrix* g = new Matrix;
	setGraph(g, adjacency, 5);
	DisplayGraph(g);
	cout << "  BFS from 1: "; BFS(g, 1);
	cout << "  DFS from 1: "; DFS(g, 1);
	cout << "\n";
}

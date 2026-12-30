// Checks the core operations of each data structure. Exits non-zero on the first failure.
#include "dsa/dsa.h"
#include <cassert>
#include <sstream>

static string captured(void (*fn)(BTree*), BTree* t)
{
	stringstream out;
	auto* old = cout.rdbuf(out.rdbuf());
	fn(t);
	cout.rdbuf(old);
	return out.str();
}

int main()
{
	LList* list = NULL;
	for (long double x : {1, 2, 3, 4})
		LLInsert(list, x, length(list));
	assert(length(list) == 4 && sum(list) == 10 && Max(list) == 4);
	assert(LLSearch(list, 3) && !LLSearch(list, 7));
	assert(LLDelete(list, 1) == 1 && list->data == 2);   // deleting the head updates the caller's pointer
	assert(LLDelete(list, 3) == 4 && length(list) == 2);
	assert(LLDelete(list, 9) == -1);
	ReverseLL(list);
	assert(list->data == 3 && list->next->data == 2);

	Stack* st = NULL;
	assert(isEmpty(st));
	push(st, 1); push(st, 2);
	assert(peek(st) == 2 && pop(st) == 2 && pop(st) == 1 && isEmpty(st));

	Queue* q = NULL;
	enqueue(q, 1); enqueue(q, 2);
	assert(dequeue(q) == 1 && dequeue(q) == 2 && isEmpty(q));

	BTree* t = NULL;
	for (long double x : {30, 25, 50, 10, 28})
		BTreeInsert(t, x);
	assert(captured(Inorder, t) == "10 25 28 30 50 ");
	assert(BTreeSearch(t, 28) && !BTreeSearch(t, 29));

	Matrix* m = new Matrix;
	double diag[] = {5, 6, 7};
	DSet(m, diag, 3);
	assert(DGet(m, 2, 2) == 6 && DGet(m, 1, 2) == 0);

	double adjacency[] = {0, 1, 0, 1, 0, 0};   // 3 vertices, edges 1-2 and 1-3
	Matrix* g = new Matrix;
	setGraph(g, adjacency, 3);
	assert(GetGraph(g, 1, 2) == 1 && GetGraph(g, 2, 1) == 1 && GetGraph(g, 2, 3) == 0);

	DoublyLL* dl = NULL;
	Insert(dl, 0, 2); Insert(dl, 0, 1); Insert(dl, 2, 3);
	assert(Length(dl) == 3 && Delete(dl, 1) == 1 && dl->data == 2);

	CircularLL* c = NULL;
	assert(Length(c) == 0);
	CircularLLInsert(c, 1, 0); CircularLLInsert(c, 2, 1);
	assert(Length(c) == 2 && c->next->next == c);

	Poly a{2, new Term[2]{{3, 2}, {1, 0}}};   // 3x^2 + 1
	Poly b{1, new Term[1]{{2, 1}}};           // 2x
	Poly* s = addPoly(&a, &b);
	assert(s->n == 3 && EvalPoly(s, 2) == 17);

	cout << "all tests passed\n";
}

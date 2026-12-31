#include "dsa/nonlinear/BinarySearchTree.h"
#include "check.h"

int main()
{
	BTree* t = nullptr;
	CHECK(!BTreeSearch(t, 1));
	CHECK(run([&] { Inorder(t); }).empty());

	for (long double x : {30, 25, 50, 10, 28, 40, 60})
		BTreeInsert(t, x);
	BTreeInsert(t, 28); // a duplicate is ignored
	CHECK(run([&] { Inorder(t); }) == "10 25 28 30 40 50 60 ");
	CHECK(run([&] { Preorder(t); }) == "30 25 10 28 50 40 60 ");
	CHECK(run([&] { Postorder(t); }) == "10 28 25 40 60 50 30 ");
	CHECK(BTreeSearch(t, 30) && BTreeSearch(t, 10) && BTreeSearch(t, 60));
	CHECK(!BTreeSearch(t, 29));

	destroy(t);
	CHECK(t == nullptr);
	return failures();
}

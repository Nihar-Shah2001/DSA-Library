#pragma once
// Unbalanced binary search tree without duplicates. An empty tree is a null pointer.
#include <iostream>

struct BTree
{
	long double data = 0;
	BTree* lchild = nullptr;
	BTree* rchild = nullptr;
};

// Inserts x. Does nothing if x is already in the tree.
inline void BTreeInsert(BTree*& t, long double x)
{
	BTree** link = &t;
	while (*link)
	{
		BTree* node = *link;
		if (node->data == x)
			return;
		link = node->data < x ? &node->rchild : &node->lchild;
	}
	*link = new BTree{x, nullptr, nullptr};
}

// Prints node, left subtree, right subtree.
inline void Preorder(const BTree* p)
{
	if (p)
	{
		std::cout << p->data << " ";
		Preorder(p->lchild);
		Preorder(p->rchild);
	}
}

// Prints left subtree, node, right subtree, which is ascending order.
inline void Inorder(const BTree* p)
{
	if (p)
	{
		Inorder(p->lchild);
		std::cout << p->data << " ";
		Inorder(p->rchild);
	}
}

// Prints left subtree, right subtree, node.
inline void Postorder(const BTree* p)
{
	if (p)
	{
		Postorder(p->lchild);
		Postorder(p->rchild);
		std::cout << p->data << " ";
	}
}

// Returns true if x is in the tree.
inline bool BTreeSearch(const BTree* t, long double x)
{
	while (t)
	{
		if (t->data == x)
			return true;
		t = t->data < x ? t->rchild : t->lchild;
	}
	return false;
}

// Frees every node and sets the root to null.
inline void destroy(BTree*& t)
{
	if (t)
	{
		destroy(t->lchild);
		destroy(t->rchild);
		delete t;
		t = nullptr;
	}
}

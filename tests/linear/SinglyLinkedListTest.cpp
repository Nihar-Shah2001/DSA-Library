#include "dsa/linear/SinglyLinkedList.h"
#include "check.h"

static LList* make(std::initializer_list<long double> values)
{
	LList* list = nullptr;
	for (long double x : values)
		LLInsert(list, x, length(list));
	return list;
}

static std::string show(const LList* list)
{
	return run([&] { LLDisplay(list); });
}

static void testInsert()
{
	LList* list = nullptr;
	LLInsert(list, 2);    // empty
	LLInsert(list, 1);    // head, the default
	LLInsert(list, 4, 2); // end
	LLInsert(list, 3, 2); // middle
	CHECK(show(list) == "1 2 3 4 ");
	CHECK_THROWS(LLInsert(list, 9, -1), std::out_of_range);
	CHECK_THROWS(LLInsert(list, 9, 5), std::out_of_range);
	CHECK(length(list) == 4);
	destroy(list);
	CHECK(list == nullptr);
}

static void testQueries()
{
	LList* list = make({-3, -1, -2});
	CHECK(length(list) == 3 && sum(list) == -6 && Max(list) == -1);
	CHECK(LLSearch(list, -2) && !LLSearch(list, 7));
	destroy(list);

	CHECK(length(list) == 0 && sum(list) == 0 && !LLSearch(list, 0));
	CHECK_THROWS(Max(list), std::out_of_range);
}

static void testDelete()
{
	LList* list = make({1, 2, 3, 4});
	CHECK(LLDelete(list, 1) == 1); // head
	CHECK(LLDelete(list, 3) == 4); // end
	CHECK(show(list) == "2 3 ");
	CHECK_THROWS(LLDelete(list, 0), std::out_of_range);
	CHECK_THROWS(LLDelete(list, 3), std::out_of_range);
	CHECK(LLDelete(list, 2) == 3 && LLDelete(list, 1) == 2 && list == nullptr);
}

static void testIsSorted()
{
	LList* negative = make({-5, -1, 0, 0, 2});
	LList* unsorted = make({1, 3, 2});
	CHECK(LLisSorted(nullptr) && LLisSorted(negative) && !LLisSorted(unsorted));
	destroy(negative);
	destroy(unsorted);
}

static void testRemoveDuplicate()
{
	LList* list = make({1, 1, 1, 2, 3, 3});
	LLRemoveDuplicate(list);
	CHECK(show(list) == "1 2 3 ");
	destroy(list);
	LLRemoveDuplicate(list); // an empty list is fine
}

static void testReverse()
{
	LList* list = make({1, 2, 3});
	ReverseLL(list);
	CHECK(show(list) == "3 2 1 ");
	destroy(list);
	ReverseLL(list);
	CHECK(list == nullptr);
}

static void testMerge()
{
	LList* merged = MergeLL(make({2, 4, 6}), make({1, 4, 5, 9}));
	CHECK(show(merged) == "1 2 4 4 5 6 9 ");
	merged = MergeLL(merged, nullptr);
	CHECK(length(merged) == 7);
	merged = MergeLL(nullptr, merged);
	CHECK(length(merged) == 7);
	destroy(merged);
	CHECK(MergeLL(nullptr, nullptr) == nullptr);
}

int main()
{
	testInsert();
	testQueries();
	testDelete();
	testIsSorted();
	testRemoveDuplicate();
	testReverse();
	testMerge();
	return failures();
}

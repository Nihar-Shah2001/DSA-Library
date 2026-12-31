#include "dsa/linear/CircularLinkedList.h"
#include "check.h"

static std::string show(const CircularLL* list)
{
	return run([&] { Display(list); });
}

int main()
{
	CircularLL* list = nullptr;
	CHECK(Length(list) == 0 && show(list) == "\n");
	CHECK_THROWS(CircularLLInsert(list, 9, 1), std::out_of_range);
	CHECK_THROWS(Delete(list, 1), std::out_of_range);

	CircularLLInsert(list, 2, 0); // empty
	CHECK(list->next == list);
	CircularLLInsert(list, 1, 0); // head
	CircularLLInsert(list, 4, 2); // end
	CircularLLInsert(list, 3, 2); // middle
	CHECK(show(list) == "1 2 3 4 \n" && Length(list) == 4);
	CHECK_THROWS(CircularLLInsert(list, 9, -1), std::out_of_range);

	CHECK(Delete(list, 1) == 1); // head: the caller's pointer moves on
	CHECK(show(list) == "2 3 4 \n");
	CHECK(Delete(list, 3) == 4); // end
	CHECK(show(list) == "2 3 \n");
	CHECK_THROWS(Delete(list, 0), std::out_of_range);
	CHECK_THROWS(Delete(list, 3), std::out_of_range);
	CHECK(Delete(list, 2) == 3 && Delete(list, 1) == 2 && list == nullptr);

	for (int i = 0; i < 3; i++)
		CircularLLInsert(list, i, i);
	destroy(list);
	CHECK(list == nullptr);
	destroy(list); // an empty list is fine
	return failures();
}

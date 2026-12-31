#include "dsa/linear/DoublyLinkedList.h"
#include "check.h"

static std::string show(const DoublyLL* list)
{
	return run([&] { Display(list); });
}

// Checks that every prev pointer matches the next pointer leading to it.
static bool linked(const DoublyLL* list)
{
	const DoublyLL* prev = nullptr;
	for (; list; prev = list, list = list->next)
	{
		if (list->prev != prev)
			return false;
	}
	return true;
}

int main()
{
	DoublyLL* list = nullptr;
	Insert(list, 0, 2); // empty
	Insert(list, 0, 1); // head
	Insert(list, 2, 4); // end
	Insert(list, 2, 3); // middle
	CHECK(show(list) == "1 2 3 4 \n" && Length(list) == 4 && linked(list));
	CHECK_THROWS(Insert(list, -1, 9), std::out_of_range);
	CHECK_THROWS(Insert(list, 5, 9), std::out_of_range);

	Reverse(list);
	CHECK(show(list) == "4 3 2 1 \n" && linked(list));

	CHECK(Delete(list, 2) == 3 && linked(list)); // middle
	CHECK(Delete(list, 1) == 4 && linked(list)); // head
	CHECK(Delete(list, 2) == 1 && linked(list)); // end
	CHECK_THROWS(Delete(list, 0), std::out_of_range);
	CHECK_THROWS(Delete(list, 2), std::out_of_range);

	// The value comes back at full precision.
	Insert(list, 0, 0.1L);
	CHECK(Delete(list, 1) == 0.1L);

	destroy(list);
	CHECK(list == nullptr && Length(list) == 0);
	Reverse(list);
	CHECK(list == nullptr);
	return failures();
}

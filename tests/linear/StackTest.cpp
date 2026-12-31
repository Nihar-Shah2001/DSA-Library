#include "dsa/linear/Stack.h"
#include "check.h"

int main()
{
	Stack* st = nullptr;
	CHECK(isEmpty(st));
	CHECK_THROWS(pop(st), std::out_of_range);
	CHECK_THROWS(peek(st), std::out_of_range);

	push(st, 1);
	push(st, 2.5);
	push(st, -1);
	CHECK(!isEmpty(st) && peek(st) == -1);
	CHECK(run([&] { Display(st); }) == "-1 2.5 1 ");
	CHECK(pop(st) == -1 && pop(st) == 2.5 && pop(st) == 1 && isEmpty(st));

	push(st, 1);
	push(st, 2);
	destroy(st);
	CHECK(isEmpty(st));
	return failures();
}

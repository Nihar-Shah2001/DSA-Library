#include "dsa/linear/Queue.h"
#include "check.h"

int main()
{
	Queue* q = nullptr;
	CHECK(isEmpty(q) && rear(q) == nullptr);
	CHECK_THROWS(dequeue(q), std::out_of_range);
	CHECK_THROWS(peek(q), std::out_of_range);

	enqueue(q, 1);
	enqueue(q, 2.5); // not truncated to an integer
	enqueue(q, -1);
	CHECK(!isEmpty(q) && peek(q) == 1 && rear(q)->data == -1);
	CHECK(run([&] { Display(q); }) == "1 2.5 -1 ");
	CHECK(dequeue(q) == 1 && dequeue(q) == 2.5 && dequeue(q) == -1 && isEmpty(q));

	enqueue(q, 1);
	enqueue(q, 2);
	destroy(q);
	CHECK(isEmpty(q));
	return failures();
}

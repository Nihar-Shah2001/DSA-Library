#include "dsa/math/SparseMatrix.h"
#include "check.h"

static Sparse* read(const std::string& input)
{
	Sparse s;
	run([&] { create(&s); }, input);
	return new Sparse(s);
}

// For input that should be rejected.
static void readAndDiscard(const std::string& input)
{
	Sparse* s = read(input);
	destroy(s);
}

int main()
{
	Sparse* a = read("2 3 2  0 0 1  1 1 2");
	Sparse* b = read("2 3 3  0 2 4  1 0 5  1 1 3");
	CHECK(run([&] { display(*a); }) == "1 0 0 \n0 2 0 \n");

	Sparse* s = add(a, b);
	CHECK(s->num == 4); // (1, 1) is in both, so it is summed
	CHECK(run([&] { display(*s); }) == "1 0 4 \n5 5 0 \n");
	destroy(s);
	CHECK(s == nullptr);

	Sparse* rows = read("3 3 0"); // same number of columns only
	Sparse* cols = read("2 2 0"); // same number of rows only
	CHECK_THROWS(add(a, rows), std::invalid_argument);
	CHECK_THROWS(add(a, cols), std::invalid_argument);

	CHECK_THROWS(readAndDiscard("2 x"), std::runtime_error);
	CHECK_THROWS(readAndDiscard("2 2 1  0 0"), std::runtime_error);
	CHECK_THROWS(readAndDiscard("2 2 -1"), std::invalid_argument);
	CHECK_THROWS(readAndDiscard("2 2 1  2 0 1"), std::invalid_argument);        // outside
	CHECK_THROWS(readAndDiscard("2 2 2  1 0 1  0 0 1"), std::invalid_argument); // out of order
	CHECK_THROWS(readAndDiscard("2 2 2  0 0 1  0 0 1"), std::invalid_argument); // duplicate

	for (Sparse* m : {a, b, rows, cols})
		destroy(m);
	return failures();
}

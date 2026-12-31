#include "dsa/math/Polynomial.h"
#include "check.h"

static Poly* read(const std::string& input)
{
	Poly p;
	run([&] { CreatePoly(&p); }, input);
	return new Poly(p);
}

// For input that should be rejected.
static void readAndDiscard(const std::string& input)
{
	Poly* p = read(input);
	destroy(p);
}

int main()
{
	Poly* a = read("2  3 2  1 0");  // 3x^2 + 1
	Poly* b = read("2  -2 1  4 0"); // -2x + 4
	CHECK(run([&] { DisplayPoly(*a); }) == "3x^2 + 1x^0\n");

	Poly* s = addPoly(a, b);
	CHECK(run([&] { DisplayPoly(*s); }) == "3x^2 + -2x^1 + 5x^0\n");
	CHECK(EvalPoly(s, 2) == 13 && EvalPoly(s, 0) == 5);
	destroy(s);
	CHECK(s == nullptr);

	Poly* zero = read("0");
	CHECK(EvalPoly(zero, 3) == 0 && run([&] { DisplayPoly(*zero); }) == "\n");

	CHECK_THROWS(readAndDiscard("x"), std::runtime_error);
	CHECK_THROWS(readAndDiscard("1  3"), std::runtime_error);
	CHECK_THROWS(readAndDiscard("-1"), std::invalid_argument);
	CHECK_THROWS(readAndDiscard("2  1 0  3 2"), std::invalid_argument); // ascending

	for (Poly* p : {a, b, zero})
		destroy(p);
	return failures();
}

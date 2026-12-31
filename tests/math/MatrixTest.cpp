#include "dsa/math/Matrix.h"
#include "check.h"

int main()
{
	const double A[] = {1, 2, 3, 4, 5, 6};
	Matrix* m = new Matrix;

	DSet(m, A, 3);
	CHECK(DGet(m, 2, 2) == 2 && DGet(m, 1, 2) == 0);
	CHECK(run([&] { DDisplay(m); }) == "1 0 0 \n0 2 0 \n0 0 3 \n");
	CHECK_THROWS(DGet(m, 0, 1), std::out_of_range);
	CHECK_THROWS(DGet(m, 4, 4), std::out_of_range);

	LowTSet(m, A, 3);
	CHECK(triangleSize(m) == 3);
	CHECK(LowTGet(m, 2, 1) == 2 && LowTGet(m, 3, 2) == 5 && LowTGet(m, 1, 2) == 0);
	CHECK(run([&] { LowTDisplay(m); }) == "1 0 0 \n2 3 0 \n4 5 6 \n");
	CHECK_THROWS(LowTGet(m, 4, 1), std::out_of_range);

	UpTSet(m, A, 3);
	CHECK(UpTGet(m, 1, 2) == 2 && UpTGet(m, 2, 3) == 5 && UpTGet(m, 2, 1) == 0);
	CHECK(run([&] { UpTDisplay(m); }) == "1 2 3 \n0 4 5 \n0 0 6 \n");
	CHECK_THROWS(UpTGet(m, 1, 4), std::out_of_range);

	CHECK_THROWS(DSet(m, A, -1), std::invalid_argument);
	CHECK_THROWS(LowTSet(m, A, -1), std::invalid_argument);
	CHECK_THROWS(UpTSet(m, A, -1), std::invalid_argument);

	DSet(m, A, 0);
	CHECK(run([&] { DDisplay(m); }).empty());
	destroy(m);
	CHECK(m == nullptr);
	return failures();
}

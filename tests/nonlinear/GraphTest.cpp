#include "dsa/nonlinear/Graph.h"
#include "check.h"

int main()
{
	// 1 - 2, 1 - 3, 2 - 4, 3 - 4; vertex 5 is not connected.
	const double adjacency[] = {0, 1, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0};
	Matrix* g = new Matrix;
	setGraph(g, adjacency, 5);
	CHECK(GetGraph(g, 1, 2) == 1 && GetGraph(g, 2, 1) == 1 && GetGraph(g, 2, 3) == 0);
	CHECK_THROWS(GetGraph(g, 0, 1), std::out_of_range);
	CHECK_THROWS(GetGraph(g, 1, 6), std::out_of_range);
	CHECK(run([&] { DisplayGraph(g); }) == "0 1 1 0 0 \n"
	                                       "1 0 0 1 0 \n"
	                                       "1 0 0 1 0 \n"
	                                       "0 1 1 0 0 \n"
	                                       "0 0 0 0 0 \n");

	CHECK(run([&] { BFS(g, 1); }) == "1 2 3 4 \n");
	CHECK(run([&] { DFS(g, 1); }) == "1 2 4 3 \n");
	CHECK(run([&] { BFS(g, 5); }) == "5 \n");
	CHECK(run([&] { DFS(g, 5); }) == "5 \n");
	CHECK_THROWS(BFS(g, 0), std::out_of_range);
	CHECK_THROWS(DFS(g, 6), std::out_of_range);

	run([&] { setGraph(g, 2); }, "0 7 0");
	CHECK(triangleSize(g) == 2 && GetGraph(g, 1, 2) == 7);
	CHECK_THROWS(run([&] { setGraph(g, 2); }, "0 x"), std::runtime_error);
	CHECK_THROWS(setGraph(g, -1), std::invalid_argument);
	CHECK(GetGraph(g, 1, 2) == 7); // unchanged by the failed calls
	destroy(g);
	CHECK(g == nullptr);
	return failures();
}

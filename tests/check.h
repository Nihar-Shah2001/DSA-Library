#pragma once
// Minimal test helpers. A test's main() runs its checks and returns failures().
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

inline int& failures()
{
	static int count = 0;
	return count;
}

inline void check(bool ok, const char* what, const char* file, int line)
{
	if (!ok)
	{
		std::cerr << file << ":" << line << ": failed: " << what << "\n";
		failures()++;
	}
}

// Unlike assert(), these also run in Release builds and carry on after a failure.
#define CHECK(condition) check((condition), #condition, __FILE__, __LINE__)
#define CHECK_THROWS(expression, exception)                                                        \
	check(throws<exception>([&] { (void)(expression); }), #expression " throws " #exception,       \
	      __FILE__, __LINE__)

template <typename Exception> bool throws(const std::function<void()>& fn)
{
	try
	{
		fn();
	}
	catch (const Exception&)
	{
		return true;
	}
	return false;
}

// Points a stream at another buffer until the end of the scope.
class Redirect
{
public:
	Redirect(std::ios& stream, std::streambuf* buffer)
	    : stream(stream), original(stream.rdbuf(buffer))
	{
	}
	~Redirect()
	{
		stream.rdbuf(original);
	}
	Redirect(const Redirect&) = delete;
	Redirect& operator=(const Redirect&) = delete;

private:
	std::ios& stream;
	std::streambuf* original;
};

// Runs fn with the given standard input and returns what it printed.
inline std::string run(const std::function<void()>& fn, const std::string& input = "")
{
	std::istringstream in(input);
	std::ostringstream out;
	const Redirect redirectIn(std::cin, in.rdbuf());
	const Redirect redirectOut(std::cout, out.rdbuf());
	std::cin.clear();
	fn();
	return out.str();
}

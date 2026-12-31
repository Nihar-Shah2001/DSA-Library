#pragma once
// Polynomial as an array of terms, which must be in descending order of exponent.
#include <cmath>
#include <iostream>
#include <stdexcept>

struct Term
{
	int coeff = 0;
	int exp = 0;
};

struct Poly
{
	int n = 0; // number of terms
	Term* terms = nullptr;
};

// Reads a polynomial from standard input into p. Any terms p already had are
// not freed. Throws std::runtime_error if the input is not a number, or
// std::invalid_argument if the number of terms is negative or the exponents
// are not descending; p is then left unchanged.
inline void CreatePoly(Poly* p)
{
	Poly in;
	std::cout << "Number of terms: ";
	if (!(std::cin >> in.n))
		throw std::runtime_error("CreatePoly: expected a number");
	if (in.n < 0)
		throw std::invalid_argument("CreatePoly: number of terms must not be negative");

	std::cout << "Enter terms (coefficient exponent), highest exponent first:\n";
	in.terms = new Term[in.n];
	for (int i = 0; i < in.n; i++)
	{
		if (!(std::cin >> in.terms[i].coeff >> in.terms[i].exp))
		{
			delete[] in.terms;
			throw std::runtime_error("CreatePoly: expected a number");
		}
		if (i > 0 && in.terms[i].exp >= in.terms[i - 1].exp)
		{
			delete[] in.terms;
			throw std::invalid_argument("CreatePoly: exponents must be descending");
		}
	}
	*p = in;
}

// Prints the polynomial, for example "3x^2 + -2x^1 + 1x^0", then a newline.
inline void DisplayPoly(const Poly& p)
{
	for (int i = 0; i < p.n; i++)
	{
		if (i > 0)
			std::cout << " + ";
		std::cout << p.terms[i].coeff << "x^" << p.terms[i].exp;
	}
	std::cout << "\n";
}

// Returns the sum as a new polynomial, which the caller frees with destroy().
inline Poly* addPoly(const Poly* p1, const Poly* p2)
{
	Term* terms = new Term[p1->n + p2->n];
	int i = 0, j = 0, k = 0;
	while (i < p1->n && j < p2->n)
	{
		if (p1->terms[i].exp > p2->terms[j].exp)
			terms[k++] = p1->terms[i++];
		else if (p1->terms[i].exp < p2->terms[j].exp)
			terms[k++] = p2->terms[j++];
		else
		{
			terms[k] = p1->terms[i++];
			terms[k++].coeff += p2->terms[j++].coeff;
		}
	}
	while (i < p1->n)
		terms[k++] = p1->terms[i++];
	while (j < p2->n)
		terms[k++] = p2->terms[j++];
	return new Poly{k, terms};
}

// Returns the value of the polynomial at x.
inline long double EvalPoly(const Poly* p, long double x)
{
	long double val = 0;
	for (int i = 0; i < p->n; i++)
		val += p->terms[i].coeff * std::pow(x, p->terms[i].exp);
	return val;
}

// Frees a polynomial created with new, such as the result of addPoly(), and
// sets the pointer to null.
inline void destroy(Poly*& p)
{
	if (p)
		delete[] p->terms;
	delete p;
	p = nullptr;
}

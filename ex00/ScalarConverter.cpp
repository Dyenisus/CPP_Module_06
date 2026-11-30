/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:10:54 by yesoytur          #+#    #+#             */
/*   Updated: 2026/11/30 19:10:55 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cerrno>
#include <cmath>
#include <cctype>
#include <climits>
#include <limits>

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &other) { (void)other; }
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return *this;
}
ScalarConverter::~ScalarConverter() {}

enum e_type { CHAR, INT, FLOAT, DOUBLE, PSEUDO, INVALID };

static e_type detectType(const std::string &s)
{
	if (s.length() == 1 && !std::isdigit(static_cast<unsigned char>(s[0])))
		return CHAR;
	if (s == "nan" || s == "nanf" || s == "+inf" || s == "-inf"
		|| s == "+inff" || s == "-inff" || s == "inf" || s == "inff")
		return PSEUDO;

	size_t i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	size_t digits = 0;
	while (i < s.length() && std::isdigit(static_cast<unsigned char>(s[i])))
	{
		i++;
		digits++;
	}
	if (i == s.length())
		return digits ? INT : INVALID;
	if (s[i] != '.')
		return INVALID;
	i++;
	while (i < s.length() && std::isdigit(static_cast<unsigned char>(s[i])))
	{
		i++;
		digits++;
	}
	if (digits == 0)
		return INVALID;
	if (i == s.length())
		return DOUBLE;
	if (s[i] == 'f' && i + 1 == s.length())
		return FLOAT;
	return INVALID;
}

// C++98 has no std::isnan / std::isinf (added in C++11).
// NaN is the only value that is not equal to itself.
static bool isNan(double d)
{
	return d != d;
}

static bool isInf(double d)
{
	return d == std::numeric_limits<double>::infinity()
		|| d == -std::numeric_limits<double>::infinity();
}

// strtod sets ERANGE on overflow (returns +-HUGE_VAL) and on underflow
// (returns ~0). Only overflow makes the conversion impossible.
static bool strtodOverflowed(double d)
{
	return errno == ERANGE && (d == HUGE_VAL || d == -HUGE_VAL);
}

// A double rounds to a finite float below FLT_MAX + half a float step
// (step at the top is 2^104); at or above that it becomes inf.
static bool overflowsFloat(double d)
{
	return std::fabs(d) >= static_cast<double>(std::numeric_limits<float>::max())
		+ std::ldexp(1.0, 103);
}

// Same rule as int: the fraction is dropped (truncation toward zero) and the
// result must be in [0, 127]. So -0.5 -> 0 and 127.9 -> 127, matching int.
static void printChar(double d)
{
	std::cout << "char: ";
	if (isNan(d) || d <= -1.0 || d >= 128.0)
	{
		std::cout << "impossible" << std::endl;
		return;
	}
	int c = static_cast<int>(d);
	if (!std::isprint(c))
		std::cout << "Non displayable";
	else
		std::cout << "'" << static_cast<char>(c) << "'";
	std::cout << std::endl;
}

static void printInt(double d)
{
	std::cout << "int: ";
	if (isNan(d) || d < static_cast<double>(INT_MIN)
		|| d > static_cast<double>(INT_MAX))
		std::cout << "impossible";
	else
		std::cout << static_cast<int>(d);
	std::cout << std::endl;
}

static std::string formatPrecision(double v, int precision)
{
	std::ostringstream oss;
	oss << std::setprecision(precision) << v;
	return oss.str();
}

// True if the text reads back to the same value at the target type's precision.
static bool readsBack(const std::string &s, double v, bool isFloat)
{
	double back = std::strtod(s.c_str(), NULL);
	if (isFloat)
		return static_cast<float>(back) == static_cast<float>(v);
	return back == v;
}

// Prints "x.0" for whole values. Otherwise uses digits10 significant digits,
// or the full 9 (float) / 17 (double) when digits10 would hide the real value.
// (max_digits10 is C++11, so the values are written out for C++98.)
static void printFloating(double v, const char *suffix, int precision,
	bool isFloat)
{
	if (isNan(v))
		std::cout << "nan";
	else if (isInf(v))
		std::cout << (v > 0 ? "+inf" : "-inf");
	else if (v == std::floor(v) && std::fabs(v) < 1e16)
		std::cout << std::fixed << std::setprecision(1) << v;
	else
	{
		std::string s = formatPrecision(v, precision);
		if (!readsBack(s, v, isFloat))
			s = formatPrecision(v, isFloat ? 9 : 17);
		if (s.find_first_of(".eE") == std::string::npos)
			s += ".0";
		std::cout << s;
	}
	std::cout.unsetf(std::ios::fixed);
	std::cout << suffix << std::endl;
}

static void printFloat(double d)
{
	std::cout << "float: ";
	if (!isNan(d) && !isInf(d)
		&& overflowsFloat(d))
	{
		std::cout << "impossible" << std::endl;
		return;
	}
	float f = static_cast<float>(d);
	printFloating(static_cast<double>(f), "f",
		std::numeric_limits<float>::digits10, true);
}

static void printDouble(double d)
{
	std::cout << "double: ";
	printFloating(d, "", std::numeric_limits<double>::digits10, false);
}

static void printAll(double d)
{
	printChar(d);
	printInt(d);
	printFloat(d);
	printDouble(d);
}

static void printImpossible()
{
	std::cout << "char: impossible" << std::endl
		<< "int: impossible" << std::endl
		<< "float: impossible" << std::endl
		<< "double: impossible" << std::endl;
}

void ScalarConverter::convert(const std::string &literal)
{
	if (literal.empty())
		return printImpossible();

	e_type type = detectType(literal);
	const char *str = literal.c_str();
	char *end = NULL;

	errno = 0;
	switch (type)
	{
		case CHAR:
			// via unsigned char: a byte above 127 must not turn negative.
			printAll(static_cast<double>(
				static_cast<unsigned char>(literal[0])));
			break;
		case INT:
		{
			long l = std::strtol(str, &end, 10);
			// Too big for int but still a valid number: let float/double show it.
			if (errno == ERANGE || l < INT_MIN || l > INT_MAX)
			{
				errno = 0;
				double d = std::strtod(str, &end);
				if (strtodOverflowed(d))
					return printImpossible();
				return printAll(d);
			}
			printAll(static_cast<double>(static_cast<int>(l)));
			break;
		}
		case FLOAT:
		{
			// strtof is C99, not C++98: parse as double, then range-check for float.
			double d = std::strtod(str, &end);
			if (strtodOverflowed(d) || overflowsFloat(d))
				return printImpossible();
			float f = static_cast<float>(d);
			printAll(static_cast<double>(f));
			break;
		}
		case DOUBLE:
		case PSEUDO:
		{
			double d = std::strtod(str, &end);
			if (strtodOverflowed(d))
				return printImpossible();
			printAll(d);
			break;
		}
		default:
			printImpossible();
	}
}

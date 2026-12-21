/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waroon <waroon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 20:41:54 by waroon            #+#    #+#             */
/*   Updated: 2026/12/21 17:46:17 by waroon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/ScalarConverter.hpp"
#include <iostream>
#include <limits>
#include <cerrno>
#include <cstdlib>
#include <cctype>
#include <cmath>

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter& others)
{
	(void)others;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter &other)
{
	(void)other;
	return (*this);
}

ScalarConverter::~ScalarConverter()
{
}

static bool isPseudo(const std::string &literal);
static bool isChar(const std::string &literal);
static bool isInt(const std::string &literal);
static bool isFloat(const std::string &literal);
static bool isDouble(const std::string &literal);
static void printChar(char c);
static void printFloat(float f);
static void printDouble(double d);
static void printPseudo(const std::string &literal);
static void convertFromChar(const std::string &literal);
static void convertFromInt(const std::string &literal);
static void convertFromFloat(const std::string &literal);
static void convertFromDouble(const std::string &literal);
static void printImpossible(void);

void ScalarConverter::convert(const std::string &literal)
{
	if (isPseudo(literal))
		printPseudo(literal);
	else if (isChar(literal))
		convertFromChar(literal);
	else if (isInt(literal))
		convertFromInt(literal);
	else if (isFloat(literal))
		convertFromFloat(literal);
	else if (isDouble(literal))
		convertFromDouble(literal);
	else
		printImpossible();
}

static void printPseudo(const std::string &literal)
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	if (literal == "-inff" || literal == "+inff" || literal == "nanf")
	{
		std::cout << "float: " << literal << std::endl;
		std::cout << "double: " << literal.substr(0, literal.length() - 1) << std::endl;
	}
	else
	{
		std::cout << "float: " << literal << "f" << std::endl;
		std::cout << "double: " << literal << std::endl;
	}
}

static void convertFromChar(const std::string &literal)
{
	char c = literal[0];

	printChar(c);
	std::cout << "int: " << static_cast<int>(c) << std::endl;
	printFloat(static_cast<float>(c));
	printDouble(static_cast<double>(c));
}

static void convertFromInt(const std::string &literal)
{
	int i = static_cast<int>(std::strtol(literal.c_str(), NULL, 10));

	if (i < 0 || i > 127)
		std::cout << "char: impossible" << std::endl;
	else
		printChar(static_cast<char>(i));
	std::cout << "int: " << i << std::endl;
	printFloat(static_cast<float>(i));
	printDouble(static_cast<double>(i));
}

static void convertFromFloat(const std::string &literal)
{
	float f = static_cast<float>(std::strtod(literal.c_str(), NULL));
	double d = static_cast<double>(f);

	if (d <= -1.0 || d >= 128.0)
		std::cout << "char: impossible" << std::endl;
	else
		printChar(static_cast<char>(f));

	if (d < static_cast<double>(std::numeric_limits<int>::min())
		|| d > static_cast<double>(std::numeric_limits<int>::max()))
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(f) << std::endl;

	printFloat(f);
	printDouble(d);
}

static void convertFromDouble(const std::string &literal)
{
	double d = std::strtod(literal.c_str(), NULL);

	if (d <= -1.0 || d >= 128.0)
		std::cout << "char: impossible" << std::endl;
	else
		printChar(static_cast<char>(d));

	if (d < static_cast<double>(std::numeric_limits<int>::min())
		|| d > static_cast<double>(std::numeric_limits<int>::max()))
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(d) << std::endl;

	if (d < -static_cast<double>(std::numeric_limits<float>::max())
		|| d > static_cast<double>(std::numeric_limits<float>::max()))
		std::cout << "float: impossible" << std::endl;
	else
		printFloat(static_cast<float>(d));

	printDouble(d);
}

static void printImpossible(void)
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

static bool isPseudo(const std::string &literal)
{
	return (literal == "-inf" || literal == "+inf" || literal == "nan"
		|| literal == "-inff" || literal == "+inff" || literal == "nanf");
}

static bool isChar(const std::string &literal)
{
	return (literal.length() == 1
		&& std::isprint(static_cast<unsigned char>(literal[0]))
		&& !std::isdigit(static_cast<unsigned char>(literal[0])));
}

static bool isInt(const std::string &literal)
{
	if (literal.empty() || std::isspace(static_cast<unsigned char>(literal[0])))
		return (false);

	errno = 0;
	char *end = NULL;
	long val = std::strtol(literal.c_str(), &end, 10);
	return (errno != ERANGE
		&& end != literal.c_str()
		&& *end == '\0'
		&& val >= std::numeric_limits<int>::min()
		&& val <= std::numeric_limits<int>::max());
}

static bool isFloat(const std::string &literal)
{
	if (literal.empty()
		|| std::isspace(static_cast<unsigned char>(literal[0]))
		|| literal.find('.') == std::string::npos
		|| literal.find_first_of("eExX") != std::string::npos)
		return (false);

	errno = 0;
	char *end = NULL;
	double val = std::strtod(literal.c_str(), &end);
	return (errno != ERANGE
		&& end != literal.c_str()
		&& *end == 'f'
		&& *(end + 1) == '\0'
		&& val >= -std::numeric_limits<float>::max()
		&& val <= std::numeric_limits<float>::max());
}

static bool isDouble(const std::string &literal)
{
	if (literal.empty()
		|| std::isspace(static_cast<unsigned char>(literal[0]))
		|| literal.find('.') == std::string::npos
		|| literal.find_first_of("eExX") != std::string::npos)
		return (false);

	errno = 0;
	char *end = NULL;
	std::strtod(literal.c_str(), &end);
	return (errno != ERANGE && end != literal.c_str() && *end == '\0');
}

static void printChar(char c)
{
	if (std::isprint(static_cast<unsigned char>(c)))
		std::cout << "char: '" << c << "'" << std::endl;
	else
		std::cout << "char: Non displayable" << std::endl;
}

static void printFloat(float f)
{
	std::cout << "float: " << f;
	if (f == std::floor(f) && std::fabs(f) < 1e6f)
		std::cout << ".0";
	std::cout << "f" << std::endl;
}

static void printDouble(double d)
{
	std::cout << "double: " << d;
	if (d == std::floor(d) && std::fabs(d) < 1e6)
		std::cout << ".0";
	std::cout << std::endl;
}

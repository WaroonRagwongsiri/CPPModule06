/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waroon <waroon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:08:01 by waroon            #+#    #+#             */
/*   Updated: 2026/12/21 17:45:58 by waroon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/A.hpp"
#include "../includes/B.hpp"
#include "../includes/C.hpp"

#include <iostream>
#include <cstdlib>

#define RED		"\033[31m"
#define GREEN	"\033[32m"
#define BLUE	"\033[34m"
#define RESET	"\033[0m"

Base *generate(void)
{
	int r = std::rand() % 3;
	if (r == 0)
		return new A();
	if (r == 1)
		return new B();
	return new C();
}

void identify(Base* p)
{
	if (dynamic_cast<A *>(p) != NULL)
		std::cout << RED "A" RESET << std::endl;
	else if (dynamic_cast<B *>(p) != NULL)
		std::cout << GREEN "B" RESET << std::endl;
	else if (dynamic_cast<C *>(p) != NULL)
		std::cout << BLUE "C" RESET << std::endl;
}

void identify(Base& p)
{
	try
	{
		(void) dynamic_cast<A&>(p);
		std::cout << RED "A" RESET << std::endl;
		return ;
	}
	catch (...) {}
	try
	{
		(void) dynamic_cast<B&>(p);
		std::cout << GREEN "B" RESET << std::endl;
		return ;
	}
	catch (...) {}
	try
	{
		(void) dynamic_cast<C&>(p);
		std::cout << BLUE "C" RESET << std::endl;
		return ;
	}
	catch (...) {}
}

int main(void)
{
	A a;
	B b;
	C c;
	std::cout << "Real" << std::endl;
	identify(a);
	identify(&a);
	identify(b);
	identify(&b);
	identify(c);
	identify(&c);
	std::cout << std::endl;

	std::cout << "Generated" << std::endl;
	for (int i = 0; i < 5; i++)
	{
		Base *p = generate();
		identify(p);
		identify(*p);
		delete p;
	}
	return (0);
}

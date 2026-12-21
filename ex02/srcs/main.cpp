/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waroon <waroon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 16:08:01 by waroon            #+#    #+#             */
/*   Updated: 2026/12/21 16:31:10 by waroon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/A.hpp"
#include "../includes/B.hpp"
#include "../includes/C.hpp"

#include <iostream>
#include <cstdlib>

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
	if (dynamic_cast<A *>(p))
		std::cout << "actually A" << std::endl;
	else if (dynamic_cast<B* >(p))
		std::cout << "actually B" << std::endl;
	else if (dynamic_cast<C* >(p))
		std::cout << "actually C" << std::endl;
}

void identify(Base& p)
{
	try
	{
		(void) dynamic_cast<A&>(p);
		std::cout << "actually A" << std::endl;
	}
	catch (...) {}
	try
	{
		(void) dynamic_cast<B&>(p);
		std::cout << "actually B" << std::endl;
	}
	catch (...) {}
	try
	{
		(void) dynamic_cast<C&>(p);
		std::cout << "actually C" << std::endl;
	}
	catch (...) {}
}

int main(void)
{
	A a;
	B b;
	C c;
	identify(&a);
	identify(a);
	std::cout << std::endl;
	identify(&b);
	identify(b);
	std::cout << std::endl;
	identify(&c);
	identify(c);
	return (0);
}

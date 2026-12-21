/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waroon <waroon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 15:46:45 by waroon            #+#    #+#             */
/*   Updated: 2026/12/21 15:55:48 by waroon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Serializer.hpp"
#include <cstddef>
#include <iostream>

int main(void)
{
	Data *d = new Data();
	Data *ptr = NULL;
	uintptr_t raw = 0;

	d->val = 999;
	std::cout << d << std::endl;

	std::cout << std::endl;

	raw = Serializer::serialize(d);
	ptr = Serializer::deserialize(raw);

	std::cout << "0x" << std::hex << raw << std::dec << std::endl;
	std::cout << ptr << std::endl;


	std::cout << ptr->val << std::endl;
	std::cout << d->val << std::endl;
	delete d;
	return (0);
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: waroon <waroon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 15:45:40 by waroon            #+#    #+#             */
/*   Updated: 2026/12/21 15:53:56 by waroon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/Data.hpp"

Data::Data() : val(0)
{
}

Data::Data(const Data& others) : val(others.val)
{
}

Data& Data::operator=(const Data &others)
{
	if (this != &others)
		this->val = others.val;
	return (*this);
}

Data::~Data()
{
}

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:31:03 by yesoytur          #+#    #+#             */
/*   Updated: 2026/11/30 19:31:04 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"

Data::Data() : id(0), name("") {}

Data::Data(const Data &other) : id(other.id), name(other.name) {}

Data &Data::operator=(const Data &other)
{
	if (this != &other)
	{
		id = other.id;
		name = other.name;
	}
	return *this;
}

Data::~Data() {}

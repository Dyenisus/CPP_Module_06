/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:11:13 by yesoytur          #+#    #+#             */
/*   Updated: 2026/11/30 19:11:14 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include <iostream>

int main()
{
	Data		data;
	data.id = 42;
	data.name = "yesoytur";

	uintptr_t	raw = Serializer::serialize(&data);
	Data		*back = Serializer::deserialize(raw);

	std::cout << "original ptr: " << &data << std::endl;
	std::cout << "raw value:    " << raw << std::endl;
	std::cout << "deserialized: " << back << std::endl;
	std::cout << "equal:        " << (back == &data ? "yes" : "no") << std::endl;
	std::cout << "data:         " << back->id << " " << back->name << std::endl;
	return 0;
}

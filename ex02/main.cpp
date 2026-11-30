/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yesoytur <yesoytur@student.42istanbul.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 19:11:59 by yesoytur          #+#    #+#             */
/*   Updated: 2026/11/30 19:12:00 by yesoytur         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "identify.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));
	for (int i = 0; i < 5; i++)
	{
		Base *p = generate();
		std::cout << "ptr: ";
		identify(p);
		std::cout << "ref: ";
		identify(*p);
		delete p;
	}
	return 0;
}

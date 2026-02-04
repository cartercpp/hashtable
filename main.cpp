#include <iostream>
#include <string>
#include <array>
#include "hashtable.hpp"

int main()
{
	hashtable<unsigned int, std::string>
		hTable;

	const std::array<std::string, 10> numbers{
		"one", "two", "three", "four", "five",
		"six", "seven", "eight", "nine", "ten"
	};

	for (unsigned int i = 0; i < 10; ++i)
		hTable.emplace(i, numbers[i]);

	for (unsigned int i = 0; i < 10; ++i)
		std::cout << hTable.at(i) << '\n';
	std::cin.get();
}
#include <iostream>
#include <string>
#include <cstdlib>

int main()
{
	std::string col = "2374";
	std::cout << std::strtol(&col, nullptr, 10) + 3 << "\n";
	std::cout << col;

}

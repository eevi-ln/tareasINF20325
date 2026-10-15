#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>

int main()
{
	std::istringstream test("ThisIsATest\t    2     \n");
	std::string line;
	std::getline(test, line, '\n');
	std::string comando;

	std::cout << line << '\n';
	
	short argNum = 0;

	short l = 0;
	short r = line.find_first_of(" \t", l);
	comando = line.substr(l, r-l);

	std::string arg;
	std::string temp;

	l = line.find_first_not_of(" \t", r);
	for(int i = 0; i < l; i++)
	{
		if(line[i] != '\t') std::cout << ' ';
		else std::cout << line[i];
	}
	std::cout << "^\n";
	std::cout << l << "\n";

	if(l != -1)
	{
		argNum = 1;
		r = line.find_first_of(" \t", l+1);
		for(int i = 0; i < r; i++)
		{
			if(line[i] != '\t') std::cout << ' ';
			else std::cout << line[i];
		}
		std::cout << "^\n";
		std::cout << r << "\n";

		arg = line.substr(l, r-l);

		if(r != -1)
		{
			argNum = 2;
			temp = line.substr(r);

		}
	}

	std::cout << '\n' << argNum << '\n'
		  << "|" << comando
		  << "|" << arg
		  << "|" << temp << "|\n";
}

#include <iostream>
#include <fstream>

int main(int argc, char* argv[])
{
	std::string path(argv[1]);
	std::fstream file(path, std::ios::in);

	if(!file.is_open())
	{
		std::cout << "no abierto\n";
		return 0;
	}

	while(!file.eof())
	{
		std::string line;
		std::getline(file, line, '\n');
		std::cout << line << '\n';
	}

	return 1;
}

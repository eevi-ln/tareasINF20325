#include <iostream>
#include <string>

void truncarEspacios(std::string* s)
{
	std::string result;
	std::string temp;

	short l{0}, r{0};
	while(l != -1 && r != -1)
	{
		r = s->find('|', l+1);

		if(l != -1)
			temp = s->substr(l+(l == 0 ? 0 : 1), r-l-1+(l == 0 ? 1 : 0));

		l = r;
		while(temp[temp.length()-1] == ' ') temp.pop_back();
		if(temp.find_first_not_of(" \t", 0) != -1)
			temp = temp.substr(temp.find_first_not_of(" \t", 0), -1);
		result += temp+'|';
		std::cout << '|' << temp << "|\n";
	}
	if((*s)[s->length()-1] != '|') result.pop_back();

	*s = result;
	return;

}

int main()
{
	std::string s("           	ID   | NOMBRE      |COSTE|ATAQUE|EFECTO");

	std::cout << s << "\n";

	truncarEspacios(&s);
	std::cout << s << "\n";

	return 0;


}

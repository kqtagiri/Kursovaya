#include "mistakes.h"

int Int() {
	int a = 0, size = 0;
	char press;
	do {
		press = _getch();
		if (press >= '0' && press <= '9') {
			a = a * 10 + (press - '0');
			size++;
			std::cout << (press - '0');
		}
		if (press == 8 && size != 0) {
			a /= 10;
			size--;
			std::cout << "\b \b";
		}
	} while (press != 13 || size == 0);
	return a;
}

int IntForFilter() {
	std::string s = "";
	char press;
	do {
		press = _getch();
		if ((press >= '0' && press <= '9') || (press == '-' && s.size() == 0)) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	} while (press != 13 || s.empty() || s == "-");
	return std::stoi(s);
}

double Double() {
	std::string s = "";
	int count = 0;
	char press;
	do {
		press = _getch();
		if ((press >= '0' && press <= '9') || (press == '.' && count == 0)) {
			s += press;
			std::cout << press;
			if (press == '.')
				count++;
		}
		if (press == 8 && !s.empty()) {
			if (s[s.size() - 1] == '.')
				count--;
			s.pop_back();
			std::cout << "\b \b";
		}
	} while (press != 13 || s.empty());
	return std::stod(s);
}

double DoubleForFilter() {
	std::string s = "";
	int count = 0;
	char press;
	do {
		press = _getch();
		if ((press >= '0' && press <= '9') || (press == '.' && count == 0) || (press == '-' && s.size() == 0)) {
			s += press;
			std::cout << press;
			if (press == '.')
				count++;
		}
		if (press == 8 && !s.empty()) {
			if (s[s.size() - 1] == '.')
				count--;
			s.pop_back();
			std::cout << "\b \b";
		}
	} while (press != 13 || s.empty() || s == "-");
	return std::stod(s);
}

std::string OnlySmallLetters() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if (press >= 'a' && press <= 'z') {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string OnlyHighLetters() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if (press >= 'A' && press <= 'Z') {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string OnlyLetters() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if ((press >= 'a' && press <= 'z') || (press >= 'A' && press <= 'Z')) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string LettersWithInt() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if ((press >= 'a' && press <= 'z') || (press >= 'A' && press <= 'Z') || (press >= '0' && press <= '9')) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string WithRussianLetters() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if ((press >= 'a' && press <= 'z') || (press >= 'A' && press <= 'Z') || (press >= 'à' && press <= 'ÿ') || (press >= 'À' && press <= 'ß') || (press >= '0' && press <= '9')) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string StringForFilter() {
	std::string s = "";
	char press = ' ';
	while (press != 13) {
		press = _getch();
		if ((press >= 'a' && press <= 'z') || (press >= 'A' && press <= 'Z') || (press >= 'à' && press <= 'ÿ') || (press >= 'À' && press <= 'ß') || (press >= '0' && press <= '9')) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

std::string OnlyRussianLetters() {
	std::string s = "";
	char press = ' ';
	while (press != 13 || s.empty()) {
		press = _getch();
		if ((press >= 'à' && press <= 'ÿ') || (press >= 'À' && press <= 'ß')) {
			s += press;
			std::cout << press;
		}
		if (press == 8 && !s.empty()) {
			s.pop_back();
			std::cout << "\b \b";
		}
	}
	return s;
}

char PasswordLetters() {//0-9, a-z, A-Z, backspace, enter
	std::string s = "";
	char press = ' ';
	while (true) {
		press = _getch();
		if ((press >= 'a' && press <= 'z') || (press >= 'A' && press <= 'Z') || (press >= '0' && press <= '9') || press == 8 || press == 13)
			return press;
		else
			continue;
	}
}

std::string TransformToLower(std::string s) {
	for (int i = 0; i < s.size(); i++) {
		if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))
			s[i] = tolower(s[i]);
		else {
			switch (s[i])
			{
			case 'À': s[i] = 'à'; break;
			case 'Á': s[i] = 'á'; break;
			case 'Â': s[i] = 'â'; break;
			case 'Ã': s[i] = 'ã'; break;
			case 'Ä': s[i] = 'ä'; break;
			case 'Å': s[i] = 'å'; break;
			case 'Æ': s[i] = 'æ'; break;
			case 'Ç': s[i] = 'ç'; break;
			case 'È': s[i] = 'è'; break;
			case 'É': s[i] = 'é'; break;
			case 'Ê': s[i] = 'ê'; break;
			case 'Ë': s[i] = 'ë'; break;
			case 'Ì': s[i] = 'ì'; break;
			case 'Í': s[i] = 'í'; break;
			case 'Î': s[i] = 'î'; break;
			case 'Ï': s[i] = 'ï'; break;
			case 'Ð': s[i] = 'ð'; break;
			case 'Ñ': s[i] = 'ñ'; break;
			case 'Ò': s[i] = 'ò'; break;
			case 'Ó': s[i] = 'ó'; break;
			case 'Ô': s[i] = 'ô'; break;
			case 'Õ': s[i] = 'õ'; break;
			case 'Ö': s[i] = 'ö'; break;
			case '×': s[i] = '÷'; break;
			case 'Ø': s[i] = 'ø'; break;
			case 'Ù': s[i] = 'ù'; break;
			case 'Ú': s[i] = 'ú'; break;
			case 'Û': s[i] = 'û'; break;
			case 'Ü': s[i] = 'ü'; break;
			case 'Ý': s[i] = 'ý'; break;
			case 'Þ': s[i] = 'þ'; break;
			case 'ß': s[i] = 'ÿ'; break;
			}
		}
	}
	return s;
}

void SortCollection(std::vector<int>& collection) {
	std::sort(collection.begin(), collection.end());
}
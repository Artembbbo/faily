#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>
bool is_mark(char);
bool is_right(size_t, size_t, std::string&);
int main() {
	int32_t counter = 0;
	size_t start = 0;
	size_t end = 0;
	size_t max_length = 0;
	size_t word_size;
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	std::ifstream file("input.txt");
	if (file.peek() == EOF) {
		std::cout << "File empty";
		return 0;
	}
	std::vector<std::string> strs;
	std::string str;
	if (file.is_open()) {
		while (std::getline(file, str)) {
			strs.push_back(str);
		}
		file.close();
	}
	else {
		std::cout << "Cant open file";
		return 0;
	}
	
	for (size_t i = 0; i < strs.size();i++) {
		for (size_t j = 0; j < strs[i].size(); j++) {
			if (is_mark(strs[i][j]) == 0) {
				start = j;
				while (j < strs[i].size() && is_mark(strs[i][j]) == 0) {
					j++;
				}
				end = j;
				word_size = end - start;
				if (is_right(start, end, strs[i]) == 1 && word_size > max_length) {
					max_length = word_size;
				}
				if (j < strs[i].size()) { j--; }
			}
		}
	}
	for (size_t k = 0; k < strs.size(); k++) {
		for (size_t o = 0; o < strs[k].size(); o++) {
			if (is_mark(strs[k][o]) == 0) {
				start = o;
				while (o < strs[k].size() && is_mark(strs[k][o]) == 0) {
					o++;
				}
				end = o;
				word_size = end - start;
				if (is_right(start, end, strs[k]) == 1 && word_size == max_length) {
					for (size_t y = start; y < end; y++) {
						std::cout << strs[k][y];
					}
					std::cout << std::endl;
					counter++;
					if (counter > 10) { return 0; }
				}
				if (o < strs[k].size()) { o--; }
			}
		}
	}
	if (max_length == 0) {
		std::cout << "No words in file";
	}
}
bool is_mark(char sym) {
	if (sym >= 'A' && sym <= 'Z') { return false; }
	if (sym >= 'a' && sym <= 'z') { return false; }
	if (sym >= '0' && sym <= '9') { return false; }
	unsigned char usym = static_cast<unsigned char>(sym);
	if (usym >= 192 && usym <= 223 && usym != 215) { return false; }
	if (usym >= 224 && usym <= 255 && usym != 247) { return false; }
	if (usym == 168 || usym == 184) { return false; }
	else
		return true;
}
bool is_right(size_t start, size_t end, std::string& str) {
	for (size_t i = start; i < end - 1; i++) {
		if (str[i] >= str[i + 1]) {
			return false;
		}
	}
	return true;
}
#include <clocale>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

void setupConsole() {
#ifdef _WIN32
  system("chcp 65001 > nul");
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
  std::setlocale(LC_ALL, "ru_RU.UTF-8");
}

int main() {
  setupConsole();

  std::vector<std::string> data;
  std::string value;

  std::cout << "Введите данные (пустая строка означает конец ввода):"
            << std::endl;

  while (true) {
    std::getline(std::cin, value);

    if (value.empty()) {
      break;
    }

    data.push_back(value);
  }

  std::cout << std::endl;
  std::cout << "Данные в обратном порядке:" << std::endl;

  for (auto it = data.rbegin(); it != data.rend(); ++it) {
    std::cout << *it << std::endl;
  }

  return 0;
}
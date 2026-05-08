#include <clocale>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

void setupConsole() {  // магия кодировки
#ifdef _WIN32
  system("chcp 65001 > nul");
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);
#endif
  std::setlocale(LC_ALL, "ru_RU.UTF-8");
}

template <typename T>
struct is_vector : std::false_type {};

template <typename T, typename Alloc>
struct is_vector<std::vector<T, Alloc>> : std::true_type {};

template <typename... Containers>
class MultiIterator {
 private:
  std::tuple<Containers...> containers;
  std::size_t containerIndex = 0;
  std::size_t elementIndex = 0;

 public:
  MultiIterator(Containers... args)
      : containers(std::move(
            args)...) {  // преобразовываем в rvalue и инициализируем containers
    static_assert((is_vector<std::decay_t<Containers>>::value && ...),
                  "Все контейнеры должны быть std::vector !!!");
  }

  bool isNextExists() {
    skipEmptyContainers();
    return containerIndex < sizeof...(Containers);
  }

  std::string next() {
    skipEmptyContainers();

    if (containerIndex >= sizeof...(Containers)) {
      return "";
    }

    std::string result = getCurrentElement<0>();

    elementIndex++;

    return result;
  }

 private:
  void skipEmptyContainers() {
    while (containerIndex < sizeof...(Containers) &&
           elementIndex >= getCurrentSize<0>()) {
      containerIndex++;
      elementIndex = 0;
    }
  }

  template <std::size_t I>
  std::size_t getCurrentSize() const {
    if constexpr (I < sizeof...(Containers)) {
      if (I == containerIndex) {
        return std::get<I>(containers).size();
      }

      return getCurrentSize<I +
                            1>();  // Рекурсивный проход по контейнерам (I
                                   // должен быть определен во время компиляции)
    } else {
      return 0;
    }
  }

  template <std::size_t I>
  std::string getCurrentElement() const {
    if constexpr (I < sizeof...(Containers)) {
      if (I == containerIndex) {
        std::ostringstream out;
        out << std::get<I>(containers)[elementIndex];
        return out.str();
      }

      return getCurrentElement<I + 1>();  // Рекурсивный проход по контейнерам
                                          // (I должен быть определен во время
                                          // компиляции)
    } else {
      return "";
    }
  }
};

int main() {
  setupConsole();

  std::vector<std::string> emails = {"kirillchic@gmail.com", "LosAB@mail.mil",
                                     "ESnowden@mail.ru"};

  std::vector<std::string> phones = {"+7 900 111-22-33", "+7 901 444-55-66"};

  std::vector<int> tg_ids = {2146102680, 1572748754, 1711934128};

  MultiIterator iterator(emails, phones, tg_ids);

  std::cout << "Combined data:" << std::endl;

  while (iterator.isNextExists()) {
    std::cout << iterator.next() << std::endl;
  }

  return 0;
}
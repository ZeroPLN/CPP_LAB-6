#include <iomanip>
#include <iostream>
#include <limits>
#include <clocale>

#include "Tariff.h"

/// <summary>
/// Проверка ввода на корректность
/// </summary>
/// <returns>Коррекное значение</returns>
int InputVal() {
  int value;

  while (!(std::cin >> value)) {
    std::cin.clear();
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Ошибка! Повторите ввод: ";
  }

  return value;
}

/// <summary>
/// Задание 1
/// Показывает расчет стоимости тарифов связи за месяц
/// </summary>
void Task1() {
  MinuteTariff minute("Разговор", 120, 1.5);
  PackageTariff package("Сотня", 300, 150, 2);
  InternetTariff internet("Онлайн", 12.5, 20, 100);

  std::cout << "Задание 1. Тарифы связи\n\n";
  std::cout << std::fixed << std::setprecision(2);

  minute.print();
  std::cout << "За месяц: " << minute.value() << " руб.\n\n";

  package.print();
  std::cout << "За месяц: " << package.value() << " руб.\n\n";

  internet.print();
  std::cout << "За месяц: " << internet.value() << " руб.\n";
}

void Task4() {

}

/// <summary>
/// Главная функция
/// </summary>
/// <returns>0</returns>
int main() {
  setlocale(LC_ALL, "ru_RU.UTF-8");
  int action;

  do {
    std::cout << "\n----------------------------------\n";
    std::cout << "1. Задание 1 Наследование\n";
    std::cout << "4. Задание 4 Шаблоны классов\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите задание: ";
    
    action = InputVal();

    switch (action) {
      case 1:
        Task1();
        break;

      case 4:
        Task4();
        break;

      case 0:
        std::cout << "Завершение программы.\n";
        break;

      default:
        std::cout << "Неверный номер задания!\n";
        break;
    }
  } while (action != 0);

  return 0;
}
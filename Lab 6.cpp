#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "Tariff.h"

/// <summary>
/// Проверка ввода на корректность
/// </summary>
/// <returns>Введенное целое число или 0 при завершении ввода</returns>
int InputVal() {
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    int value;
    char extra;

    if (input >> value && !(input >> extra)) {
      return value;
    }

    std::cout << "Ошибка! Введите целое число: ";
  }

  return 0;
}

/// <summary>
/// Задание 1. Расчет стоимости тарифов связи за месяц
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

/// <summary>
/// Задание 2. Обработка коллекции тарифов
/// </summary>
/// <param name="tariffs">Коллекция тарифов связи</param>
void Task2(const std::vector<std::unique_ptr<Tariff>>& tariffs) {
  std::cout << std::fixed << std::setprecision(2);

  if (tariffs.empty()) {
    std::cout << "Коллекция пуста.\n";
    std::cout << "Сумма: 0.00 руб.\n";
    return;
  }

  double sum = 0;
  const Tariff* best = tariffs.front().get();

  for (const auto& tariff : tariffs) {
    tariff->print();

    double cost = tariff->value();

    std::cout << "За месяц: " << cost << " руб.\n\n";

    sum += cost;

    if (cost > best->value()) {
      best = tariff.get();
    }
  }

  std::cout << "Сумма: " << sum << " руб.\n";
  std::cout << "Среднее: " << sum / tariffs.size() << " руб.\n";

  std::cout << "Самый дорогой тариф: " << best->getName() 
    << " (" << best->value() << " руб.)\n";
}

/// <summary>
/// Главная функция программы
/// </summary>
/// <returns>Код завершения программы</returns>
int main() {
  setlocale(LC_ALL, "ru_RU.UTF-8");
  int action;

  do {
    std::cout << "\n----------------------------------\n";
    std::cout << "1. Задание 1. Наследование\n";
    std::cout << "2. Задание 2. Абстрактные классы и полиморфизм\n";
    std::cout << "0. Выход\n";
    std::cout << "----------------------------------\n";
    std::cout << "Выберите задание: ";

    action = InputVal();

    switch (action) {
      case 1:
        Task1();
        break;

      case 2: {
        std::vector<std::unique_ptr<Tariff>> tariffs;

        tariffs.push_back(
            std::make_unique<MinuteTariff>("Разговор", 120, 1.5));

        tariffs.push_back(
            std::make_unique<PackageTariff>("Сотня", 300, 150, 2));

        tariffs.push_back(
            std::make_unique<InternetTariff>("Онлайн", 12.5, 20, 100));

        tariffs.push_back(
            std::make_unique<MinuteTariff>("Старт", 100, 2));

        tariffs.push_back(
            std::make_unique<PackageTariff>("Базовый", 300, 80, 2));

        tariffs.push_back(
            std::make_unique<InternetTariff>("Сеть", 15, 20, 100));

        Task2(tariffs);

        tariffs.clear();

        std::cout << "\nПосле очистки:\n";
        Task2(tariffs);

        break;
      }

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

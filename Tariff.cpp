#include "Tariff.h"

#include <algorithm>
#include <iostream>

Tariff::Tariff(const std::string& name) : name(name) {}

const std::string& Tariff::getName() const {
  return name;
}

void Tariff::printName() const {
  std::cout << "Название: " << getName() << '\n';
}

MinuteTariff::MinuteTariff(const std::string& name, int n, double p)
    : Tariff(name), n(n), p(p) {}

void MinuteTariff::print() const {
  printName();
  std::cout << "Тип: минутный\n"
    << "Минут: " << n << '\n'
    << "Цена минуты: " << p << " руб.\n";
}

double MinuteTariff::value() const {
  return n * p;
}

PackageTariff::PackageTariff(const std::string& name, double b, int n, double p)
    : Tariff(name), b(b), n(n), p(p) {}

void PackageTariff::print() const {
  printName();
  std::cout << "Тип: пакетный (включено 100 минут)\n"
    << "Абонентская плата: " << b << " руб.\n"
    << "Минут: " << n << '\n'
    << "Цена минуты сверх пакета: " << p << " руб.\n";
}

double PackageTariff::value() const {
  return b + std::max(0, n - 100) * p;
}

InternetTariff::InternetTariff(const std::string& name, double g, double p, double b)
    : Tariff(name), g(g), p(p), b(b) {}

void InternetTariff::print() const {
  printName();
  std::cout << "Тип: интернет\n"
    << "Трафик: " << g << " ГБ\n"
    << "Цена за 1 ГБ: " << p << " руб.\n"
    << "Абонентская плата: " << b << " руб.\n";
}

double InternetTariff::value() const {
  return g * p + b;
}

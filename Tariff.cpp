#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

#include "Tariff.h"

/// <summary>
/// Проверка на положительность и конечность параметра
/// </summary>
/// <param name="x">Входящий параметр</param>
static void CheckPositive(double x) {
  if (!std::isfinite(x) || x <= 0) {
    throw std::invalid_argument("Значение должно быть положительным и конечным.");
  }
}

Tariff::Tariff(const std::string& name) : name(name) {
  if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
    throw std::invalid_argument("Название не может быть пустым.");
  }
}

const std::string& Tariff::getName() const {
  return name;
}

void Tariff::print() const {
  std::cout << "Название: " << getName() << '\n';
}

MinuteTariff::MinuteTariff(const std::string& name, int n, double p)
    : Tariff(name), n(n), p(p) {
  if (n < 0) {
    throw std::invalid_argument("Количество минут не может быть отрицательным.");
  }
  CheckPositive(p);
}

void MinuteTariff::print() const {
  Tariff::print();
  std::cout << "Тип: минутный\n"
    << "Минут: " << n << '\n'
    << "Цена минуты: " << p << " руб.\n";
}

double MinuteTariff::value() const {
  return n * p;
}

PackageTariff::PackageTariff(const std::string& name, double b, int n, double p)
    : Tariff(name), b(b), n(n), p(p) {
  if (n < 0) {
    throw std::invalid_argument("Количество минут не может быть отрицательным.");
  }
  CheckPositive(b);
  CheckPositive(p);
}

void PackageTariff::print() const {
  Tariff::print();
  std::cout << "Тип: пакетный (включено 100 минут)\n"
    << "Абонентская плата: " << b << " руб.\n"
    << "Минут: " << n << '\n'
    << "Цена минуты сверх пакета: " << p << " руб.\n";
}

double PackageTariff::value() const {
  return b + std::max(0, n - 100) * p;
}

InternetTariff::InternetTariff(const std::string& name, double g, double p, double b)
    : Tariff(name), g(g), p(p), b(b) {
  CheckPositive(g);
  CheckPositive(p);
  CheckPositive(b);
}

void InternetTariff::print() const {
  Tariff::print();
  std::cout << "Тип: интернет\n"
    << "Трафик: " << g << " ГБ\n"
    << "Цена за 1 ГБ: " << p << " руб.\n"
    << "Абонентская плата: " << b << " руб.\n";
}

double InternetTariff::value() const {
  return g * p + b;
}
#pragma once

#include <string>

/// <summary>
/// Абстрактный базовый класс тарифа связи
/// </summary>
class Tariff {

 public:
  /// <summary>
  /// Создает тариф связи
  /// </summary>
  /// <param name="name">Название тарифа</param>
  explicit Tariff(const std::string& name);

  /// <summary>
  /// Виртуальный деструктор
  /// </summary>
  virtual ~Tariff() = default;

  /// <summary>
  /// Возвращает название тарифа
  /// </summary>
  /// <returns>Название тарифа</returns>
  const std::string& getName() const;

  /// <summary>
  /// Выводит информацию о тарифе
  /// </summary>
  virtual void print() const = 0;

  /// <summary>
  /// Вычисляет стоимость тарифа за месяц
  /// </summary>
  /// <returns>Стоимость тарифа за месяц</returns>
  virtual double value() const = 0;

 protected:
  /// <summary>
  /// Выводит название тарифа
  /// </summary>
  void printName() const;

 private:
  std::string name;
};

/// <summary>
/// Тариф с оплатой каждой минуты разговора
/// </summary>
class MinuteTariff : public Tariff {

 public:
  /// <summary>
  /// Создает минутный тариф
  /// </summary>
  /// <param name="name">Название тарифа</param>
  /// <param name="n">Количество минут</param>
  /// <param name="p">Цена минуты</param>
  MinuteTariff(const std::string& name, int n, double p);

  /// <summary>
  /// Выводит название тарифа и его параметры
  /// </summary>
  void print() const override;

  /// <summary>
  /// Вычисляет стоимость тарифа за месяц
  /// </summary>
  /// <returns>Стоимость тарифа за месяц</returns>
  double value() const override;

 private:
  int n;
  double p;
};

/// <summary>
/// Пакетный тариф связи
/// </summary>
class PackageTariff : public Tariff {


 public:
  /// <summary>
  /// Создает пакетный тариф связи
  /// </summary>
  /// <param name="name">Название тарифа</param>
  /// <param name="b">Абонентская плата</param>
  /// <param name="n">Всего использовано минут</param>
  /// <param name="p">Цена минуты сверх пакета</param>
  PackageTariff(const std::string& name, double b, int n, double p);

  /// <summary>
  /// Выводит название тарифа и его параметры
  /// </summary>
  void print() const override;

  /// <summary>
  /// Вычисляет стоимость тарифа за месяц
  /// </summary>
  /// <returns>Стоимость тарифа за месяц</returns>
  double value() const override;

 private:
  double b;
  int n;
  double p;
};

/// <summary>
/// Интернет-тариф
/// </summary>
class InternetTariff : public Tariff {

 public:
  /// <summary>
  /// Создает интернет-тариф
  /// </summary>
  /// <param name="name">Название тарифа</param>
  /// <param name="g">Объем трафика в ГБ</param>
  /// <param name="p">Цена одного ГБ</param>
  /// <param name="b">Абонентская плата</param>
  InternetTariff(const std::string& name, double g, double p, double b);

  /// <summary>
  /// Выводит название тарифа и его параметры
  /// </summary>
  void print() const override;

  /// <summary>
  /// Вычисляет стоимость тарифа за месяц
  /// </summary>
  /// <returns>Стоимость тарифа за месяц</returns>
  double value() const override;

 private:
  double g;
  double p;
  double b;
};

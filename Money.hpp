#pragma once
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

inline long long parseMoney(const std::string& text) {
  if (text.empty()) throw std::invalid_argument("Сумма не указана");

  std::size_t dot = text.find('.');
  if (dot != std::string::npos && text.find('.', dot + 1) != std::string::npos)
    throw std::invalid_argument("Некорректная сумма");

  std::string whole = dot == std::string::npos ? text : text.substr(0, dot);
  std::string fraction = dot == std::string::npos ? "" : text.substr(dot + 1);

  if (whole.empty() || fraction.size() > 2 ||
      (dot != std::string::npos && fraction.empty()))
    throw std::invalid_argument("Некорректная сумма");

  long long rubles = 0;
  const long long maxRubles = std::numeric_limits<long long>::max() / 100;

  for (char c : whole) {
    if (c < '0' || c > '9') throw std::invalid_argument("Некорректная сумма");
    int digit = c - '0';
    if (rubles > (maxRubles - digit) / 10)
      throw std::invalid_argument("Слишком большая сумма");
    rubles = rubles * 10 + digit;
  }

  long long kopecks = 0;
  for (char c : fraction) {
    if (c < '0' || c > '9') throw std::invalid_argument("Некорректная сумма");
    kopecks = kopecks * 10 + (c - '0');
  }
  if (fraction.size() == 1) kopecks *= 10;

  if (rubles > (std::numeric_limits<long long>::max() - kopecks) / 100)
    throw std::invalid_argument("Слишком большая сумма");

  return rubles * 100 + kopecks;
}

inline std::string formatMoney(long long kopecks) {
  std::ostringstream output;
  output << kopecks / 100 << '.'
         << std::setw(2) << std::setfill('0') << kopecks % 100;
  return output.str();
}

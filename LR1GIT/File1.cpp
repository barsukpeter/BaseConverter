#define NOMINMAX
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
#include <windows.h>
#include "fast_float/fast_float.h"
#include <system_error>

std::string toBase36(long long value, int base) {
    if (base < 2 || base > 36) {
        return "";
    }
    if (value == 0) {
        return "0";
    }
    const std::string digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    bool isNegative = value < 0;
    unsigned long long n = isNegative
        ? static_cast<unsigned long long>(-(value + 1)) + 1ULL
        : static_cast<unsigned long long>(value);
    std::string result;
    while (n > 0) {
        result.push_back(digits[static_cast<size_t>(n % base)]);
        n /= base;
    }
    if (isNegative) {
        result.push_back('-');
    }
    std::reverse(result.begin(), result.end());
    return result;
}

bool validBase(int base)
{
    return base >= 2 && base <= 36;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::cout << "Введіть число, вихідну й цільову основу через пробіл: ";
    std::string line;
    std::getline(std::cin, line);

    if (line.empty())
    {
        std::cout << "Не введено жодного значення. "
            << "Очікується: число, вихідна й цільова основа." << std::endl;
        return 1;
    }

    std::istringstream in(line);
    std::string number, extra;
    int fromBase = 0, toBase = 0;
    if (!(in >> number >> fromBase >> toBase) || (in >> extra))
    {
        std::cout << "Потрібно рівно три значення: число та дві основи (цілі числа)." << std::endl;
        return 1;
    }

    if (!validBase(fromBase))
    {
        std::cout << "Вихідна основа " << fromBase
            << " недопустима: потрібно ціле число від 2 до 36." << std::endl;
        return 1;
    }

    if (!validBase(toBase))
    {
        std::cout << "Цільова основа " << toBase
            << " недопустима: потрібно ціле число від 2 до 36." << std::endl;
        return 1;
    }

    long long value = 0;
    const char* first = number.data();
    const char* last = first + number.size();
    auto res = fast_float::from_chars(first, last, value, fromBase);

    if (res.ec == std::errc::result_out_of_range) {
        std::cout << "Число занадто велике для обробки." << std::endl;
        return 1;
    }
    if (res.ec == std::errc::invalid_argument || res.ptr != last) {
        char badChar = (res.ptr != last) ? *res.ptr : number.front();
        std::cout << "Символ '" << badChar << "' недопустимий для основи " << fromBase << "." << std::endl;
        return 1;
    }

    std::cout << toBase36(value, toBase) << std::endl;
    return 0;
}
#define NOMINMAX
#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>
#include <limits>
#include <windows.h>
#include "fast_float/fast_float.h"
#include <system_error>
#include <vector>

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

std::string process(const std::string& line)
{
    if (line.empty())
    {
        return "Не введено жодного значення. Очікується: число, вихідна й цільова основа.";
    }

    std::istringstream in(line);
    std::string number, extra;
    int fromBase = 0, toBase = 0;
    if (!(in >> number >> fromBase >> toBase) || (in >> extra))
    {
        return "Потрібно рівно три значення: число та дві основи (цілі числа).";
    }

    if (!validBase(fromBase))
    {
        return "Вихідна основа " + std::to_string(fromBase)
            + " недопустима: потрібно ціле число від 2 до 36.";
    }

    if (!validBase(toBase))
    {
        return "Цільова основа " + std::to_string(toBase)
            + " недопустима: потрібно ціле число від 2 до 36.";
    }

    long long value = 0;
    const char* first = number.data();
    const char* last = first + number.size();
    auto res = fast_float::from_chars(first, last, value, fromBase);

    if (res.ec == std::errc::result_out_of_range) {
        return "Число занадто велике для обробки.";
    }
    if (res.ec == std::errc::invalid_argument || res.ptr != last) {
        char badChar = (res.ptr != last) ? *res.ptr : number.front();
        return std::string("Символ '") + badChar + "' недопустимий для основи " + std::to_string(fromBase) + ".";
    }

    return toBase36(value, toBase);
}

struct TestCase {
    std::string input;
    std::string expected;
};

int runTests()
{
    std::vector<TestCase> cases = {
        { "0 10 16",    "0" },
        { "10 10 1",    "Цільова основа 1 недопустима: потрібно ціле число від 2 до 36." },
        { "10 10 37",   "Цільова основа 37 недопустима: потрібно ціле число від 2 до 36." },
        { "12G 16 10",  "Символ 'G' недопустимий для основи 16." },
        { "255 10 16",  "FF" },
        { "",           "Не введено жодного значення. Очікується: число, вихідна й цільова основа." },
        { "-255 10 36", "-73" },
        { "10 2",       "Потрібно рівно три значення: число та дві основи (цілі числа)." }
    };

    int passed = 0;
    for (const TestCase& c : cases) {
        std::string actual = process(c.input);
        bool ok = (actual == c.expected);
        if (ok) passed++;

        std::cout << (ok ? "[ЗБІГ]    " : "[ПОМИЛКА] ")
            << "вхід: «" << c.input << "»\n"
            << "          очікується: «" << c.expected << "»\n"
            << "          фактично:   «" << actual << "»\n";
    }

    std::cout << "\nПройшло " << passed << " з " << cases.size() << std::endl;
    return static_cast<int>(cases.size()) - passed;
}

int main(int argc, char* argv[])
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    if (argc > 1 && std::string(argv[1]) == "--test") {
        return runTests();
    }

    std::cout << "Введіть число, вихідну й цільову основу через пробіл: ";
    std::string line;
    std::getline(std::cin, line);

    std::cout << process(line) << std::endl;
    return 0;
}
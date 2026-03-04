#include "generator.h"
#include <string>
#include <cstdlib>
#include <ctime>
#include <iostream> // Добавил для вывода ошибок

std::string generatePassword(int length, bool useUpper, bool useLower,bool useDigits, bool useSpecial) {
    
    // Проверка длины пароля
    if (length <= 0) {
        std::cout << "Ошибка: длина пароля должна быть положительной. Использую длину 8.\n";
        length = 8;
    }
    
    std::string upperChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    std::string lowerChars = "abcdefghijklmnopqrstuvwxyz";
    std::string digitChars = "0123456789";
    std::string specialChars = "!@#$%^&*()_+-=[]{}|;:,.<>?";
    
    std::string availableChars = "";
    
    if (useUpper) availableChars += upperChars;
    if (useLower) availableChars += lowerChars;
    if (useDigits) availableChars += digitChars;
    if (useSpecial) availableChars += specialChars;
    
    // Проверка, что выбран хотя бы один тип символов
    if (availableChars.empty()) {
        std::cout << "Ошибка: должен быть выбран хотя бы один тип символов. Использую только строчные буквы.\n";
        availableChars = lowerChars;
    }
    
    // Инициализация генератора случайных чисел
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        seeded = true;
    }
    
    std::string password = "";
    for (int i = 0; i < length; ++i) {
        int randomIndex = std::rand() % availableChars.length();
        password += availableChars[randomIndex];
    }
    
    return password;
}
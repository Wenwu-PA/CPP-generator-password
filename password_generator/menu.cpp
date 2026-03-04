#include <iostream>
#include "menu.h"
#include "generator.h"
#include "file_manager.h"

void displayMainMenu() {
    std::cout << "\n=== ГЕНЕРАТОР ПАРОЛЕЙ ===\n";
    std::cout << "1. Сгенерировать новый пароль\n";
    std::cout << "2. Показать все сохраненные пароли\n";
    std::cout << "3. Найти пароль по сервису\n";
    std::cout << "4. Удалить пароль\n";
    std::cout << "5. Очистить все пароли\n";
    std::cout << "0. Выход\n";
    std::cout << "Выберите действие: ";
}

int getUserChoice() {
    int choice;
    std::cin >> choice;
    
    if (std::cin.fail()) {
        std::cin.clear();
        // Очищаем буфер
        while (std::cin.get() != '\n');
        return -1;
    }
    
    // Очищаем буфер после успешного ввода
    while (std::cin.get() != '\n');
    
    return choice;
}

// Функция для безопасного ввода булевых значений (0 или 1)
bool getBoolInput() {
    int value;
    std::cin >> value;
    
    // Проверяем, что ввод был успешным и значение равно 0 или 1
    while (std::cin.fail() || (value != 0 && value != 1)) {
        std::cin.clear();
        while (std::cin.get() != '\n'); // Очищаем буфер
        
        std::cout << "Ошибка! Введите 1 (да) или 0 (нет): ";
        std::cin >> value;
    }
    
    // Очищаем буфер
    while (std::cin.get() != '\n');
    
    return (value == 1);
}
void setEncoding(){
    #ifdef _WIN32
        std::system("chcp 65001");
    #endif
};
void clearScreen() {
    // Для Windows
    #ifdef _WIN32
        system("cls");
    // Для Linux/Mac
    #else
        system("clear");
    #endif
}

void handleMenuChoice(int choice) {
    switch(choice) {
        case 1: {
            int length;
            bool useUpper, useLower, useDigits, useSpecial;
            
            std::cout << "Введите длину пароля: ";
            std::cin >> length;
            
            // Проверка корректности длины
            while (std::cin.fail() || length <= 0) {
                std::cin.clear();
                while (std::cin.get() != '\n');
                std::cout << "Ошибка! Введите положительное число: ";
                std::cin >> length;
            }
            
            std::cout << "Использовать заглавные буквы? (1-да/0-нет): ";
            useUpper = getBoolInput();
            
            std::cout << "Использовать строчные буквы? (1-да/0-нет): ";
            useLower = getBoolInput();
            
            std::cout << "Использовать цифры? (1-да/0-нет): ";
            useDigits = getBoolInput();
            
            std::cout << "Использовать спецсимволы? (1-да/0-нет): ";
            useSpecial = getBoolInput();
            
            std::string password = generatePassword(length, useUpper, useLower, 
                                                    useDigits, useSpecial);
            
            std::cout << "\nСгенерированный пароль: " << password << "\n";
            
            char save;
            std::cout << "Сохранить пароль? (y/n): ";
            std::cin >> save;
            
            // Проверка ввода для y/n
            while (std::cin.fail() || (save != 'y' && save != 'Y' && save != 'n' && save != 'N')) {
                std::cin.clear();
                while (std::cin.get() != '\n');
                std::cout << "Ошибка! Введите y (да) или n (нет): ";
                std::cin >> save;
            }
            
            if (save == 'y' || save == 'Y') {
                std::string service;
                std::cout << "Введите название сервиса: ";
                while (std::cin.get() != '\n'); // Очищаем буфер перед getline
                std::getline(std::cin, service);
                
                // Проверка, что название сервиса не пустое
                while (service.empty()) {
                    std::cout << "Название сервиса не может быть пустым. Введите название: ";
                    std::getline(std::cin, service);
                }
                
                savePassword(service, password);
            }
            break;
        }
        
        case 2:
            displayAllPasswords();
            break;
            
        case 3: {
            std::string service;
            std::cout << "Введите название сервиса для поиска: ";
            std::getline(std::cin, service);
            
            // Проверка, что название сервиса не пустое
            while (service.empty()) {
                std::cout << "Название сервиса не может быть пустым. Введите название: ";
                std::getline(std::cin, service);
            }
            
            findPassword(service);
            break;
        }
        
        case 4: {
            std::string service;
            std::cout << "Введите название сервиса для удаления: ";
            std::getline(std::cin, service);
            
            // Проверка, что название сервиса не пустое
            while (service.empty()) {
                std::cout << "Название сервиса не может быть пустым. Введите название: ";
                std::getline(std::cin, service);
            }
            
            deletePassword(service);
            break;
        }
        
        case 5:
            char confirm;
            std::cout << "Вы уверены? Все пароли будут удалены! (y/n): ";
            std::cin >> confirm;
            
            // Проверка ввода для y/n
            while (std::cin.fail() || (confirm != 'y' && confirm != 'Y' && confirm != 'n' && confirm != 'N')) {
                std::cin.clear();
                while (std::cin.get() != '\n');
                std::cout << "Ошибка! Введите y (да) или n (нет): ";
                std::cin >> confirm;
            }
            
            if (confirm == 'y' || confirm == 'Y') {
                clearAllPasswords();
            }
            // Очищаем буфер
            while (std::cin.get() != '\n');
            break;
            
        case 0:
            std::cout << "Программа завершена.\n";
            break;
            
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
    }
    
    if (choice != 0) {
        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.get();
    }
}
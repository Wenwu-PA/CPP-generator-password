#include "file_manager.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

const std::string FILENAME = "passwords.txt";

void savePassword(const std::string& service, const std::string& password) {
    std::ofstream file(FILENAME, std::ios::app);
    
    if (!file.is_open()) {
        std::cerr << "Ошибка открытия файла для записи!\n";
        return;
    }
    
    file << service << "|" << password << "\n";
    file.close();
    
    std::cout << "Пароль успешно сохранен!\n";
}

void displayAllPasswords() {
    std::ifstream file(FILENAME);
    
    if (!file.is_open()) {
        std::cout << "Файл с паролями не найден или пуст.\n";
        return;
    }
    
    std::string line;
    bool found = false;
    
    std::cout << "\n=== СОХРАНЕННЫЕ ПАРОЛИ ===\n";
    
    while (std::getline(file, line)) {
        size_t delimiterPos = line.find('|');
        if (delimiterPos != std::string::npos) {
            std::string service = line.substr(0, delimiterPos);
            std::string password = line.substr(delimiterPos + 1);
            
            std::cout << "Сервис: " << service << "\n";
            std::cout << "Пароль: " << password << "\n";
            std::cout << "------------------------\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "Нет сохраненных паролей.\n";
    }
    
    file.close();
}

void findPassword(const std::string& service) {
    std::ifstream file(FILENAME);
    
    if (!file.is_open()) {
        std::cout << "Файл с паролями не найден.\n";
        return;
    }
    
    std::string line;
    bool found = false;
    
    while (std::getline(file, line)) {
        size_t delimiterPos = line.find('|');
        if (delimiterPos != std::string::npos) {
            std::string currentService = line.substr(0, delimiterPos);
            if (currentService == service) {
                std::string password = line.substr(delimiterPos + 1);
                std::cout << "Найден пароль для " << service << ": " << password << "\n";
                found = true;
                break;
            }
        }
    }
    
    if (!found) {
        std::cout << "Пароль для сервиса \"" << service << "\" не найден.\n";
    }
    
    file.close();
}

void deletePassword(const std::string& service) {
    std::ifstream file(FILENAME);
    
    if (!file.is_open()) {
        std::cout << "Файл с паролями не найден.\n";
        return;
    }
    
    std::vector<std::string> lines;
    std::string line;
    bool found = false;
    int deletedCount = 0;
    
    while (std::getline(file, line)) {
        size_t delimiterPos = line.find('|');
        if (delimiterPos != std::string::npos) {
            std::string currentService = line.substr(0, delimiterPos);
            if (currentService == service) {
                found = true;
                deletedCount++;
                continue; // Пропускаем добавление этой строки
            }
        }
        lines.push_back(line);
    }
    file.close();
    
    if (found) {
        std::ofstream outFile(FILENAME, std::ios::trunc);
        for (const auto& l : lines) {
            if (!l.empty()) {
                outFile << l << "\n";
            }
        }
        outFile.close();
        std::cout << "Удалено записей: " << deletedCount << "\n";
    } else {
        std::cout << "Пароль для сервиса \"" << service << "\" не найден.\n";
    }
}

void clearAllPasswords() {
    std::ofstream file(FILENAME, std::ios::trunc);
    
    if (file.is_open()) {
        file.close();
        std::cout << "Все пароли успешно удалены!\n";
    } else {
        std::cerr << "Ошибка при очистке файла!\n";
    }
}
#include <iostream>
#include "menu.h"

int main() {
    int choice;
    do {
        setEncoding();
        clearScreen();
        displayMainMenu();
        choice = getUserChoice();
        
        if (choice != -1) {
            handleMenuChoice(choice);
        } else {
            std::cout << "Ошибка ввода! Пожалуйста, введите число.\n";
            std::cout << "Нажмите Enter для продолжения...";
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}
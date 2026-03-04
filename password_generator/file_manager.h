#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>

void savePassword(const std::string& service, const std::string& password);
void displayAllPasswords();
void findPassword(const std::string& service);
void deletePassword(const std::string& service);
void clearAllPasswords();

#endif
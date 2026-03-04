#ifndef GENERATOR_H
#define GENERATOR_H

#include <string>

std::string generatePassword(int length, bool useUpper, bool useLower,bool useDigits, bool useSpecial);

#endif
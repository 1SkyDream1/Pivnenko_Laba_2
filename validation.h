#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>

// Функции валидации
int getValidInt(const std::string& prompt);
float getValidFloat(const std::string& prompt);
float getValidPositiveFloat(const std::string& prompt);
int getValidPositiveInt(const std::string& prompt);
bool getYesNoInput(const std::string& prompt);
int getValidId(const std::string& prompt);

#endif
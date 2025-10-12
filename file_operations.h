#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include "pipe.h"
#include "compressor_station.h"

// Функции для работы с файлами
void saveToFile(const std::vector<Pipe>& pipes, const std::vector<CompressorStation>& stations);
void loadFromFile(std::vector<Pipe>& pipes, std::vector<CompressorStation>& stations);

#endif 
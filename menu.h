#ifndef MENU_H
#define MENU_H

#include "pipe.h"
#include "compressor_station.h"

// Функции меню
void displayMainMenu();
void displayPipeMenu();
void displayStationMenu();
void displaySearchMenu();
void displayAll(const std::vector<Pipe>& pipes, const std::vector<CompressorStation>& stations);

#endif 
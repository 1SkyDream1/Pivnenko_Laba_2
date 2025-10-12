#ifndef COMPRESSOR_STATION_H
#define COMPRESSOR_STATION_H

#include <string> 
#include <vector>
#include <unordered_set>

struct CompressorStation {
    int id;
    std::string name;
    int total;
    int active_total;
    int station_class;

    CompressorStation();
};

// Внешние переменные для ID
extern int nextStationId;
extern std::unordered_set<int> usedStationIds;

// Функции для работы с компрессорными станциями
void addCompressorStation(std::vector<CompressorStation>& stations);
void displayAllStations(const std::vector<CompressorStation>& stations);
void displayCompressorStation(const CompressorStation& cs);
void editCompressorStation(std::vector<CompressorStation>& stations);
void deleteCompressorStation(std::vector<CompressorStation>& stations);
int findStationById(const std::vector<CompressorStation>& stations, int id);

// Функции для управления ID
int generateStationId();
void releaseStationId(int id);
bool isStationIdUsed(int id);

// Функции поиска и фильтрации
void searchStations(const std::vector<CompressorStation>& stations);
std::vector<int> filterStationsByName(const std::vector<CompressorStation>& stations, const std::string& name);
std::vector<int> filterStationsByUnusedWorkshops(const std::vector<CompressorStation>& stations, float min_unused_percent);
void displayFilteredStations(const std::vector<CompressorStation>& stations, const std::vector<int>& indices);

#endif
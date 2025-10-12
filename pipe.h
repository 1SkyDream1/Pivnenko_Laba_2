#ifndef PIPE_H
#define PIPE_H

#include <string>
#include <vector>
#include <unordered_set>

struct Pipe {
    int id;
    std::string name;
    float length_km;
    int diameter_mm;
    bool is_work;

    Pipe();
};
 
// Внешние переменные для ID
extern int nextPipeId;
extern std::unordered_set<int> usedPipeIds;

// Функции для работы с трубами
void addPipe(std::vector<Pipe>& pipes);
void displayAllPipes(const std::vector<Pipe>& pipes);
void displayPipe(const Pipe& pipe);
void editPipe(std::vector<Pipe>& pipes);
void deletePipe(std::vector<Pipe>& pipes);
void editPipeStatus(Pipe& pipe);
int findPipeById(const std::vector<Pipe>& pipes, int id);

// Функции для управления ID
int generatePipeId();
void releasePipeId(int id);
bool isPipeIdUsed(int id);

// Функции поиска и фильтрации
void searchPipes(const std::vector<Pipe>& pipes);
std::vector<int> filterPipesByName(const std::vector<Pipe>& pipes, const std::string& name);
std::vector<int> filterPipesUnderRepair(const std::vector<Pipe>& pipes);
void displayFilteredPipes(const std::vector<Pipe>& pipes, const std::vector<int>& indices);

// Функции пакетного редактирования
void batchEditPipes(std::vector<Pipe>& pipes);
void batchEditSelectedPipes(std::vector<Pipe>& pipes, const std::vector<int>& indices);
void batchEditAllPipes(std::vector<Pipe>& pipes);
void showBatchEditMenu(std::vector<Pipe>& pipes, const std::vector<int>& indices);

#endif
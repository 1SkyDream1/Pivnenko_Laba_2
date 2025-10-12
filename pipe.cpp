#include <iostream>
#include <algorithm>
#include <random>
#include <iomanip>
#include <unordered_set>
#include <sstream>  // Добавляем для stringstream
#include "pipe.h"
#include "validation.h"

using namespace std;

int nextPipeId = 1;
unordered_set<int> usedPipeIds;

Pipe::Pipe() : id(0), length_km(0), diameter_mm(0), is_work(true) {}
 
int generatePipeId() {
    // Сначала пытаемся использовать следующий последовательный ID
    if (!isPipeIdUsed(nextPipeId)) {
        int newId = nextPipeId++;
        usedPipeIds.insert(newId);
        return newId;
    }

    // Если следующий ID занят, ищем свободный
    for (int i = 1; i <= 1000000; i++) {
        if (!isPipeIdUsed(i)) {
            usedPipeIds.insert(i);
            if (i >= nextPipeId) {
                nextPipeId = i + 1;
            }
            return i;
        }
    }

    // Если все ID заняты (маловероятно), генерируем случайный
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1000000, 2000000);

    while (true) {
        int randomId = dis(gen);
        if (!isPipeIdUsed(randomId)) {
            usedPipeIds.insert(randomId);
            return randomId;
        }
    }
}

void releasePipeId(int id) {
    usedPipeIds.erase(id);
}

bool isPipeIdUsed(int id) {
    return usedPipeIds.find(id) != usedPipeIds.end();
}

void addPipe(vector<Pipe>& pipes) {
    Pipe pipe;
    pipe.id = generatePipeId();

    cout << "\n=== Добавление новой трубы ===" << endl;
    cout << "Введите название трубы: ";
    getline(cin, pipe.name);
    pipe.length_km = getValidPositiveFloat("Введите длину трубы (км): ");
    pipe.diameter_mm = getValidPositiveInt("Введите диаметр трубы (мм): ");
    pipe.is_work = true;

    pipes.push_back(pipe);
    cout << "Труба успешно добавлена! ID: " << pipe.id << endl;
}

void displayAllPipes(const vector<Pipe>& pipes) {
    cout << "\n=== Список всех труб ===" << endl;
    if (pipes.empty()) {
        cout << "Трубы не добавлены" << endl;
        return;
    }

    // Сортируем по ID для удобства просмотра
    vector<Pipe> sortedPipes = pipes;
    sort(sortedPipes.begin(), sortedPipes.end(),
        [](const Pipe& a, const Pipe& b) { return a.id < b.id; });

    for (const auto& pipe : sortedPipes) {
        displayPipe(pipe);
        cout << "------------------------" << endl;
    }
}

void displayPipe(const Pipe& pipe) {
    cout << "ID: " << pipe.id << " (уникальный идентификатор)" << endl;
    cout << "Название: " << pipe.name << endl;
    cout << "Длина: " << pipe.length_km << " км" << endl;
    cout << "Диаметр: " << pipe.diameter_mm << " мм" << endl;
    cout << "Состояние: " << (pipe.is_work ? "В работе" : "В ремонте") << endl;
}

void editPipe(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Ошибка! Трубы не добавлены." << endl;
        return;
    }

    displayAllPipes(pipes);
    int id = getValidId("Введите ID трубы для редактирования: ");

    int index = findPipeById(pipes, id);
    if (index == -1) {
        cout << "Труба с ID " << id << " не найдена!" << endl;
        return;
    }

    cout << "\n=== Редактирование трубы ===" << endl;
    displayPipe(pipes[index]);

    cout << "\nЧто вы хотите изменить?" << endl;
    cout << "1. Изменить статус ремонта" << endl;
    cout << "2. Изменить все параметры" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    switch (choice) {
    case 1:
        editPipeStatus(pipes[index]);
        break;
    case 2:
        cout << "Введите новое название трубы: ";
        getline(cin, pipes[index].name);
        pipes[index].length_km = getValidPositiveFloat("Введите новую длину трубы (км): ");
        pipes[index].diameter_mm = getValidPositiveInt("Введите новый диаметр трубы (мм): ");
        cout << "Данные трубы успешно обновлены!" << endl;
        break;
    case 0:
        cout << "Редактирование отменено." << endl;
        break;
    default:
        cout << "Неверный выбор. Редактирование отменено." << endl;
    }
}

void editPipeStatus(Pipe& pipe) {
    pipe.is_work = !pipe.is_work;
    cout << "Статус трубы изменен на: "
        << (pipe.is_work ? "В работе" : "В ремонте") << endl;
}

void deletePipe(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Ошибка! Трубы не добавлены." << endl;
        return;
    }

    displayAllPipes(pipes);
    int id = getValidId("Введите ID трубы для удаления: ");

    int index = findPipeById(pipes, id);
    if (index == -1) {
        cout << "Труба с ID " << id << " не найдена!" << endl;
        return;
    }

    cout << "Вы действительно хотите удалить трубу \"" << pipes[index].name << "\" (ID: " << pipes[index].id << ")?";
    if (getYesNoInput("")) {
        releasePipeId(pipes[index].id); // Освобождаем ID
        pipes.erase(pipes.begin() + index);
        cout << "Труба успешно удалена!" << endl;
    }
    else {
        cout << "Удаление отменено." << endl;
    }
}

int findPipeById(const vector<Pipe>& pipes, int id) {
    for (size_t i = 0; i < pipes.size(); i++) {
        if (pipes[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Функции поиска и фильтрации труб
void searchPipes(const vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Ошибка! Трубы не добавлены." << endl;
        return;
    }

    cout << "\n=== Поиск труб ===" << endl;
    cout << "Выберите критерий поиска:" << endl;
    cout << "1. По названию" << endl;
    cout << "2. По признаку «в ремонте»" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    vector<int> filteredIndices;

    switch (choice) {
    case 1: {
        cout << "Введите название трубы (или часть названия): ";
        string name;
        getline(cin, name);
        filteredIndices = filterPipesByName(pipes, name);
        break;
    }
    case 2: {
        filteredIndices = filterPipesUnderRepair(pipes);
        break;
    }
    case 0:
        cout << "Поиск отменен." << endl;
        return;
    default:
        cout << "Неверный выбор!" << endl;
        return;
    }

    if (filteredIndices.empty()) {
        cout << "Трубы по заданным критериям не найдены." << endl;
    }
    else {
        cout << "\n=== Найдено труб: " << filteredIndices.size() << " ===" << endl;
        displayFilteredPipes(pipes, filteredIndices);

        // Предложение пакетного редактирования
        if (!filteredIndices.empty()) {
            cout << "\nХотите выполнить пакетное редактирование найденных труб?";
            if (getYesNoInput("")) {
                batchEditSelectedPipes(const_cast<vector<Pipe>&>(pipes), filteredIndices);
            }
        }
    }
}

vector<int> filterPipesByName(const vector<Pipe>& pipes, const string& name) {
    vector<int> indices;
    for (size_t i = 0; i < pipes.size(); i++) {
        if (pipes[i].name.find(name) != string::npos) {
            indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

vector<int> filterPipesUnderRepair(const vector<Pipe>& pipes) {
    vector<int> indices;
    for (size_t i = 0; i < pipes.size(); i++) {
        if (!pipes[i].is_work) { // Трубы в ремонте
            indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

void displayFilteredPipes(const vector<Pipe>& pipes, const vector<int>& indices) {
    for (int index : indices) {
        displayPipe(pipes[index]);
        cout << "------------------------" << endl;
    }

    // Статистика
    if (!indices.empty()) {
        int under_repair_count = 0;
        for (int index : indices) {
            if (!pipes[index].is_work) {
                under_repair_count++;
            }
        }

        cout << "=== Статистика поиска ===" << endl;
        cout << "Всего найдено: " << indices.size() << " труб" << endl;
        cout << "Из них в ремонте: " << under_repair_count << endl;
    }
}

// Функции пакетного редактирования
void batchEditPipes(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Ошибка! Трубы не добавлены." << endl;
        return;
    }

    cout << "\n=== Пакетное редактирование труб ===" << endl;
    cout << "1. Выбрать трубы для редактирования через поиск" << endl;
    cout << "2. Редактировать все трубы" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    switch (choice) {
    case 1: {
        // Поиск и выбор труб
        vector<int> filteredIndices;

        cout << "\n=== Поиск труб для пакетного редактирования ===" << endl;
        cout << "Выберите критерий поиска:" << endl;
        cout << "1. По названию" << endl;
        cout << "2. По признаку «в ремонте»" << endl;
        cout << "0. Отмена" << endl;
        cout << "Выберите опцию: ";

        int searchChoice = getValidInt("");
        switch (searchChoice) {
        case 1: {
            cout << "Введите название трубы (или часть названия): ";
            string name;
            getline(cin, name);
            filteredIndices = filterPipesByName(pipes, name);
            break;
        }
        case 2: {
            filteredIndices = filterPipesUnderRepair(pipes);
            break;
        }
        case 0:
            cout << "Пакетное редактирование отменено." << endl;
            return;
        default:
            cout << "Неверный выбор!" << endl;
            return;
        }

        if (filteredIndices.empty()) {
            cout << "Трубы по заданным критериям не найдены." << endl;
            return;
        }

        cout << "\n=== Найдено труб: " << filteredIndices.size() << " ===" << endl;
        displayFilteredPipes(pipes, filteredIndices);

        batchEditSelectedPipes(pipes, filteredIndices);
        break;
    }
    case 2: {
        // Редактирование всех труб
        batchEditAllPipes(pipes);
        break;
    }
    case 0:
        cout << "Пакетное редактирование отменено." << endl;
        break;
    default:
        cout << "Неверный выбор!" << endl;
    }
}

void batchEditSelectedPipes(vector<Pipe>& pipes, const vector<int>& indices) {
    if (indices.empty()) {
        cout << "Нет выбранных труб для редактирования." << endl;
        return;
    }

    cout << "\n=== Пакетное редактирование выбранных труб ===" << endl;
    cout << "Будет отредактировано: " << indices.size() << " труб" << endl;

    showBatchEditMenu(pipes, indices);
}

void batchEditAllPipes(vector<Pipe>& pipes) {
    if (pipes.empty()) {
        cout << "Ошибка! Трубы не добавлены." << endl;
        return;
    }

    cout << "\n=== Пакетное редактирование всех труб ===" << endl;
    cout << "Будет отредактировано: " << pipes.size() << " труб" << endl;

    // Создаем список индексов всех труб
    vector<int> allIndices;
    for (size_t i = 0; i < pipes.size(); i++) {
        allIndices.push_back(static_cast<int>(i));
    }

    showBatchEditMenu(pipes, allIndices);
}

void showBatchEditMenu(vector<Pipe>& pipes, const vector<int>& indices) {
    cout << "\nВыберите действие для пакетного редактирования:" << endl;
    cout << "1. Перевести все выбранные трубы в работу" << endl;
    cout << "2. Перевести все выбранные трубы в ремонт" << endl;
    cout << "3. Изменить диаметр всех выбранных труб" << endl;
    cout << "4. Выборочное редактирование (выбрать конкретные трубы)" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    switch (choice) {
    case 1: {
        // Перевести все в работу
        int count = 0;
        for (int index : indices) {
            if (!pipes[index].is_work) {
                pipes[index].is_work = true;
                count++;
            }
        }
        cout << "Переведено в работу: " << count << " труб" << endl;
        break;
    }
    case 2: {
        // Перевести все в ремонт
        int count = 0;
        for (int index : indices) {
            if (pipes[index].is_work) {
                pipes[index].is_work = false;
                count++;
            }
        }
        cout << "Переведено в ремонт: " << count << " труб" << endl;
        break;
    }
    case 3: {
        // Изменить диаметр всех труб
        int new_diameter = getValidPositiveInt("Введите новый диаметр для всех выбранных труб (мм): ");
        for (int index : indices) {
            pipes[index].diameter_mm = new_diameter;
        }
        cout << "Диаметр изменен для " << indices.size() << " труб" << endl;
        break;
    }
    case 4: {
        // Выборочное редактирование
        cout << "\n=== Выборочное редактирование ===" << endl;
        cout << "Отметьте трубы для редактирования (введите номера через пробел):" << endl;

        // Показываем список выбранных труб с номерами
        for (size_t i = 0; i < indices.size(); i++) {
            cout << i + 1 << ". ";
            displayPipe(pipes[indices[i]]);
            cout << "------------------------" << endl;
        }

        cout << "Введите номера труб для редактирования (через пробел): ";
        string input;
        cin.ignore();
        getline(cin, input);

        // Парсим введенные номера
        vector<int> selectedNumbers;
        stringstream ss(input);  // Теперь stringstream будет работать
        string token;
        while (getline(ss, token, ' ')) {
            try {
                int num = stoi(token);
                if (num >= 1 && num <= static_cast<int>(indices.size())) {
                    selectedNumbers.push_back(num - 1);
                }
            }
            catch (...) {
                // Игнорируем некорректный ввод
            }
        }

        if (selectedNumbers.empty()) {
            cout << "Не выбрано ни одной трубы." << endl;
            return;
        }

        // Редактируем выбранные трубы
        cout << "\nЧто вы хотите изменить в выбранных трубах?" << endl;
        cout << "1. Изменить статус ремонта" << endl;
        cout << "2. Изменить диаметр" << endl;
        cout << "0. Отмена" << endl;
        cout << "Выберите опцию: ";

        int editChoice = getValidInt("");
        switch (editChoice) {
        case 1: {
            cout << "Выберите новый статус:" << endl;
            cout << "1. В работе" << endl;
            cout << "2. В ремонте" << endl;
            int statusChoice = getValidInt("Выберите опцию: ");

            bool newStatus = (statusChoice == 1);
            for (int num : selectedNumbers) {
                pipes[indices[num]].is_work = newStatus;
            }
            cout << "Статус изменен для " << selectedNumbers.size() << " труб" << endl;
            break;
        }
        case 2: {
            int new_diameter = getValidPositiveInt("Введите новый диаметр (мм): ");
            for (int num : selectedNumbers) {
                pipes[indices[num]].diameter_mm = new_diameter;
            }
            cout << "Диаметр изменен для " << selectedNumbers.size() << " труб" << endl;
            break;
        }
        case 0:
            cout << "Редактирование отменено." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }
        break;
    }
    case 0:
        cout << "Пакетное редактирование отменено." << endl;
        break;
    default:
        cout << "Неверный выбор!" << endl;
    }
}
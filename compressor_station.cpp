#include <iostream>
#include <iomanip>
#include <algorithm>
#include <random> 
#include <unordered_set>
#include "compressor_station.h"
#include "validation.h"

using namespace std;

int nextStationId = 1;
unordered_set<int> usedStationIds;

CompressorStation::CompressorStation() : id(0), total(0), active_total(0), station_class(0) {}

int generateStationId() {
    // Сначала пытаемся использовать следующий последовательный ID
    if (!isStationIdUsed(nextStationId)) {
        int newId = nextStationId++;
        usedStationIds.insert(newId);
        return newId;
    }

    // Если следующий ID занят, ищем свободный
    for (int i = 1; i <= 1000000; i++) {
        if (!isStationIdUsed(i)) {
            usedStationIds.insert(i);
            if (i >= nextStationId) {
                nextStationId = i + 1;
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
        if (!isStationIdUsed(randomId)) {
            usedStationIds.insert(randomId);
            return randomId;
        }
    }
}

void releaseStationId(int id) {
    usedStationIds.erase(id);
}

bool isStationIdUsed(int id) {
    return usedStationIds.find(id) != usedStationIds.end();
}

void addCompressorStation(vector<CompressorStation>& stations) {
    CompressorStation cs;
    cs.id = generateStationId();

    cout << "\n=== Добавление новой КС ===" << endl;
    cout << "Введите название КС: ";
    getline(cin, cs.name);
    cs.total = getValidPositiveInt("Введите общее количество цехов: ");

    while (true) {
        cs.active_total = getValidInt("Введите количество работающих цехов: ");
        if (cs.active_total >= 0 && cs.active_total <= cs.total) {
            break;
        }
        cout << "Ошибка! Количество работающих цехов не может превышать общее количество ("
            << cs.total << ") и не может быть отрицательным. Попробуйте снова." << endl;
    }

    cs.station_class = getValidPositiveInt("Введите класс станции: ");

    stations.push_back(cs);
    cout << "Компрессорная станция успешно добавлена! ID: " << cs.id << endl;
}

void displayAllStations(const vector<CompressorStation>& stations) {
    cout << "\n=== Список всех КС ===" << endl;
    if (stations.empty()) {
        cout << "КС не добавлены" << endl;
        return;
    }

    // Сортируем по ID для удобства просмотра
    vector<CompressorStation> sortedStations = stations;
    sort(sortedStations.begin(), sortedStations.end(),
        [](const CompressorStation& a, const CompressorStation& b) { return a.id < b.id; });

    for (const auto& station : sortedStations) {
        displayCompressorStation(station);
        cout << "------------------------" << endl;
    }
}

void displayCompressorStation(const CompressorStation& cs) {
    float unused_percent = (cs.total > 0) ? (100.0f * (cs.total - cs.active_total) / cs.total) : 0;

    cout << "ID: " << cs.id << " (уникальный идентификатор)" << endl;
    cout << "Название: " << cs.name << endl;
    cout << "Общее количество цехов: " << cs.total << endl;
    cout << "Работающих цехов: " << cs.active_total << endl;
    cout << "Незадействованных цехов: " << (cs.total - cs.active_total) << endl;
    cout << "Процент незадействованных цехов: " << fixed << setprecision(1) << unused_percent << "%" << endl;
    cout << "Класс станции: " << cs.station_class << endl;
}

void editCompressorStation(vector<CompressorStation>& stations) {
    if (stations.empty()) {
        cout << "Ошибка! КС не добавлены." << endl;
        return;
    }

    displayAllStations(stations);
    int id = getValidId("Введите ID КС для редактирования: ");

    int index = findStationById(stations, id);
    if (index == -1) {
        cout << "КС с ID " << id << " не найдена!" << endl;
        return;
    }

    cout << "\n=== Редактирование КС ===" << endl;
    displayCompressorStation(stations[index]);

    cout << "\nЧто вы хотите сделать?" << endl;
    cout << "1. Запустить цех" << endl;
    cout << "2. Остановить цех" << endl;
    cout << "3. Изменить все параметры" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    switch (choice) {
    case 1:
        if (stations[index].active_total < stations[index].total) {
            stations[index].active_total++;
            cout << "Цех запущен. Теперь работает " << stations[index].active_total
                << " из " << stations[index].total << " цехов." << endl;
        }
        else {
            cout << "Ошибка! Все цехи уже работают." << endl;
        }
        break;
    case 2:
        if (stations[index].active_total > 0) {
            stations[index].active_total--;
            cout << "Цех остановлен. Теперь работает " << stations[index].active_total
                << " из " << stations[index].total << " цехов." << endl;
        }
        else {
            cout << "Ошибка! Нет работающих цехов для остановки." << endl;
        }
        break;
    case 3:
        cout << "Введите новое название КС: ";
        getline(cin, stations[index].name);
        stations[index].total = getValidPositiveInt("Введите новое общее количество цехов: ");

        while (true) {
            stations[index].active_total = getValidInt("Введите новое количество работающих цехов: ");
            if (stations[index].active_total >= 0 && stations[index].active_total <= stations[index].total) {
                break;
            }
            cout << "Ошибка! Количество работающих цехов не может превышать общее количество ("
                << stations[index].total << ") и не может быть отрицательным. Попробуйте снова." << endl;
        }

        stations[index].station_class = getValidPositiveInt("Введите новый класс станции: ");
        cout << "Данные КС успешно обновлены!" << endl;
        break;
    case 0:
        cout << "Редактирование отменено." << endl;
        break;
    default:
        cout << "Неверный выбор. Редактирование отменено." << endl;
    }
}

void deleteCompressorStation(vector<CompressorStation>& stations) {
    if (stations.empty()) {
        cout << "Ошибка! КС не добавлены." << endl;
        return;
    }

    displayAllStations(stations);
    int id = getValidId("Введите ID КС для удаления: ");

    int index = findStationById(stations, id);
    if (index == -1) {
        cout << "КС с ID " << id << " не найдена!" << endl;
        return;
    }

    cout << "Вы действительно хотите удалить КС \"" << stations[index].name << "\" (ID: " << stations[index].id << ")?";
    if (getYesNoInput("")) {
        releaseStationId(stations[index].id); // Освобождаем ID
        stations.erase(stations.begin() + index);
        cout << "КС успешно удалена!" << endl;
    }
    else {
        cout << "Удаление отменено." << endl;
    }
}

int findStationById(const vector<CompressorStation>& stations, int id) {
    for (size_t i = 0; i < stations.size(); i++) {
        if (stations[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// Функции поиска и фильтрации КС
void searchStations(const vector<CompressorStation>& stations) {
    if (stations.empty()) {
        cout << "Ошибка! КС не добавлены." << endl;
        return;
    }

    cout << "\n=== Поиск компрессорных станций ===" << endl;
    cout << "Выберите критерий поиска:" << endl;
    cout << "1. По названию" << endl;
    cout << "2. По проценту незадействованных цехов" << endl;
    cout << "0. Отмена" << endl;
    cout << "Выберите опцию: ";

    int choice = getValidInt("");
    vector<int> filteredIndices;

    switch (choice) {
    case 1: {
        cout << "Введите название КС (или часть названия): ";
        string name;
        getline(cin, name);
        filteredIndices = filterStationsByName(stations, name);
        break;
    }
    case 2: {
        float min_unused_percent = getValidFloat("Введите минимальный процент незадействованных цехов: ");
        filteredIndices = filterStationsByUnusedWorkshops(stations, min_unused_percent);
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
        cout << "КС по заданным критериям не найдены." << endl;
    }
    else {
        cout << "\n=== Найдено КС: " << filteredIndices.size() << " ===" << endl;
        displayFilteredStations(stations, filteredIndices);
    }
}

vector<int> filterStationsByName(const vector<CompressorStation>& stations, const string& name) {
    vector<int> indices;
    for (size_t i = 0; i < stations.size(); i++) {
        if (stations[i].name.find(name) != string::npos) {
            indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

vector<int> filterStationsByUnusedWorkshops(const vector<CompressorStation>& stations, float min_unused_percent) {
    vector<int> indices;
    for (size_t i = 0; i < stations.size(); i++) {
        float unused_percent = (stations[i].total > 0) ? (100.0f * (stations[i].total - stations[i].active_total) / stations[i].total) : 0;
        if (unused_percent >= min_unused_percent) {
            indices.push_back(static_cast<int>(i));
        }
    }
    return indices;
}

void displayFilteredStations(const vector<CompressorStation>& stations, const vector<int>& indices) {
    for (int index : indices) {
        displayCompressorStation(stations[index]);
        cout << "------------------------" << endl;
    }

    // Статистика
    if (!indices.empty()) {
        float avg_unused_percent = 0;
        for (int index : indices) {
            float unused_percent = (stations[index].total > 0) ?
                (100.0f * (stations[index].total - stations[index].active_total) / stations[index].total) : 0;
            avg_unused_percent += unused_percent;
        }

        cout << "=== Статистика поиска ===" << endl;
        cout << "Всего найдено: " << indices.size() << " КС" << endl;
        cout << "Средний процент незадействованных цехов: " << fixed << setprecision(1)
            << (avg_unused_percent / indices.size()) << "%" << endl;
    }
}
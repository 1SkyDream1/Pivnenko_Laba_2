#include <iostream>
#include "menu.h"

using namespace std;

void displayMainMenu() {
    cout << "\n=== Система управления трубопроводом ===" << endl;
    cout << "1. Управление трубами" << endl;
    cout << "2. Управление КС" << endl;
    cout << "3. Поиск объектов" << endl;
    cout << "4. Просмотр всех объектов" << endl;
    cout << "5. Сохранить в файл" << endl;
    cout << "6. Загрузить из файла" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите опцию: ";
} 

void displayPipeMenu() {
    cout << "\n=== Управление трубами ===" << endl;
    cout << "1. Добавить трубу" << endl;
    cout << "2. Просмотреть все трубы" << endl;
    cout << "3. Редактировать трубу" << endl;
    cout << "4. Удалить трубу" << endl;
    cout << "5. Поиск труб" << endl;
    cout << "6. Пакетное редактирование труб" << endl;  // Новая опция
    cout << "0. Назад" << endl;
    cout << "Выберите опцию: ";
}

void displayStationMenu() {
    cout << "\n=== Управление КС ===" << endl;
    cout << "1. Добавить КС" << endl;
    cout << "2. Просмотреть все КС" << endl;
    cout << "3. Редактировать КС" << endl;
    cout << "4. Удалить КС" << endl;
    cout << "5. Поиск КС" << endl;
    cout << "0. Назад" << endl;
    cout << "Выберите опцию: ";
}

void displaySearchMenu() {
    cout << "\n=== Поиск объектов ===" << endl;
    cout << "1. Поиск труб" << endl;
    cout << "2. Поиск КС" << endl;
    cout << "0. Назад" << endl;
    cout << "Выберите опцию: ";
}

void displayAll(const vector<Pipe>& pipes, const vector<CompressorStation>& stations) {
    cout << "\n=== Просмотр всех объектов ===" << endl;

    cout << "\n--- Трубы ---" << endl;
    if (pipes.empty()) {
        cout << "Трубы не добавлены" << endl;
    }
    else {
        for (const auto& pipe : pipes) {
            displayPipe(pipe);
            cout << "------------------------" << endl;
        }
    }

    cout << "\n--- Компрессорные станции ---" << endl;
    if (stations.empty()) {
        cout << "КС не добавлены" << endl;
    }
    else {
        for (const auto& station : stations) {
            displayCompressorStation(station);
            cout << "------------------------" << endl;
        }
    }
}
#include <iostream>
#include <fstream>
#include <stdexcept>
#include "file_operations.h"
#include "pipe.h"
#include "compressor_station.h"
 
using namespace std;

void saveToFile(const vector<Pipe>& pipes, const vector<CompressorStation>& stations) {
    // Проверяем, есть ли данные для сохранения
    if (pipes.empty() && stations.empty()) {
        cout << "Нет данных для сохранения. Трубы и КС не добавлены." << endl;
        return;
    }

    ofstream outFile("data.txt");
    if (!outFile.is_open()) {
        cout << "Ошибка! Не удалось открыть файл для записи." << endl;
        return;
    }

    // Сохраняем использованные ID
    outFile << "USED_PIPE_IDS";
    for (int id : usedPipeIds) {
        outFile << " " << id;
    }
    outFile << endl;

    outFile << "USED_STATION_IDS";
    for (int id : usedStationIds) {
        outFile << " " << id;
    }
    outFile << endl;

    // Сохраняем следующее ID для труб и станций
    outFile << "NEXT_PIPE_ID " << nextPipeId << endl;
    outFile << "NEXT_STATION_ID " << nextStationId << endl;

    // Сохраняем трубы (только если они есть)
    outFile << "PIPES " << pipes.size() << endl;
    if (!pipes.empty()) {
        for (const auto& pipe : pipes) {
            outFile << pipe.id << endl;
            outFile << pipe.name << endl;
            outFile << pipe.length_km << endl;
            outFile << pipe.diameter_mm << endl;
            outFile << pipe.is_work << endl;
        }
    }

    // Сохраняем станции (только если они есть)
    outFile << "STATIONS " << stations.size() << endl;
    if (!stations.empty()) {
        for (const auto& station : stations) {
            outFile << station.id << endl;
            outFile << station.name << endl;
            outFile << station.total << endl;
            outFile << station.active_total << endl;
            outFile << station.station_class << endl;
        }
    }

    outFile.close();

    // Подробное сообщение о том, что было сохранено
    cout << "Данные успешно сохранены в файл 'data.txt'" << endl;
    if (!pipes.empty()) {
        cout << "- Сохранено труб: " << pipes.size() << endl;
    }
    if (!stations.empty()) {
        cout << "- Сохранено КС: " << stations.size() << endl;
    }
}

void loadFromFile(vector<Pipe>& pipes, vector<CompressorStation>& stations) {
    ifstream inFile("data.txt");
    if (!inFile.is_open()) {
        cout << "Ошибка! Файл 'data.txt' не найден." << endl;
        return;
    }

    string line;
    string section;

    try {
        // Читаем использованные ID труб
        inFile >> section;
        if (section != "USED_PIPE_IDS") throw runtime_error("Неверный формат файла");
        usedPipeIds.clear();
        while (inFile.peek() != '\n' && inFile >> section) {
            if (section == "USED_STATION_IDS") break; // Конец списка
            usedPipeIds.insert(stoi(section));
        }

        // Читаем использованные ID станций
        if (section != "USED_STATION_IDS") {
            inFile >> section;
            if (section != "USED_STATION_IDS") throw runtime_error("Неверный формат файла");
        }
        usedStationIds.clear();
        while (inFile.peek() != '\n' && inFile >> section) {
            if (section == "NEXT_PIPE_ID") break; // Конец списка
            usedStationIds.insert(stoi(section));
        }
        inFile.ignore();

        // Читаем следующее ID для труб
        inFile >> section;
        if (section != "NEXT_PIPE_ID") throw runtime_error("Неверный формат файла");
        inFile >> nextPipeId;
        inFile.ignore();

        // Читаем следующее ID для станций
        inFile >> section;
        if (section != "NEXT_STATION_ID") throw runtime_error("Неверный формат файла");
        inFile >> nextStationId;
        inFile.ignore();

        // Читаем трубы
        inFile >> section;
        if (section != "PIPES") throw runtime_error("Неверный формат файла");
        int pipeCount;
        inFile >> pipeCount;
        inFile.ignore();

        pipes.clear();
        for (int i = 0; i < pipeCount; i++) {
            Pipe pipe;
            getline(inFile, line);
            pipe.id = stoi(line);
            getline(inFile, pipe.name);
            getline(inFile, line);
            pipe.length_km = stof(line);
            getline(inFile, line);
            pipe.diameter_mm = stoi(line);
            getline(inFile, line);
            pipe.is_work = (line == "1");
            pipes.push_back(pipe);
        }

        // Читаем станции
        inFile >> section;
        if (section != "STATIONS") throw runtime_error("Неверный формат файла");
        int stationCount;
        inFile >> stationCount;
        inFile.ignore();

        stations.clear();
        for (int i = 0; i < stationCount; i++) {
            CompressorStation cs;
            getline(inFile, line);
            cs.id = stoi(line);
            getline(inFile, cs.name);
            getline(inFile, line);
            cs.total = stoi(line);
            getline(inFile, line);
            cs.active_total = stoi(line);
            getline(inFile, line);
            cs.station_class = stoi(line);
            stations.push_back(cs);
        }

        inFile.close();

        // Подробное сообщение о том, что было загружено
        cout << "Данные успешно загружены из файла 'data.txt'" << endl;
        if (pipeCount > 0) {
            cout << "- Загружено труб: " << pipeCount << endl;
        }
        if (stationCount > 0) {
            cout << "- Загружено КС: " << stationCount << endl;
        }
        if (pipeCount == 0 && stationCount == 0) {
            cout << "- Файл не содержит данных о трубах и КС" << endl;
        }

    }
    catch (const exception& e) {
        cout << "Ошибка при загрузке файла: " << e.what() << endl;
        inFile.close();
        pipes.clear();
        stations.clear();
        // Сбрасываем ID
        nextPipeId = 1;
        nextStationId = 1;
        usedPipeIds.clear();
        usedStationIds.clear();
    }
}
#include <iostream>
#include <clocale>
#include <vector>
#include "pipe.h" 
#include "compressor_station.h"
#include "validation.h"
#include "file_operations.h"
#include "menu.h"

using namespace std;
 
int main() {
    setlocale(LC_ALL, "Russian");

    vector<Pipe> pipes;
    vector<CompressorStation> stations;
    int choice;

    while (true) {
        displayMainMenu();
        choice = getValidInt("");

        switch (choice) {
        case 1: {
            int pipeChoice;
            do {
                displayPipeMenu();
                pipeChoice = getValidInt("");
                switch (pipeChoice) {
                case 1:
                    addPipe(pipes);
                    break;
                case 2:
                    displayAllPipes(pipes);
                    break;
                case 3:
                    editPipe(pipes);
                    break;
                case 4:
                    deletePipe(pipes);
                    break;
                case 5:
                    searchPipes(pipes);
                    break;
                case 6:  // Новая опция - пакетное редактирование
                    batchEditPipes(pipes);
                    break;
                case 0:
                    break;
                default:
                    cout << "Неверный выбор!" << endl;
                }
            } while (pipeChoice != 0);
            break;
        }
        case 2: {
            int stationChoice;
            do {
                displayStationMenu();
                stationChoice = getValidInt("");
                switch (stationChoice) {
                case 1:
                    addCompressorStation(stations);
                    break;
                case 2:
                    displayAllStations(stations);
                    break;
                case 3:
                    editCompressorStation(stations);
                    break;
                case 4:
                    deleteCompressorStation(stations);
                    break;
                case 5:
                    searchStations(stations);
                    break;
                case 0:
                    break;
                default:
                    cout << "Неверный выбор!" << endl;
                }
            } while (stationChoice != 0);
            break;
        }
        case 3: {
            int searchChoice;
            do {
                displaySearchMenu();
                searchChoice = getValidInt("");
                switch (searchChoice) {
                case 1:
                    searchPipes(pipes);
                    break;
                case 2:
                    searchStations(stations);
                    break;
                case 0:
                    break;
                default:
                    cout << "Неверный выбор!" << endl;
                }
            } while (searchChoice != 0);
            break;
        }
        case 4:
            displayAll(pipes, stations);
            break;
        case 5:
            saveToFile(pipes, stations);
            break;
        case 6:
            loadFromFile(pipes, stations);
            break;
        case 0:
            cout << "Выход из программы..." << endl;
            return 0;
        default:
            cout << "Неверный выбор. Пожалуйста, выберите от 0 до 6." << endl;
        }
    }

    return 0;
}
#include <iostream>
#include <fstream>
#include "Page.hpp"

using namespace BrowserHistory;

int main() {
    setlocale(LC_ALL, "Russian");
    std::locale::global(std::locale(""));

    Page* history = nullptr;

    // Чтение из файла
    std::ifstream inFile("input.txt");
    if (!inFile.is_open()) {
        std::cout << "Ошибка открытия файла input.txt!" << std::endl;
        return 1;
    }

    int n;
    inFile >> n;

    for (int i = 0; i < n; i++) {
        char url[100], title[100];
        int timestamp;

        inFile >> url >> title >> timestamp;
        addPage(&history, url, title, timestamp);
    }
    inFile.close();

    std::cout << "Загружено записей: " << getListSize(history) << std::endl;

    // 1. Вывод истории в файл
    printHistoryToFile(history, "output.txt");
    std::cout << "История сохранена в output.txt" << std::endl;

    // 2. Поиск последней посещённой страницы
    Page* lastPage = getLastVisitedPage(history);
    if (lastPage != nullptr) {
        std::cout << "Последняя посещённая страница: " << lastPage->title
            << " (" << lastPage->url << ")" << std::endl;
    }

    
    int uniqueDomains = countUniqueDomains(history);
    std::cout << "Уникальных доменов: " << uniqueDomains << std::endl;

    
    std::cout << "Удаляем youtube.com..." << std::endl;
    removePageByUrl(&history, "youtube.com");
    std::cout << "После удаления записей: " << getListSize(history) << std::endl;

    
    std::cout << "Добавляем новую страницу..." << std::endl;
    addPage(&history, "example.com", "Example", 1699005000);

    
    std::cout << "Очищаем историю..." << std::endl;
    clearHistory(&history);
    std::cout << "После очистки записей: " << getListSize(history) << std::endl;

    return 0;
}
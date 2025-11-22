#include "Page.hpp"
#include <cstring>
#include <iostream>
#include <fstream>

namespace BrowserHistory {
    void initPage(Page* page, const char* url, const char* title, int timestamp) {
        page->url = new char[strlen(url) + 1];
        strcpy(page->url, url);

        page->title = new char[strlen(title) + 1];
        strcpy(page->title, title);

        page->timestamp = timestamp;
        page->next = nullptr;
    }

    void freePage(Page* page) {
        delete[] page->url;
        delete[] page->title;
    }

    void addPage(Page** head, const char* url, const char* title, int timestamp) {
        if (!url || !title) {
            std::cout << "Ошибка: URL и заголовок не могут быть пустыми!\n";
            return;
        }

        Page* newPage = new Page;
        initPage(newPage, url, title, timestamp);

        newPage->next = *head;
        *head = newPage;
    }

    void removePageByUrl(Page** head, const char* url) {
        if (!*head || !url) return;

        Page* current = *head;
        Page* prev = nullptr;

        while (current != nullptr) {
            if (strcmp(current->url, url) == 0) {
                if (prev == nullptr) {
                    *head = current->next;
                }
                else {
                    prev->next = current->next;
                }
                freePage(current);
                delete current;
                return;
            }
            prev = current;
            current = current->next;
        }
    }

    Page* getLastVisitedPage(Page* head) {
        return head;
    }

    int countUniqueDomains(Page* head) {
        if (!head) return 0;

        int count = 0;
        Page* current = head;

        while (current != nullptr) {
            Page* temp = head;
            bool isUnique = true;

            while (temp != current) {
                if (strcmp(temp->url, current->url) == 0) {
                    isUnique = false;
                    break;
                }
                temp = temp->next;
            }

            if (isUnique) {
                count++;
            }

            current = current->next;
        }

        return count;
    }

    void printHistoryToFile(Page* head, const char* filename) {
        std::ofstream outFile(filename);
        if (!outFile.is_open()) {
            std::cout << "Ошибка открытия файла " << filename << "!\n";
            return;
        }

        outFile << "История браузера (от новых к старым):\n";
        Page* current = head;
        while (current != nullptr) {
            outFile << "URL: " << current->url
                << ", Заголовок: " << current->title
                << ", Время: " << current->timestamp << "\n";
            current = current->next;
        }

        Page* lastPage = getLastVisitedPage(head);
        if (lastPage != nullptr) {
            outFile << "\nПоследняя посещённая страница: " << lastPage->url
                << " (" << lastPage->title << ")\n";
        }

        outFile << "Количество уникальных доменов: " << countUniqueDomains(head) << "\n";

        outFile.close();
    }

    void clearHistory(Page** head) {
        Page* current = *head;
        while (current != nullptr) {
            Page* temp = current;
            current = current->next;
            freePage(temp);
            delete temp;
        }
        *head = nullptr;
    }

    int getListSize(Page* head) {
        int count = 0;
        Page* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
}
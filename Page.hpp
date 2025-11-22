#pragma once

namespace BrowserHistory {
    struct Page {
        char* url;
        char* title;
        int timestamp;
        Page* next;
    };

    void clearHistory(Page** head);
    void removePageByUrl(Page** head, const char* url);
    void addPage(Page** head, const char* url, const char* title, int timestamp);

    void initPage(Page* page, const char* url, const char* title, int timestamp);
    void freePage(Page* page);
    void removePageByUrl(Page** head, const char* url);
    Page* getLastVisitedPage(Page* head);
    int countUniqueDomains(Page* head);
    void printHistoryToFile(Page* head, const char* filename);
    
    int getListSize(Page* head);
}


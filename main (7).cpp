#include <iostream>
#include <cstdio>
#include <cstring>
#include <limits>
using namespace std;

struct Book {
    char author[50];
    char title[100];
    char publisher[50];
    int year;
};

int main() {
    int n;
    cout << "Кількість книг: ";
    cin >> n;
    if (n <= 0)
        return 0;
    Book *books = new Book[n];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < n; ++i) {
        cout << "Книга " << i + 1 << "\n";
        cout << "Автор: ";
        cin.getline(books[i].author, 50);
        cout << "Назва: ";
        cin.getline(books[i].title, 100);
        cout << "Видавництво: ";
        cin.getline(books[i].publisher, 50);
        cout << "Рік видання: ";
        cin >> books[i].year;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    FILE *fp = fopen("BOOK.txt", "w");
    if (fp == NULL) {
        delete[] books;
        return 1;
    }
    for (int i = 0; i < n; ++i) {
        fprintf(fp, "%s;%s;%s;%d\n", books[i].author, books[i].title,
                books[i].publisher, books[i].year);
    }
    fclose(fp);

    fp = fopen("BOOK.txt", "r");
    if (fp == NULL) {
        delete[] books;
        return 1;
    }
    cout << "\nКниги видавництва Просвіта:\n";
    char line[256];
    Book b;
    while (fgets(line, sizeof(line), fp)) {
        char *p = strtok(line, ";\n");
        if (!p)
            continue;
        strncpy(b.author, p, 49);
        b.author[49] = '\0';
        p = strtok(NULL, ";\n");
        if (!p)
            continue;
        strncpy(b.title, p, 99);
        b.title[99] = '\0';
        p = strtok(NULL, ";\n");
        if (!p)
            continue;
        strncpy(b.publisher, p, 49);
        b.publisher[49] = '\0';
        p = strtok(NULL, ";\n");
        if (!p)
            continue;
        b.year = atoi(p);
        if (strcmp(b.publisher, "Просвіта") == 0) {
            cout << b.author << ", " << b.title << ", "
                 << b.publisher << ", " << b.year << endl;
        }
    }
    fclose(fp);
    delete[] books;
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

class Book {
private:
    string author;
    string title;
    int year;
    int pages;
    int circulation;
public:
    void input() {
        cin.ignore();
        cout << "Author: ";
        getline(cin, author);
        cout << "Title: ";
        getline(cin, title);
        cout << "Year of publication: ";
        cin >> year;
        cout << "Number of pages: ";
        cin >> pages;
        cout << "Circulation: ";
        cin >> circulation;
    }
    void display(int index = -1) const {
        if (index != -1)
            cout << index + 1 << ". ";
        cout << author << ", " << title << ", "
             << year << ", " << pages << ", " << circulation << endl;
    }
    string getAuthor() const { return author; }
    string getTitle() const { return title; }
    int getYear() const { return year; }
};
void addBook(vector<Book> &books) {
    Book b;
    b.input();
    books.push_back(b);
}

void displayBooks(const vector<Book> &books) {
    if (books.empty()) {
        cout << "No books available.\n";
        return;
    }
    cout << "\nList of books:\n";
    for (size_t i = 0; i < books.size(); i++) {
        books[i].display(i);
    }
}
void deleteBook(vector<Book> &books) {
    if (books.empty()) {
        cout << "No books to delete.\n";
        return;
    }
    displayBooks(books);
    int index;
    cout << "Enter the number of the book to delete: ";
    cin >> index;
    if (index < 1 || index > (int)books.size()) {
        cout << "Invalid index.\n";
        return;
    }
    books.erase(books.begin() + (index - 1));
    cout << "Book deleted.\n";
}
void searchBook(const vector<Book> &books) {
    if (books.empty()) {
        cout << "No books to search.\n";
        return;
    }
    cin.ignore();
    string key;
    cout << "Enter author or title to search: ";
    getline(cin, key);

    bool found = false;
    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].getAuthor().find(key) != string::npos ||
            books[i].getTitle().find(key) != string::npos) {
            books[i].display(i);
            found = true;
        }
    }
    if (!found) cout << "No books found.\n";
}
void sortBooks(vector<Book> &books) {
    if (books.empty()) {
        cout << "No books to sort.\n";
        return;
    }
    int choice;
    cout << "Sort by:\n";
    cout << "1. Author\n";
    cout << "2. Title\n";
    cout << "3. Year\n";
    cout << "Choose: ";
    cin >> choice;

    switch (choice) {
        case 1:
            sort(books.begin(), books.end(), [](const Book &a, const Book &b) {
                return a.getAuthor() < b.getAuthor();
            });
            cout << "Books sorted by author.\n";
            break;
        case 2:
            sort(books.begin(), books.end(), [](const Book &a, const Book &b) {
                return a.getTitle() < b.getTitle();
            });
            cout << "Books sorted by title.\n";
            break;
        case 3:
            sort(books.begin(), books.end(), [](const Book &a, const Book &b) {
                return a.getYear() < b.getYear();
            });
            cout << "Books sorted by year.\n";
            break;
        default:
            cout << "Invalid choice.\n";
    }
}
int main() {
    vector<Book> books;
    int choice;

    do {
        cout << "\nMenu:\n";
        cout << "1. Add book\n";
        cout << "2. Show all books\n";
        cout << "3. Delete book\n";
        cout << "4. Search book\n";
        cout << "5. Sort books\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
        case 1: addBook(books); break;
        case 2: displayBooks(books); break;
        case 3: deleteBook(books); break;
        case 4: searchBook(books); break;
        case 5: sortBooks(books); break;
        case 0: cout << "Exit.\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}

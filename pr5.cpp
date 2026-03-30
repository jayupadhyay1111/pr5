#include <iostream>
#include <string>
using namespace std;

#define MAX_ITEMS 100

// ================= ABSTRACT BASE CLASS =================
class LibraryItem {
private:
    string title;
    string author;
    string dueDate;

public:
    // Getters
    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getDueDate() { return dueDate; }

    // Setters
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    void setDueDate(string d) { dueDate = d; }

    // Pure Virtual Functions (Abstraction)
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    virtual ~LibraryItem() {}
};


// ================= BOOK CLASS =================
class Book : public LibraryItem {
private:
    int pages;

public:
    void input() {
        string title, author, dueDate;
        cout << "Enter Title: ";
        getline(cin, title);
        setTitle(title);

        cout << "Enter Author: ";
        getline(cin, author);
        setAuthor(author);

        cout << "Enter Due Date: ";
        getline(cin, dueDate);
        setDueDate(dueDate);

        cout << "Enter Pages: ";
        cin >> pages;
        cin.ignore();

        if (pages <= 0)
            throw "Invalid number of pages!";
    }

    void checkOut() override {
        cout << "Book checked out: " << getTitle() << endl;
    }

    void returnItem() override {
        cout << "Book returned: " << getTitle() << endl;
    }

    void displayDetails() override {
        cout << "\n[BOOK]\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Author: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Pages: " << pages << endl;
    }
};


// ================= DVD CLASS =================
class DVD : public LibraryItem {
private:
    int duration;

public:
    void input() {
        string title, author, dueDate;
        cout << "Enter Title: ";
        getline(cin, title);
        setTitle(title);

        cout << "Enter Director: ";
        getline(cin, author);
        setAuthor(author);

        cout << "Enter Due Date: ";
        getline(cin, dueDate);
        setDueDate(dueDate);

        cout << "Enter Duration (minutes): ";
        cin >> duration;
        cin.ignore();

        if (duration <= 0)
            throw "Invalid duration!";
    }

    void checkOut() override {
        cout << "DVD checked out: " << getTitle() << endl;
    }

    void returnItem() override {
        cout << "DVD returned: " << getTitle() << endl;
    }

    void displayDetails() override {
        cout << "\n[DVD]\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Director: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Duration: " << duration << " mins\n";
    }
};


// ================= MAGAZINE CLASS =================
class Magazine : public LibraryItem {
private:
    int issueNumber;

public:
    void input() {
        string title, author, dueDate;
        cout << "Enter Title: ";
        getline(cin, title);
        setTitle(title);

        cout << "Enter Publisher: ";
        getline(cin, author);
        setAuthor(author);

        cout << "Enter Due Date: ";
        getline(cin, dueDate);
        setDueDate(dueDate);

        cout << "Enter Issue Number: ";
        cin >> issueNumber;
        cin.ignore();

        if (issueNumber <= 0)
            throw "Invalid issue number!";
    }

    void checkOut() override {
        cout << "Magazine checked out: " << getTitle() << endl;
    }

    void returnItem() override {
        cout << "Magazine returned: " << getTitle() << endl;
    }

    void displayDetails() override {
        cout << "\n[MAGAZINE]\n";
        cout << "Title: " << getTitle() << endl;
        cout << "Publisher: " << getAuthor() << endl;
        cout << "Due Date: " << getDueDate() << endl;
        cout << "Issue Number: " << issueNumber << endl;
    }
};


// ================= LIBRARY SYSTEM =================
class LibrarySystem {
private:
    LibraryItem* items[MAX_ITEMS];
    int count;

public:
    LibrarySystem() {
        count = 0;
    }

    void addItem() {
        if (count >= MAX_ITEMS) {
            cout << "Library full!\n";
            return;
        }

        int type;
        cout << "\n1. Book\n2. DVD\n3. Magazine\nChoose type: ";
        cin >> type;
        cin.ignore();

        try {
            if (type == 1) {
                items[count] = new Book();
                ((Book*)items[count])->input();
            }
            else if (type == 2) {
                items[count] = new DVD();
                ((DVD*)items[count])->input();
            }
            else if (type == 3) {
                items[count] = new Magazine();
                ((Magazine*)items[count])->input();
            }
            else {
                cout << "Invalid type!\n";
                return;
            }
            count++;
        }
        catch (const char* msg) {
            cout << "Error: " << msg << endl;
        }
    }

    void displayAll() {
        if (count == 0) {
            cout << "No items available!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            items[i]->displayDetails();
        }
    }

    void searchItem(string title) {
        for (int i = 0; i < count; i++) {
            if (items[i]->getTitle() == title) {
                items[i]->displayDetails();
                return;
            }
        }
        cout << "Item not found!\n";
    }

    void checkOutItem(string title) {
        for (int i = 0; i < count; i++) {
            if (items[i]->getTitle() == title) {
                items[i]->checkOut();
                return;
            }
        }
        cout << "Item not found!\n";
    }

    void returnItem(string title) {
        for (int i = 0; i < count; i++) {
            if (items[i]->getTitle() == title) {
                items[i]->returnItem();
                return;
            }
        }
        cout << "Item not found!\n";
    }

    ~LibrarySystem() {
        for (int i = 0; i < count; i++) {
            delete items[i];
        }
    }
};


// ================= MAIN =================
int main() {
    LibrarySystem ls;
    int choice;
    string title;

    do {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Item\n";
        cout << "2. View All Items\n";
        cout << "3. Search Item\n";
        cout << "4. Check Out Item\n";
        cout << "5. Return Item\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                ls.addItem();
                break;
            case 2:
                ls.displayAll();
                break;
            case 3:
                cout << "Enter Title: ";
                getline(cin, title);
                ls.searchItem(title);
                break;
            case 4:
                cout << "Enter Title: ";
                getline(cin, title);
                ls.checkOutItem(title);
                break;
            case 5:
                cout << "Enter Title: ";
                getline(cin, title);
                ls.returnItem(title);
                break;
            case 6:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}

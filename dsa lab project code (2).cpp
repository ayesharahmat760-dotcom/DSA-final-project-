#include <iostream>
#include <queue>
using namespace std;

// ========== BOOK STRUCTURE ==========
struct Book {
    int id;
    string name;
    string author;
    bool available;
    Book* next;
};

// ========== ADD BOOK ==========
void addBook(Book*& head) {
    Book* newBook = new Book;

    cout << "\nEnter Book ID: ";
    cin >> newBook->id;

    cout << "Enter Book Name: ";
    cin >> newBook->name;

    cout << "Enter Author Name: ";
    cin >> newBook->author;

    newBook->available = true;
    newBook->next = NULL;

    if (head == NULL) {
        head = newBook;
    } else {
        Book* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    cout << "Book added successfully!\n";
}

// ========== DISPLAY BOOKS ==========
void displayBooks(Book* head) {
    if (head == NULL) {
        cout << "\nNo books available.\n";
        return;
    }

    Book* temp = head;

    cout << "\nID\tName\tAuthor\tStatus\n";
    cout << "---------------------------------------\n";

    while (temp != NULL) {
        cout << temp->id << "\t"
             << temp->name << "\t"
             << temp->author << "\t"
             << (temp->available ? "Available" : "Issued") << endl;

        temp = temp->next;
    }
}

// ========== SEARCH BOOK ==========
void searchBook(Book* head) {
    int id;
    cout << "\nEnter Book ID to search: ";
    cin >> id;

    Book* temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Book Found: " << temp->name << endl;
            return;
        }
        temp = temp->next;
    }

    cout << "Book not found.\n";
}

// ========== SORT BOOKS ==========
void sortBooks(Book* head) {
    if (head == NULL) {
        cout << "\nNo books to sort.\n";
        return;
    }

    for (Book* i = head; i != NULL; i = i->next) {
        for (Book* j = i->next; j != NULL; j = j->next) {
            if (i->id > j->id) {
                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->author, j->author);
                swap(i->available, j->available);
            }
        }
    }

    cout << "Books sorted successfully.\n";
}

// ========== ADD REQUEST ==========
void addRequest(queue<int>& requestQueue) {
    int bookID;

    cout << "\nEnter Book ID to request: ";
    cin >> bookID;

    requestQueue.push(bookID);

    cout << "Request added to queue.\n";
}

// ========== PROCESS REQUEST ==========
void processRequest(Book* head, queue<int>& requestQueue) {
    if (requestQueue.empty()) {
        cout << "\nNo pending requests.\n";
        return;
    }

    int bookID = requestQueue.front();
    requestQueue.pop();

    Book* temp = head;

    while (temp != NULL) {
        if (temp->id == bookID) {
            if (temp->available) {
                temp->available = false;
                cout << "Book issued successfully.\n";
            } else {
                cout << "Book already issued.\n";
            }
            return;
        }
        temp = temp->next;
    }

    cout << "Book not found.\n";
}

// ========== MENU ==========
void menu() {
    cout << "\n========= LIBRARY SYSTEM =========\n";
    cout << "1. Add Book\n";
    cout << "2. Display Books\n";
    cout << "3. Search Book\n";
    cout << "4. Sort Books\n";
    cout << "5. Request Book\n";
    cout << "6. Process Request\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

// ========== MAIN FUNCTION ==========
int main() {
    Book* head = NULL;
    queue<int> requestQueue;
    int choice;

    do {
        menu();
        cin >> choice;

        switch (choice) {
            case 1:
                addBook(head);
                break;

            case 2:
                displayBooks(head);
                break;

            case 3:
                searchBook(head);
                break;

            case 4:
                sortBooks(head);
                break;

            case 5:
                addRequest(requestQueue);
                break;

            case 6:
                processRequest(head, requestQueue);
                break;

            case 7:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
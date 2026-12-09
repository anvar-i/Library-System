#include <iostream>
#include <string>

#include "DStructures.h"
#include "BookManagement.h"
#include "BorrowerManagement.h"
#include "History.h"
#include "Queue.h"
#include "Registration.h"
using namespace std;

//QoL methods
int getNumber(string text) {
    int x;
    while (true) {
        cout << text;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number!\n";
    }
}
string getText(string text) {
    string s;
    cout << text;
    getline(cin, s);
    return s;
}
bool inQueue(Queue* q, int id) {
    Student* cur = q->head;
    while (cur != nullptr) {
        if (cur->studentID == id) return true;
        cur = cur->next;
    }
    return false;
}

//showing menus
void showMainMenu() {
    cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
    cout << "1. Book Management\n";
    cout << "2. Borrower Registration\n";
    cout << "3. Borrow / Return Books\n";
    cout << "4. Borrowing History\n";
    cout << "5. Waiting Queue\n";
    cout << "0. Exit\n";
    cout << "================================================\n";
}
void registrationMenu(Registry& registry) {
    int choice = -1;

    while (choice != 0) {
        cout << "\n========== BORROWER REGISTRATION ==========\n";
        cout << "1. Register New Borrower\n";
        cout << "2. Search Borrower by ID\n";
        cout << "3. Display All Registered Borrowers\n";
        cout << "4. Display Registration Statistics\n";
        cout << "0. Back to Main Menu\n";
        cout << "===========================================\n";

        choice = getNumber("Enter choice: ");

        switch (choice) {

        case 1: {
            int id = getNumber("Person ID: ");
            string name = getText("Name: ");
            string surname = getText("Surname: ");

            if (registry.addPerson(id, name, surname))
                cout << "Registration successful!\n";

            break;
        }

        case 2: {
            int id = getNumber("Enter Person ID: ");
            Person* person = registry.getPerson(id);

            if (person == nullptr) {
                cout << "Borrower not found!\n";
            }
            else {
                cout << "\nBorrower Information\n";
                cout << "Name: " << person->name << endl;
                cout << "Surname: " << person->surname << endl;
                cout << "Person ID: " << person->id << endl;
            }

            break;
        }

        case 3:
            registry.display();
            break;

        case 4:
            cout << "Registered borrowers: "
                << registry.getCount() << " / 30\n";

            cout << "Available registration slots: "
                << 30 - registry.getCount() << endl;
            break;

        case 0:
            break;

        default:
            cout << "Invalid choice!\n";
        }
    }
}
void showBooksMenu() {
    cout << "\n---------- BOOKS ----------\n";
    cout << "1. Add book\n";
    cout << "2. Delete book\n";
    cout << "3. Search book\n";
    cout << "4. Show all books\n";
    cout << "5. Sort books\n";
    cout << "0. Back\n";
}
void showBorrowersMenu() {
    cout << "\n--------- BORROWERS ---------\n";
    cout << "1. Borrow a book\n";
    cout << "2. Return a book\n";
    cout << "3. Show all borrowers\n";
    cout << "4. Show books of one person\n";
    cout << "5. Show last borrower\n";
    cout << "0. Back\n";
}
void showHistoryMenu() {
    cout << "\n---------- HISTORY ----------\n";
    cout << "1. Show last operation\n";
    cout << "2. Delete last operation\n";
    cout << "0. Back\n";
}
void showQueueMenu() {
    cout << "\n------- WAITING QUEUE -------\n";
    cout << "1. Join queue for a book\n";
    cout << "2. Remove first person from queue\n";
    cout << "3. Show first person in queue\n";
    cout << "4. Show whole queue of a book\n";
    cout << "0. Back\n";
}

int main() {
    BookManagement books;
    BorrowerManagement borrowers;
    HistoryStack history;
     Registry registry;
    books.AddBook(1, "Harry Potter", "JR", 2002);
    books.AddBook(2, "Harry Potter 2", "JR", 2003);
    books.AddBook(3, "Harry Potter 3", "JR", 2004);
    books.AddBook(4, "Harry Potter 4", "JR", 2005);
    books.AddBook(5, "Harry Potter 5", "JR", 2006);
    books.AddBook(6, "Harry Potter 6", "JR", 2007);

    int mainChoice = -1;

    while (mainChoice != 0) {
        showMainMenu();
        mainChoice = getNumber("Your choice: ");

        switch (mainChoice) {

            // ================= BOOKS =================
        case 1: {
            int sub = -1;
            while (sub != 0) {
                showBooksMenu();
                sub = getNumber("Your choice: ");
                cout << endl;

                switch (sub) {
                case 1: {
                    int id = getNumber("Book ID: ");
                    string name = getText("Title: ");
                    string author = getText("Author: ");
                    int year = getNumber("Year: ");
                    books.AddBook(id, name, author, year);
                    break;
                }
                case 2: {
                    int id = getNumber("Book ID to delete: ");
                    books.DeleteBook(id);
                    break;
                }
                case 3: {
                    int id = getNumber("Book ID to search: ");
                    if (books.Find(id) == nullptr) {
                        cout << "Book not found." << endl;
                    }
                    else {
                        books.Search(id);
                        history.addOperation(bookSearched, id, 0);
                    }
                    break;
                }
                case 4:
                    books.Display();
                    break;
                case 5: {
                    int type = getNumber("Sort by 1 - ID, 2 - title: ");
                    if (type == 1) books.Sort(true);
                    else if (type == 2) books.Sort(false);
                    else cout << "Wrong option." << endl;
                    break;
                }
                case 0:
                    break;
                default:
                    cout << "No such option, try again." << endl;
                }
            }
            break;
        }
        case 2:
            registrationMenu(registry);
            break;
              // ================= BORROWERS =================
        case 3: {
            int sub = -1;
            while (sub != 0) {
                showBorrowersMenu();
                sub = getNumber("Your choice: ");
                cout << endl;

                switch (sub) {
                case 1: {
                    int bookID = getNumber("Book ID: ");
                    Book* b = books.Find(bookID);

                    if (b == nullptr) {
                        cout << "Book not found!\n";
                        break;
                    }

                    int personID = getNumber("Person ID: ");

                    // Check registration
                    Person* person = registry.getPerson(personID);

                    if (person == nullptr) {
                        cout << "You are not registered!\n";
                        cout << "Please register before borrowing a book.\n";
                        break;
                    }

                    string name = person->name;
                    string surname = person->surname;

                    // Check book availability
                    if (!b->available) {
                        cout << "This book is already issued.\n";

                        int join = getNumber("Join waiting queue? 1 - Yes, 0 - No: ");

                        if (join == 1) {
                            if (b->waiting->inQueue(personID)) {
                                cout << "You are already in the queue.\n";
                            }
                            else {
                                b->waiting->enqueue(personID, name, surname);
                                cout << "Added to waiting queue!\n";
                            }
                        }

                        break;
                    }

                    // Check waiting queue
                    if (!b->waiting->isEmpty()) {
                        if (b->waiting->head->studentID != personID) {
                            cout << "This book is reserved for person "
                                << b->waiting->head->studentID << ".\n";
                            break;
                        }
                    }
                    else {
                        b->waiting->enqueue(personID, name, surname);
                    }

                    // Issue book
                    b->available = false;

                    borrowers.addBorrower(name, surname, bookID, personID);
                    history.addOperation(bookBorrowed, bookID, personID);

                    cout << "Book issued successfully!\n";

                    break;
                }
                case 2: {
                    string name;
                    string surname;
                    int personID = getNumber("Person ID: ");
                    int bookID = getNumber("Book ID: ");
                    name = registry.getPerson(personID)->name;
                    surname = registry.getPerson(personID)->surname;
                    if (borrowers.returnBook(name, surname, personID, bookID)) {
                        Book* b = books.Find(bookID);
                        if (b != nullptr) {
                            b->available = true;
                            if (!b->waiting->isEmpty()) {
                                cout << "Next in line for this book: person "
                                    << b->waiting->head->studentID << endl;
                            }
                        }
                        history.addOperation(bookReturned, bookID, personID);
                        cout << "Book returned." << endl;
                    }
                    else {
                        cout << "No such record. Check the data." << endl;
                    }
                    break;
                }
                case 3:
                    borrowers.displayBorrowers();
                    break;
                case 4: {
                    int personID = getNumber("Person ID: ");
                    borrowers.displayBorrower(personID);
                    break;
                }
                case 5:
                    borrowers.lastBorrower();
                    break;
                case 0:
                    break;
                default:
                    cout << "No such option, try again." << endl;
                }
            }
            break;
        }

              // ================= HISTORY =================
        case 4: {
            int sub = -1;
            while (sub != 0) {
                showHistoryMenu();
                sub = getNumber("Your choice: ");
                cout << endl;

                switch (sub) {
                case 1:
                    if (history.isEmptyHistory()) {
                        cout << "History is empty." << endl;
                    }
                    else {
                        history.seeLastOperation();
                        cout << endl;
                    }
                    break;
                case 2:
                    if (history.isEmptyHistory()) {
                        cout << "History is empty." << endl;
                    }
                    else {
                        history.deleteLastOperation();
                    }
                    break;
                case 0:
                    break;
                default:
                    cout << "No such option, try again." << endl;
                }
            }
            break;
        }

              // ================= QUEUE =================
        case 5: {
            int sub = -1;
            while (sub != 0) {
                showQueueMenu();
                sub = getNumber("Your choice: ");
                cout << endl;

                switch (sub) {
                case 1: {
                    int bookID = getNumber("Book ID: ");

                    Book* b = books.Find(bookID);

                    if (b == nullptr) {
                        cout << "Book not found!\n";
                        break;
                    }

                    if (b->available && b->waiting->isEmpty()) {
                        cout << "The book is available!\n";
                        cout << "You can borrow it directly.\n";
                        break;
                    }

                    int personID = getNumber("Person ID: ");

                    // Check registration
                    Person* person = registry.getPerson(personID);

                    if (person == nullptr) {
                        cout << "You are not registered!\n";
                        cout << "Please register first.\n";
                        break;
                    }

                    if (b->waiting->inQueue(personID)) {
                        cout << "You are already in the queue.\n";
                    }
                    else {
                        b->waiting->enqueue(
                            personID,
                            person->name,
                            person->surname
                        );

                        cout << "Successfully added to waiting queue!\n";
                    }

                    break;
                }
    
                case 2: {
                    int bookID = getNumber("Book ID: ");
                    Book* b = books.Find(bookID);
                    if (b == nullptr) {
                        cout << "Book not found." << endl;
                    }
                    else if (b->waiting->isEmpty()) {
                        cout << "Queue for this book is empty." << endl;
                    }
                    else {
                        b->waiting->dequeue();
                    }
                    break;
                }
                case 3: {
                    int bookID = getNumber("Book ID: ");
                    Book* b = books.Find(bookID);
                    if (b == nullptr) cout << "Book not found." << endl;
                    else b->waiting->front();
                    break;
                }
                case 4: {
                    int bookID = getNumber("Book ID: ");
                    Book* b = books.Find(bookID);
                    if (b == nullptr) {
                        cout << "Book not found." << endl;
                    }
                    else {
                        cout << "Queue for book " << bookID << ": ";
                        b->waiting->displayQueue();
                        if (!b->waiting->isEmpty()) cout << "end";
                        cout << endl;
                    }
                    break;
                }
                case 0:
                    break;
                default:
                    cout << "No such option, try again." << endl;
                }
            }
            break;
        }

        case 0:
            cout << "Bye!" << endl;
            break;

        default:
            cout << "No such option, try again." << endl;
        }
    }

    return 0;
}

//stack -> history
//queue -> borrower queue
//single linked list -> book add/delete/sort/search
//double linked list -> borrower add/delete/edit/search
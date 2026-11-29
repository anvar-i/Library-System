#pragma once

#include <iostream>
#include <string>

#include "BorrowerManagement.h"

class Menu {
private:
    BorrowerManagement& borrowerManagement;

    // Ask for an integer until the user types a valid one.
    // Returns false only if the input stream is closed (Ctrl+D / Ctrl+Z).
    bool readInt(const string& prompt, int& value) {
        while (true) {
            cout << prompt;

            if (cin >> value) {
                cin.ignore(10000, '\n');   // remove the rest of the line
                return true;
            }

            if (cin.eof()) return false;

            cin.clear();                   // reset the error state
            cin.ignore(10000, '\n');       // throw away the bad input
            cout << "Invalid input. Please enter a number.\n";
        }
    }

    // Ask for a line of text (names can contain spaces).
    bool readText(const string& prompt, string& value) {
        cout << prompt;
        return static_cast<bool>(getline(cin, value));
    }

    void addBorrower() {
        string name, surname;
        int bookID, personID;

        if (!readText("Enter name: ", name)) return;
        if (!readText("Enter surname: ", surname)) return;
        if (!readInt("Enter Book ID: ", bookID)) return;
        if (!readInt("Enter Person ID: ", personID)) return;

        borrowerManagement.addBorrower(name, surname, bookID, personID);
        cout << "Borrowing record added successfully.\n";
    }

    void searchByPersonID() {
        int personID;
        if (!readInt("Enter Person ID: ", personID)) return;

        // getBorrower(PersonID) returns the first matching record
        DoubleNode<Borrower>* result = borrowerManagement.getBorrower(personID);

        if (result == nullptr)
            cout << "No borrower found with Person ID: " << personID << endl;
        else
            borrowerManagement.displayBorrower(personID, result->info.borrowedBookID);
    }

    void searchByPersonAndBookID() {
        int personID, bookID;

        if (!readInt("Enter Person ID: ", personID)) return;
        if (!readInt("Enter Book ID: ", bookID)) return;

        // displayBorrower already prints "not found" if there is no match
        borrowerManagement.displayBorrower(personID, bookID);
    }

    void displayBorrowerBooks() {
        int personID;
        if (!readInt("Enter Person ID: ", personID)) return;

        borrowerManagement.displayBorrower(personID);
    }

    void returnBook() {
        string name, surname;
        int personID, bookID;

        if (!readText("Enter name: ", name)) return;
        if (!readText("Enter surname: ", surname)) return;
        if (!readInt("Enter Person ID: ", personID)) return;
        if (!readInt("Enter Book ID: ", bookID)) return;

        if (borrowerManagement.returnBook(name, surname, personID, bookID))
            cout << "Book returned successfully.\n";
        else
            cout << "No matching borrowing record was found.\n";
    }

    void displayLastBorrowerByPerson() {
        int personID;
        if (!readInt("Enter Person ID: ", personID)) return;

        borrowerManagement.lastBorrower(personID);
    }

    void displayMenu() {
        cout << "\n========== LIBRARY SYSTEM ==========\n"
             << "1.  Add borrowing record\n"
             << "2.  Search by Person ID\n"
             << "3.  Search by Person ID and Book ID\n"
             << "4.  Display all books borrowed by a person\n"
             << "5.  Return a book\n"
             << "6.  Display all borrowers\n"
             << "7.  Display globally last borrowing record\n"
             << "8.  Display person's last borrowing record\n"
             << "9.  Display total borrowing records\n"
             << "10. Check whether borrower list is empty\n"
             << "0.  Exit\n"
             << "=====================================\n";
    }

public:
    Menu(BorrowerManagement& management) : borrowerManagement(management) {}

    void run() {
        int choice;

        while (true) {
            displayMenu();

            if (!readInt("Enter your choice: ", choice)) {
                cout << "\nInput closed. Exiting.\n";
                return;
            }

            cout << endl;

            switch (choice) {
                case 1 :  addBorrower(); break;
                case 2 :  searchByPersonID(); break;
                case 3 :  searchByPersonAndBookID(); break;
                case 4 :  displayBorrowerBooks(); break;
                case 5 :  returnBook(); break;
                case 6 :  borrowerManagement.displayBorrowers(); break;
                case 7 :  borrowerManagement.lastBorrower(); break;
                case 8 :  displayLastBorrowerByPerson(); break;
                case 9 :  cout << "Total borrowing records: " << borrowerManagement.getSize() << endl; break;
                case 10:
                    if    (borrowerManagement.isEmpty())  cout << "The borrower list is empty.\n";
                    else  cout << "The borrower list is not empty.\n"; break;
                case 0 :  cout << "Exiting Library System.\n"; return;
                default:  cout << "Invalid choice. Please try again.\n";
            }
        }
    }
};
#pragma once
// Library Book Borrowing and Return Management System
// Team name: ________
// Section: ________
// Members: ________ (ID), ________ (ID), ________ (ID), ________ (ID)

#pragma once
#include <iostream>
#include <string>
using namespace std;

// registered person
struct Person {
	int id;
	string name;
	string surname;
};

// Registry of borrowers, based on a fixed-size ARRAY.
// The array is always kept sorted by ID, so we can use binary search.
class Registry {
	static const int MAX = 30;   // maximum number of registered people
	Person people[MAX];
	int count;

public:
	Registry() { count = 0; }

	bool isEmpty() { return count == 0; }
	bool isFull() { return count == MAX; }
	int getCount() { return count; }

	// Register a new person.
	// Insertion into a sorted array: shift bigger IDs to the right. O(n)
	bool addPerson(int id, string name, string surname) {
		if (id <= 0 || name.empty() || surname.empty()) {
			cout << "Error: invalid data." << endl;
			return false;
		}
		if (isFull()) {
			cout << "Error: registry is full (" << MAX << " people)." << endl;
			return false;
		}
		if (findPerson(id) != -1) {
			cout << "Error: person with this ID is already registered." << endl;
			return false;
		}

		int i = count - 1;
		while (i >= 0 && people[i].id > id) {
			people[i + 1] = people[i];
			i--;
		}
		people[i + 1].id = id;
		people[i + 1].name = name;
		people[i + 1].surname = surname;
		count++;
		return true;
	}

	// Binary search by ID. Returns index or -1. O(log n)
	int findPerson(int id) {
		int low = 0;
		int high = count - 1;
		while (low <= high) {
			int mid = (low + high) / 2;
			if (people[mid].id == id) return mid;
			else if (people[mid].id < id) low = mid + 1;
			else high = mid - 1;
		}
		return -1;
	}

	// Returns pointer to the person or nullptr if not registered
	Person* getPerson(int id) {
		int index = findPerson(id);
		if (index == -1) return nullptr;
		return &people[index];
	}

	// Remove a person: shift the elements to the left. O(n)
	bool removePerson(int id) {
		int index = findPerson(id);
		if (index == -1) return false;
		for (int i = index; i < count - 1; i++) {
			people[i] = people[i + 1];
		}
		count--;
		return true;
	}

	void display() {
		if (isEmpty()) {
			cout << "No registered people." << endl;
			return;
		}
		cout << "Registered people: " << count << " of " << MAX << endl;
		cout << "ID | Name | Surname" << endl;
		cout << "-------------------" << endl;
		for (int i = 0; i < count; i++) {
			cout << people[i].id << " | " << people[i].name << " | "
				<< people[i].surname << endl;
		}
	}
};
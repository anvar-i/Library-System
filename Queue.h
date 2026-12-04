#pragma once
#include <iostream>
#include <string>
using namespace std;

class Student {
public:
	Student* next;
	int studentID;
	string name;
	string surname;
};

class Queue {
public:
	Student* head;
	Student* rear;

	Queue() {
		head = nullptr;
		rear = nullptr;
	}

	bool isEmpty() {
		return head == nullptr;
	}

	void enqueue(int id, string name, string surname) {
		Student* st = new Student;
		st->studentID = id;
		st->name = name;
		st->surname = surname;
		st->next = nullptr;
		if (isEmpty()) {
			head = rear = st;
		}
		else {
			rear->next = st;
			rear = st;
		}
	}

	void dequeue() {
		if (isEmpty()) {
			cout << "Underflow" << endl;
		}
		else {
			Student* deleted = head;
			cout << "Deleted student: " << deleted->studentID << endl;
			head = head->next;
			if (head == nullptr) rear = nullptr; // очередь опустела
			delete deleted;
		}
	}

	void front() {
		if (isEmpty()) {
			cout << "QUEUE is EMPTY! \n";
			return;
		}
		cout << "Front: " << head->studentID << " | " << head->name
			<< " | " << head->surname << endl;
	}

	void displayQueue() {
		if (isEmpty()) {
			cout << "QUEUE is EMPTY! \n";
			return;
		}
		Student* current = head;
		while (current != nullptr) {
			cout << current->studentID << " | " << current->surname
				<< " | " << current->name << " -> ";
			current = current->next;
		}
	}

	// стоит ли человек с таким ID уже в очереди
	bool inQueue(int id) {
		Student* current = head;
		while (current != nullptr) {
			if (current->studentID == id) return true;
			current = current->next;
		}
		return false;
	}

	int getMynumber() {
		Student* current = head;
		int num = 0;
		while (current != nullptr) {
			num++;
			current = current->next;
		}
		return num;
	}

	~Queue() {
		while (head != nullptr) {
			Student* temp = head;
			head = head->next;
			delete temp;
		}
	}
};
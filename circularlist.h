#pragma once

#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <stdexcept>
#include <iostream>

using namespace std;

template <typename C>
class CircularLinkedList {

	template <typename N>
	class Node {
	public:
		// constructors
		Node() {};
		~Node() {};

		// others
		Node<N>* getNext() const { return this->next; }

	private:
		N elem;
		Node<N>* next;

		friend class CircularLinkedList<C>;
	};

private:
	Node<C>* cursor;

public:
	CircularLinkedList();
	~CircularLinkedList();
	void advance();

	void add(const C& e);
	void addBack(const C& e);

	void remove();

	C& front() const;
	C& back() const;
	C& at(int pos) const;

	bool empty() const;
	void clear();
	void printList() const;
	C printListReversed(Node<C>* current) const;
	int size() const;
};

#endif // !CIRCULARLINKEDLIST_H

template <typename C>
CircularLinkedList<C>::CircularLinkedList() : cursor(NULL) {

}

template <typename C>
CircularLinkedList<C>::~CircularLinkedList() {
	while (!empty()) remove();
}

template <typename C>
void CircularLinkedList<C>::advance() {
	cursor = cursor->next;
}

template <typename C>
void CircularLinkedList<C>::add(const C& e) {
	Node<C>* newNode = new Node<C>;
	newNode->elem = e;
	if (empty()) {
		cursor = newNode;
		cursor->next = cursor;
	}
	else {
		newNode->next = cursor->next;
		cursor->next = newNode;
	}
}

template <typename C>
void CircularLinkedList<C>::addBack(const C& e) {
	Node<C>* newNode = new Node<C>;
	newNode->elem = e;
	if (empty()) {
		cursor = newNode;
		cursor->next = cursor;
	}
	else {
		Node<C>* temp = cursor;
		
		while (temp->next != cursor) {
			temp = temp->next;
		}

		newNode->next = cursor;
		temp->next = newNode;
		cursor = newNode;
	}
}

template <typename C>
void CircularLinkedList<C>::remove() {
	if (empty()) throw runtime_error("List is Empty.");
	Node<C>* old = cursor->next;
	if (old == cursor) {
		cursor = NULL;
	}
	else {
		cursor->next = old->next;
	}
	delete old;
}

template <typename C>
C& CircularLinkedList<C>::front() const {
	return cursor->next->elem;
}

template <typename C>
C& CircularLinkedList<C>::back() const {
	return cursor->elem;
}

template <typename C>
C& CircularLinkedList<C>::at(int pos) const {
	if (empty()) throw runtime_error("List is Empty.");
	Node<C>* current = cursor->next;
	for (int i = 0; i < pos; i++) {
		if (current == cursor) throw runtime_error("Position out of bounds.");
		current = current->next;
	}
	return current->elem;
}

template <typename C>
bool CircularLinkedList<C>::empty() const {
	return cursor == NULL;
}

template <typename C>
void CircularLinkedList<C>::clear() {
	while (!empty()) remove();
}

template <typename C>
void CircularLinkedList<C>::printList() const {
	Node<C>* tmp = this->cursor->next; // node at front
	if (!empty()) {
		while (tmp != cursor) {
			cout << tmp->elem << " ";
			tmp = tmp->next;
		}
		cout << tmp->elem << " "; // last node: cursor, back
	}
}

template <typename C>
C CircularLinkedList<C>::printListReversed(Node<C>* current) const { // prints list in reverse order using recursion. Feed front node
	if (empty()) throw runtime_error("List is Empty.");

	if (current == cursor) {
		cout << current->elem << " ";
		return current->elem;
	}
	else {
		printListReversed(current->next);
		cout << current->elem << " ";
	}
	
}

template <typename C>
int CircularLinkedList<C>::size() const {
	if (empty()) return 0;
	int count = 0;
	Node<C>* temp = cursor;
	do {
		count++;
		temp = temp->next;
	} while (temp != cursor);
	
	return count;
}

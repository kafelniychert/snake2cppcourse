#pragma once

#include "node.h"
#include <stdexcept>

namespace Math {

    template <typename T>
    class LinkedList {
    private:
        Node<T>* head;
        Node<T>* tail;
        Node<T>* current;
        int listSize;

    public:
        LinkedList()
            : head(nullptr), tail(nullptr),
            current(nullptr), listSize(0) {
        }

        ~LinkedList() {
            while (head != nullptr) {
                Node<T>* temp = head;
                head = head->getNext();
                delete temp;
            }
        }

        LinkedList(const LinkedList&) = delete;
        LinkedList& operator=(const LinkedList&) = delete;

        Node<T>* getFirst() const {
            return head;
        }

        Node<T>* getCurrent() const {
            return current;
        }

        Node<T>* getLast() const {
            return tail;
        }

        /*T* begin() const {
            return head->getValue();
        }

        T* end() const {
            return tail->getValue();
        }*/

        Node<T>* next() {
            if (current != nullptr &&
                current->getNext() != nullptr) {
                current = current->getNext();
            }

            return current;
        }

        Node<T>* previous() {
            if (current != nullptr &&
                current->getPrevious() != nullptr) {
                current = current->getPrevious();
            }

            return current;
        }

        int size() const {
            return listSize;
        }

        void push(T x) {
            Node<T>* newNode = new Node<T>(x);

            if (head == nullptr) {
                head = newNode;
                tail = newNode;
                current = newNode;
            }
            else {
                tail->setNext(newNode);
                newNode->setPrevious(tail);
                tail = newNode;
            }

            listSize++;
        }

        Node<T>* get(int ind) const {
            if (ind < 0 || ind >= listSize) {
                throw std::out_of_range("Invalid index");
            }

            Node<T>* temp = head;

            for (int i = 0; i < ind; i++) {
                temp = temp->getNext();
            }

            return temp;
        }

        T pop() {
            if (tail == nullptr) {
                throw std::out_of_range("List is empty");
            }

            Node<T>* temp = tail;
            T value = temp->getValue();

            tail = tail->getPrevious();

            if (tail != nullptr) {
                tail->setNext(nullptr);
            }
            else {
                head = nullptr;
            }

            if (current == temp) {
                current = tail;
            }

            delete temp;
            listSize--;

            return value;
        }

        bool operator==(const LinkedList<T>& other) const {
            if (listSize != other.listSize) {
                return false;
            }

            Node<T>* a = head;
            Node<T>* b = other.head;

            while (a != nullptr) {
                if (a->getValue() != b->getValue()) {
                    return false;
                }

                a = a->getNext();
                b = b->getNext();
            }

            return true;
        }

        bool operator!=(const LinkedList<T>& other) const {
            return !(*this == other);
        }
    };
}
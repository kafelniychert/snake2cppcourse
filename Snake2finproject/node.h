#pragma once

namespace Math {

    template <typename T>
    class Node {
    private:
        T value;
        Node<T>* next;
        Node<T>* previous;

    public:
        Node(T value)
            : value(value), next(nullptr), previous(nullptr) {
        }

        T getValue() const {
            return value;
        }

        Node<T>* getNext() const {
            return next;
        }

        Node<T>* getPrevious() const {
            return previous;
        }

        void setValue(T newValue) {
            value = newValue;
        }

        void setNext(Node<T>* newNext) {
            next = newNext;
        }

        void setPrevious(Node<T>* newPrevious) {
            previous = newPrevious;
        }

        bool operator==(const Node<T>& other) const {
            return value == other.value;
        }

        bool operator!=(const Node<T>& other) const {
            return !(*this == other);
        }
    };
}
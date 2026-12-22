#pragma once

namespace Math {

    template <typename T>
    class Node {
    private:
        T value;
        Node next;
        Node previous;

    public:
        // Constructors
        Node(T value) : value(value)

        T getValue() const { return value; }
        Node<T> getNext() const { return next; }
        Node<T> getPrevious() const { return previous; }

        void setValue(T newValue) { value = newValue; }
        void setNext(Node<T> newNext) { next = newNext; }
        void setPrevious(Node<T> newPrevious) { previous = newPrevious; }

        bool operator!=(const LinkedList<T>& other) const {
            return /*implement*/;
        }

        bool operator==(const LinkedList<T>& other) const {
            return /*implement*/;
        }
    };

}
#pragma once

namespace Math {

    template <typename T>
    class LinkedList {
    private:
        Node<T> head;
        Node<T> tail;
        Node<T> current;
        int size;

    public:
        // Constructors
        LinkedList() : head(nullptr), tail(nullptr), current(nullptr), size(0)

        // Getters and Setters
        Node<T> getFirst() const { return head; }
        Node<T> getCurrent() const { return current; }
        Node<T> getLast() const { return tail; }
        Node<T> next() { current = current.getNext(); return current; }
        Node<T> previous() { current = current.getPrevious(); return current; } //add error handling and all
        int size() const { return size; }

        void push(T x) { /*implement*/ }
        Node<T> get(int ind) const { /*implement*/ }
        Node<T> pop() { /*implement*/ }

        bool operator!=(const LinkedList<T>& other) const {
            return /*implement*/;
        }

        bool operator==(const LinkedList<T>& other) const {
            return /*implement*/;
        }
    };

}
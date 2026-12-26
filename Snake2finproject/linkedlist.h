/**
 * @file linkedlist.h
 * @brief Owning, doubly linked list used for the snake's body.
 */

#pragma once

#include "node.h"
#include <stdexcept>

namespace Math {

    /**
     * @brief A doubly linked list that owns its nodes and stores elements by value.
     *
     * @details In Snake the first node is the neck, and the last node is the tail. The two links allow
     *          drawing from front to back and moving from back to front. A pointer returned by an
     *          accessor stays valid only while its node exists.
     *
     * @tparam T Element type copied into each node.
     * @invariant An empty list has two null endpoints. Otherwise the head has no predecessor and the
     *            tail has no successor.
     */
    template <typename T>
    class LinkedList {
    private:
        Node<T>* head; ///< First node in traversal order.
        Node<T>* tail; ///< Last node, used for appending and removing elements.
        int listSize; ///< Number of nodes currently owned.

    public:
        /**
         * @brief Construct an empty list.
         *
         * @details Set both endpoints to nullptr and the element count to zero.
         */
        LinkedList()
            : head(nullptr), tail(nullptr), listSize(0) {
        }

        /**
         * @brief Release every node owned by the list.
         *
         * @details Advance to the next node before freeing the current one. This takes one pass and does
         *          not recursively destroy the chain.
         */
        ~LinkedList() {
            while (head != nullptr) {
                Node<T>* temp = head;
                head = head->getNext();
                delete temp;
            }
        }

        // Copying the pointers would leave two lists responsible for deleting the same nodes.
        /**
         * @brief Disable copy construction.
         *
         * @details Two shallow copies would try to delete the same nodes. The compiler rejects attempts
         *          to copy this list.
         *
         * @note This constructor is explicitly deleted.
         */
        LinkedList(const LinkedList&) = delete;

        /**
         * @brief Disable copy assignment.
         *
         * @details Replacing one chain with the raw pointers of another would lose the old chain and
         *          leave two owners for the new one.
         *
         * @note This operator is explicitly deleted.
         */
        LinkedList& operator=(const LinkedList&) = delete;

        /**
         * @brief Access the first element in constant time.
         *
         * @details Return the head pointer without transferring ownership. The snake starts drawing from
         *          this node.
         *
         * @return A borrowed pointer to the first node, or nullptr for an empty list.
         */
        Node<T>* getFirst() const {
            return head;
        }

        /**
         * @brief Access the final element in constant time.
         *
         * @details Return the tail pointer so callers can start a backward traversal without searching
         *          from the head.
         *
         * @return A borrowed pointer to the final node, or nullptr for an empty list.
         */
        Node<T>* getLast() const {
            return tail;
        }

        /**
         * @brief Read the number of stored elements.
         *
         * @details The list maintains a counter during insertion and removal, so this query takes
         *          constant time.
         *
         * @return Number of nodes currently in the list.
         */
        int size() const {
            return listSize;
        }

        /**
         * @brief Append one element in constant time.
         *
         * @details The first insertion sets both endpoints. Subsequent insertions connect the old tail
         *          and the new node in both directions, then advance the tail.
         *
         * @param[in] x Value to copy into the newly allocated node.
         * @post The size increases by one and getLast() points to the new node.
         */
        void push(T x) {
            Node<T>* newNode = new Node<T>(x);

            if (head == nullptr) {
                head = newNode;
                tail = newNode;
            }
            else {
                tail->setNext(newNode);
                newNode->setPrevious(tail);
                tail = newNode;
            }

            listSize++;
        }

        /**
         * @brief Find a node by its zero-based index.
         *
         * @details Validate the index, start at the head and follow one forward link for each preceding
         *          element. Access takes linear time in the index.
         *
         * @param[in] ind Position to look up, starting at zero.
         * @return A borrowed pointer to the node at the requested position.
         * @throws std::out_of_range If ind is negative or greater than or equal to size().
         */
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

        /**
         * @brief Remove the last element in constant time.
         *
         * @details Save the value, move the tail back and detach the old last node before deleting it.
         *          Removing the only node also clears the head.
         *
         * @return A copy of the removed value.
         * @throws std::out_of_range If the list is empty.
         * @post The removed node's address is no longer valid.
         */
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

            delete temp;
            listSize--;

            return value;
        }

        /**
         * @brief Compare lists in order.
         *
         * @details Reject unequal lengths first. Walk the two chains together until the first mismatch
         *          or the end. T must support inequality.
         *
         * @param[in] other List whose length and ordered elements are compared with this list.
         * @return True if both lists contain equal values in the same order.
         */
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

        /**
         * @brief Check whether the two lists differ.
         *
         * @details Delegate to equality and negate its result so both comparisons follow the same rules.
         *
         * @param[in] other List whose length and ordered elements are compared with this list.
         * @return True if the lengths differ or any corresponding values differ.
         */
        bool operator!=(const LinkedList<T>& other) const {
            return !(*this == other);
        }
    };
}

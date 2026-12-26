/**
 * @file node.h
 * @brief Storage and links for one element of a doubly linked list.
 */

#pragma once

namespace Math {

    /**
     * @brief One element of a doubly linked list.
     *
     * @details Each node stores a value and two non-owning links. LinkedList manages the lifetime of
     *          every node. Updating a link here does not update the corresponding link in the
     *          neighboring node.
     *
     * @tparam T Type of the value stored in the node.
     */
    template <typename T>
    class Node {
    private:
        T value; ///< Element stored by value.
        Node<T>* next; ///< Successor or nullptr at the tail.
        Node<T>* previous; ///< Predecessor or nullptr at the head.

    public:
        /**
         * @brief Create a detached node.
         *
         * @details Copy the supplied value and initialize both links to nullptr. The list connects the
         *          node when it is appended.
         *
         * @param[in] value Initial element to store by value.
         */
        Node(T value)
            : value(value), next(nullptr), previous(nullptr) {
        }

        /**
         * @brief Read the stored element.
         *
         * @details The caller receives a copy. Changes to that copy need an explicit setValue() call to
         *          affect the list.
         *
         * @return A copy of the node's current value.
         */
        T getValue() const {
            return value;
        }

        /**
         * @brief Follow the link toward the tail.
         *
         * @details Read the forward link without changing either node.
         *
         * @return A borrowed pointer to the successor, or nullptr at the tail.
         */
        Node<T>* getNext() const {
            return next;
        }

        /**
         * @brief Follow the link toward the head.
         *
         * @details Read the backward link used when moving the snake from tail to neck.
         *
         * @return A borrowed pointer to the predecessor, or nullptr at the head.
         */
        Node<T>* getPrevious() const {
            return previous;
        }

        /**
         * @brief Replace the stored element without changing the links.
         *
         * @details Assign the supplied value to the existing node. The node keeps its place in the
         *          chain.
         *
         * @param[in] newValue Replacement element to store.
         */
        void setValue(T newValue) {
            value = newValue;
        }

        /**
         * @brief Update the forward link.
         *
         * @details Store the successor pointer. The list maintains the reverse link when it attaches a
         *          new node.
         *
         * @param[in] newNext Successor, or nullptr if this node becomes the tail.
         */
        void setNext(Node<T>* newNext) {
            next = newNext;
        }

        /**
         * @brief Record the predecessor for backward traversal.
         *
         * @details Store the previous node's address without transferring ownership.
         *
         * @param[in] newPrevious Predecessor, or nullptr for the first node.
         */
        void setPrevious(Node<T>* newPrevious) {
            previous = newPrevious;
        }

        /**
         * @brief Compare two nodes by their stored values.
         *
         * @details The comparison ignores link addresses and requires equality to be defined for T.
         *
         * @param[in] other Node whose stored value is compared with this node's value.
         * @return True if the two stored values compare equal.
         */
        bool operator==(const Node<T>& other) const {
            return value == other.value;
        }

        /**
         * @brief Check whether two nodes hold different values.
         *
         * @details Negate the value comparison, independently of the nodes' locations in their lists.
         *
         * @param[in] other Node whose stored value is compared with this node's value.
         * @return True if the stored values differ.
         */
        bool operator!=(const Node<T>& other) const {
            return !(*this == other);
        }
    };
}

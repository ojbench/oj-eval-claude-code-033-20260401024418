#pragma once
#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include <memory>
#include <cstddef>

namespace sjtu {

/**
 * @tparam T Type of the elements.
 * Be careful that T may not be default constructable.
 *
 * @brief A list that supports operations like std::list.
 *
 * Doubly-linked list implementation with sentinel nodes.
 */
template <typename T>
class list {
  private:
    struct Node {
        alignas(T) char data_buffer[sizeof(T)];
        bool has_data;
        Node* prev;
        Node* next;

        // Constructor for sentinel nodes (no data)
        Node() : has_data(false), prev(nullptr), next(nullptr) {}

        // Constructor for data nodes
        Node(const T& value, Node* p = nullptr, Node* n = nullptr)
            : has_data(true), prev(p), next(n) {
            new (data_buffer) T(value);
        }

        // Destructor
        ~Node() {
            if (has_data) {
                reinterpret_cast<T*>(data_buffer)->~T();
            }
        }

        T* data() {
            return reinterpret_cast<T*>(data_buffer);
        }

        const T* data() const {
            return reinterpret_cast<const T*>(data_buffer);
        }
    };

    Node* head;  // Sentinel node before first element
    Node* tail;  // Sentinel node after last element
    size_t list_size;

  public:
    class iterator;
    class const_iterator;

  public:

    /**
     * Constructs & Assignments
     * At least three: default constructor, copy constructor/assignment
     */
    list() : list_size(0) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    list(const list &other) : list_size(0) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;

        for (Node* curr = other.head->next; curr != other.tail; curr = curr->next) {
            push_back(*(curr->data()));
        }
    }

    list &operator=(const list &other) {
        if (this == &other) return *this;

        clear();
        for (Node* curr = other.head->next; curr != other.tail; curr = curr->next) {
            push_back(*(curr->data()));
        }
        return *this;
    }

    /* Destructor. */
    ~list() {
        clear();
        delete head;
        delete tail;
    }

    /* Access the first / last element. */
    T &front() noexcept {
        return *(head->next->data());
    }

    T &back()  noexcept {
        return *(tail->prev->data());
    }

    const T &front() const noexcept {
        return *(head->next->data());
    }

    const T &back()  const noexcept {
        return *(tail->prev->data());
    }

    /* Return an iterator pointing to the first element. */
    iterator begin() noexcept {
        return iterator(head->next);
    }

    const_iterator cbegin() const noexcept {
        return const_iterator(head->next);
    }

    /* Return an iterator pointing to one past the last element. */
    iterator end() noexcept {
        return iterator(tail);
    }

    const_iterator cend() const noexcept {
        return const_iterator(tail);
    }

    /* Checks whether the container is empty. */
    bool empty() const noexcept {
        return list_size == 0;
    }

    /* Return count of elements in the container. */
    size_t size() const noexcept {
        return list_size;
    }

    /* Clear the contents. */
    void clear() noexcept {
        Node* curr = head->next;
        while (curr != tail) {
            Node* next_node = curr->next;
            delete curr;
            curr = next_node;
        }
        head->next = tail;
        tail->prev = head;
        list_size = 0;
    }

    /**
     * @brief Insert value before pos (pos may be the end() iterator).
     * @return An iterator pointing to the inserted value.
     * @throw Throw if the iterator is invalid.
     */
    iterator insert(iterator pos, const T &value) {
        Node* curr = pos.node;
        Node* new_node = new Node(value, curr->prev, curr);
        curr->prev->next = new_node;
        curr->prev = new_node;
        list_size++;
        return iterator(new_node);
    }

    /**
     * @brief Remove the element at pos (remove end() iterator is invalid).
     * returns an iterator pointing to the following element, if pos pointing to
     * the last element, end() will be returned.
     * @throw Throw if the container is empty, or the iterator is invalid.
     */
    iterator erase(iterator pos) noexcept {
        Node* curr = pos.node;
        Node* prev_node = curr->prev;
        Node* next_node = curr->next;

        prev_node->next = next_node;
        next_node->prev = prev_node;

        delete curr;
        list_size--;

        return iterator(next_node);
    }

    /* Add an element to the front/back. */
    void push_front(const T &value) {
        insert(begin(), value);
    }

    void push_back(const T &value) {
        insert(end(), value);
    }

    /* Removes the first/last element. */
    void pop_front() noexcept {
        erase(begin());
    }

    void pop_back() noexcept {
        erase(iterator(tail->prev));
    }

  public:

    /**
     * Basic requirements:
     * operator ++, --, *, ->
     * operator ==, != between iterators and const iterators
     * constructing a const iterator from an iterator
     */
    class iterator {
      private:
        Node* node;
        friend class list<T>;
        friend class const_iterator;

      public:
        iterator() : node(nullptr) {}
        iterator(Node* n) : node(n) {}

        iterator &operator++() {
            node = node->next;
            return *this;
        }

        iterator &operator--() {
            node = node->prev;
            return *this;
        }

        iterator operator++(int) {
            iterator tmp = *this;
            node = node->next;
            return tmp;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            node = node->prev;
            return tmp;
        }

        T &operator*() const noexcept {
            return *(node->data());
        }

        T *operator->() const noexcept {
            return node->data();
        }

        /* A operator to check whether two iterators are same (pointing to the same memory) */
        friend bool operator==(const iterator &a, const iterator &b) {
            return a.node == b.node;
        }

        friend bool operator!=(const iterator &a, const iterator &b) {
            return a.node != b.node;
        }

        // Comparison with const_iterator
        friend bool operator==(const iterator &a, const const_iterator &b) {
            return a.node == b.node;
        }

        friend bool operator!=(const iterator &a, const const_iterator &b) {
            return a.node != b.node;
        }
    };

    /**
     * Const iterator should have same functions as iterator, just for a const object.
     * It should be able to construct from an iterator.
     * It should be able to compare with an iterator.
     */
    class const_iterator {
      private:
        Node* node;
        friend class list<T>;
        friend class iterator;

      public:
        const_iterator() : node(nullptr) {}
        const_iterator(Node* n) : node(n) {}
        const_iterator(const iterator &it) : node(it.node) {}

        const_iterator &operator++() {
            node = node->next;
            return *this;
        }

        const_iterator &operator--() {
            node = node->prev;
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            node = node->next;
            return tmp;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            node = node->prev;
            return tmp;
        }

        const T &operator*() const noexcept {
            return *(node->data());
        }

        const T *operator->() const noexcept {
            return node->data();
        }

        friend bool operator==(const const_iterator &a, const const_iterator &b) {
            return a.node == b.node;
        }

        friend bool operator!=(const const_iterator &a, const const_iterator &b) {
            return a.node != b.node;
        }

        // Comparison with iterator
        friend bool operator==(const const_iterator &a, const iterator &b) {
            return a.node == b.node;
        }

        friend bool operator!=(const const_iterator &a, const iterator &b) {
            return a.node != b.node;
        }
    };
};

} // namespace sjtu

#endif // SJTU_LIST_HPP

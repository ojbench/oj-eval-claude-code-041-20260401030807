#ifndef SJTU_MAP_HPP
#define SJTU_MAP_HPP

#include <functional>
#include <cstddef>
#include "utility.hpp"

namespace sjtu {

template<class Key, class T, class Compare = std::less<Key>>
class map {
public:
    typedef pair<const Key, T> value_type;

private:
    enum Color { RED, BLACK };

    struct Node {
        value_type* data;
        Node* left;
        Node* right;
        Node* parent;
        Color color;

        // Constructor for sentinel/header node
        Node()
            : data(nullptr), left(nullptr), right(nullptr),
              parent(nullptr), color(BLACK) {}

        Node(const value_type& val, Node* p = nullptr)
            : data(new value_type(val)), left(nullptr), right(nullptr),
              parent(p), color(RED) {}

        Node(value_type&& val, Node* p = nullptr)
            : data(new value_type(std::move(val))), left(nullptr), right(nullptr),
              parent(p), color(RED) {}

        template<typename... Args>
        Node(Node* p, Args&&... args)
            : data(new value_type(std::forward<Args>(args)...)),
              left(nullptr), right(nullptr), parent(p), color(RED) {}

        ~Node() {
            delete data;
        }
    };

    Node* root;
    Node* header; // sentinel node, header->left points to leftmost, header->right points to root
    size_t tree_size;
    Compare comp;

    Node* minimum(Node* node) const {
        if (!node) return header;
        while (node->left) node = node->left;
        return node;
    }

    Node* maximum(Node* node) const {
        if (!node) return header;
        while (node->right) node = node->right;
        return node;
    }

    Node* successor(Node* node) const {
        if (node->right) return minimum(node->right);
        Node* p = node->parent;
        while (p != header && node == p->right) {
            node = p;
            p = p->parent;
        }
        return p;
    }

    Node* predecessor(Node* node) const {
        if (node == header) {
            // predecessor of end() is the rightmost node
            return maximum(root);
        }
        if (node->left) return maximum(node->left);
        Node* p = node->parent;
        while (p != header && node == p->left) {
            node = p;
            p = p->parent;
        }
        return p;
    }

    void rotate_left(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == header) {
            root = y;
            header->right = y;
        } else if (x == x->parent->left) {
            x->parent->left = y;
        } else {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void rotate_right(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == header) {
            root = y;
            header->right = y;
        } else if (x == x->parent->right) {
            x->parent->right = y;
        } else {
            x->parent->left = y;
        }
        y->right = x;
        x->parent = y;
    }

    void insert_fixup(Node* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                Node* y = z->parent->parent->right;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        z = z->parent;
                        rotate_left(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_right(z->parent->parent);
                }
            } else {
                Node* y = z->parent->parent->left;
                if (y && y->color == RED) {
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        rotate_right(z);
                    }
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rotate_left(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    void transplant(Node* u, Node* v) {
        if (u->parent == header) {
            root = v;
            header->right = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v) v->parent = u->parent;
    }

    void delete_fixup(Node* x, Node* x_parent) {
        while (x != root && (!x || x->color == BLACK)) {
            if (x == x_parent->left) {
                Node* w = x_parent->right;
                if (w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotate_left(x_parent);
                    w = x_parent->right;
                }
                if ((!w->left || w->left->color == BLACK) &&
                    (!w->right || w->right->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else {
                    if (!w->right || w->right->color == BLACK) {
                        if (w->left) w->left->color = BLACK;
                        w->color = RED;
                        rotate_right(w);
                        w = x_parent->right;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->right) w->right->color = BLACK;
                    rotate_left(x_parent);
                    x = root;
                }
            } else {
                Node* w = x_parent->left;
                if (w->color == RED) {
                    w->color = BLACK;
                    x_parent->color = RED;
                    rotate_right(x_parent);
                    w = x_parent->left;
                }
                if ((!w->right || w->right->color == BLACK) &&
                    (!w->left || w->left->color == BLACK)) {
                    w->color = RED;
                    x = x_parent;
                    x_parent = x->parent;
                } else {
                    if (!w->left || w->left->color == BLACK) {
                        if (w->right) w->right->color = BLACK;
                        w->color = RED;
                        rotate_left(w);
                        w = x_parent->left;
                    }
                    w->color = x_parent->color;
                    x_parent->color = BLACK;
                    if (w->left) w->left->color = BLACK;
                    rotate_right(x_parent);
                    x = root;
                }
            }
        }
        if (x) x->color = BLACK;
    }

    void clear_tree(Node* node) {
        if (!node) return;
        clear_tree(node->left);
        clear_tree(node->right);
        delete node;
    }

    Node* copy_tree(Node* node, Node* parent) {
        if (!node) return nullptr;
        Node* new_node = new Node(*node->data, parent);
        new_node->color = node->color;
        new_node->left = copy_tree(node->left, new_node);
        new_node->right = copy_tree(node->right, new_node);
        return new_node;
    }

public:
    class const_iterator;
    class iterator {
        friend class map;
        friend class const_iterator;
    private:
        Node* ptr;
        const map* container;

    public:
        iterator() : ptr(nullptr), container(nullptr) {}
        iterator(Node* p, const map* c) : ptr(p), container(c) {}
        iterator(const iterator& other) : ptr(other.ptr), container(other.container) {}

        iterator operator++(int) {
            iterator tmp = *this;
            ptr = container->successor(ptr);
            return tmp;
        }

        iterator& operator++() {
            ptr = container->successor(ptr);
            return *this;
        }

        iterator operator--(int) {
            iterator tmp = *this;
            ptr = container->predecessor(ptr);
            return tmp;
        }

        iterator& operator--() {
            ptr = container->predecessor(ptr);
            return *this;
        }

        value_type& operator*() const { return *(ptr->data); }
        value_type* operator->() const { return ptr->data; }
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator==(const const_iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        bool operator!=(const const_iterator& rhs) const { return ptr != rhs.ptr; }
    };

    class const_iterator {
        friend class map;
        friend class iterator;
    private:
        Node* ptr;
        const map* container;

    public:
        const_iterator() : ptr(nullptr), container(nullptr) {}
        const_iterator(Node* p, const map* c) : ptr(p), container(c) {}
        const_iterator(const iterator& other) : ptr(other.ptr), container(other.container) {}
        const_iterator(const const_iterator& other) : ptr(other.ptr), container(other.container) {}

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ptr = container->successor(ptr);
            return tmp;
        }

        const_iterator& operator++() {
            ptr = container->successor(ptr);
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            ptr = container->predecessor(ptr);
            return tmp;
        }

        const_iterator& operator--() {
            ptr = container->predecessor(ptr);
            return *this;
        }

        const value_type& operator*() const { return *(ptr->data); }
        const value_type* operator->() const { return ptr->data; }
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator==(const const_iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        bool operator!=(const const_iterator& rhs) const { return ptr != rhs.ptr; }
    };

    map() : root(nullptr), header(new Node()), tree_size(0) {
        header->left = header;
        header->right = nullptr;
    }

    map(const map& other) : root(nullptr), header(new Node()), tree_size(other.tree_size) {
        if (other.root) {
            root = copy_tree(other.root, header);
            header->right = root;
            header->left = minimum(root);
        } else {
            header->left = header;
            header->right = nullptr;
        }
    }

    map& operator=(const map& other) {
        if (this == &other) return *this;
        clear();
        tree_size = other.tree_size;
        if (other.root) {
            root = copy_tree(other.root, header);
            header->right = root;
            header->left = minimum(root);
        }
        return *this;
    }

    ~map() {
        clear();
        delete header;
    }

    T& at(const Key& key) {
        Node* node = root;
        while (node) {
            if (comp(key, node->data->first)) {
                node = node->left;
            } else if (comp(node->data->first, key)) {
                node = node->right;
            } else {
                return node->data->second;
            }
        }
        throw std::out_of_range("map::at");
    }

    const T& at(const Key& key) const {
        Node* node = root;
        while (node) {
            if (comp(key, node->data->first)) {
                node = node->left;
            } else if (comp(node->data->first, key)) {
                node = node->right;
            } else {
                return node->data->second;
            }
        }
        throw std::out_of_range("map::at");
    }

    T& operator[](const Key& key) {
        Node* node = root;
        Node* parent = header;
        bool go_left = false;

        while (node) {
            if (comp(key, node->data->first)) {
                parent = node;
                node = node->left;
                go_left = true;
            } else if (comp(node->data->first, key)) {
                parent = node;
                node = node->right;
                go_left = false;
            } else {
                return node->data->second;
            }
        }

        Node* new_node = new Node(value_type(key, T()), parent);
        if (parent == header) {
            root = new_node;
            header->right = new_node;
            header->left = new_node;
        } else if (go_left) {
            parent->left = new_node;
            if (parent == header->left) header->left = new_node;
        } else {
            parent->right = new_node;
        }

        ++tree_size;
        if (new_node->parent != header) {
            insert_fixup(new_node);
        } else {
            root->color = BLACK;
        }

        return new_node->data->second;
    }

    iterator begin() {
        return iterator(header->left, this);
    }

    const_iterator cbegin() const {
        return const_iterator(header->left, this);
    }

    iterator end() {
        return iterator(header, this);
    }

    const_iterator cend() const {
        return const_iterator(header, this);
    }

    bool empty() const {
        return tree_size == 0;
    }

    size_t size() const {
        return tree_size;
    }

    void clear() {
        clear_tree(root);
        root = nullptr;
        header->left = header;
        header->right = nullptr;
        tree_size = 0;
    }

    pair<iterator, bool> insert(const value_type& value) {
        Node* node = root;
        Node* parent = header;
        bool go_left = false;

        while (node) {
            if (comp(value.first, node->data->first)) {
                parent = node;
                node = node->left;
                go_left = true;
            } else if (comp(node->data->first, value.first)) {
                parent = node;
                node = node->right;
                go_left = false;
            } else {
                return pair<iterator, bool>(iterator(node, this), false);
            }
        }

        Node* new_node = new Node(value, parent);
        if (parent == header) {
            root = new_node;
            header->right = new_node;
            header->left = new_node;
        } else if (go_left) {
            parent->left = new_node;
            if (parent == header->left) header->left = new_node;
        } else {
            parent->right = new_node;
        }

        ++tree_size;
        if (new_node->parent != header) {
            insert_fixup(new_node);
        } else {
            root->color = BLACK;
        }

        return pair<iterator, bool>(iterator(new_node, this), true);
    }

    void erase(iterator pos) {
        Node* z = pos.ptr;
        Node* y = z;
        Node* x;
        Node* x_parent;
        Color y_original_color = y->color;

        if (!z->left) {
            x = z->right;
            x_parent = z->parent;
            transplant(z, z->right);
            if (header->left == z) {
                header->left = z->right ? minimum(z->right) : z->parent;
            }
        } else if (!z->right) {
            x = z->left;
            x_parent = z->parent;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            y_original_color = y->color;
            x = y->right;
            x_parent = y;

            if (y->parent == z) {
                if (x) x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
                x_parent = y->parent;
            }

            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
            if (header->left == z) {
                header->left = y;
            }
        }

        delete z;
        --tree_size;

        if (tree_size == 0) {
            header->left = header;
            header->right = nullptr;
        } else if (y_original_color == BLACK) {
            delete_fixup(x, x_parent);
        }
    }

    size_t count(const Key& key) const {
        return find(key) != cend() ? 1 : 0;
    }

    iterator find(const Key& key) {
        Node* node = root;
        while (node) {
            if (comp(key, node->data->first)) {
                node = node->left;
            } else if (comp(node->data->first, key)) {
                node = node->right;
            } else {
                return iterator(node, this);
            }
        }
        return end();
    }

    const_iterator find(const Key& key) const {
        Node* node = root;
        while (node) {
            if (comp(key, node->data->first)) {
                node = node->left;
            } else if (comp(node->data->first, key)) {
                node = node->right;
            } else {
                return const_iterator(node, this);
            }
        }
        return cend();
    }
};

}

#endif

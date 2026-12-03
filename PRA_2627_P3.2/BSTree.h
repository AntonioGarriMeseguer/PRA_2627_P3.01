#ifndef BSTREE_H
#define BSTREE_H
#include <ostream>
#include <stdexcept>

template <typename T>
class BSTree {
    private:
        struct Node {
            T elem;
            Node* left;
            Node* right;
        };
        Node* root = nullptr;
        int nelem = 0;

        Node* insert(Node* node, T e) {
            if (node == nullptr) { nelem++; return new Node{e, nullptr, nullptr}; }
            if (e < node->elem) node->left = insert(node->left, e);
            else if (e > node->elem) node->right = insert(node->right, e);
            else throw std::runtime_error("Elemento duplicado");
            return node;
        }

        Node* remove(Node* node, T e) {
            if (node == nullptr) throw std::runtime_error("Elemento no encontrado");
            if (e < node->elem) node->left = remove(node->left, e);
            else if (e > node->elem) node->right = remove(node->right, e);
            else if (node->left != nullptr && node->right != nullptr) {
              
                Node* m = node->left;
                while (m->right != nullptr) m = m->right;
                node->elem = m->elem;
                node->left = remove(node->left, node->elem);
            } else {
                Node* child = node->left != nullptr ? node->left : node->right;
                delete node;
                nelem--;
                return child;
            }
            return node;
        }

        static void print(std::ostream &out, Node* node) {
            if (node == nullptr) return;
            print(out, node->left);
            out << node->elem << " ";
            print(out, node->right);
        }

        static void destroy(Node* node) {
            if (node == nullptr) return;
            destroy(node->left);
            destroy(node->right);
            delete node;
        }

    public:
        BSTree() = default;
        BSTree(const BSTree&) = delete;
        BSTree& operator=(const BSTree&) = delete;
        ~BSTree() { destroy(root); }

        void insert(T e) { root = insert(root, e); }
        void remove(T e) { root = remove(root, e); }

        T search(T e) const {
            Node* node = root;
            while (node != nullptr) {
                if (e < node->elem) node = node->left;
                else if (e > node->elem) node = node->right;
                else return node->elem;
            }
            throw std::runtime_error("Elemento no encontrado");
        }

        int size() const { return nelem; }

        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &t) {
            print(out, t.root);
            return out;
        }
};

#endif

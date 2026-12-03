#ifndef LISTLINKED_H
#define LISTLINKED_H
#include <ostream>
#include <stdexcept>

template <typename T>
class ListLinked {
    private:
        struct Node { T data; Node* next; };
        Node* first = nullptr;
        int n = 0;

        Node** link(int pos) {
            Node** p = &first;
            for (int i = 0; i < pos; i++) p = &(*p)->next;
            return p;
        }

    public:
        ListLinked() = default;
        ListLinked(const ListLinked&) = delete;
        ListLinked& operator=(const ListLinked&) = delete;
        ~ListLinked() { while (n > 0) remove(0); }

        void insert(int pos, T e) {
            if (pos < 0 || pos > n) throw std::out_of_range("Posicion no valida");
            Node** p = link(pos);
            *p = new Node{e, *p};
            n++;
        }
        void prepend(T e) { insert(0, e); }
        T remove(int pos) {
            if (pos < 0 || pos >= n) throw std::out_of_range("Posicion no valida");
            Node** p = link(pos);
            Node* old = *p;
            T e = old->data;
            *p = old->next;
            delete old;
            n--;
            return e;
        }
        T get(int pos) {
            if (pos < 0 || pos >= n) throw std::out_of_range("Posicion no valida");
            return (*link(pos))->data;
        }
        int search(T e) {
            int i = 0;
            for (Node* p = first; p != nullptr; p = p->next, i++)
                if (p->data == e) return i;
            return -1;
        }
        int size() { return n; }

        friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &l) {
            for (Node* p = l.first; p != nullptr; p = p->next) out << p->data << " ";
            return out;
        }
};

#endif

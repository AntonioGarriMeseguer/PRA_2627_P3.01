#ifndef BSTREEDICT_H
#define BSTREEDICT_H
#include <ostream>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "BSTree.h"

template <typename V>
class BSTreeDict: public Dict<V> {
    private:
        BSTree<TableEntry<V>> tree;

    public:
        void insert(std::string key, V value) override {
            tree.insert(TableEntry<V>(key, value));
        }
        V search(std::string key) override {
            return tree.search(TableEntry<V>(key)).value;
        }
        V remove(std::string key) override {
            V value = search(key);
            tree.remove(TableEntry<V>(key));
            return value;
        }
        int entries() override { return tree.size(); }
        V operator[](std::string key) { return search(key); }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &d) {
            out << d.tree;
            return out;
        }
};

#endif

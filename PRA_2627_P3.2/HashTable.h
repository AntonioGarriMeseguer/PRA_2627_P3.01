#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h" 

template <typename V>
class HashTable: public Dict<V> {
    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(std::string key) {
            int sum = 0;
            for (char c : key) sum += static_cast<unsigned char>(c);
            return sum % max;
        }

    public:
        HashTable(int size) : n(0), max(size), table(nullptr) {
            if (size <= 0) throw std::runtime_error("Tamano no valido");
            table = new ListLinked<TableEntry<V>>[size];
        }
        ~HashTable() { delete[] table; }

       
        HashTable(const HashTable&) = delete;
        HashTable& operator=(const HashTable&) = delete;

        void insert(std::string key, V value) override {
            int b = h(key);
            if (table[b].search(TableEntry<V>(key)) != -1)
                throw std::runtime_error("La clave ya existe");
            table[b].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));
            if (pos == -1) throw std::runtime_error("Clave no encontrada");
            return table[b].get(pos).value;
        }

        V remove(std::string key) override {
            int b = h(key);
            int pos = table[b].search(TableEntry<V>(key));
            if (pos == -1) throw std::runtime_error("Clave no encontrada");
            V value = table[b].remove(pos).value;
            n--;
            return value;
        }

        int entries() override { return n; }
        int capacity() { return max; }
        V operator[](std::string key) { return search(key); }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            for (int i = 0; i < th.max; i++)
                out << "Cubeta " << i << ": " << th.table[i] << "\n";
            return out;
        }
};

#endif

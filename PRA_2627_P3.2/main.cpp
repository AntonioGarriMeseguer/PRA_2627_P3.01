#include <cassert>
#include <iostream>
#include <stdexcept>
#include "HashTable.h"
#include "BSTreeDict.h"

template <typename F>
bool lanza(F f) {
    try { f(); } catch (const std::runtime_error&) { return true; }
    return false;
}

template <typename D>
void probar(D &d) {
    const char* claves[] = {"Five", "Two", "One", "Seven", "Six", "Four", "Ten"};
    int i = 0;
    for (auto k : claves) d.insert(k, i++);
    assert(d.entries() == 7);
    assert(d.search("Five") == 0 && d["Ten"] == 6);
    assert(lanza([&] { d.insert("One", 9); }));
    assert(lanza([&] { d.search("Nada"); }));
    assert(lanza([&] { d.remove("Nada"); }));
    std::cout << d << "\n";
    // Borrado en distinto orden (hojas, uno y dos hijos)
    int quedan = 7;
    for (auto k : {"Five", "Two", "Seven", "One", "Ten", "Four", "Six"}) {
        d.remove(k);
        assert(d.entries() == --quedan);
        assert(lanza([&] { d.search(k); }));
    }
}

int main() {
    HashTable<int> th(5);
    assert(th.capacity() == 5);
    probar(th);
    BSTreeDict<int> bst;
    probar(bst);
    std::cout << "Todas las pruebas OK\n";
}

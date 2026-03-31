#include <iostream>
#include <cassert>
#include "map.hpp"

void test_basic_operations() {
    sjtu::map<int, int> m;

    // Test empty
    assert(m.empty());
    assert(m.size() == 0);

    // Test insert
    auto res1 = m.insert(sjtu::pair<const int, int>(1, 10));
    assert(res1.second == true);
    assert(m.size() == 1);

    auto res2 = m.insert(sjtu::pair<const int, int>(1, 20));
    assert(res2.second == false);
    assert(m.size() == 1);

    // Test operator[]
    m[2] = 20;
    m[3] = 30;
    assert(m.size() == 3);
    assert(m[1] == 10);
    assert(m[2] == 20);
    assert(m[3] == 30);

    std::cout << "Basic operations test passed!" << std::endl;
}

void test_iterators() {
    sjtu::map<int, int> m;
    m[5] = 50;
    m[2] = 20;
    m[8] = 80;
    m[1] = 10;
    m[9] = 90;

    // Test forward iteration
    int prev = 0;
    for (auto it = m.begin(); it != m.end(); ++it) {
        assert(it->first > prev);
        prev = it->first;
    }

    // Test backward iteration
    auto it = m.end();
    --it;
    assert(it->first == 9);
    --it;
    assert(it->first == 8);

    std::cout << "Iterator test passed!" << std::endl;
}

void test_erase() {
    sjtu::map<int, int> m;
    for (int i = 1; i <= 10; ++i) {
        m[i] = i * 10;
    }

    auto it = m.find(5);
    m.erase(it);
    assert(m.size() == 9);
    assert(m.find(5) == m.end());

    it = m.find(1);
    m.erase(it);
    assert(m.size() == 8);

    it = m.find(10);
    m.erase(it);
    assert(m.size() == 7);

    std::cout << "Erase test passed!" << std::endl;
}

void test_find_and_count() {
    sjtu::map<int, int> m;
    m[1] = 10;
    m[2] = 20;
    m[3] = 30;

    assert(m.find(1) != m.end());
    assert(m.find(2) != m.end());
    assert(m.find(4) == m.end());

    assert(m.count(1) == 1);
    assert(m.count(4) == 0);

    std::cout << "Find and count test passed!" << std::endl;
}

void test_copy() {
    sjtu::map<int, int> m1;
    m1[1] = 10;
    m1[2] = 20;
    m1[3] = 30;

    sjtu::map<int, int> m2(m1);
    assert(m2.size() == 3);
    assert(m2[1] == 10);
    assert(m2[2] == 20);

    sjtu::map<int, int> m3;
    m3 = m1;
    assert(m3.size() == 3);
    assert(m3[3] == 30);

    std::cout << "Copy test passed!" << std::endl;
}

int main() {
    std::cout << "Running comprehensive tests..." << std::endl;

    test_basic_operations();
    test_iterators();
    test_erase();
    test_find_and_count();
    test_copy();

    std::cout << "\nAll tests passed!" << std::endl;

    return 0;
}

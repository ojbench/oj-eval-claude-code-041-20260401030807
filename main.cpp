#include <iostream>
#include "map.hpp"

int main() {
    sjtu::map<int, int> m;

    // Basic test
    m[1] = 10;
    m[2] = 20;
    m[3] = 30;

    std::cout << "Map size: " << m.size() << std::endl;

    for (auto it = m.begin(); it != m.end(); ++it) {
        std::cout << it->first << " => " << it->second << std::endl;
    }

    return 0;
}

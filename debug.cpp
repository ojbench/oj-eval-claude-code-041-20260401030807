#include <iostream>
#include "map.hpp"

int main() {
    sjtu::map<int, int> m;
    m[5] = 50;
    m[2] = 20;
    m[8] = 80;
    m[1] = 10;
    m[9] = 90;

    std::cout << "Map contents (forward):" << std::endl;
    for (auto it = m.begin(); it != m.end(); ++it) {
        std::cout << it->first << " => " << it->second << std::endl;
    }

    std::cout << "\nTrying --end():" << std::endl;
    auto it = m.end();
    std::cout << "end() points to header" << std::endl;
    --it;
    std::cout << "After --end(), key = " << it->first << ", value = " << it->second << std::endl;

    return 0;
}

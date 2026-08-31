#include <iostream>
#include <vector>
#include <string>

int main() {
    std::vector<std::string> parts{"PING", "ECHO", "SET"};
    for (const auto& p : parts) {
        std::cout << p << '\n';
    }
    std::cout << "C++" << __cplusplus << '\n';
    return 0;
}
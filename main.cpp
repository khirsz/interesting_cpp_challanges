#include <iostream>
#include <cstdint>
#include <iomanip>

union TypePunning {
    uint32_t u;
    float f;
    uint8_t bytes[4];
};

int main() {

    TypePunning ub{};
    ub.u = 0x3F800000u; // IEEE-754 bit pattern for 1.0f

    std::cout << "raw uint32: 0x" << std::hex << ub.u << std::dec << '\n';
    std::cout << "as float: " << ub.f << '\n';

    std::cout << "bytes:";
    for (auto b : ub.bytes)
        std::cout << ' ' << std::hex << std::setw(2) << std::setfill('0') << int(b);
    std::cout << std::dec << '\n';

    ub.f = 2.5f;
    std::cout << "set float = " << ub.f << " -> raw int = 0x" << std::hex << ub.u << std::dec << '\n';

    //auto i = reinterpret_cast<int32_t>(ub.f); // does not compile, break strict aliasing rules
}
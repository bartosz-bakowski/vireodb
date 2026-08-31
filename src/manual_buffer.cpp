#include <iostream>
#include <string>
#include "base/buffer.h"

using vireo::Buffer;

// Zamienia bajty sterujące na widoczne sekwencje, żeby dało się je wypisać.
std::string escape(std::string_view s) {
    std::string r;
    for (char c : s) {
        if (c == '\r')      r += "\\r";
        else if (c == '\n') r += "\\n";
        else                r += c;
    }
    return r;
}

void dump(const Buffer& b, const char* label) {
    size_t cap  = b.debug_capacity();
    size_t rd   = b.readable();
    size_t wr   = b.writable();
    size_t used = cap - rd - wr;          // strefa zużyta, czyli read_pos_

    std::cout << "\n--- " << label << " ---\n";
    std::cout << "  zuzyte=" << used
              << "  readable=" << rd
              << "  writable=" << wr
              << "  capacity=" << cap << "\n";
    std::cout << " to jes test\"" << escape(b.view());              
    std::cout << "  tresc: \"" << escape(b.view()) << "\"\n";    
}

// Udaje read() z gniazda: kopiuje do dst tyle bajtów, ile się zmieści.
size_t fake_read(std::string_view source, char* dst, size_t max) {
    size_t n = source.size() < max ? source.size() : max;
    std::memcpy(dst, source.data(), n);
    return n;
}

int main() {
      std::cout << "=== 1. stan poczatkowy ===\n";
    Buffer buf;
    dump(buf, "pusty bufor");

    // -----------------------------------------------------------------------
    std::cout << "\n=== 2. append i odczyt przez peek ===\n";
    buf.append("*1\r\n$4\r\nPING\r\n");
    dump(buf, "po append 14 bajtow");

    const char* p = buf.peek();
    std::cout << "  pierwszy bajt: '" << p[0] << "'\n";
    std::cout << "  bajty 8..11:   '" << std::string(p + 8, 4) << "'\n";

    // -----------------------------------------------------------------------
    std::cout << "\n=== 3. consume czesciowe ===\n";
    buf.consume(4);                        // zjadamy naglowek "*1\r\n"
    dump(buf, "po consume(4)");
    std::cout << "  UWAGA: strefa zuzyta urosla, pamiec sie nie ruszyla\n";
 
    std::cout << "\n=== koniec ===\n";
    return 0;
}
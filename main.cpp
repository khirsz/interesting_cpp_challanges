#include <vector>
#include <string>
#include <iostream>

static constexpr size_t BUFFER_SIZE = 32;

class CircularBuffer {
    public:
    CircularBuffer(size_t size) : m_size(size), m_buffer(m_size, ' ') {
    }

    bool isEmpty() {
        return (m_head == m_tail && !m_full);
    }

    bool isFull() {
        return m_full;
    }

    void print() {
        std::cout << "h:" << m_head << " t:" << m_tail << " e:" << isEmpty() 
            << " f:" << isFull() << " b->|";

        for (char& c : m_buffer) {
            std::cout << c << "|";
        }

        std::cout << std::endl;
    }

    void put(char c) {
        m_buffer[m_head] = c;

        m_head = (m_head + 1) % m_size;

        if (isFull()) {
            m_tail = (m_tail + 1) % m_size;
        }

        if (m_head == m_tail) {
            m_full = true;
        }

        std::cout << "p:" << c << " ";
        print();
    }

    char get() {
        char c = ' ';
        if (!isEmpty()) {
            m_full = false;

            c = m_buffer[m_tail];
            m_buffer[m_tail] = ' ';

            m_tail = (m_tail + 1) % m_size;
        }

        std::cout << "g:" << c << " ";
        print();

        return c;
    }

    private:
    size_t m_size;
    std::vector<char> m_buffer;

    size_t m_head = 0;
    size_t m_tail = 0;
    bool m_full = false;
};

int main() { 
    CircularBuffer cb(3);

    cb.put('a');
    std::string ret = "" + cb.get();

    cb.put('b');
    cb.put('c');
    cb.put('d');
    cb.put('e');
    ret += cb.get();
    ret += cb.get();
    ret += cb.get();
    ret += cb.get();
    cb.put('f');


    std::cout << "ret: " << ret.c_str();
    return 0;
}
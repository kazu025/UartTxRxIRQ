#pragma once
#include <cstddef>

template<typename T, size_t N>
class RingBuffer {
public:
    RingBuffer() : head(0), tail(0), count(0) {}

    bool push(const T& v) {
        if (count == N) return false; // Full
        buffer[head] = v;
        head = (head + 1) % N;
        count++;
        return true;
    }

    bool pop(T& out) {
        if (count == 0) return false; // Empty
        out = buffer[tail];
        tail = (tail + 1) % N;
        count--;
        return true;
    }

    size_t size() const { return count; }
    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == N; }

private:
    T buffer[N];
    volatile size_t head;
    volatile size_t tail;
    volatile size_t count;
};

#include <iostream>
#include <pthread.h>

class MutexLock {
private:
    pthread_mutex_t& mtx;

public:
    MutexLock(pthread_mutex_t& m) : mtx(m) {
        pthread_mutex_lock(&mtx);
    }

    ~MutexLock() {
        pthread_mutex_unlock(&mtx);
    }

    MutexLock(const MutexLock&) = delete;
    MutexLock& operator=(const MutexLock&) = delete;
};

class SafeCounter {
private:
    int value;
    pthread_mutex_t mtx;

public:
    SafeCounter() : value(0) {
        pthread_mutex_init(&mtx, nullptr);
    }

    ~SafeCounter() {
        pthread_mutex_destroy(&mtx);
    }

    void increment() {
        MutexLock lock(mtx);
        ++value;
    }

    int getValue() {
        MutexLock lock(mtx);
        return value;
    }
};

void* threadFunc(void* arg) {
    SafeCounter* counter = static_cast<SafeCounter*>(arg);
    for (int i = 0; i < 50000; ++i) {
        counter->increment();
    }
    return nullptr;
}

int main() {
    SafeCounter counter;

    const int NUM_THREADS = 4;
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_create(&threads[i], nullptr, threadFunc, &counter);
    }

    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], nullptr);
    }

    std::cout << "Slutligt värde: " << counter.getValue() << "\n";

    return 0;
}
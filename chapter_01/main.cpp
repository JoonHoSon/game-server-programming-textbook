#include <chrono>
#include <iostream>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

const int MaxCount = 1'500'000;

#ifdef _WIN32
const int ThreadCount = 16;
#else
const int ThreadCount = 4;
#endif

bool isPrimeNumber(int number) {
    if (number == 1) {
        return false;
    }

    if (number == 2 || number == 3) {
        return true;
    }

    for (int i = 2; i < number - 1; i++) {
        if ((number % i) == 0) {
            return false;
        }
    }

    return true;
}

void printNumbers(const std::vector<int>& primes) {
    for (int v : primes) {
        std::cout << v << std::endl;
    }
}

int main() {
    int num = 1;
    std::recursive_mutex num_mutex;
    std::vector<int> primes;
    std::recursive_mutex primes_mutex;
    auto t0 = std::chrono::system_clock::now();

    std::vector<std::shared_ptr<std::thread>> threads;

    for (int i = 0; i < ThreadCount; i++) {
        std::shared_ptr<std::thread> thread(new std::thread([&]() {
            while (true) {
                int n;
                {
                    std::lock_guard<std::recursive_mutex> num_lock(num_mutex);
                    n = num;
                    num++;
                }

                if (n >= MaxCount) {
                    break;
                }

                if (isPrimeNumber(n)) {
                    std::lock_guard<std::recursive_mutex> primes_lock(primes_mutex);
                    primes.push_back(n);
                }
            }
        }));

        threads.push_back(thread);
    }

    for (auto thread : threads) {
        thread->join();
    }

    auto t1 = std::chrono::system_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

    std::cout << "Took : " << duration << " milliseconds." << std::endl;

    return 0;
}

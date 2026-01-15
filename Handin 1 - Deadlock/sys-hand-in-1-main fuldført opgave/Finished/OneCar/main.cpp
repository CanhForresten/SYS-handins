#include "onecar.h"

#include <iostream>
using namespace std;

int main() {
    // Create a vector to hold all threads
    vector<thread> threads;

    // Launch the entry gate, exit gate, and car as separate threads
    threads.emplace_back(entryGate);
    threads.emplace_back(exitGate);
    threads.emplace_back(car);

    // Wait for all threads to finish
    for(auto& t: threads) {
        if(t.joinable()) {
            t.join();
        }
    }

    return 0;
}
    #include <iostream>
    #include "mulCars.h"
    using namespace std;

    int main() {
        srand(time(0));
        vector<thread> threads;

        threads.emplace_back(entryGate);
        threads.emplace_back(exitGate);

        for(int i = 0; i < 10; i++) {
            threads.emplace_back(car, i, (rand() % 5 + 1));
        }

        for(auto& t: threads) {
            if(t.joinable()) {
                t.join();
            }
        }
        return 0;
    }
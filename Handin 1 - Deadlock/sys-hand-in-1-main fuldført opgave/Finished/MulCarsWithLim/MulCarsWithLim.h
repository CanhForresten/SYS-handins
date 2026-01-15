#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>
using namespace std;

std::thread EntryGateThread;
std::mutex cv_m;
condition_variable Cv;

std::queue<int> cars;       // entering cars queue
std::queue<int> carsExit;   // exting cars queue

bool entryGateBusy = false;
bool exitGateBusy = false;
bool entryGateOpen = false;
bool exitGateOpen = false;

int carCounter = 0;
int noLots = 2;

auto car(int id, int time) {
    unique_lock<mutex> lock(cv_m);   // wait for gate

    cerr << "Car " << id << " approaching..." << " request entry" << std::endl
         << std::endl;

    cars.push(id);   // push car thread to the Entering cars queue

    Cv.notify_all();

    Cv.wait(lock, [id] {
        return entryGateOpen && cars.front() == id && carCounter < noLots;
    });

    cerr << "Car " << id << " is entering the gate \n \n";
    entryGateBusy = true;

    Cv.notify_all();
    lock.unlock();
    this_thread::sleep_for(chrono::seconds(1));
    lock.lock();

    cerr << "Car " << id << " has entered and is parked......."
         << " Parks for " << time << " seconds" << std::endl
         << std::endl;
    entryGateBusy = false;
    cars.pop();
    carCounter++;
    cerr << carCounter << "\n\n";

    Cv.notify_all();
    lock.unlock();
    this_thread::sleep_for(chrono::seconds(time));
    lock.lock();

    cerr << "Car " << id << " signals to leave" << std::endl << std::endl;
    carsExit.push(id);
    Cv.notify_all();

    Cv.wait(lock, [id] { return exitGateOpen && carsExit.front() == id; });
    cerr << "Car " << id << " is leaving" << std::endl << std::endl;
    exitGateBusy = true;
    Cv.notify_all();

    lock.unlock();
    this_thread::sleep_for(chrono::seconds(1));
    lock.lock();

    cerr << "Car " << id << " has left" << std::endl << std::endl;
    carsExit.pop();

    carCounter--;

    exitGateBusy = false;

    Cv.notify_all();

    lock.unlock();
    this_thread::sleep_for(chrono::seconds(1));
    lock.lock();
}

void entryGate() {
    unique_lock<mutex> lock(cv_m);
    while(true) {
        Cv.wait(lock, [] {
            return cars.size() > 0 && !entryGateBusy && carCounter < noLots;
        });
        cerr << "Entry Gate opens...... Wating for car " << cars.front()
             << " to enter" << std::endl
             << std::endl;
        entryGateOpen = true;
        Cv.notify_all();

        lock.unlock();
        this_thread::sleep_for(chrono::seconds(1));
        lock.lock();

        Cv.wait(lock, [] { return entryGateOpen && !entryGateBusy; });
        cerr << "Entry Gate closes" << std::endl << std::endl;
        entryGateOpen = false;
        Cv.notify_all();

        lock.unlock();
        this_thread::sleep_for(chrono::seconds(1));
        lock.lock();
    }
}

void exitGate() {
    unique_lock<mutex> lock(cv_m);
    while(true) {
        Cv.wait(lock, [] {
            return !exitGateOpen && !exitGateBusy && !carsExit.empty();
        });
        cerr << "Exit Gate opens....... Wating for car " << carsExit.front()
             << " to leave" << std::endl 
             << std::endl;
        exitGateOpen = true;

        Cv.notify_all();
        lock.unlock();
        this_thread::sleep_for(chrono::seconds(1));
        lock.lock();

        Cv.wait(lock, [] { return exitGateOpen && !exitGateBusy; });
        cerr << "Exit Gate closes" << std::endl << std::endl;
        exitGateOpen = false;
        Cv.notify_all();
        
        lock.unlock();
        this_thread::sleep_for(chrono::seconds(1));
        lock.lock();
    }
}
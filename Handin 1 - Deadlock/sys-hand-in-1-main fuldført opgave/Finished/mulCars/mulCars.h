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

std::queue<int> cars;
std::queue<int> carsExit;
bool entryGateBusy = false;
bool exitGateBusy = false;
bool entryGateOpen = false;
bool exitGateOpen = false;

auto car(int id, int time) {
    unique_lock<mutex> lock(cv_m);   // wait for gate

    cerr << "Car " << id << " approaching..." << " request enrty" << std::endl
         << std::endl;
    cars.push(id);

    Cv.notify_all();

    Cv.wait(lock, [id] { return entryGateOpen && cars.front() == id; });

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
    exitGateBusy = false;

    Cv.notify_all();

    lock.unlock();
    this_thread::sleep_for(chrono::seconds(1));
    lock.lock();
}

void entryGate() {
    unique_lock<mutex> lock(cv_m);
    while(true) {
        Cv.wait(lock, [] { return cars.size() > 0 && !entryGateBusy; });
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
            return carsExit.size() > 0 && !exitGateBusy && !exitGateOpen;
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
        this_thread::sleep_for(chrono::seconds(1));
    }
}
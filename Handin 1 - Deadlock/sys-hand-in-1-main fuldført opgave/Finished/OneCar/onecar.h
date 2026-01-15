#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
using namespace std;

std::thread EntryGateThread;
std::mutex cv_m;
condition_variable Cv;

bool carEnter = false;
bool carExit = false;
bool entryGateOpen = false;
bool exitGateOpen = false;

void car() {
    while(1) {
        cerr << "Car approaching..." << std::endl << std::endl;

        this_thread::sleep_for(chrono::seconds(1));
        {
            lock_guard<mutex> lk(cv_m);
            cerr << "request entry\n \n";
            carEnter = true;
        }
        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();
        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return entryGateOpen; });
            cerr << "Car has entered the gate \n \n";
            carEnter = false;
        }
        this_thread::sleep_for(chrono::seconds(1));
        
        Cv.notify_all();

        {
            lock_guard<mutex> lk(cv_m);
            cerr << "Car is parked....... Parks for 3 seconds \n \n";
        }
        
        this_thread::sleep_for(chrono::seconds(3));
        {
            lock_guard<mutex> lk(cv_m);
            cerr << "Car signals to leave \n \n";
            carExit = true;
        }
        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();

        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return exitGateOpen; });
            cerr << "Car is leaving \n \n";
            carExit = false;
        }
        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();
    }
}

void entryGate() {
    while(1) {
        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return carEnter; });
            cerr << "Entry Gate opens...... Waiting for car to enter \n \n";
            entryGateOpen = true;
        }
        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();

        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return !carEnter; });
            cerr << "Entry Gate closes \n \n";
            entryGateOpen = false;
        }
        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();
    }
}

void exitGate() {
    while(1) {
        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return carExit; });
            cerr << "Exit Gate opens....... Waiting for car to leave\n \n";
            exitGateOpen = true;
            this_thread::sleep_for(chrono::seconds(1));
        }

        Cv.notify_all();

        {
            unique_lock<mutex> lock(cv_m);
            Cv.wait(lock, [] { return !carExit; });
            cerr << "Exit Gate closes \n \n";
            exitGateOpen = false;
        }

        this_thread::sleep_for(chrono::seconds(1));
        Cv.notify_all();
    }
}
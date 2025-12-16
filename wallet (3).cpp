#include "wallet.hpp"
#include <iostream>
#include <chrono>

Wallet::Wallet() : rupees(0), virtual_rupees(0) {}

// destructor: wait for all threads to finish
Wallet::~Wallet() {
    for (std::thread &t : workers) {
        if (t.joinable()) {
            t.join();
        }
    }
}

// returns the virtual balance (thread-safe)
unsigned int Wallet::balance() {
    std::lock_guard<std::mutex> lock(virtual_mtx);
    return virtual_rupees;
}


void Wallet::credit(unsigned int val) {
    for (unsigned int i = 0; i < val; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // wait 100ms
        
        std::lock_guard<std::mutex> lock(mtx);
        rupees++;
        std::cout << "Anim: +1 rubis (Physique: " << rupees << ")" << std::endl;
    }
}

void Wallet::debit(unsigned int val) {
    for (unsigned int i = 0; i < val; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        std::lock_guard<std::mutex> lock(mtx);
        if (rupees > 0) rupees--;
        std::cout << "Anim: -1 rubis (Physique: " << rupees << ")" << std::endl;
    }
}

// virtual part

bool Wallet::virtual_credit(unsigned int val) {
    {
        std::lock_guard<std::mutex> lock(virtual_mtx);
        virtual_rupees += val; // update instant balance
    }

    // start animation thread
    workers.push_back(std::thread(&Wallet::credit, this, val));
    return true;
}

bool Wallet::virtual_debit(unsigned int val) {
    {
        std::lock_guard<std::mutex> lock(virtual_mtx);
        if (virtual_rupees < val) {
            return false; // not enough money
        }
        virtual_rupees -= val; // deduct immediately
    }

    // start animation thread
    workers.push_back(std::thread(&Wallet::debit, this, val));
    return true;
}
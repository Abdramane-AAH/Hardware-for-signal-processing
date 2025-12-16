#ifndef WALLET_HPP
#define WALLET_HPP

#include <mutex>
#include <thread>
#include <vector>

class Wallet {
private:
    unsigned int rupees;          // slow counter (visual only)
    unsigned int virtual_rupees;  // actual money available (instant)
    
    std::mutex mtx;               // lock for rupees
    std::mutex virtual_mtx;       // lock for virtual_rupees
    
    // store threads here to join them later
    std::vector<std::thread> workers;

public:
    Wallet();
    ~Wallet(); // destructor (waits for threads to finish)

    unsigned int balance(); // returns the virtual balance

    // background tasks (slow animation)
    void credit(unsigned int val);
    void debit(unsigned int val);

    // instant operations called by main
    bool virtual_credit(unsigned int val);
    bool virtual_debit(unsigned int val);
};

#endif
#include <iostream>
#include "wallet.hpp"

int main() {
    Wallet myWallet;

    std::cout << "--- Final Test: Instant Wallet ---" << std::endl;
    
    // 1. Player gets 10 rupees
    std::cout << "[ACTION] Gaining 10 rupees!" << std::endl;
    myWallet.virtual_credit(10);

    // 2. Check balance right away
    std::cout << "[INFO] Virtual balance: " << myWallet.balance() << std::endl;

    // 3. Try to buy sword (8 rupees) IMMEDIATELY
    std::cout << "[ACTION] Buying sword (8 rupees)..." << std::endl;
    
    if (myWallet.virtual_debit(8)) {
        std::cout << ">> SUCCESS: Purchase valid! Item is yours." << std::endl;
    } else {
        std::cout << ">> FAIL: Not enough money." << std::endl;
    }

    std::cout << "[INFO] Remaining virtual balance: " << myWallet.balance() << std::endl;

    std::cout << "\n--- Physical animations continue in background ---" << std::endl;
    // The program won't exit until coins finish dropping
    // Handled by the destructor in wallet.cpp
    
    return 0;
}
#include "BlackJack.h"

#include <random>
#include <iostream>

int main(void) {
    std::cout << "high!" << std::endl;
    // Seed randomness
    std::random_device dev;
    std::mt19937 rng(dev());
    
    BlackJack bj(rng);
    std::cout << "Make a move: ";
    int opt = 0;
    while (opt != 1) {
        std::cin >> opt;
        if (opt == 2) {
            std::cout << "Topdeck: " << bj.topDeck() << std::endl;
        } else if (opt == 3) {
            std::cout << "Shuffling..." << std::endl;
            bj.shuffleDeck();
        }
        std::cout << "Size: " << bj.getDeck().size() << std::endl;
    }

    std::cout << "finished" << std::endl;
}
#pragma once

#include <vector>
#include <random>
#include <algorithm>

// Simple Black Jack game. 
// Player only has two options, hit or stand (no doubling or splitting)
// Dealer draws til 17 or higher cards

class BlackJack {
 private:
    static inline const std::vector<int> standardDeck = 
    {1, 1, 1, 1, // Aces
    2, 2, 2, 2,
    3, 3, 3, 3,
    4, 4, 4, 4,
    5, 5, 5, 5,
    6, 6, 6, 6,
    7, 7, 7, 7,
    8, 8, 8, 8,
    9, 9, 9, 9,
    10,10,10,10,
    10,10,10,10, // Jack
    10,10,10,10, // Queen
    10,10,10,10  // Kings
    };

    std::vector<int> deck;
    std::vector<int> seen;
    std::vector<int> player;
    std::vector<int> dealer;

    int dealerSum;
    int playerSum;
    bool playerAces;
    bool dealerAces;
    std::mt19937 seed;
    
    void addCard(int card);
 public:
    BlackJack(std::mt19937 seed);
    ~BlackJack();

    void initGame();
    void playerHit();
    void playerStand();
    void dealerPlay();
    int getResult();

    void shuffleDeck();
    int topDeck();

    std::vector<int> getDeck();
    std::vector<int> getSeen();
    std::vector<int> getPlayer();
    std::vector<int> getDealer();
};
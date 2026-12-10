#include "BlackJack.h"
    
BlackJack::BlackJack(std::mt19937 seed) {
    this->seed = seed;
    initGame();
}

BlackJack::~BlackJack() {}

void BlackJack::shuffleDeck() {
    this->deck = standardDeck;
    this->seen.clear();
    this->player.clear();
    this->dealer.clear();

    std::shuffle(std::begin(deck), std::end(deck), this->seed);
}

int BlackJack::topDeck(bool reveal=true) {
    if (deck.size() == 0) return 0;
    int card = deck.back();
    if (reveal) seen.push_back(card); 
    deck.pop_back();
    return card;
}

void BlackJack::initGame() {
    shuffleDeck();
    this->playerSum = 0;
    this->playerAces = 0;
    this->dealerSum = 0;
    this->dealerAces = 0;

    // Dealer draws one blind dealer[0] and one everyone can see dealer[1]
    dealer.push_back(topDeck(false)); // blind
    dealer.push_back(topDeck()); // seen

    // player draws two card
    player.push_back(topDeck());
    player.push_back(topDeck());

    addCard(dealer[1], dealerSum, dealerAces);
    addCard(player[0], playerSum, playerAces);
    addCard(player[1], playerSum, playerAces);
}

void BlackJack::playerHit() {
    int draw = topDeck();
    addCard(draw, playerSum, playerAces);
    this->player.push_back(draw);
    if (playerSum > 21) playerSum = INT_MAX;
}

void BlackJack::playerStand() {
    dealerPlay();
}
void BlackJack::dealerPlay() {
    // Reveal hidden dealer card
    addCard(dealer[0], dealerSum, dealerAces);
    seen.push_back(dealer[0]);
    
    // Dealer must keep playing until 17 or higher
    while ((dealerSum < playerSum || dealerSum < 17) && dealerSum < 21) {
        int draw = topDeck();
        addCard(draw, dealerSum, dealerAces);
        dealer.push_back(draw);
    }
    if (dealerSum > 21) dealerSum = INT_MAX;
}

int BlackJack::getResult() {
    if (playerSum == INT_MAX) return -1;
    if (dealerSum == INT_MAX) return 1;
    if (playerSum > dealerSum) return 1;
    if (playerSum < dealerSum) return -1;
    return 0;
}

void BlackJack::addCard(int card, int& sum, int& numAces) {
    bool isAce = (card == 1);
    if (isAce) {
        // Add 11 Ace as hard hand
        sum += 11;
        numAces += 1;
    } else {
        sum += card;
    }
    // If the hand goes over 21 and we have an ace, drop it
    while (sum > 21 && numAces > 0) {
        sum -= 10;
        numAces -= 1;
    }
}   


std::vector<int> BlackJack::getDeck() { return this->deck; }
std::vector<int> BlackJack::getSeen() { return this->seen; }
std::vector<int> BlackJack::getPlayer() { return this->player; }
std::vector<int> BlackJack::getDealer() { return this->dealer; }
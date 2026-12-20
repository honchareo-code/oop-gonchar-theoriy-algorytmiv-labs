/*
Student Z-25-VT: Gonchar Eduard
Task: Simulate Chess and Monopoly games using the Template Method pattern.
The base class defines the common game loop, while each game implements its
own initialization, moves, ending condition, and winner output.
Source: Lab 4 handout, Appendix A, Figure A.2; modified with ChatGPT:
https://chatgpt.com/
C++ standard: C++20
*/

#include <cassert>
#include <cstdlib>
#include <ctime>
#include <iostream>

class Game {
public:
    virtual ~Game() = default;

    // Template method: the common sequence is fixed for every game.
    void playOneGame() {
        resetGame();
        assert(playersCount > 0);

        int currentPlayer = 0;
        while (!endOfGame()) {
            makePlay(currentPlayer);
            currentPlayer = (currentPlayer + 1) % playersCount;
            if (currentPlayer == 0) {
                ++movesCount;
            }
        }

        printWinner();
    }

protected:
    virtual void initializeGame() = 0;
    virtual void makePlay(int player) = 0;
    virtual bool endOfGame() const = 0;
    virtual void printWinner() const = 0;

    int playersCount = 0;
    int movesCount = 0;
    int playerWon = -1;

private:
    void resetGame() {
        movesCount = 0;
        playerWon = -1;
        initializeGame();
    }
};

class Monopoly : public Game {
protected:
    void initializeGame() override {
        playersCount = std::rand() % 7 + 2;
    }

    void makePlay(int player) override {
        if (movesCount < 20) {
            return;
        }

        const int chances = movesCount > 199 ? 199 : movesCount;
        const int randomValue = static_cast<int>(
            static_cast<double>(std::rand()) /
            (static_cast<double>(RAND_MAX) + 1.0) * 4000.0);
        if (randomValue < chances) {
            playerWon = player;
        }
    }

    bool endOfGame() const override {
        return playerWon != -1;
    }

    void printWinner() const override {
        assert(playerWon >= 0);
        assert(playerWon < playersCount);
        std::cout << "Monopoly: player " << playerWon
                  << " won in " << movesCount << " rounds." << std::endl;
    }
};

class Chess : public Game {
protected:
    void initializeGame() override {
        playersCount = 2;
    }

    void makePlay(int player) override {
        assert(player < playersCount);
        if (movesCount < 2) {
            return;
        }

        const int chances = movesCount > 99 ? 99 : movesCount;
        const int randomValue = static_cast<int>(
            static_cast<double>(std::rand()) /
            (static_cast<double>(RAND_MAX) + 1.0) * 700.0);
        if (randomValue < chances) {
            playerWon = player;
        }
    }

    bool endOfGame() const override {
        return playerWon != -1;
    }

    void printWinner() const override {
        assert(playerWon >= 0);
        assert(playerWon < playersCount);
        std::cout << "Chess: player " << playerWon
                  << " won in " << movesCount << " rounds." << std::endl;
    }
};

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Chess chess;
    for (int i = 0; i < 100; ++i) {
        chess.playOneGame();
    }

    Monopoly monopoly;
    for (int i = 0; i < 100; ++i) {
        monopoly.playOneGame();
    }

    return 0;
}

/*
Example output (the simulation is random; only two sample lines are shown):
Chess: player 1 won in 4 rounds.
Monopoly: player 3 won in 28 rounds.
*/

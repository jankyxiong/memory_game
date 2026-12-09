// main.cpp
// Memoarrr! console game: sets up the players and runs the main game loop
// (seven rounds, then the final ranking), following the project pseudo-code.
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdlib>   
#include <ctime>     
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>


#include "Display.h"
#include "ExpertRules.h"
#include "Game.h"
#include "Rules.h"
#include "RubisDeck.h"

namespace {

const int MIN_PLAYERS = 2;
const int MAX_PLAYERS = 4;

// Seats in the order players are added: 2 players face each other.
const std::array<Side, MAX_PLAYERS> SEATS{Side::top, Side::bottom, Side::left, Side::right};

// The three cards directly in front of each side of the board.
std::vector<Position> cardsInFrontOf(Side side) {
    static const std::array<std::vector<Position>, MAX_PLAYERS> FRONT{{
        {{A, Two}, {A, Three}, {A, Four}},  // top
        {{E, Two}, {E, Three}, {E, Four}},  // bottom
        {{B, One}, {C, One}, {D, One}},     // left
        {{B, Five}, {C, Five}, {D, Five}},  // right
    }};
    return FRONT[static_cast<int>(side)];
}

// Reads a whole line from the keyboard. Throws if the input has ended.
std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line))
        throw std::runtime_error("Input ended");
    return line;
}

// Asks for a whole number between min and max until one is entered.
int askNumber(const std::string& question, int min, int max) {
    while (true) {
        std::cout << question << " (" << min << "-" << max << "): ";
        try {
            int value = std::stoi(readLine());
            if (value >= min && value <= max)
                return value;
        } catch (const std::exception&) {
            // not a number: ask again
        }
        std::cout << "Please enter a number from " << min << " to " << max << ".\n";
    }
}

// Converts text like "B4" or "b4" to a position. Returns false if the text
// is not a letter A-E followed by a number 1-5.
bool parsePosition(const std::string& text, Position& pos) {
    if (text.size() != 2)
        return false;
    int row = std::toupper(static_cast<unsigned char>(text[0])) - 'A';
    int col = text[1] - '1';
    if (row < A || row > E || col < One || col > Five)
        return false;
    pos = {static_cast<Letter>(row), static_cast<Number>(col)};
    return true;
}

// Asks the player for a position. Returns false if they just press Enter
// (used to skip optional actions); asks again if the text is not a position.
bool askPosition(const std::string& prompt, Position& pos) {
    while (true) {
        std::cout << prompt;
        const std::string text = readLine();
        if (text.empty())
            return false;
        if (parsePosition(text, pos))
            return true;
        std::cout << "Enter a row letter A-E followed by a column number 1-5.\n";
    }
}

// Returns true if at least one face-down card may be chosen this turn.
bool hasSelectableCard(const Game& game, const Rules& rules) {
    for (int row = A; row <= E; ++row)
        for (int col = One; col <= Five; ++col) {
            const Position pos{static_cast<Letter>(row), static_cast<Number>(col)};
            try {
                if (!game.isFaceUp(pos.first, pos.second) && !rules.isBlocked(pos))
                    return true;
            } catch (const OutOfRange&) {
                // the empty centre: not a card
            }
        }
    return false;
}

// Asks the player for a face-down card that is not blocked, turns it face up
// and returns its position.
Position chooseCard(Game& game, const Rules& rules, const Player& player) {
    const std::string prompt = player.getName() + ", choose a card to turn over (e.g. B4): ";
    Position pos;
    while (true) {
        if (!askPosition(prompt, pos))
            continue;
        if (rules.isBlocked(pos)) {
            std::cout << "That card is blocked by the walrus. Choose another one.\n";
            continue;
        }
        try {
            if (game.turnFaceUp(pos.first, pos.second))
                return pos;
            std::cout << "That card is already face up.\n";
        } catch (const OutOfRange&) {
            std::cout << "There is no card there.\n";
        }
    }
}

// Shows each player, one at a time, the three cards in front of them.
void revealCardsInFront(Game& game, const Display& display) {
    for (const Player& player : game.getPlayers()) {
        std::cout << "\n"
                  << player.getName() << ", press Enter to look at your 3 cards "
                  << "(other players look away)...";
        readLine();
        const std::vector<Position> front = cardsInFrontOf(player.getSide());
        for (const Position& pos : front)
            game.turnFaceUp(pos.first, pos.second);
        display.print(std::cout, game);
        std::cout << "Press Enter to hide them again...";
        readLine();
        for (const Position& pos : front)
            game.turnFaceDown(pos.first, pos.second);
        std::cout << std::string(40, '\n');  // scroll the cards off the screen
    }
}

// Plays one turn for the next active player. A player whose card does not
// match, or who has no card left to turn over, is out of the round. With the
// expert rules, a matching card then triggers its animal's action.
void playTurn(Game& game, Rules& rules, const Display& display) {
    const Player& current = rules.getNextPlayer(game);
    Player& player = game.getPlayer(current.getSide());

    if (!hasSelectableCard(game, rules)) {
        std::cout << player.getName() << " has no card left to turn over and is out.\n";
        player.setActive(false);
        return;
    }

    const Position pos = chooseCard(game, rules, player);
    game.setCurrentCard(game.getCard(pos.first, pos.second));
    display.print(std::cout, game);
    if (!rules.isValid(game)) {
        std::cout << "No match! " << player.getName() << " is out of this round.\n";
        player.setActive(false);
        return;
    }
    if (rules.applyEffect(game, pos, askPosition))
        display.print(std::cout, game);
}

// Plays a whole round and gives rubies to the last player still in it.
void playRound(Game& game, Rules& rules, const Display& display, RubisDeck& rubisDeck) {
    std::cout << "\n===== Round " << game.getRound() + 1 << " =====\n";
    game.allFacesDown();
    rules.newRound();
    for (Player& player : game.getPlayers())
        player.setActive(true);

    revealCardsInFront(game, display);
    display.print(std::cout, game);

    while (!rules.roundOver(game))
        playTurn(game, rules, display);

    for (Player& player : game.getPlayers()) {
        if (player.isActive()) {
            Rubis* prize = rubisDeck.getNext();
            if (prize != nullptr) {
                player.addRubis(*prize);
                std::cout << player.getName() << " wins the round and gets " << *prize << "!\n";
            }
        }
    }
    game.setRound(game.getRound() + 1);
}

// Prints every player from fewest to most rubies, then the winner(s).
void printResults(Game& game) {
    std::vector<Player> ranking = game.getPlayers();
    for (Player& player : ranking)
        player.setDisplayMode(true);
    std::sort(ranking.begin(), ranking.end(),
              [](const Player& a, const Player& b) { return a.getNRubies() < b.getNRubies(); });

    std::cout << "\n===== Final results =====\n";
    for (const Player& player : ranking)
        std::cout << player << '\n';

    const int best = ranking.back().getNRubies();
    std::cout << "\nWinner:";
    for (const Player& player : ranking)
        if (player.getNRubies() == best)
            std::cout << ' ' << player.getName();
    std::cout << " with " << best << (best == 1 ? " ruby" : " rubies") << "!\n";
}

// Display modes and rule sets the player can choose from. Version 1-4 is
// read as two independent on/off choices, so any combination works.
const std::array<std::function<std::unique_ptr<Display>()>, 2> DISPLAYS{{
    [] { return std::unique_ptr<Display>(new BoardDisplay); },
    [] { return std::unique_ptr<Display>(new ExpertDisplay); },
}};
const std::array<std::function<std::unique_ptr<Rules>()>, 2> RULE_SETS{{
    [] { return std::unique_ptr<Rules>(new Rules); },
    [] { return std::unique_ptr<Rules>(new ExpertRules); },
}};

}  // namespace

int main() {
    try {
        std::srand(static_cast<unsigned>(std::time(nullptr))); // randomize a new board
        std::cout << "Welcome to Memoarrr!\n\n"
                  << "Game versions:\n"
                  << "  1. Base game\n"
                  << "  2. Expert display\n"
                  << "  3. Expert rules\n"
                  << "  4. Expert display + expert rules\n";
        const int version = askNumber("Choose a game version", 1, 4) - 1;
        const std::unique_ptr<Display> display = DISPLAYS[version % 2]();
        const std::unique_ptr<Rules> rules = RULE_SETS[version / 2]();

        const int nPlayers = askNumber("Number of players", MIN_PLAYERS, MAX_PLAYERS);

        Game game;
        for (int i = 0; i < nPlayers; ++i) {
            std::cout << "Name of player " << i + 1 << ": ";
            std::string name = readLine();
            if (name.empty())
                name = "Player " + std::to_string(i + 1);
            game.addPlayer(Player(name, SEATS[i]));
        }

        RubisDeck& rubisDeck = RubisDeck::make_RubisDeck();
        rubisDeck.shuffle();

        std::cout << '\n';
        display->print(std::cout, game);
        while (!rules->gameOver(game))
            playRound(game, *rules, *display, rubisDeck);

        printResults(game);
    } catch (const NoMoreCards& e) {
        std::cerr << "Could not build the board: " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Game stopped: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

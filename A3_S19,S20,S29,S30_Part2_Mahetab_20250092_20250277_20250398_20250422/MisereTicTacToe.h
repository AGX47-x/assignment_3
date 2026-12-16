#ifndef MISERE_TIC_TAC_TOE_H
#define MISERE_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


// MisereBoard
// 3 in a row means losing
class MisereBoard : public bgf::Board<char> {
private:
    char blank_symbol = '.';
    bool has_three_in_a_row(char sym) const;

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


// Smart AI
class MisereSmartPlayer : public bgf::Player<char> {
private:
    char opponent_symbol; // Tracks the opponent's mark ('O' if AI is 'X', or vice versa)

    // Smart AI Helper: Checks if `sym` completed 3-in-a-row (a LOSS in Misere rules)
    bool has_three_in_a_row(const std::vector<std::vector<char>>& grid, char sym) const;

    // Smart AI Helper: Checks if the simulated board has no empty cells remaining
    bool is_board_full(const std::vector<std::vector<char>>& grid, char blank) const;

    // Smart AI Core: Minimax algorithm with Alpha-Beta pruning for Misere rules
    int minimax(std::vector<std::vector<char>>& grid, int depth, bool is_maximizing,
                int alpha, int beta, char blank) const;

public:
    MisereSmartPlayer(std::string name, char symbol);

    // Smart AI Hook: Called automatically by bgf::GameEngine::run() for AI turns
    std::optional<bgf::Move<char>> choose_move() override;
};


// MisereUI
// makes the user choose (Human or Random Computer or Smart AI)
class MisereUI : public bgf::ConsoleUI<char> {
public:
    MisereUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
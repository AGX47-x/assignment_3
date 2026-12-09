#ifndef DIAMOND_TIC_TAC_TOE_H
#define DIAMOND_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


// 1. DiamondBoard
// 5x5 Diamond Grid with 13 playable cells
// Complete a line of 3 and a line of 4 in different directions to win
class DiamondBoard : public bgf::Board<char> {
private:
    char blank_symbol = '.';
    char blocked_symbol = '#';

    // checks if this place is inside the diamond or not
    bool is_diamond_cell(int r, int c) const;

    bool has_diamond_win(char sym) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


// Smart AI
class DiamondSmartPlayer : public bgf::Player<char> {
private:
    char opponent_symbol; // Tracks the opponent's mark ('O' if AI is 'X', or vice versa)

    // Smart AI Helper: Checks if (r, c) is a playable diamond cell
    bool is_diamond_cell(int r, int c) const;

    // Smart AI Helper: Checks if `sym` has both a 3-in-a-row and 4-in-a-row in different directions
    bool has_diamond_win(const std::vector<std::vector<char>>& grid, char sym) const;

    // Smart AI Helper: Checks if all 13 diamond cells are occupied
    bool is_board_full(const std::vector<std::vector<char>>& grid, char blank) const;

    // Smart AI Heuristic: Scores non-terminal positions (4-lines, 3-lines, open threats, center control)
    int evaluate_board(const std::vector<std::vector<char>>& grid, char blank) const;

    // Smart AI Core: Depth-limited Minimax with Alpha-Beta pruning
    int minimax(std::vector<std::vector<char>>& grid, int depth, int max_depth,
                bool is_maximizing, int alpha, int beta, char blank) const;

public:
    DiamondSmartPlayer(std::string name, char symbol);

    // Smart AI Hook: Called automatically by bgf::GameEngine::run() for AI turns
    std::optional<bgf::Move<char>> choose_move() override;
};


// DiamondUI
// makes the user choose (Human or Random Computer or Smart AI)
class DiamondUI : public bgf::ConsoleUI<char> {
public:
    DiamondUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    char empty_cell_;
    char p1_symbol_;
    char p2_symbol_;

public:
    explicit FiveByFiveBoard(char p1_symbol = 'X', char p2_symbol = 'O', char empty_cell = ' ');

    char get_p1_symbol() const { return p1_symbol_; }
    char get_p2_symbol() const { return p2_symbol_; }
    char get_empty_cell() const { return empty_cell_; }

    int count_three_in_a_row(char symbol) const;
    int evaluate_board(char ai_symbol, char opp_symbol) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFiveSmartAI : public bgf::Player<char> {
private:
    char opp_symbol_;
    int max_depth_;

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing,
                char current_sym, int alpha, int beta) const;

public:
    FiveByFiveSmartAI(std::string name, char symbol, char opp_symbol, int max_depth = 3);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    explicit FiveByFiveConsoleUI(int width = 3);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

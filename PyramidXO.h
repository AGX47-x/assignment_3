#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class PyramidBoard : public bgf::Board<char>
{
private:
    bool is_valid_cell(int x, int y) const;

public:
    PyramidBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidSmartPlayer : public bgf::Player<char>
{
private:
    char opp_symbol;
    bool has_three(const vector<vector<char>> &grid, char s) const;
    bool is_full(const vector<vector<char>> &grid) const;
    int minimax(vector<vector<char>> &grid, int depth, bool is_max, int alpha, int beta) const;

public:
    PyramidSmartPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class PyramidUI : public bgf::ConsoleUI<char>
{
public:
    PyramidUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
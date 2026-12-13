#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class FourByFourBoard : public bgf::Board<char>
{
public:
    FourByFourBoard();
    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FourByFourSmartPlayer : public bgf::Player<char>
{
private:
    char opp_symbol;
    bool has_three(const vector<vector<char>> &grid, char s) const;
    int evaluate(const vector<vector<char>> &grid) const;
    int minimax(vector<vector<char>> &grid, int depth, bool is_max, int alpha, int beta) const;

public:
    FourByFourSmartPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class FourByFourUI : public bgf::ConsoleUI<char>
{
public:
    FourByFourUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
#pragma once

#include "BoardGame_Framework.h"

class SUSBoard : public bgf::Board<char>
{
private:
    int p1_sus = 0;
    int p2_sus = 0;

    bool is_sus(char a, char b, char c) const;
    int new_sus_at(int r, int c) const;

public:
    SUSBoard();

    int get_p1_sus() const;
    int get_p2_sus() const;

    bool update_board(const bgf::Move<char> &move) override;
    bool undo_move(const bgf::Move<char> &move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class SUSAIPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int evaluate_board(const SUSBoard &b) const;
    int minimax(SUSBoard &b, bool is_ai_turn, int depth) const;

public:
    SUSAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char>
{
public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
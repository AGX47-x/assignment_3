#pragma once

#include "BoardGame_Framework.h"

class ConnectFourBoard : public bgf::Board<char>
{
private:
    bool has_four_from(int r, int c, int dr, int dc, char sym) const;

public:
    ConnectFourBoard();

    bool set_cell_direct(int r, int c, char sym, int delta_moves);
    std::unique_ptr<bgf::Board<char>> clone() const override;

    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class ConnectFourAIPlayer : public bgf::Player<char>
{
private:
    char opponent_symbol() const;
    int score_window(char a, char b, char c, char d) const;
    int evaluate_board(const ConnectFourBoard &b) const;
    int minimax(ConnectFourBoard &b, int depth, int alpha, int beta, bool maximizing) const;

public:
    ConnectFourAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class ConnectFourUI : public bgf::ConsoleUI<char>
{
public:
    ConnectFourUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
};
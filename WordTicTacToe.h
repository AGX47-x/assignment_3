#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    std::unordered_set<std::string> dictionary_;
    char empty_cell_;

    static char to_upper_char(char c);
    static std::string clean_word(const std::string& s);
    bool is_valid_word_str(const std::string& w) const;
    bool check_three(char a, char b, char c) const;

public:
    explicit WordBoard(const std::string& dict_file = "dic.txt", char empty_cell = ' ');

    bool load_dictionary(const std::string& dict_file);
    bool has_dictionary() const { return !dictionary_.empty(); }

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int evaluate_position(char ai_symbol, char opp_symbol) const;
};

class WordSmartAI : public bgf::Player<char> {
private:
    char opp_symbol_;
    int max_depth_;

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing,
                int alpha, int beta) const;
    std::vector<char> candidate_letters(const bgf::Board<char>& b) const;

public:
    WordSmartAI(std::string name, char symbol, char opp_symbol, int max_depth = 2);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    explicit WordConsoleUI(int width = 3);
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

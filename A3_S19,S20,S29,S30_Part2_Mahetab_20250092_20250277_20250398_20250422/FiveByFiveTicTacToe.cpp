#include "FiveByFiveTicTacToe.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

namespace {

char norm_sym(char c) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

}

FiveByFiveBoard::FiveByFiveBoard(char p1_symbol, char p2_symbol, char empty_cell)
    : bgf::Board<char>(5, 5, empty_cell),
      empty_cell_(empty_cell),
      p1_symbol_(norm_sym(p1_symbol)),
      p2_symbol_(norm_sym(p2_symbol)) {}

int FiveByFiveBoard::count_three_in_a_row(char symbol) const {
    char s = norm_sym(symbol);
    int total = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s) {
                ++total;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s) {
                ++total;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 0; c <= columns - 3; ++c) {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s) {
                ++total;
            }
        }
    }

    for (int r = 0; r <= rows - 3; ++r) {
        for (int c = 2; c < columns; ++c) {
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s) {
                ++total;
            }
        }
    }

    return total;
}

int FiveByFiveBoard::evaluate_board(char ai_symbol, char opp_symbol) const {
    int ai_cnt = count_three_in_a_row(ai_symbol);
    int opp_cnt = count_three_in_a_row(opp_symbol);
    return (ai_cnt - opp_cnt) * 100;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    if (n_moves >= 24) return false;

    int x = move.get_x();
    int y = move.get_y();
    char sym = norm_sym(move.get_symbol());

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != empty_cell_) return false;
    if (sym != p1_symbol_ && sym != p2_symbol_) return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == empty_cell_) return false;

    board[x][y] = empty_cell_;
    if (n_moves > 0) --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;

    char me = norm_sym(player.get_symbol());
    char opp = (me == p1_symbol_) ? p2_symbol_ : p1_symbol_;
    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>&) const {
    if (n_moves < 24) return false;
    return count_three_in_a_row(p1_symbol_) == count_three_in_a_row(p2_symbol_);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    auto copy = std::make_unique<FiveByFiveBoard>(p1_symbol_, p2_symbol_, empty_cell_);
    copy->board = board;
    copy->n_moves = n_moves;
    return copy;
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    char sym = norm_sym(symbol);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == empty_cell_) {
                moves.emplace_back(r, c, sym);
            }
        }
    }
    return moves;
}

FiveByFiveSmartAI::FiveByFiveSmartAI(std::string name, char symbol, char opp_symbol, int max_depth)
    : bgf::Player<char>(std::move(name), norm_sym(symbol), bgf::PlayerType::AI),
      opp_symbol_(norm_sym(opp_symbol)),
      max_depth_(max_depth) {}

int FiveByFiveSmartAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing,
                                char current_sym, int alpha, int beta) const {
    const auto* fb = dynamic_cast<const FiveByFiveBoard*>(&sim_board);
    if (!fb) return 0;

    if (fb->get_n_moves() >= 24 || depth == 0) {
        return fb->evaluate_board(this->symbol, opp_symbol_);
    }

    std::vector<bgf::Move<char>> moves = fb->get_valid_moves(current_sym);
    if (moves.empty()) {
        return fb->evaluate_board(this->symbol, opp_symbol_);
    }

    char next_sym = (norm_sym(current_sym) == norm_sym(this->symbol)) ? opp_symbol_ : norm_sym(this->symbol);
    int best = is_maximizing ? std::numeric_limits<int>::min()
                             : std::numeric_limits<int>::max();

    for (const auto& m : moves) {
        if (!sim_board.update_board(m)) continue;
        int val = minimax(sim_board, depth - 1, !is_maximizing, next_sym, alpha, beta);
        sim_board.undo_move(m);

        if (is_maximizing) {
            best = std::max(best, val);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, val);
            beta = std::min(beta, best);
        }

        if (beta <= alpha) {
            break;
        }
    }

    return best;
}

std::optional<bgf::Move<char>> FiveByFiveSmartAI::choose_move() {
    const bgf::Board<char>* current = get_board_ptr();
    const auto* fb = dynamic_cast<const FiveByFiveBoard*>(current);
    if (!current || !fb) return std::nullopt;

    std::vector<bgf::Move<char>> moves = fb->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    auto copy = current->clone();
    if (!copy) return moves.front();

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto& m : moves) {
        if (!copy->update_board(m)) continue;
        int score = minimax(*copy, max_depth_ - 1, false, opp_symbol_,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max());
        copy->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType ptype = prompt_player_type(label);

        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (ptype == bgf::PlayerType::AI) {
            char opp = syms[1 - i];
            players[i] = std::make_shared<FiveByFiveSmartAI>(name, syms[i], opp, 3);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row (0-4) and col (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

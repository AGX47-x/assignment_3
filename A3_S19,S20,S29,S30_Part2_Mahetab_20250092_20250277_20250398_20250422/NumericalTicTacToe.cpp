#include "NumericalTicTacToe.h"
#include <iostream>
#include <limits>

namespace {

constexpr std::array<std::array<std::pair<int, int>, 3>, 8> kLines = {{
    {{{0, 0}, {0, 1}, {0, 2}}},
    {{{1, 0}, {1, 1}, {1, 2}}},
    {{{2, 0}, {2, 1}, {2, 2}}},
    {{{0, 0}, {1, 0}, {2, 0}}},
    {{{0, 1}, {1, 1}, {2, 1}}},
    {{{0, 2}, {1, 2}, {2, 2}}},
    {{{0, 0}, {1, 1}, {2, 2}}},
    {{{0, 2}, {1, 1}, {2, 0}}}
}};

}

NumericalBoard::NumericalBoard(int empty_cell)
    : bgf::Board<int>(3, 3, empty_cell), empty_cell_(empty_cell), used_numbers_{} {}

bool NumericalBoard::is_allowed_for_symbol(int num, int symbol) const {
    if (num < 1 || num > 9) return false;
    if (symbol == 1) return (num % 2) == 1;
    if (symbol == 2) return (num % 2) == 0;
    return false;
}

bool NumericalBoard::is_number_used(int num) const {
    if (num < 1 || num > 9) return false;
    return used_numbers_[static_cast<std::size_t>(num)];
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != empty_cell_) return false;
    if (num < 1 || num > 9) return false;
    if (used_numbers_[static_cast<std::size_t>(num)]) return false;

    int expected_parity = (n_moves % 2 == 0) ? 1 : 2;
    if (!is_allowed_for_symbol(num, expected_parity)) return false;

    board[x][y] = num;
    used_numbers_[static_cast<std::size_t>(num)] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == empty_cell_) return false;

    int val = board[x][y];
    if (val >= 1 && val <= 9) {
        used_numbers_[static_cast<std::size_t>(val)] = false;
    }
    board[x][y] = empty_cell_;
    if (n_moves > 0) --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    for (const auto& line : kLines) {
        int a = board[line[0].first][line[0].second];
        int b = board[line[1].first][line[1].second];
        int c = board[line[2].first][line[2].second];

        if (a != empty_cell_ && b != empty_cell_ && c != empty_cell_) {
            if (a + b + c == 15) {
                return true;
            }
        }
    }
    return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves >= rows * columns) && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    auto copy = std::make_unique<NumericalBoard>(empty_cell_);
    copy->board = board;
    copy->n_moves = n_moves;
    copy->used_numbers_ = used_numbers_;
    return copy;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    if (n_moves >= rows * columns) return moves;

    int turn_sym = (symbol == 1 || symbol == 2) ? symbol : ((n_moves % 2 == 0) ? 1 : 2);

    for (int num = 1; num <= 9; ++num) {
        if (!is_allowed_for_symbol(num, turn_sym)) continue;
        if (used_numbers_[static_cast<std::size_t>(num)]) continue;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (board[r][c] == empty_cell_) {
                    moves.emplace_back(r, c, num);
                }
            }
        }
    }
    return moves;
}

NumericalConsoleUI::NumericalConsoleUI(int width) : bgf::ConsoleUI<int>(width) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    int syms[2] = {1, 2};
    std::string hints[2] = {"Odd 1,3,5,7,9", "Even 2,4,6,8"};

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + hints[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType ptype = prompt_player_type(label);

        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, syms[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<int>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int r = -1, c = -1, num = 0;
    std::string pool = (player.get_symbol() == 1) ? "odd (1,3,5,7,9)" : "even (2,4,6,8)";

    std::cout << player.get_name() << " [" << pool
              << "], enter row (0-2), col (0-2), and number: ";
    if (!(std::cin >> r >> c >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<int>(r, c, num);
}

#include "WordTicTacToe.h"
#include <algorithm>
#include <cctype>
#include <fstream>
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

WordBoard::WordBoard(const std::string& dict_file, char empty_cell)
    : bgf::Board<char>(3, 3, empty_cell), empty_cell_(empty_cell) {
    load_dictionary(dict_file);
}

char WordBoard::to_upper_char(char c) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

std::string WordBoard::clean_word(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char ch : s) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            out.push_back(to_upper_char(ch));
        }
    }
    return out;
}

bool WordBoard::load_dictionary(const std::string& dict_file) {
    dictionary_.clear();
    std::ifstream in(dict_file);
    if (!in.is_open()) {
        return false;
    }

    std::string raw;
    while (in >> raw) {
        std::string w = clean_word(raw);
        if (w.size() == 3 &&
            std::all_of(w.begin(), w.end(), [](char c) {
                return std::isalpha(static_cast<unsigned char>(c));
            })) {
            dictionary_.insert(w);
        }
    }
    return !dictionary_.empty();
}

bool WordBoard::is_valid_word_str(const std::string& w) const {
    if (w.size() != 3) return false;
    for (char c : w) {
        if (c == empty_cell_ || !std::isalpha(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return dictionary_.find(w) != dictionary_.end();
}

bool WordBoard::check_three(char a, char b, char c) const {
    std::string w;
    w.push_back(a);
    w.push_back(b);
    w.push_back(c);
    return is_valid_word_str(w);
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = to_upper_char(move.get_symbol());

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != empty_cell_) return false;
    if (!std::isalpha(static_cast<unsigned char>(letter))) return false;

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == empty_cell_) {
        return false;
    }
    board[x][y] = empty_cell_;
    if (n_moves > 0) --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    for (const auto& line : kLines) {
        char a = board[line[0].first][line[0].second];
        char b = board[line[1].first][line[1].second];
        char c = board[line[2].first][line[2].second];
        if (check_three(a, b, c)) {
            return true;
        }
    }
    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves >= rows * columns) && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    auto copy = std::make_unique<WordBoard>();
    copy->rows = rows;
    copy->columns = columns;
    copy->board = board;
    copy->n_moves = n_moves;
    copy->empty_cell_ = empty_cell_;
    copy->dictionary_ = dictionary_;
    return copy;
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char ch = to_upper_char(symbol);
    if (!std::isalpha(static_cast<unsigned char>(ch))) {
        return moves;
    }

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == empty_cell_) {
                moves.emplace_back(r, c, ch);
            }
        }
    }
    return moves;
}

int WordBoard::evaluate_position(char, char) const {
    int score = 0;

    for (const auto& line : kLines) {
        char cells[3] = {
            board[line[0].first][line[0].second],
            board[line[1].first][line[1].second],
            board[line[2].first][line[2].second]
        };

        std::string full_word;
        int filled = 0;
        for (char c : cells) {
            if (c != empty_cell_) {
                ++filled;
                full_word.push_back(c);
            }
        }

        if (filled == 3) {
            if (is_valid_word_str(full_word)) {
                score += 1000;
            }
        } else if (filled == 2) {
            int matches = 0;
            for (const std::string& dict_w : dictionary_) {
                bool ok = true;
                for (int idx = 0; idx < 3; ++idx) {
                    if (cells[idx] != empty_cell_ && dict_w[idx] != cells[idx]) {
                        ok = false;
                        break;
                    }
                }
                if (ok) ++matches;
            }
            score += matches * 3;
        }
    }

    return score;
}

WordSmartAI::WordSmartAI(std::string name, char symbol, char opp_symbol, int max_depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      opp_symbol_(opp_symbol),
      max_depth_(max_depth) {}

std::vector<char> WordSmartAI::candidate_letters(const bgf::Board<char>& b) const {
    const auto* wb = dynamic_cast<const WordBoard*>(&b);
    std::vector<char> letters;
    std::array<bool, 26> seen{};

    for (int r = 0; r < b.get_rows(); ++r) {
        for (int c = 0; c < b.get_columns(); ++c) {
            char cell = b.get_cell(r, c);
            if (std::isalpha(static_cast<unsigned char>(cell))) {
                char up = static_cast<char>(std::toupper(static_cast<unsigned char>(cell)));
                int idx = up - 'A';
                if (idx >= 0 && idx < 26 && !seen[idx]) {
                    seen[idx] = true;
                    letters.push_back(up);
                }
            }
        }
    }

    const char common[] = {'E', 'A', 'R', 'O', 'T', 'I', 'S', 'N'};
    for (char c : common) {
        int idx = c - 'A';
        if (!seen[idx]) {
            seen[idx] = true;
            letters.push_back(c);
        }
    }

    (void)wb;
    return letters;
}

int WordSmartAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing,
                           int alpha, int beta) const {
    const auto* wb = dynamic_cast<const WordBoard*>(&sim_board);
    if (!wb) return 0;

    if (wb->is_win(*this)) {
        return is_maximizing ? (-10000 - depth) : (10000 + depth);
    }
    if (wb->is_draw(*this) || depth == 0) {
        return wb->evaluate_position(this->symbol, opp_symbol_);
    }

    std::vector<char> letters = candidate_letters(sim_board);
    int best = is_maximizing ? std::numeric_limits<int>::min()
                             : std::numeric_limits<int>::max();

    for (int r = 0; r < sim_board.get_rows(); ++r) {
        for (int c = 0; c < sim_board.get_columns(); ++c) {
            if (sim_board.get_cell(r, c) != ' ') continue;

            for (char ch : letters) {
                bgf::Move<char> m(r, c, ch);
                if (!sim_board.update_board(m)) continue;

                if (wb->is_win(*this)) {
                    sim_board.undo_move(m);
                    if (is_maximizing) {
                        return 10000 + depth;
                    } else {
                        return -10000 - depth;
                    }
                }

                int val = minimax(sim_board, depth - 1, !is_maximizing, alpha, beta);
                sim_board.undo_move(m);

                if (is_maximizing) {
                    best = std::max(best, val);
                    alpha = std::max(alpha, best);
                } else {
                    best = std::min(best, val);
                    beta = std::min(beta, best);
                }

                if (beta <= alpha) {
                    return best;
                }
            }
        }
    }

    return (best == std::numeric_limits<int>::min() || best == std::numeric_limits<int>::max())
               ? wb->evaluate_position(this->symbol, opp_symbol_)
               : best;
}

std::optional<bgf::Move<char>> WordSmartAI::choose_move() {
    const bgf::Board<char>* current = get_board_ptr();
    const auto* wb = dynamic_cast<const WordBoard*>(current);
    if (!current || !wb) return std::nullopt;

    auto copy = current->clone();
    if (!copy) return std::nullopt;

    std::vector<char> letters = candidate_letters(*current);
    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (int r = 0; r < current->get_rows(); ++r) {
        for (int c = 0; c < current->get_columns(); ++c) {
            if (current->get_cell(r, c) != ' ') continue;

            for (char ch : letters) {
                bgf::Move<char> m(r, c, ch);
                if (!copy->update_board(m)) continue;

                int score = 0;
                if (copy->is_win(*this)) {
                    score = 100000;
                } else {
                    score = minimax(*copy, max_depth_ - 1, false,
                                    std::numeric_limits<int>::min(),
                                    std::numeric_limits<int>::max());
                }

                copy->undo_move(m);

                if (!best_move.has_value() || score > best_score) {
                    best_score = score;
                    best_move = m;
                }
            }
        }
    }

    return best_move;
}

WordConsoleUI::WordConsoleUI(int width) : bgf::ConsoleUI<char>(width) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'1', '2'};

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType ptype = prompt_player_type(label);

        if (ptype == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, 'A');
        } else if (ptype == bgf::PlayerType::AI) {
            char opp = (i == 0) ? '2' : '1';
            players[i] = std::make_shared<WordSmartAI>(name, syms[i], opp, 2);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r = -1, c = -1;
    char ch = ' ';

    std::cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    if (!(std::cin >> r >> c >> ch)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(r, c, ch);
}

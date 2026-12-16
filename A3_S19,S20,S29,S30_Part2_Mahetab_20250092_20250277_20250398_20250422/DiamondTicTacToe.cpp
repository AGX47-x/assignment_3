#include "DiamondTicTacToe.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>


// DiamondBoard
bool DiamondBoard::is_diamond_cell(int r, int c) const {
    return std::abs(r - 2) + std::abs(c - 2) <= 2;
}

// fills the diamond cells with '.'
// otherewise fills it will '#'
DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, '#') {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c)) {
                board[r][c] = blank_symbol;
            }
        }
    }
}

bool DiamondBoard::has_diamond_win(char choice) const {
    bool has3[4] = { false, false, false, false };
    bool has4[4] = { false, false, false, false };

    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (!is_diamond_cell(r, c) || board[r][c] != choice) continue;

            for (int d = 0; d < 4; ++d) {
                // [d = 0 : horizontal line, d = 1 : vertical line, d = 2 : left diagonal, d = 3 : right diagonal]
                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                
                // if the place before me is like my symbol, so it already counted me in its loop, so you should skip me
                if (in_bounds(prev_r, prev_c) && is_diamond_cell(prev_r, prev_c) && board[prev_r][prev_c] == choice) {
                    continue;
                }

                int len = 0;
                int nr = r, nc = c;
                while (in_bounds(nr, nc) && is_diamond_cell(nr, nc) && board[nr][nc] == choice) {
                    len++;
                    nr += dr[d];
                    nc += dc[d];
                }

                if (len >= 3) has3[d] = true;
                if (len >= 4) has4[d] = true;
            }
        }
    }

    // has 3 && has 4 in different directions
    for (int d1 = 0; d1 < 4; ++d1) {
        if (!has3[d1]) continue;
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has4[d2]) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char mark = move.get_symbol();

    if (!in_bounds(x, y) || !is_diamond_cell(x, y) || board[x][y] != blank_symbol) {
        return false;
    }

    board[x][y] = mark;
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_diamond_win(player.get_symbol());
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    // 13 total playable cells in the 5x5 diamond
    return (n_moves == 13 && !has_diamond_win('X') && !has_diamond_win('O'));
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (is_diamond_cell(r, c) && board[r][c] == blank_symbol) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}


// ============================================================================
// SMART AI
// ============================================================================

// Smart AI Constructor: Registers player with bgf::PlayerType::AI and sets opponent symbol
DiamondSmartPlayer::DiamondSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
    opponent_symbol = (symbol == 'X') ? 'O' : 'X';
}

// Smart AI Helper: Checks if coordinates lie inside the 5x5 diamond
bool DiamondSmartPlayer::is_diamond_cell(int r, int c) const {
    return r >= 0 && r < 5 && c >= 0 && c < 5 && (std::abs(r - 2) + std::abs(c - 2) <= 2);
}

// Smart AI Helper: Checks if `sym` achieved a 3-line and 4-line in two distinct directions
bool DiamondSmartPlayer::has_diamond_win(const std::vector<std::vector<char>>& grid, char sym) const {
    bool has3[4] = { false, false, false, false };
    bool has4[4] = { false, false, false, false };

    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (!is_diamond_cell(r, c) || grid[r][c] != sym) continue;

            for (int d = 0; d < 4; ++d) {
                int prev_r = r - dr[d];
                int prev_c = c - dc[d];
                if (is_diamond_cell(prev_r, prev_c) && grid[prev_r][prev_c] == sym) continue;

                int len = 0;
                int nr = r, nc = c;
                while (is_diamond_cell(nr, nc) && grid[nr][nc] == sym) {
                    len++;
                    nr += dr[d];
                    nc += dc[d];
                }

                if (len >= 3) has3[d] = true;
                if (len >= 4) has4[d] = true;
            }
        }
    }

    for (int d1 = 0; d1 < 4; ++d1) {
        if (!has3[d1]) continue;
        for (int d2 = 0; d2 < 4; ++d2) {
            if (d1 != d2 && has4[d2]) return true;
        }
    }
    return false;
}

// Smart AI Helper: Checks if all 13 diamond cells are filled
bool DiamondSmartPlayer::is_board_full(const std::vector<std::vector<char>>& grid, char blank) const {
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_diamond_cell(r, c) && grid[r][c] == blank) return false;
        }
    }
    return true;
}

// Smart AI Heuristic: Evaluates board progress toward simultaneous 3-line + 4-line
int DiamondSmartPlayer::evaluate_board(const std::vector<std::vector<char>>& grid, char blank) const {
    auto score_symbol = [&](char sym) -> int {
        int score = 0;
        int dirs_with_3 = 0;
        int dirs_with_4 = 0;

        const int dr[4] = { 0, 1, 1, 1 };
        const int dc[4] = { 1, 0, 1, -1 };

        // Reward central diamond cells (higher connectivity across rows/cols/diagonals)
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (is_diamond_cell(r, c) && grid[r][c] == sym) {
                    int dist_from_center = std::abs(r - 2) + std::abs(c - 2);
                    score += (3 - dist_from_center) * 4;
                }
            }
        }

        // Measure contiguous runs and open ends in each of the 4 directions
        for (int d = 0; d < 4; ++d) {
            bool dir3 = false;
            bool dir4 = false;

            for (int r = 0; r < 5; ++r) {
                for (int c = 0; c < 5; ++c) {
                    if (!is_diamond_cell(r, c) || grid[r][c] != sym) continue;

                    int prev_r = r - dr[d];
                    int prev_c = c - dc[d];
                    if (is_diamond_cell(prev_r, prev_c) && grid[prev_r][prev_c] == sym) continue;

                    int len = 0;
                    int nr = r, nc = c;
                    while (is_diamond_cell(nr, nc) && grid[nr][nc] == sym) {
                        len++;
                        nr += dr[d];
                        nc += dc[d];
                    }

                    // Count open ends around the contiguous line
                    int open_ends = 0;
                    if (is_diamond_cell(prev_r, prev_c) && grid[prev_r][prev_c] == blank) open_ends++;
                    if (is_diamond_cell(nr, nc) && grid[nr][nc] == blank) open_ends++;

                    if (len >= 4) {
                        dir4 = true;
                        dir3 = true;
                        score += 120;
                    } else if (len == 3) {
                        dir3 = true;
                        score += 45 + open_ends * 20;
                    } else if (len == 2 && open_ends > 0) {
                        score += 10 * open_ends;
                    }
                }
            }

            if (dir3) dirs_with_3++;
            if (dir4) dirs_with_4++;
        }

        // Extra bonus when close to combining a 4-line with a 3-line in another direction
        if (dirs_with_4 >= 1 && dirs_with_3 >= 2) score += 250;
        else if (dirs_with_3 >= 2) score += 80;

        return score;
    };

    return score_symbol(this->symbol) - score_symbol(opponent_symbol);
}

// Smart AI Core: Depth-limited Minimax with Alpha-Beta pruning
int DiamondSmartPlayer::minimax(std::vector<std::vector<char>>& grid, int depth, int max_depth,
                                bool is_maximizing, int alpha, int beta, char blank) const {
    // --- 1. Terminal & Depth-Cutoff Checks ---
    if (has_diamond_win(grid, this->symbol)) {
        return 10000 - depth * 100;  // AI wins -> large positive score (prefers faster win)
    }
    if (has_diamond_win(grid, opponent_symbol)) {
        return -10000 + depth * 100; // Opponent wins -> large negative score (delays loss)
    }
    if (is_board_full(grid, blank)) {
        return 0;                    // Draw
    }
    if (depth >= max_depth) {
        return evaluate_board(grid, blank); // Heuristic evaluation at search horizon
    }

    // --- 2. AI's Turn (Maximizing Player: seeks highest score) ---
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (is_diamond_cell(r, c) && grid[r][c] == blank) {
                    grid[r][c] = this->symbol; // Simulate AI move
                    int score = minimax(grid, depth + 1, max_depth, false, alpha, beta, blank);
                    grid[r][c] = blank;        // Undo move (backtrack)

                    best_score = std::max(best_score, score);
                    alpha = std::max(alpha, best_score); // Update guaranteed lower bound
                    if (beta <= alpha) return best_score;  // Beta cutoff: prune suboptimal branch
                }
            }
        }
        return best_score;
    }
    // --- 3. Opponent's Turn (Minimizing Player: assumes optimal opponent counterplay) ---
    else {
        int best_score = std::numeric_limits<int>::max();
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                if (is_diamond_cell(r, c) && grid[r][c] == blank) {
                    grid[r][c] = opponent_symbol; // Simulate opponent move
                    int score = minimax(grid, depth + 1, max_depth, true, alpha, beta, blank);
                    grid[r][c] = blank;           // Undo move (backtrack)

                    best_score = std::min(best_score, score);
                    beta = std::min(beta, best_score);   // Update guaranteed upper bound
                    if (beta <= alpha) return best_score;  // Alpha cutoff: prune suboptimal branch
                }
            }
        }
        return best_score;
    }
}

// Smart AI Move Selector: Runs Alpha-Beta Minimax across all valid diamond cells (zero I/O)
std::optional<bgf::Move<char>> DiamondSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto grid = board->get_board_matrix(); // Copy board in memory (zero console I/O)
    char blank = '.';

    // Count empty cells to adapt search depth (searches all the way to endgame once <= 9 cells remain)
    int empty_cells = 0;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (is_diamond_cell(r, c) && grid[r][c] == blank) empty_cells++;
        }
    }
    int max_depth = (empty_cells <= 9) ? empty_cells : 5;

    int best_score = std::numeric_limits<int>::min();
    int best_r = -1;
    int best_c = -1;

    // Order candidate moves center-first for stronger Alpha-Beta pruning
    const std::vector<std::pair<int, int>> move_order = {
        {2, 2},
        {1, 2}, {3, 2}, {2, 1}, {2, 3},
        {1, 1}, {1, 3}, {3, 1}, {3, 3},
        {0, 2}, {4, 2}, {2, 0}, {2, 4}
    };

    for (const auto& [r, c] : move_order) {
        if (grid[r][c] == blank) {
            grid[r][c] = this->symbol; // Try candidate move
            int move_score = minimax(
                grid, 1, max_depth, false,
                std::numeric_limits<int>::min(),
                std::numeric_limits<int>::max(),
                blank
            );
            grid[r][c] = blank;        // Restore board state

            if (move_score > best_score) {
                best_score = move_score;
                best_r = r;
                best_c = c;
            }
        }
    }

    if (best_r == -1 || best_c == -1) return std::nullopt;
    return bgf::Move<char>(best_r, best_c, this->symbol);
}


// DiamondUI
DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    display_message("=== Welcome to Diamond Tic-Tac-Toe (Make a 3-line and 4-line to win) ===");
    display_message("Note: '#' cells are outside the diamond; '.' cells are playable.");

    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label); // 1 for Human, 2 for Random Computer, 3 for Smart AI

        if (type == bgf::PlayerType::AI) {
            return std::make_shared<DiamondSmartPlayer>(name, sym); // Smart AI
        }
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); // RandomPlayer
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN); // Human
    };

    return { make_player("Player 1 (X)", 'X'), make_player("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-4, playable '.' cells only): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
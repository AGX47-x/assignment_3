#include "MisereTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>


// MisereBoard
MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, '.') {}

bool MisereBoard::has_three_in_a_row(char choice) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == choice && board[i][1] == choice && board[i][2] == choice) return true;
        if (board[0][i] == choice && board[1][i] == choice && board[2][i] == choice) return true;
    }
    if (board[0][0] == choice && board[1][1] == choice && board[2][2] == choice) return true;
    if (board[0][2] == choice && board[1][1] == choice && board[2][0] == choice) return true;
    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char mark = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != blank_symbol) {
        return false;
    }

    board[x][y] = mark;
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    // win if opponent has 3 in a row
    char opp_choice = (player.get_symbol() == 'X') ? 'O' : 'X';
    return has_three_in_a_row(opp_choice);
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    // completing 3-in-a-row means that I lose
    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !has_three_in_a_row('X') && !has_three_in_a_row('O'));
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == blank_symbol) {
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
MisereSmartPlayer::MisereSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
    opponent_symbol = (symbol == 'X') ? 'O' : 'X';
}

// Smart AI Helper: Detects 3-in-a-row on the simulated board state
bool MisereSmartPlayer::has_three_in_a_row(const std::vector<std::vector<char>>& grid, char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (grid[i][0] == sym && grid[i][1] == sym && grid[i][2] == sym) return true; // Row check
        if (grid[0][i] == sym && grid[1][i] == sym && grid[2][i] == sym) return true; // Column check
    }
    if (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym) return true;     // Main diagonal
    if (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym) return true;     // Anti-diagonal
    return false;
}

// Smart AI Helper: Checks if all 9 cells are filled (draw state if no 3-in-a-row)
bool MisereSmartPlayer::is_board_full(const std::vector<std::vector<char>>& grid, char blank) const {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (grid[r][c] == blank) return false;
    return true;
}

// Smart AI Core: Minimax search with Alpha-Beta pruning (Inverted Misere scoring)
int MisereSmartPlayer::minimax(std::vector<std::vector<char>>& grid, int depth, bool is_maximizing,
                               int alpha, int beta, char blank) const {
    // --- 1. Terminal State Evaluation (Inverted Misere Rules) ---
    if (has_three_in_a_row(grid, this->symbol)) {
        return -10 + depth; // AI made 3-in-a-row -> AI LOSES (penalize; +depth delays loss)
    }
    if (has_three_in_a_row(grid, opponent_symbol)) {
        return 10 - depth;  // Opponent made 3-in-a-row -> AI WINS (reward; -depth prefers faster win)
    }
    if (is_board_full(grid, blank)) {
        return 0;           // Full board with no 3-in-a-row -> Draw
    }

    // --- 2. AI's Turn (Maximizing Player: seeks highest score) ---
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (grid[r][c] == blank) {
                    grid[r][c] = this->symbol; // Simulate placing AI symbol
                    int score = minimax(grid, depth + 1, false, alpha, beta, blank); // Recurse for opponent
                    grid[r][c] = blank;        // Undo move (backtrack)

                    best_score = std::max(best_score, score);
                    alpha = std::max(alpha, best_score); // Update guaranteed lower bound
                    if (beta <= alpha) return best_score;  // Beta cutoff: prune worse branches
                }
            }
        }
        return best_score;
    }
    // --- 3. Opponent's Turn (Minimizing Player: assumes optimal opponent play) ---
    else {
        int best_score = std::numeric_limits<int>::max();
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (grid[r][c] == blank) {
                    grid[r][c] = opponent_symbol; // Simulate placing opponent symbol
                    int score = minimax(grid, depth + 1, true, alpha, beta, blank); // Recurse for AI
                    grid[r][c] = blank;           // Undo move (backtrack)

                    best_score = std::min(best_score, score);
                    beta = std::min(beta, best_score);   // Update guaranteed upper bound
                    if (beta <= alpha) return best_score;  // Alpha cutoff: prune worse branches
                }
            }
        }
        return best_score;
    }
}

// Smart AI Move Selector: Runs Minimax across every empty cell with zero console I/O
std::optional<bgf::Move<char>> MisereSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    auto grid = board->get_board_matrix(); // Copy board matrix in memory (zero console I/O)
    char blank = '.';

    int best_score = std::numeric_limits<int>::min(); // Best Minimax evaluation found so far
    int best_r = -1;
    int best_c = -1;

    // Evaluate every valid empty cell as a candidate AI move
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == blank) {
                grid[r][c] = this->symbol; // Try candidate move
                int move_score = minimax(
                    grid, 0, false,        // Depth 0; next turn is opponent (minimizing)
                    std::numeric_limits<int>::min(),
                    std::numeric_limits<int>::max(),
                    blank
                );
                grid[r][c] = blank;        // Restore board state

                // Keep the cell that produces the highest Minimax score
                if (move_score > best_score) {
                    best_score = move_score;
                    best_r = r;
                    best_c = c;
                }
            }
        }
    }

    if (best_r == -1 || best_c == -1) return std::nullopt;
    return bgf::Move<char>(best_r, best_c, this->symbol);
}



// MisereUI
MisereUI::MisereUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereUI::setup_players() {
    display_message("=== Welcome to Misere Tic-Tac-Toe (Avoid 3-in-a-row!) ===");

    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label); // 1 for Human, 2 for Random Computer, 3 for Smart AI

        if (type == bgf::PlayerType::AI) {
            return std::make_shared<MisereSmartPlayer>(name, sym); // Smart AI
        }
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); // RandomPlayer
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN); // Human
    };

    return { make_player("Player 1 (X)", 'X'), make_player("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> MisereUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
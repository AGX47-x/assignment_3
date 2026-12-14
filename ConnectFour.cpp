#include "ConnectFour.h"
#include <algorithm>
#include <cctype>
#include <limits>

ConnectFourBoard::ConnectFourBoard() : bgf::Board<char>(6, 7, '.') {}

bool ConnectFourBoard::set_cell_direct(int r, int c, char sym, int delta_moves)
{
    if (!in_bounds(r, c))
        return false;
    board[r][c] = sym;
    n_moves += delta_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> ConnectFourBoard::clone() const
{
    return std::make_unique<ConnectFourBoard>(*this);
}

bool ConnectFourBoard::has_four_from(int r, int c, int dr, int dc, char sym) const
{
    for (int k = 0; k < 4; ++k)
    {
        int nr = r + k * dr;
        int nc = c + k * dc;
        if (!in_bounds(nr, nc) || board[nr][nc] != sym)
        {
            return false;
        }
    }
    return true;
}

bool ConnectFourBoard::update_board(const bgf::Move<char> &move)
{
    int col = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (col < 0 || col >= columns)
        return false;
    if (sym != 'X' && sym != 'O')
        return false;

    for (int row = rows - 1; row >= 0; --row)
    {
        if (board[row][col] == '.')
        {
            board[row][col] = sym;
            n_moves++;
            return true;
        }
    }
    return false;
}

bool ConnectFourBoard::is_win(const bgf::Player<char> &player) const
{
    char sym = static_cast<char>(std::toupper(player.get_symbol()));

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < columns; ++c)
        {
            if (board[r][c] != sym)
                continue;

            if (has_four_from(r, c, 0, 1, sym) ||
                has_four_from(r, c, 1, 0, sym) ||
                has_four_from(r, c, 1, 1, sym) ||
                has_four_from(r, c, 1, -1, sym))
            {
                return true;
            }
        }
    }
    return false;
}

bool ConnectFourBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves >= rows * columns && !is_win(player);
}

std::vector<bgf::Move<char>> ConnectFourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    char sym = static_cast<char>(std::toupper(symbol));

    const int col_order[7] = {3, 2, 4, 1, 5, 0, 6};
    for (int idx = 0; idx < columns; ++idx)
    {
        int col = col_order[idx];
        for (int row = rows - 1; row >= 0; --row)
        {
            if (board[row][col] == '.')
            {
                moves.emplace_back(row, col, sym);
                break;
            }
        }
    }
    return moves;
}

ConnectFourAIPlayer::ConnectFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), static_cast<char>(std::toupper(symbol)), bgf::PlayerType::AI) {}

char ConnectFourAIPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int ConnectFourAIPlayer::score_window(char a, char b, char c, char d) const
{
    char opp = opponent_symbol();
    int ai_cnt = (a == this->symbol) + (b == this->symbol) + (c == this->symbol) + (d == this->symbol);
    int opp_cnt = (a == opp) + (b == opp) + (c == opp) + (d == opp);
    int empty_cnt = (a == '.') + (b == '.') + (c == '.') + (d == '.');

    if (ai_cnt == 4)
        return 10000;
    if (opp_cnt == 4)
        return -10000;
    if (ai_cnt == 3 && empty_cnt == 1)
        return 15;
    if (ai_cnt == 2 && empty_cnt == 2)
        return 4;
    if (opp_cnt == 3 && empty_cnt == 1)
        return -20;

    return 0;
}

int ConnectFourAIPlayer::evaluate_board(const ConnectFourBoard &b) const
{
    const auto &grid = b.get_board_matrix();
    int rows = b.get_rows();
    int cols = b.get_columns();
    int score = 0;

    int center_col = cols / 2;
    for (int r = 0; r < rows; ++r)
    {
        if (grid[r][center_col] == this->symbol)
            score += 6;
        else if (grid[r][center_col] == opponent_symbol())
            score -= 6;
    }

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            score += score_window(grid[r][c], grid[r][c + 1], grid[r][c + 2], grid[r][c + 3]);
        }
    }
    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            score += score_window(grid[r][c], grid[r + 1][c], grid[r + 2][c], grid[r + 3][c]);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 0; c <= cols - 4; ++c)
        {
            score += score_window(grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2], grid[r + 3][c + 3]);
        }
    }

    for (int r = 0; r <= rows - 4; ++r)
    {
        for (int c = 3; c < cols; ++c)
        {
            score += score_window(grid[r][c], grid[r + 1][c - 1], grid[r + 2][c - 2], grid[r + 3][c - 3]);
        }
    }

    return score;
}

int ConnectFourAIPlayer::minimax(ConnectFourBoard &b, int depth, int alpha, int beta, bool maximizing) const
{
    bgf::Player<char> ai_probe("AI", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("OPP", opponent_symbol(), bgf::PlayerType::AI);

    if (b.is_win(ai_probe))
        return 100000 + depth;
    if (b.is_win(opp_probe))
        return -100000 - depth;
    if (b.get_n_moves() >= b.get_rows() * b.get_columns() || depth == 0)
    {
        return evaluate_board(b);
    }

    char turn_sym = maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn_sym);
    if (moves.empty())
        return evaluate_board(b);

    if (maximizing)
    {
        int best = std::numeric_limits<int>::min();
        for (const auto &m : moves)
        {
            int r = m.get_x();
            int c = m.get_y();
            b.set_cell_direct(r, c, turn_sym, 1);
            int val = minimax(b, depth - 1, alpha, beta, false);
            b.set_cell_direct(r, c, '.', -1);

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
    else
    {
        int best = std::numeric_limits<int>::max();
        for (const auto &m : moves)
        {
            int r = m.get_x();
            int c = m.get_y();
            b.set_cell_direct(r, c, turn_sym, 1);
            int val = minimax(b, depth - 1, alpha, beta, true);
            b.set_cell_direct(r, c, '.', -1);

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha)
                break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> ConnectFourAIPlayer::choose_move()
{
    const bgf::Board<char> *base_ptr = this->get_board_ptr();
    const ConnectFourBoard *current = dynamic_cast<const ConnectFourBoard *>(base_ptr);
    if (!current)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves = current->get_valid_moves(this->symbol);
    if (moves.empty())
        return std::nullopt;

    auto cloned_ptr = current->clone();
    ConnectFourBoard *sim = dynamic_cast<ConnectFourBoard *>(cloned_ptr.get());
    if (!sim)
        return moves.front();

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    const int search_depth = 5;
    for (const auto &m : moves)
    {
        int r = m.get_x();
        int c = m.get_y();
        sim->set_cell_direct(r, c, this->symbol, 1);
        int score = minimax(*sim, search_depth - 1,
                            std::numeric_limits<int>::min(),
                            std::numeric_limits<int>::max(),
                            false);
        sim->set_cell_direct(r, c, '.', -1);

        if (score > best_score)
        {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

ConnectFourUI::ConnectFourUI() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConnectFourUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; ++i)
    {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI)
        {
            players[i] = std::make_shared<ConnectFourAIPlayer>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else
        {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> ConnectFourUI::get_human_move(const bgf::Player<char> &player)
{
    int col;
    std::cout << player.get_name() << " [" << player.get_symbol()
              << "], enter column (0-6): ";
    if (!(std::cin >> col))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}
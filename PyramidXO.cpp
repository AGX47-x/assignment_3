#include "PyramidXO.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, ' ')
{
    board[0][2] = '.';

    board[1][1] = '.';
    board[1][2] = '.';
    board[1][3] = '.';

    for (int j = 0; j < 5; j++)
    {
        board[2][j] = '.';
    }
}

bool PyramidBoard::is_valid_cell(int x, int y) const
{
    if (x == 0 && y == 2)
        return true;
    if (x == 1 && y >= 1 && y <= 3)
        return true;
    if (x == 2 && y >= 0 && y <= 4)
        return true;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!is_valid_cell(x, y) || board[x][y] != '.')
        return false;

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!is_valid_cell(x, y) || board[x][y] == '.')
        return false;

    board[x][y] = '.';
    n_moves--;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    if (board[1][1] == s && board[1][2] == s && board[1][3] == s)
        return true;

    for (int c = 0; c <= 2; c++)
    {
        if (board[2][c] == s && board[2][c + 1] == s && board[2][c + 2] == s)
            return true;
    }

    if (board[0][2] == s && board[1][2] == s && board[2][2] == s)
        return true;

    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    if (board[0][2] == s && board[1][3] == s && board[2][4] == s)
        return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return make_unique<PyramidBoard>(*this);
}

vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < columns; j++)
        {
            if (board[i][j] == '.')
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

PyramidSmartPlayer::PyramidSmartPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
{
    opp_symbol = (symbol == 'X') ? 'O' : 'X';
}

bool PyramidSmartPlayer::has_three(const vector<vector<char>> &grid, char s) const
{
    if (grid[1][1] == s && grid[1][2] == s && grid[1][3] == s)
        return true;

    for (int c = 0; c <= 2; c++)
    {
        if (grid[2][c] == s && grid[2][c + 1] == s && grid[2][c + 2] == s)
            return true;
    }

    if (grid[0][2] == s && grid[1][2] == s && grid[2][2] == s)
        return true;

    if (grid[0][2] == s && grid[1][1] == s && grid[2][0] == s)
        return true;

    if (grid[0][2] == s && grid[1][3] == s && grid[2][4] == s)
        return true;

    return false;
}

bool PyramidSmartPlayer::is_full(const vector<vector<char>> &grid) const
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (grid[i][j] == '.')
                return false;
        }
    }
    return true;
}

int PyramidSmartPlayer::minimax(vector<vector<char>> &grid, int depth, bool is_max, int alpha, int beta) const
{
    if (has_three(grid, symbol))
        return 10 - depth;
    if (has_three(grid, opp_symbol))
        return -10 + depth;
    if (is_full(grid))
        return 0;

    if (is_max)
    {
        int best = numeric_limits<int>::min();
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (grid[i][j] == '.')
                {
                    grid[i][j] = symbol;
                    int val = minimax(grid, depth + 1, false, alpha, beta);
                    grid[i][j] = '.';

                    best = max(best, val);
                    alpha = max(alpha, best);
                    if (beta <= alpha)
                        return best;
                }
            }
        }
        return best;
    }
    else
    {
        int best = numeric_limits<int>::max();
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (grid[i][j] == '.')
                {
                    grid[i][j] = opp_symbol;
                    int val = minimax(grid, depth + 1, true, alpha, beta);
                    grid[i][j] = '.';

                    best = min(best, val);
                    beta = min(beta, best);
                    if (beta <= alpha)
                        return best;
                }
            }
        }
        return best;
    }
}

optional<bgf::Move<char>> PyramidSmartPlayer::choose_move()
{
    const bgf::Board<char> *b = get_board_ptr();
    if (!b)
        return nullopt;

    auto grid = b->get_board_matrix();
    int best_score = numeric_limits<int>::min();
    int best_r = -1;
    int best_c = -1;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (grid[i][j] == '.')
            {
                grid[i][j] = symbol;
                int score = minimax(grid, 0, false, numeric_limits<int>::min(), numeric_limits<int>::max());
                grid[i][j] = '.';

                if (score > best_score)
                {
                    best_score = score;
                    best_r = i;
                    best_c = j;
                }
            }
        }
    }

    if (best_r == -1)
        return nullopt;

    return bgf::Move<char>(best_r, best_c, symbol);
}

PyramidUI::PyramidUI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row (0 to 2) and col (0 to 4): ";

    while (!(cin >> x >> y))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter row and col: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

array<shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;
    string labels[2] = {"Player X", "Player O"};
    char symbols[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++)
    {
        string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::AI)
        {
            players[i] = make_shared<PyramidSmartPlayer>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else
        {
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}
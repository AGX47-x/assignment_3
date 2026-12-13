#include "FourByFourXO.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, '.')
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char> &move)
{
    if (!move.has_origin())
        return false;

    int fx = move.get_origin()->first;
    int fy = move.get_origin()->second;
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty))
        return false;

    if (board[fx][fy] != sym || board[tx][ty] != '.')
        return false;

    if (abs(tx - fx) + abs(ty - fy) != 1)
        return false;

    board[fx][fy] = '.';
    board[tx][ty] = sym;
    n_moves++;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char> &move)
{
    if (!move.has_origin())
        return false;

    int fx = move.get_origin()->first;
    int fy = move.get_origin()->second;
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(fx, fy) || !in_bounds(tx, ty))
        return false;

    if (board[tx][ty] != sym || board[fx][fy] != '.')
        return false;

    board[tx][ty] = '.';
    board[fx][fy] = sym;
    n_moves--;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c <= 1; c++)
        {
            if (board[r][c] == s && board[r][c + 1] == s && board[r][c + 2] == s)
                return true;
        }
    }

    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r <= 1; r++)
        {
            if (board[r][c] == s && board[r + 1][c] == s && board[r + 2][c] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 0; c <= 1; c++)
        {
            if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 2; c < 4; c++)
        {
            if (board[r][c] == s && board[r + 1][c - 1] == s && board[r + 2][c - 2] == s)
                return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char> &player) const
{
    if (is_win(player))
        return false;

    return get_valid_moves(player.get_symbol()).empty() || n_moves >= 100;
}

unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const
{
    return make_unique<FourByFourBoard>(*this);
}

vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (board[r][c] == symbol)
            {
                for (int k = 0; k < 4; k++)
                {
                    int nr = r + dr[k];
                    int nc = c + dc[k];
                    if (in_bounds(nr, nc) && board[nr][nc] == '.')
                    {
                        moves.push_back(bgf::Move<char>(nr, nc, symbol, make_pair(r, c)));
                    }
                }
            }
        }
    }
    return moves;
}

FourByFourSmartPlayer::FourByFourSmartPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI)
{
    opp_symbol = (symbol == 'X') ? 'O' : 'X';
}

bool FourByFourSmartPlayer::has_three(const vector<vector<char>> &grid, char s) const
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c <= 1; c++)
        {
            if (grid[r][c] == s && grid[r][c + 1] == s && grid[r][c + 2] == s)
                return true;
        }
    }

    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r <= 1; r++)
        {
            if (grid[r][c] == s && grid[r + 1][c] == s && grid[r + 2][c] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 0; c <= 1; c++)
        {
            if (grid[r][c] == s && grid[r + 1][c + 1] == s && grid[r + 2][c + 2] == s)
                return true;
        }
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 2; c < 4; c++)
        {
            if (grid[r][c] == s && grid[r + 1][c - 1] == s && grid[r + 2][c - 2] == s)
                return true;
        }
    }

    return false;
}

int FourByFourSmartPlayer::evaluate(const vector<vector<char>> &grid) const
{
    int score = 0;

    auto score_window = [&](char a, char b, char c)
    {
        int ai_cnt = (a == symbol) + (b == symbol) + (c == symbol);
        int opp_cnt = (a == opp_symbol) + (b == opp_symbol) + (c == opp_symbol);
        int empty_cnt = (a == '.') + (b == '.') + (c == '.');

        if (ai_cnt == 2 && empty_cnt == 1)
            score += 5;
        if (opp_cnt == 2 && empty_cnt == 1)
            score -= 5;
    };

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c <= 1; c++)
            score_window(grid[r][c], grid[r][c + 1], grid[r][c + 2]);
    }

    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r <= 1; r++)
            score_window(grid[r][c], grid[r + 1][c], grid[r + 2][c]);
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 0; c <= 1; c++)
            score_window(grid[r][c], grid[r + 1][c + 1], grid[r + 2][c + 2]);
    }

    for (int r = 0; r <= 1; r++)
    {
        for (int c = 2; c < 4; c++)
            score_window(grid[r][c], grid[r + 1][c - 1], grid[r + 2][c - 2]);
    }

    return score;
}

int FourByFourSmartPlayer::minimax(vector<vector<char>> &grid, int depth, bool is_max, int alpha, int beta) const
{
    if (has_three(grid, symbol))
        return 100 - depth;
    if (has_three(grid, opp_symbol))
        return -100 + depth;
    if (depth >= 5)
        return evaluate(grid);

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    char cur = is_max ? symbol : opp_symbol;

    if (is_max)
    {
        int best = numeric_limits<int>::min();
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                if (grid[r][c] == cur)
                {
                    for (int k = 0; k < 4; k++)
                    {
                        int nr = r + dr[k];
                        int nc = c + dc[k];
                        if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4 && grid[nr][nc] == '.')
                        {
                            grid[r][c] = '.';
                            grid[nr][nc] = cur;
                            int val = minimax(grid, depth + 1, false, alpha, beta);
                            grid[nr][nc] = '.';
                            grid[r][c] = cur;

                            best = max(best, val);
                            alpha = max(alpha, best);
                            if (beta <= alpha)
                                return best;
                        }
                    }
                }
            }
        }
        return (best == numeric_limits<int>::min()) ? 0 : best;
    }
    else
    {
        int best = numeric_limits<int>::max();
        for (int r = 0; r < 4; r++)
        {
            for (int c = 0; c < 4; c++)
            {
                if (grid[r][c] == cur)
                {
                    for (int k = 0; k < 4; k++)
                    {
                        int nr = r + dr[k];
                        int nc = c + dc[k];
                        if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4 && grid[nr][nc] == '.')
                        {
                            grid[r][c] = '.';
                            grid[nr][nc] = cur;
                            int val = minimax(grid, depth + 1, true, alpha, beta);
                            grid[nr][nc] = '.';
                            grid[r][c] = cur;

                            best = min(best, val);
                            beta = min(beta, best);
                            if (beta <= alpha)
                                return best;
                        }
                    }
                }
            }
        }
        return (best == numeric_limits<int>::max()) ? 0 : best;
    }
}

optional<bgf::Move<char>> FourByFourSmartPlayer::choose_move()
{
    const bgf::Board<char> *b = get_board_ptr();
    if (!b)
        return nullopt;

    auto grid = b->get_board_matrix();
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int best_score = numeric_limits<int>::min();
    int best_fx = -1, best_fy = -1, best_tx = -1, best_ty = -1;

    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (grid[r][c] == symbol)
            {
                for (int k = 0; k < 4; k++)
                {
                    int nr = r + dr[k];
                    int nc = c + dc[k];
                    if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4 && grid[nr][nc] == '.')
                    {
                        grid[r][c] = '.';
                        grid[nr][nc] = symbol;
                        int score = minimax(grid, 0, false, numeric_limits<int>::min(), numeric_limits<int>::max());
                        grid[nr][nc] = '.';
                        grid[r][c] = symbol;

                        if (score > best_score)
                        {
                            best_score = score;
                            best_fx = r;
                            best_fy = c;
                            best_tx = nr;
                            best_ty = nc;
                        }
                    }
                }
            }
        }
    }

    if (best_fx == -1)
        return nullopt;

    return bgf::Move<char>(best_tx, best_ty, symbol, make_pair(best_fx, best_fy));
}

FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char> &player)
{
    int fx, fy, tx, ty;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter from_x from_y to_x to_y (0 to 3): ";

    while (!(cin >> fx >> fy >> tx >> ty))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter 4 numbers (0 to 3): ";
    }

    return bgf::Move<char>(tx, ty, player.get_symbol(), make_pair(fx, fy));
}

array<shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players()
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
            players[i] = make_shared<FourByFourSmartPlayer>(name, symbols[i]);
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
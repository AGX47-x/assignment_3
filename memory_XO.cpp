#include "memory_XO.h"
#include <iostream>
#include <limits>

using namespace std;

static constexpr char BLANK = ' ';
static constexpr char HIDDEN = '?';

memoryXO::memoryXO() : bgf::Board<char>(3, 3, BLANK) {}

bool memoryXO::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
    {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool memoryXO::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool memoryXO::is_win(const bgf::Player<char> &player) const
{
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s))
        {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool memoryXO::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

unique_ptr<bgf::Board<char>> memoryXO::clone() const
{
    return make_unique<memoryXO>(*this);
}

vector<bgf::Move<char>> memoryXO::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

vector<vector<char>> memoryXO::get_display_matrix() const
{
    vector<vector<char>> display = board;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (display[i][j] != BLANK)
            {
                display[i][j] = HIDDEN;
            }
        }
    }
    return display;
}

memoryUI::memoryUI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> memoryUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    cout << "\n"
         << player.get_name() << " (" << player.get_symbol()
         << "), enter x and y (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}

array<shared_ptr<bgf::Player<char>>, 2> memoryUI::setup_players()
{
    auto create_player = [this](const string &label, char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}
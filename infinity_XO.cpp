#include "infinity_XO.h"
#include <bits/stdc++.h>
static constexpr char BLANK = ' ';
infinityXO::infinityXO() : bgf::Board<char>(3, 3, BLANK) {};
bool infinityXO::update_board(const bgf::Move<char> &move)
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
    if (sym == 'X')
    {
        q_X.push({x, y});
    }
    else if (sym == 'O')
    {
        q_O.push({x, y});
    }
    if (q_X.size() > 3)
    {
        int old_x = q_X.front().first;
        int old_y = q_X.front().second;
        board[old_x][old_y] = BLANK;
        q_X.pop();
    }
    if (q_O.size() > 3)
    {
        int old_x = q_O.front().first;
        int old_y = q_O.front().second;
        board[old_x][old_y] = BLANK;
        q_O.pop();
    }
    return true;
}
bool infinityXO::is_draw(const bgf::Player<char> &player) const
{
    (void)player;
    return false;
}
bool infinityXO::is_win(const bgf::Player<char> &player) const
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
std::unique_ptr<bgf::Board<char>> infinityXO::clone() const
{
    return std::make_unique<infinityXO>(*this);
}

std::vector<bgf::Move<char>> infinityXO::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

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

infinityConsole::infinityConsole() : bgf::ConsoleUI<char>(3) {};
std::optional<bgf::Move<char>> infinityConsole::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << "\n"
              << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
};
std::array<std::shared_ptr<bgf::Player<char>>, 2> infinityConsole::setup_players()
{
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type)
        {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')};
}

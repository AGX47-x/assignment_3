#include "SUS_XO.h"
#include <algorithm>
#include <cctype>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, '.') {}

int SUSBoard::get_p1_sus() const
{
    return p1_sus;
}

int SUSBoard::get_p2_sus() const
{
    return p2_sus;
}

bool SUSBoard::is_sus(char a, char b, char c) const
{
    return a == 'S' && b == 'U' && c == 'S';
}

int SUSBoard::new_sus_at(int r, int c) const
{
    int count = 0;

    if (is_sus(board[r][0], board[r][1], board[r][2]))
        count++;
    if (is_sus(board[0][c], board[1][c], board[2][c]))
        count++;
    if (r == c && is_sus(board[0][0], board[1][1], board[2][2]))
        count++;
    if (r + c == 2 && is_sus(board[0][2], board[1][1], board[2][0]))
        count++;

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(move.get_symbol()));

    if (!in_bounds(x, y) || board[x][y] != '.')
        return false;
    if (sym != 'S' && sym != 'U')
        return false;

    board[x][y] = sym;

    int gained = new_sus_at(x, y);
    if (n_moves % 2 == 0)
    {
        p1_sus += gained;
    }
    else
    {
        p2_sus += gained;
    }

    n_moves++;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == '.' || n_moves <= 0)
        return false;

    n_moves--;
    int lost = new_sus_at(x, y);
    if (n_moves % 2 == 0)
    {
        p1_sus -= lost;
    }
    else
    {
        p2_sus -= lost;
    }

    board[x][y] = '.';
    return true;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const
{
    return std::make_unique<SUSBoard>(*this);
}

bool SUSBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
        return false;
    if (player.get_symbol() == 'S')
        return p1_sus > p2_sus;
    return p2_sus > p1_sus;
}

bool SUSBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 9)
        return false;
    if (player.get_symbol() == 'S')
        return p1_sus < p2_sus;
    return p2_sus < p1_sus;
}

bool SUSBoard::is_draw(const bgf::Player<char> &) const
{
    return n_moves == 9 && p1_sus == p2_sus;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    char sym = static_cast<char>(std::toupper(symbol));

    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (board[i][j] == '.')
            {
                moves.emplace_back(i, j, sym);
            }
        }
    }
    return moves;
}

SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), static_cast<char>(std::toupper(symbol)), bgf::PlayerType::AI) {}

char SUSAIPlayer::opponent_symbol() const
{
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSAIPlayer::evaluate_board(const SUSBoard &b) const
{
    int p1 = b.get_p1_sus();
    int p2 = b.get_p2_sus();
    int my_sus = (this->symbol == 'S') ? p1 : p2;
    int opp_sus = (this->symbol == 'S') ? p2 : p1;
    return my_sus - opp_sus;
}

int SUSAIPlayer::minimax(SUSBoard &b, bool is_ai_turn, int depth) const
{
    if (b.get_n_moves() == 9 || depth == 0)
    {
        return evaluate_board(b);
    }

    char turn_sym = is_ai_turn ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(turn_sym);
    if (moves.empty())
    {
        return evaluate_board(b);
    }

    if (is_ai_turn)
    {
        int best = std::numeric_limits<int>::min();
        for (const auto &m : moves)
        {
            b.update_board(m);
            int score = minimax(b, false, depth - 1);
            b.undo_move(m);
            best = std::max(best, score);
        }
        return best;
    }
    else
    {
        int best = std::numeric_limits<int>::max();
        for (const auto &m : moves)
        {
            b.update_board(m);
            int score = minimax(b, true, depth - 1);
            b.undo_move(m);
            best = std::min(best, score);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> SUSAIPlayer::choose_move()
{
    const bgf::Board<char> *base_ptr = this->get_board_ptr();
    const SUSBoard *current_board = dynamic_cast<const SUSBoard *>(base_ptr);
    if (!current_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves = current_board->get_valid_moves(this->symbol);
    if (moves.empty())
        return std::nullopt;

    auto cloned_ptr = current_board->clone();
    SUSBoard *sim_board = dynamic_cast<SUSBoard *>(cloned_ptr.get());
    if (!sim_board)
        return moves.front();

    int best_score = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves.front();

    for (const auto &m : moves)
    {
        sim_board->update_board(m);
        int score = minimax(*sim_board, false, 6);
        sim_board->undo_move(m);

        if (score > best_score)
        {
            best_score = score;
            best_move = m;
        }
    }

    return best_move;
}

SUSConsoleUI::SUSConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char letters[2] = {'S', 'U'};

    for (int i = 0; i < 2; ++i)
    {
        std::string label = "Player " + std::to_string(i + 1) + " (" + letters[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::AI)
        {
            players[i] = std::make_shared<SUSAIPlayer>(name, letters[i]);
        }
        else if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, letters[i]);
        }
        else
        {
            players[i] = std::make_shared<bgf::Player<char>>(name, letters[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int r, c;
    std::cout << player.get_name() << " [" << player.get_symbol()
              << "], enter row (0-2) and col (0-2): ";
    if (!(std::cin >> r >> c))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
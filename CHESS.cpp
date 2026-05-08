/* 
Project : Chess Game in C++

Concepts Used
1. Encapsulation Private data members 
2. Inheritance Piece -> Pawn, etc 
3. Polymorphism Virtual functions for movement
4. Composition Board class contains Piece objects

*/

#include <iostream>
#include <conio.h>   
#include <windows.h> 

using namespace std;

// Directional keys for navigation
const int KEY_UP = 72;
const int KEY_DOWN = 80;
const int KEY_LEFT = 75;
const int KEY_RIGHT = 77;
const int KEY_ENTER = 13;
const int KEY_ESC = 27;

enum Color { WHITE, BLACK, NONE };

class Board;




class Piece {
protected:
    Color pieceColor;
    int row;
    int col;

public:
    Piece(Color c, int r, int c_pos) 
    {
        pieceColor = c;
        row = r;
        col = c_pos;
    }

    virtual ~Piece() {}


    Color GetColor() 
    {
        return pieceColor;
    }

    int GetRow() 
    {
        return row;
    }

    int GetCol() 
    {
        return col;
    }

    void SetPosition(int r, int c) 
    {
        row = r;
        col = c;
    }

   
    virtual bool IsValidMove(int toRow, int toCol, Board& board) = 0;
    virtual const char* GetSymbol() = 0;
    virtual char GetType() = 0;
};


class Board {
private:
    Piece* grid[8][8];

public:
    Board() 
    {
        for (int r = 0; r < 8; r++) 
        {
            for (int c = 0; c < 8; c++) 
            {
                grid[r][c] = NULL;
            }
        }
    }

    ~Board() {
        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                if (grid[r][c] != NULL) {
                    delete grid[r][c];
                }
            }
        }
    }

    Piece* GetPiece(int r, int c) 
    {
        if (r < 0 || r > 7 || c < 0 || c > 7) 
        {
            return NULL;
        }
        return grid[r][c];
    }

    void PlacePiece(Piece* p) 
    {
        grid[p->GetRow()][p->GetCol()] = p;
    }

    bool IsEmpty(int r, int c) 
    {
        return grid[r][c] == NULL;
    }

    bool IsEnemy(int r, int c, Color myColor) 
    {
        if (grid[r][c] != NULL && grid[r][c]->GetColor() != myColor) 
        {
            return true;
        }
        return false;
    }

    bool IsPathClear(int fromR, int fromC, int toR, int toC) 
    {
        int rStep = 0;
        int cStep = 0;

        if (toR > fromR) rStep = 1;
        else if (toR < fromR) rStep = -1;

        if (toC > fromC) cStep = 1;
        else if (toC < fromC) cStep = -1;

        int currR = fromR + rStep;
        int currC = fromC + cStep;

        while (currR != toR || currC != toC) 
        {
            if (grid[currR][currC] != NULL) 
            {
                return false;
            }
            currR += rStep;
            currC += cStep;
        }
        return true;
    }

    Piece* MovePiece(int fromR, int fromC, int toR, int toC) 
    {
        Piece* capturedPiece = grid[toR][toC];
        Piece* movingPiece = grid[fromR][fromC];

        grid[toR][toC] = movingPiece;
        grid[fromR][fromC] = NULL;

        movingPiece->SetPosition(toR, toC);
        return capturedPiece;
    }
};



class Pawn : public Piece 
{
public:
    Pawn(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override 
    { 
        return "♟"; 
    }
    char GetType() override 
    {
        return 'P'; 
    }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        int dir = (pieceColor == WHITE) ? -1 : 1;
        int startRow = (pieceColor == WHITE) ? 6 : 1;

        if (toC == col && toR == row + dir && board.IsEmpty(toR, toC)) 
        {
            return true;
        }
        if (toC == col && row == startRow && toR == row + 2 * dir && board.IsEmpty(row + dir, col) && board.IsEmpty(toR, toC)) 
        {
            return true;
        }
        if (toR == row + dir && (toC == col + 1 || toC == col - 1) && board.IsEnemy(toR, toC, pieceColor)) 
        {
            return true;
        }
        return false;
    }
};

class Rook : public Piece 
{
public:
    Rook(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override 
    {
        return "♜"; 
    }
    char GetType() override 
    {
        return 'R'; 
    }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        if (toR != row && toC != col) return false;
        if (!board.IsPathClear(row, col, toR, toC)) return false;
        if (!board.IsEmpty(toR, toC) && !board.IsEnemy(toR, toC, pieceColor)) return false;
        return true;
    }
};

class Knight : public Piece 
{
public:
    Knight(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override 
    {
        return "♞"; 
    }
    char GetType() override 
    {
        return 'N'; 
    }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        int rDiff = (toR > row) ? (toR - row) : (row - toR);
        int cDiff = (toC > col) ? (toC - col) : (col - toC);
        if (!((rDiff == 2 && cDiff == 1) || (rDiff == 1 && cDiff == 2))) return false;
        if (!board.IsEmpty(toR, toC) && !board.IsEnemy(toR, toC, pieceColor)) return false;
        return true;
    }
};

class Bishop : public Piece 
{
public:
    Bishop(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override { return "♝"; }
    char GetType() override { return 'B'; }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        int rDiff = (toR > row) ? (toR - row) : (row - toR);
        int cDiff = (toC > col) ? (toC - col) : (col - toC);
        if (rDiff != cDiff || rDiff == 0) return false;
        if (!board.IsPathClear(row, col, toR, toC)) return false;
        if (!board.IsEmpty(toR, toC) && !board.IsEnemy(toR, toC, pieceColor)) return false;
        return true;
    }
};

class Queen : public Piece 
{
public:
    Queen(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override 
    {
        return "♛"; 
    }
    char GetType() override 
    {
        return 'Q'; 
    }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        int rDiff = (toR > row) ? (toR - row) : (row - toR);
        int cDiff = (toC > col) ? (toC - col) : (col - toC);
        bool straight = (toR == row || toC == col);
        bool diagonal = (rDiff == cDiff && rDiff != 0);
        if (!straight && !diagonal) 
            return false;
        if (!board.IsPathClear(row, col, toR, toC)) 
            return false;
        if (!board.IsEmpty(toR, toC) && !board.IsEnemy(toR, toC, pieceColor)) 
            return false;
        return true;
    }
};

class King : public Piece {
public:
    King(Color c, int r, int col) : Piece(c, r, col) {}
    const char* GetSymbol() override 
    {
        return "♚"; 
    }
    char GetType() override 
    {
        return 'K'; 
    }

    bool IsValidMove(int toR, int toC, Board& board) override 
    {
        int rDiff = (toR > row) ? (toR - row) : (row - toR);
        int cDiff = (toC > col) ? (toC - col) : (col - toC);
        if (rDiff > 1 || cDiff > 1 || (rDiff == 0 && cDiff == 0)) 
            return false;
        if (!board.IsEmpty(toR, toC) && !board.IsEnemy(toR, toC, pieceColor)) 
            return false;
        return true;
    }
};

class Game {
private:
    Board board;
    Color currentTurn;
    bool gameOver;

    int cursorR, cursorC;
    int selR, selC;
    bool hasSelection;

 
    char statusMessage[100];

  
    const char* BG_GREY = "\033[100m";
    const char* BG_BLUE = "\033[104m";
    const char* BG_CURSOR = "\033[48;5;215m";
    const char* BG_SELECTED = "\033[48;5;46m";
    const char* FG_WHITE = "\033[97m";
    const char* FG_BLACK = "\033[30m";
    const char* RESET = "\033[0m";

    void SetMessage(const char* msg) 
    {
        int i = 0;
        while (msg[i] != '\0' && i < 99) 
        {
            statusMessage[i] = msg[i];
            i++;
        }
        statusMessage[i] = '\0';
    }

    void SetupBoard() {
        board.PlacePiece(new Rook(BLACK, 0, 0));
        board.PlacePiece(new Knight(BLACK, 0, 1));
        board.PlacePiece(new Bishop(BLACK, 0, 2));
        board.PlacePiece(new Queen(BLACK, 0, 3));
        board.PlacePiece(new King(BLACK, 0, 4));
        board.PlacePiece(new Bishop(BLACK, 0, 5));
        board.PlacePiece(new Knight(BLACK, 0, 6));
        board.PlacePiece(new Rook(BLACK, 0, 7));
        for (int c = 0; c < 8; c++) 
            board.PlacePiece(new Pawn(BLACK, 1, c));

        for (int c = 0; c < 8; c++) 
            board.PlacePiece(new Pawn(WHITE, 6, c));
        board.PlacePiece(new Rook(WHITE, 7, 0));
        board.PlacePiece(new Knight(WHITE, 7, 1));
        board.PlacePiece(new Bishop(WHITE, 7, 2));
        board.PlacePiece(new Queen(WHITE, 7, 3));
        board.PlacePiece(new King(WHITE, 7, 4));
        board.PlacePiece(new Bishop(WHITE, 7, 5));
        board.PlacePiece(new Knight(WHITE, 7, 6));
        board.PlacePiece(new Rook(WHITE, 7, 7));
    }

    void DrawBoard() {
        system("cls");
        cout << "\n   --> ";
        if (currentTurn == WHITE) cout << "WHITE'S TURN";
        else cout << "BLACK'S TURN";
        cout << " <--\n\n";

        cout << "      a    b    c    d    e    f    g    h\n";
        cout << "   +----+----+----+----+----+----+----+----+\n";

        for (int r = 0; r < 8; r++) {
            cout << " " << 8 - r << " |";
            for (int c = 0; c < 8; c++) 
            {
                const char* bg = RESET;
                if (r == cursorR && c == cursorC) bg = BG_CURSOR;
                else if (hasSelection && r == selR && c == selC) bg = BG_SELECTED;
                else if ((r + c) % 2 == 0) bg = BG_GREY;
                else bg = BG_BLUE;

                Piece* p = board.GetPiece(r, c);
                if (p == NULL) {
                    cout << bg << "    " << RESET << "|";
                }
                else {
                    const char* fg = (p->GetColor() == WHITE) ? FG_WHITE : FG_BLACK;
                    cout << bg << fg << " " << p->GetSymbol() << "  " << RESET << "|";
                }
            }
            cout << " " << 8 - r << "\n";
            cout << "   +----+----+----+----+----+----+----+----+\n";
        }
        cout << "      a    b    c    d    e    f    g    h\n";
        cout << "\n   Status: " << statusMessage << endl;
    }

public:
    Game() {
        currentTurn = WHITE;
        gameOver = false;
        cursorR = 7; cursorC = 4;
        selR = -1; selC = -1;
        hasSelection = false;
        SetMessage("Move cursor to select piece.");
        SetupBoard();
    }

    void Play() {
        while (!gameOver) 
        {
            DrawBoard();
            int ch = _getch();
            if (ch == 0 || ch == 224) 
            {
                ch = _getch();
                if (ch == KEY_UP && cursorR > 0) 
                    cursorR--;
                else if (ch == KEY_DOWN && cursorR < 7) 
                    cursorR++;
                else if (ch == KEY_LEFT && cursorC > 0) 
                    cursorC--;
                else if (ch == KEY_RIGHT && cursorC < 7) 
                    cursorC++;
            }
            else if (ch == KEY_ENTER) 
            {
                if (!hasSelection) 
                {
                    Piece* p = board.GetPiece(cursorR, cursorC);
                    if (p != NULL && p->GetColor() == currentTurn) 
                    {
                        hasSelection = true;
                        selR = cursorR; 
                        selC = cursorC;
                        SetMessage("Piece selected. Now move to target.");
                    }
                }
                else {
                    Piece* p = board.GetPiece(selR, selC);
                    if (p->IsValidMove(cursorR, cursorC, board)) 
                    {
                        Piece* captured = board.MovePiece(selR, selC, cursorR, cursorC);
                        if (captured != NULL && captured->GetType() == 'K') 
                        {
                            gameOver = true;
                        }
                        delete captured;
                        hasSelection = false;
                        currentTurn = (currentTurn == WHITE) ? BLACK : WHITE;
                        SetMessage("Move successful.");
                    }
                }
            }
            else if (ch == KEY_ESC) 
            {
                hasSelection = false;
                SetMessage("Action cancelled.");
            }
        }
        DrawBoard();
        cout << "\n   CHECKMATE! GAME OVER.\n";
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Game chess;
    chess.Play();
    cout << "\nPress any key to exit...";
    _getch();
    system("pause");
    return 0;
}
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

const int SIZE = 10;
const int BOMBS = 10;

vector<vector<int>> board(SIZE, vector<int>(SIZE, 0));
vector<vector<bool>> revealed(SIZE, vector<bool>(SIZE, false));

void printBoard() {
    cout << "    a   b   c   d   e   f   g   h   i   j" << endl;
    cout << "  -----------------------------------------" << endl;
    for (int i = 0; i < SIZE; ++i) {
        cout << i << " |";
        for (int j = 0; j < SIZE; ++j) {
            cout << " ";
            if (revealed[i][j]) {
                if (board[i][j] == -1) {
                    cout << "*";
                } else if(board[i][j] == -2) {
                    cout << "#";
                } else {
                    cout << board[i][j];
                }
            } else {
                cout << ".";
            }
            cout << " |";
        }
        cout << endl;
        cout << "  -----------------------------------------" << endl;
    }
}

void placeBombs() {
    srand(time(nullptr));
    int bombsPlaced = 0;
    while (bombsPlaced < BOMBS) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;
        if (board[row][col] != -1) {
            board[row][col] = -1;
            bombsPlaced++;
        }
    }
}

int countAdjacentBombs(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int newRow = row + i;
            int newCol = col + j;
            if (newRow >= 0 && newRow < SIZE && newCol >= 0 && newCol < SIZE) {
                if (!(i == 0 && j == 0) && board[newRow][newCol] == -1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void revealZeros(int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || revealed[row][col]) {
        return;
    }
    revealed[row][col] = true;
    if (board[row][col] == 0) {
        for (int i = -1; i <= 1; ++i) {
            for (int j = -1; j <= 1; ++j) {
                revealZeros(row + i, col + j);
            }
        }
    }
}

void revealAllBombs() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == -1) {
                revealed[i][j] = true;
            }
        }
    }
}

int main() {
    placeBombs();
    int menu, playgame;
    char col;
    int row;
    int remainingBombs = 10;
    do {
        cout << "Please enter 1.play the game or 2.exit: ";
        cin >> menu;
        switch (menu) {
            case 1:
                printBoard();
                cout << "Please enter 1.choose a cell or 2.place a flag: ";
                cin >> playgame;
                switch (playgame) {
                    case 1:
                        cout << "Enter the row (0-9) and column (a-j) to select a cell: ";
                        cin >> row >> col;
                        break;
                    case 2:
                        cout << "Enter the row (0-9) and column (a-j) to place a flag: ";
                        cin >> row >> col;
                        if (revealed[row][col - 'a'] || board[row][col - 'a'] == -2) {
                            cout << "Cell already revealed or flagged. Choose another option." << endl;
                            continue;
                        }
                        if (board[row][col - 'a'] == -1) {
                        remainingBombs--;
                        }
                        board[row][col - 'a'] = -2;
                        cout <<"Remaining bombs : " <<remainingBombs <<endl;
                        if (remainingBombs == 0) {
                            cout << "YOU WIN THE GAME!" << endl;
                            printBoard();
                            return 0;
                        }
                        break;
                    default:
                        cout << "Invalid option. Please enter 1 or 2." << endl;
                        continue;
                }
                if (board[row][col - 'a'] == -1) {
                    cout << "YOU LOST THE GAME." << endl;
                    revealAllBombs();
                    printBoard();
                    break;
                } else {
                    if (playgame == 1) {
                        int bombsNearby = countAdjacentBombs(row, col - 'a');
                        cout << "Number of bombs nearby: " << bombsNearby << endl;
                        board[row][col - 'a'] = bombsNearby;
                        revealed[row][col - 'a'] = true;
                        if (bombsNearby == 0) {
                            revealZeros(row, col - 'a');
                            board[row][col - 'a'] = bombsNearby;
                        }
                    } else {
                        revealed[row][col - 'a'] = true;
                    }
                }
                break;
            case 2:
                return 0;
            default:
                cout << "Invalid option. Please enter 1 or 2." << endl;
                continue;
                }
    } while (board[row][col - 'a'] != -1);
    return 0;
}

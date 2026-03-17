#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

const int rows = 10;
const int cols = 10;

char board[rows][cols];
char mineboard[rows][cols];

int mines = 10;
int flags;
int lives = 3;
string rollno;

void initboard() {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            board[i][j] = '*';
            mineboard[i][j] = '0';
        }
}

void placemines() {
    int count = 0;
    while (count < mines) {
        int r = rand() % rows;
        int c = rand() % cols;
        if (mineboard[r][c] != 'M') {
            mineboard[r][c] = 'M';
            count++;
        }
    }
}

int countmines(int r, int c) {
    int count = 0;
    for (int i = r - 1; i <= r + 1; i++)
        for (int j = c - 1; j <= c + 1; j++)
            if (i >= 0 && i < rows && j >= 0 && j < cols)
                if (mineboard[i][j] == 'M')
                    count++;
    return count;
}

void openarea(int r, int c) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    if (board[r][c] != '*') return;

    int count = countmines(r, c);
    board[r][c] = char(count + '0');

    if (count == 0) {
        openarea(r - 1, c);
        openarea(r + 1, c);
        openarea(r, c - 1);
        openarea(r, c + 1);
    }
}

void display() {
    cout << "\n   ";
    for (int i = 0; i < cols; i++) cout << i << " ";
    cout << endl;
    for (int i = 0; i < rows; i++) {
        cout << i << "  ";
        for (int j = 0; j < cols; j++)
            cout << board[i][j] << " ";
        cout << endl;
    }
    cout << "Flags left: " << flags << " | Lives: " << lives << endl;
}

void reveal() {
    cout << "\nFinal Board:\n\n   ";
    for (int i = 0; i < cols; i++) cout << i << " ";
    cout << endl;
    for (int i = 0; i < rows; i++) {
        cout << i << "  ";
        for (int j = 0; j < cols; j++) {
            if (mineboard[i][j] == 'M') cout << "M ";
            else cout << countmines(i, j) << " ";
        }
        cout << endl;
    }
}

void savescore(int score) {
    ofstream file("scores.txt", ios::app);
    file << rollno << " " << score << endl;
}

void showscores() {
    ifstream file("scores.txt");
    cout << "\n===== LEADERBOARD =====\n";
    string r;
    int s;
    while (file >> r >> s)
        cout << r << "  " << s << endl;
}

bool checkwin() {
    int opened = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (board[i][j] != '*' && board[i][j] != 'F')
                opened++;
    return opened == (rows * cols - mines);
}

void playgame() {
    int r, c;
    char choice;
    int score = 0;

    while (true) {
        display();
        cout << "1. Open cell\n2. Place/Remove flag\nChoose: ";
        cin >> choice;
        cout << "Enter row and column: ";
        cin >> r >> c;

        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "Invalid input!\n";
            continue;
        }

        if (choice == '1') {
            if (mineboard[r][c] == 'M') {
                lives--;
                cout << "\nYou hit a mine! Lives left: " << lives << endl;
                if (lives == 0) {
                    cout << "\nGame Over! No lives left.\n";
                    reveal();
                    savescore(score);
                    break;
                }
                board[r][c] = 'X'; 
                continue; 
            }
            openarea(r, c);
            score++;
        }
        else if (choice == '2') {
            if (board[r][c] == '*' && flags > 0) { board[r][c] = 'F'; flags--; }
            else if (board[r][c] == 'F') { board[r][c] = '*'; flags++; }
        }

        if (checkwin()) {
            display();
            cout << "\nCongratulations! You Win!\n";
            reveal();
            savescore(score);
            break;
        }
    }
}

int main() {
    cout << "===== MINESWEEPER =====\n";
    cout << "Enter Roll Number: ";
    cin >> rollno;

    int choice;

    while (true) {
        cout << "\n1. Play Game\n2. View Leaderboard\n3. Quit\nChoose: ";
        cin >> choice;

        if (choice == 2) {
            showscores();
        }
        else if (choice == 3) {
            cout << "Exiting game. Goodbye!\n";
            break;
        }
        else if (choice == 1) {
            cout << "\nSelect Difficulty\n1. Easy (10 mines)\n2. Medium (20 mines)\n3. Hard (30 mines)\nChoose: ";
            cin >> choice;

            if (choice == 1) mines = 10;
            else if (choice == 2) mines = 20;
            else if (choice == 3) mines = 30;
            else mines = 10;

            flags = mines;
            lives = 3; 
            initboard();
            placemines();
            playgame();
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
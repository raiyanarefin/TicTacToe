#include <iostream>
using namespace std;

// Global variables to keep track of the board, current player, and their marker
char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
int current_player;
char current_marker;

// Function to print the Tic Tac Toe board
void drawBoard() {
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << endl;
    cout << "---|---|---" << endl;
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << endl;
}

// Function to place the player's marker on the given slot
bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    // Check if the slot is not already occupied by 'X' or 'O' (or '0')
    if (board[row][col] != 'X' && board[row][col] != 'O' && board[row][col] != '0') {
        board[row][col] = current_marker;
        return true;
    } else {
        return false;
    }
}

// Function to check if a player has won the game
int winner() {
    for (int i = 0; i < 3; i++) {
        // Checking the rows
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return current_player;
        }
        // Checking the columns
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return current_player;
        }
    }
    // Checking the diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return current_player;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return current_player;
    }

    return 0; // Return 0 if there is no winner yet
}

// Function to switch the turns and the markers between Player 1 and Player 2
void swap_player_and_marker() {
    if (current_marker == 'X') {
        current_marker = 'O'; // Swaps to 'O' or '0'
    } else {
        current_marker = 'X';
    }

    if (current_player == 1) {
        current_player = 2;
    } else {
        current_player = 1;
    }
}

// Main game logic function
void game() {
    cout << "Player 1, choose your marker (X or 0): ";
    char marker_p1;
    cin >> marker_p1;

    current_player = 1;
    current_marker = marker_p1;

    drawBoard();

    int player_won = 0;

    for (int i = 0; i < 9; i++) {
        cout << "It's player " << current_player << "'s turn. Enter your slot: ";
        int slot;
        cin >> slot;

        // Validating the slot input
        if (slot < 1 || slot > 9) {
            cout << "That is not a valid slot! Try again." << endl;
            i--; // Decrement the loop counter to give the player another try
            continue;
        }

        // Trying to place the marker
        if (!placeMarker(slot)) {
            cout << "That slot is already occupied! Try again." << endl;
            i--; // Decrement the loop counter to give the player another try
            continue;
        }

        drawBoard();
        player_won = winner();

        if (player_won == 1) {
            cout << "Player 1 Wins!" << endl;
            break;
        } else if (player_won == 2) {
            cout << "Player 2 Wins!" << endl;
            break;
        }

        swap_player_and_marker();
    }

    // Checking for a tie
    if (player_won == 0) {
        cout << "That is a tie game!" << endl;
    }
}

int main() {
    game();
    return 0;
}

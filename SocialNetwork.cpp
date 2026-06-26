#include <iostream>
#include <ctime>
#include <fstream>
#include <string>
#include <iomanip>
#include <windows.h>
using namespace std;

const int NUM_COLORS = 4;
const int NUM_TYPES = 15;
const int NUM_PLAYERS = 2;
const int INITIAL_HAND_SIZE = 7;
const int MAX_HAND_SIZE = 50;
const int DECK_SIZE = 108;

// Arrays to store color and card type names
const string COLOR_NAMES[] = { "Red", "Green", "Yellow", "Blue", "Wild" };
const string CARD_NAMES[] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9","S", "R", "D", "W", "W4" };

// Global variables for game state
int discardPile[2];
int playerHands[NUM_PLAYERS][MAX_HAND_SIZE][2];
int handSizes[NUM_PLAYERS];
bool isUnoRequired[NUM_PLAYERS];
int playerWins[NUM_PLAYERS];


void initializeDeck(int deck[][2]);  // Function to initialize the deck
void shuffleDeck(int deck[][2]);  // Function to shuffle the deck
void dealCards(int deck[][2], int&);  // Function to deal initial cards to players
bool isValidPlay(int playerCard[], int topCard[]);  // Function to check if a player's card is valid to play
void handleSpecialCard(int, int, int deck[][2], int&);  // Function to handle special cards like Skip, Reverse, Draw Two, Wild, Wild Draw Four
void saveLoadGameResult(const string&, bool);  // Function to save or load the game result to/from a file
void printPlayerHand(int);  // Function to print player's hand
void Swap(int&, int&);  // Function to swap 2 cards
void setBackgroundColor(int);  // Function to set background color for console output
void resetColor();  // Function to reset color to default
int isNumber(char);  // Function to check if a character is a number
string cardToString(int, int);  // Function to convert a card to its string representation
void printCard(int, int);  // Function to print a card with color
void printCardMul(int, int);  // Function to print multiple cards (currently empty implementation)
void displayTitle();  // Function to display the title of the game
void displayMenu();  // Function to display the main menu
void clearScreen();  // Function to clear the screen (platform-specific)
void playGame(int deck[][2], int&);  // Function to handle the gameplay logic
int main();  // Main function to run the game
void UpdateDiscardPile(int color, int type);
void PrintBoard();
void playTurn(int currentPlayer, int deck[][2], int& deckIndex);
bool callUno(int currentPlayer);


int main() {
    int deck[DECK_SIZE][2];
    int deckIndex = 0;

    // Load previous game results
    saveLoadGameResult("uno_results.txt", false);

    while (true) {
        displayTitle();
        displayMenu();

        int choice;
        cin >> choice;

        if (choice == 1)
        {
            // Initialize new game
            initializeDeck(deck);
            shuffleDeck(deck);
            deckIndex = 0;
            dealCards(deck, deckIndex);

            // Play game
            playGame(deck, deckIndex);

            // Save results after game
            saveLoadGameResult("uno_results.txt", true);
        }
        else if (choice == 2)
        {
            cout << "\n=== Game Statistics ===" << endl;
            cout << "Player 1 wins: " << playerWins[0] << endl;
            cout << "Player 2 wins: " << playerWins[1] << endl;
        }
        else if (choice == 3)
        {
            cout << "\nThanks for playing UNO!" << endl;
            return 0;
        }
        else
        {
            cout << "Invalid choice! Please try again." << endl;
        }
    }
}

//Function to swap 2 cards
void Swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void setBackgroundColor(int color) {
    int normalizedColor = (color >> 4) & 0x0F; // Extract the higher nibble
    switch (normalizedColor) {  // Use normalizedColor instead of color
    case 0: // Red background
        cout << "\033[41m\033[30m"; // Red background, Black text
        break;
    case 1: // Green background
        cout << "\033[42m\033[30m"; // Green background, Black text
        break;
    case 2: // Yellow background
        cout << "\033[43m\033[30m"; // Yellow background, Black text
        break;
    case 3: // Blue background
        cout << "\033[44m\033[30m"; // Blue background, Black text
        break;
    default: // Wild (Magenta background)
        cout << "\033[45m\033[30m"; // Magenta background, Black text
        break;
    }
}
void resetColor() {
    cout << "\033[0m"; // Reset to default color
}

//To check weather its a number or not
int isNumber(char ch) {
    return (ch >= '0' && ch <= '9');
}

// Function to convert card to string representation
string cardToString(int color, int type) {
    if (color == 4) { // Wild card
        return CARD_NAMES[type];
    }
    return CARD_NAMES[type];
}

// Function to print a card with color
void printCard(int color, int type) {
    int Color = (color << 4); // Shift the color to set it as the background color (higher nibble)
    string cardStr = cardToString(color, type);

    cout << endl << "          ";
    setBackgroundColor(Color);  // background color
    cout << " ----- ";
    resetColor();
    cout << endl << "          ";

    setBackgroundColor(Color);
    cout << "|     |";
    resetColor();
    cout << endl << "          ";

    setBackgroundColor(Color);
    cout << "| " << setw(2) << cardStr << "  |";
    resetColor();
    cout << endl << "          ";

    setBackgroundColor(Color);
    cout << "|     |";
    resetColor();
    cout << endl << "          ";

    setBackgroundColor(Color);
    cout << " ----- ";
    resetColor();
    cout << endl;
}

void printCardMul(int color, int type) {
    int Color = (color << 4); // Shift the color to set it as the background color (higher nibble)
    string cardStr = cardToString(color, type);

    for (int i = 0; i < 4; i++)
    {
        /* code */
    }

}

void printPlayerHand(int player) {
    cout << "\nPlayer " << player + 1 << "'s hand:" << endl;
    cout << "----------------------------------------" << endl;

    const int linesPerCard = 5;
    const int MAX_CARDS = 52;
    string cardLines[linesPerCard][MAX_CARDS];  // Store the text
    int cardColors[MAX_CARDS];  // Store the colors separately

    // Generate card strings
    for (int i = 0; i < handSizes[player]; i++) {
        int color = playerHands[player][i][0];
        int type = playerHands[player][i][1];
        string cardStr = cardToString(color, type);

        // Store color
        cardColors[i] = color;

        // Store card lines
        cardLines[0][i] = " ----- ";
        cardLines[1][i] = "|     |";
        // Adjust spacing based on card text length
        cardLines[2][i] = "|  " + cardStr + (cardStr.length() == 1 ? "  |" : " |");
        cardLines[3][i] = "|     |";
        cardLines[4][i] = " ----- ";
    }
    // Print each row
    for (int line = 0; line < linesPerCard; ++line) {
        for (int card = 0; card < handSizes[player]; ++card) {
            int Color = (cardColors[card] << 4);
            setBackgroundColor(Color);
            cout << cardLines[line][card];
            resetColor();
            cout << "  "; // Space between cards
        }
        cout << endl;
    }

    cout << "----------------------------------------" << endl;
}
//Function to initialize the deck
void initializeDeck(int deck[][2]) {
    int cardIndex = 0;

    // Add number cards (0-9)
    for (int color = 0; color < NUM_COLORS; color++) {
        // One zero card per color
        deck[cardIndex][0] = color;
        deck[cardIndex][1] = 0;
        cardIndex++;

        // Two of each number 1-9
        for (int num = 1; num <= 9; num++) {
            for (int copies = 0; copies < 2; copies++) {
                deck[cardIndex][0] = color;
                deck[cardIndex][1] = num;
                cardIndex++;
            }
        }

        // Two of each special card (Skip, Reverse, Draw Two)
        for (int special = 10; special <= 12; special++) {
            for (int copies = 0; copies < 2; copies++) {
                deck[cardIndex][0] = color;
                deck[cardIndex][1] = special;
                cardIndex++;
            }
        }
    }

    // Add Wild cards and Wild Draw Four (4 each)
    for (int wild = 13; wild <= 14; wild++) {
        for (int copies = 0; copies < 4; copies++) {
            deck[cardIndex][0] = 4;  // Wild cards have color 4
            deck[cardIndex][1] = wild;
            cardIndex++;
        }
    }
}

//Function to shuffle cards in deck
void shuffleDeck(int deck[][2]) {
    srand(static_cast<unsigned int>(time(0)));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Swap(deck[i][0], deck[j][0]);
        Swap(deck[i][1], deck[j][1]);
    }
}

// Modify the dealCards function to handle initial non-special card
void dealCards(int deck[][2], int& deckIndex) {
    // Reset game state
    for (int i = 0; i < NUM_PLAYERS; i++) {
        handSizes[i] = 0;
        isUnoRequired[i] = false;
    }

    // Deal initial cards
    for (int player = 0; player < NUM_PLAYERS; player++) {
        for (int card = 0; card < INITIAL_HAND_SIZE; card++) {
            playerHands[player][card][0] = deck[deckIndex][0];
            playerHands[player][card][1] = deck[deckIndex][1];
            handSizes[player]++;
            deckIndex++;
        }
    }

    // Set initial discard pile card (ensure it's not a Wild card or special card)
    while (deck[deckIndex][0] == 4 || deck[deckIndex][1] >= 10) { // If it's a Wild card or special card
        deckIndex++; // Skip it
        if (deckIndex >= DECK_SIZE) {
            deckIndex = 0; // Reset if we reach the end
            shuffleDeck(deck);
        }
    }
    discardPile[0] = deck[deckIndex][0];
    discardPile[1] = deck[deckIndex][1];
    deckIndex++;
}

bool isValidPlay(int playerCard[], int topCard[]) {
    return (playerCard[0] == topCard[0] ||           // Same color
        playerCard[1] == topCard[1] ||           // Same number/type
        playerCard[0] == 4 ||                    // Wild card
        topCard[0] == 4);                        // Top card is wild
}

bool isNextPlayerSkipped = false;

void handleSpecialCard(int specialCardType, int currentPlayer, int deck[][2], int& deckIndex) {
    int nextPlayer = (currentPlayer + 1) % NUM_PLAYERS;

    switch (specialCardType) {
    case 10: // Skip
        cout << "Player " << nextPlayer + 1 << " is skipped!" << endl;
        isNextPlayerSkipped = true;  // Set skip flag
        break;

    case 11: // Reverse
        cout << "Direction reversed (but with 2 players, it's the same as Skip)" << endl;
        isNextPlayerSkipped = true;  // In 2 player game, reverse acts as skip
        break;

    case 12: // Draw Two
        cout << "Player " << nextPlayer + 1 << " must draw 2 cards!" << endl;
        for (int i = 0; i < 2; i++) {
            if (deckIndex >= DECK_SIZE) {
                deckIndex = 0;
                shuffleDeck(deck);
            }
            playerHands[nextPlayer][handSizes[nextPlayer]][0] = deck[deckIndex][0];
            playerHands[nextPlayer][handSizes[nextPlayer]][1] = deck[deckIndex][1];
            handSizes[nextPlayer]++;
            deckIndex++;
        }
        isNextPlayerSkipped = true;  // Skip their turn after drawing
        break;

    case 14: // Wild Draw Four
        cout << "Player " << nextPlayer + 1 << " must draw 4 cards!" << endl;
        for (int i = 0; i < 4; i++) {
            if (deckIndex >= DECK_SIZE) {
                deckIndex = 0;
                shuffleDeck(deck);
            }
            playerHands[nextPlayer][handSizes[nextPlayer]][0] = deck[deckIndex][0];
            playerHands[nextPlayer][handSizes[nextPlayer]][1] = deck[deckIndex][1];
            handSizes[nextPlayer]++;
            deckIndex++;
        }
        isNextPlayerSkipped = true;  // Skip their turn after drawing
        // Fallthrough to color selection

    case 13: // Wild
        cout << "Choose new color:" << endl;
        for (int i = 0; i < 4; i++) {
            cout << i + 1 << ". " << COLOR_NAMES[i] << endl;
        }
        int colorChoice;
        do {
            cout << "Enter choice (1-4): ";
            cin >> colorChoice;
        } while (colorChoice < 1 || colorChoice > 4);

        discardPile[0] = colorChoice - 1;
        cout << "Color changed to " << COLOR_NAMES[colorChoice - 1] << endl;
        break;
    }
}


void saveLoadGameResult(const string& filename, bool isSave) {
    if (isSave) {
        ofstream file(filename);
        if (file.is_open()) {
            file << playerWins[0] << " " << playerWins[1];
            file.close();
        }
    }
    else {
        ifstream file(filename);
        if (file.is_open()) {
            file >> playerWins[0] >> playerWins[1];
            file.close();
        }
        else {
            playerWins[0] = playerWins[1] = 0;
        }
    }
}

void displayTitle() {
    cout << "\n _______________________________________" << endl;
    cout << "|                                       |" << endl;
    cout << "|             UNO CARD GAME             |" << endl;
    cout << "|_______________________________________|" << endl;
}

void displayMenu() {
    cout << "\n1. Play Game :) " << endl;
    cout << "2. View Scores ?" << endl;
    cout << "3. Exit!!!" << endl;
    cout << "Choice: ";
}

void clearScreen() {
    system("cls");
}

void playGame(int deck[][2], int& deckIndex) {
    int currentPlayer = 0;
    bool gameRunning = true;
    isNextPlayerSkipped = false; // Reset skip status at the start
    cout << "Enter e/E to terminate the game." << endl;

    while (gameRunning) {
        clearScreen();

        // Handle skipped player
        if (isNextPlayerSkipped) {
            isNextPlayerSkipped = false; // Reset skip flag
            currentPlayer = (currentPlayer + 1) % NUM_PLAYERS; // Skip to the next player
            continue;
        }

        // Check if the deck needs reshuffling
        if (deckIndex >= DECK_SIZE - 10) {
            cout << "\nReshuffling deck..." << endl;
            shuffleDeck(deck);
            deckIndex = 0;
        }

        cout << "\nCurrent Player: " << currentPlayer + 1 << endl;

        // Print the board before the turn
        PrintBoard();

        // Manage the player's turn
        playTurn(currentPlayer, deck, deckIndex);

        // Check if the player has only one card left
        if (handSizes[currentPlayer] == 1) {
            if (!callUno(currentPlayer)) {
                // Apply penalty if Uno was not called
                for (int i = 0; i < 2; i++) {
                    playerHands[currentPlayer][handSizes[currentPlayer]][0] = deck[deckIndex][0];
                    playerHands[currentPlayer][handSizes[currentPlayer]][1] = deck[deckIndex][1];
                    handSizes[currentPlayer]++;
                    deckIndex++;
                }
            }
        }

        // Check for a win condition
        if (handSizes[currentPlayer] == 0) {
            cout << "\n?? Player " << currentPlayer + 1 << " wins! ??" << endl;
            playerWins[currentPlayer]++;
            gameRunning = false;
            break;
        }

        // Move to the next player
        currentPlayer = (currentPlayer + 1) % NUM_PLAYERS;
    }
}

void UpdateDiscardPile(int color, int type) {
    discardPile[0] = color;
    discardPile[1] = type;

    cout << "Discard Pile updated to: ";
    printCard(color, type);
    cout << endl;
}

void PrintBoard() {
    cout << "\n=== Current Game State ===" << endl;
    cout << "Top of Discard Pile: ";
    printCard(discardPile[0], discardPile[1]);
    cout << "\n";

    for (int player = 0; player < NUM_PLAYERS; player++) {
        cout << "Player " << player + 1 << "'s Hand:" << endl;
        printPlayerHand(player);
        cout << endl;
    }
    cout << "==========================\n";
}

void playTurn(int currentPlayer, int deck[][2], int& deckIndex) {
    bool turnComplete = false;

    cout << "\nPlayer " << currentPlayer + 1 << "'s Turn!" << endl;
    PrintBoard();

    while (!turnComplete) {
        cout << "Choose a card (1-" << handSizes[currentPlayer] << "), 0 to draw: ";
        int choice;
        cin >> choice;

        if (choice == 0) {
            // Draw a card
            playerHands[currentPlayer][handSizes[currentPlayer]][0] = deck[deckIndex][0];
            playerHands[currentPlayer][handSizes[currentPlayer]][1] = deck[deckIndex][1];
            handSizes[currentPlayer]++;
            deckIndex++;

            cout << "Drew a card. Passing turn.\n";
            turnComplete = true;
        }
        else if (choice > 0 && choice <= handSizes[currentPlayer]) {
            choice--; // Convert to 0-based index
            if (isValidPlay(playerHands[currentPlayer][choice], discardPile)) {
                UpdateDiscardPile(playerHands[currentPlayer][choice][0], playerHands[currentPlayer][choice][1]);

                // Remove card from player's hand
                for (int i = choice; i < handSizes[currentPlayer] - 1; i++) {
                    playerHands[currentPlayer][i][0] = playerHands[currentPlayer][i + 1][0];
                    playerHands[currentPlayer][i][1] = playerHands[currentPlayer][i + 1][1];
                }
                handSizes[currentPlayer]--;

                cout << "Played card successfully!\n";
                turnComplete = true;
            }
            else {
                cout << "Invalid play! Try again.\n";
            }
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }
}

bool callUno(int currentPlayer) {
    if (handSizes[currentPlayer] == 2) {
        cout << "Call UNO? (Y/N): ";
        char response;
        cin >> response;
        if (toupper(response) == 'Y') {
            cout << "*** UNO called by Player " << currentPlayer + 1 << "! ***" << endl;
            return true;
        }
        else {
            cout << "*** Penalty: Not calling UNO! Drawing 2 cards ***" << endl;
            return false;
        }
    }
    return true; // UNO cannot be called otherwise
}


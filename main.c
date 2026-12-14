#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_ROUNDS 5
#define CHOICE_ROCK 1
#define CHOICE_PAPER 2
#define CHOICE_SCISSORS 3

#define RESULT_DRAW 0
#define RESULT_PLAYER_WIN 1
#define RESULT_COMPUTER_WIN 2

static int lastPlayerScore = 0;
static int lastComputerScore = 0;
static int hasCompletedGame = 0;

void displayWelcome(void);
void displayMenu(void);
void displayRules(void);
int getComputerChoice(void);
void displayChoice(int choice);
int findWinner(int playerChoice, int computerChoice);
int getNumberInRange(const char prompt[], int minimum, int maximum);
void displayScore(int playerScore, int computerScore);
void displayHistory(const int playerChoices[], const int computerChoices[],
                    const int results[]);
int playGame(const char playerName[]);
void discardRestOfLine(void);

int main(void)
{
    char playerName[50];
    int menuChoice;
    int replayChoice;

    displayWelcome();
    printf("Enter your name: ");

    if (scanf("%49s", playerName) != 1) {
        printf("\nNo name was entered. Goodbye!\n");
        return 0;
    }
    discardRestOfLine();

    srand((unsigned int)time(NULL));

    printf("\nWelcome, %s! Let's play.\n", playerName);

    while (1) {
        displayMenu();
        menuChoice = getNumberInRange("Enter your choice: ", 1, 4);

        if (menuChoice == -1) {
            printf("\nInput ended. Goodbye, %s!\n", playerName);
            break;
        }

        if (menuChoice == 1) {
            do {
                if (!playGame(playerName)) {
                    printf("\nInput ended. Goodbye, %s!\n", playerName);
                    return 0;
                }

                replayChoice = getNumberInRange(
                    "\nDo you want to play again?\n1. Yes\n2. No\nEnter your choice: ",
                    1, 2);

                if (replayChoice == -1) {
                    printf("\nInput ended. Goodbye, %s!\n", playerName);
                    return 0;
                }

                if (replayChoice == 1) {
                    printf("\nStarting another game...\n");
                }
            } while (replayChoice == 1);
        } else if (menuChoice == 2) {
            displayRules();
        } else if (menuChoice == 3) {
            if (hasCompletedGame) {
                displayScore(lastPlayerScore, lastComputerScore);
            } else {
                printf("\nNo completed game yet. Start a game to see your score.\n");
            }
        } else {
            printf("\nThanks for playing, %s. Goodbye!\n", playerName);
            break;
        }
    }

    return 0;
}

void displayWelcome(void)
{
    printf("============================================\n");
    printf("       ROCK PAPER SCISSORS\n");
    printf("============================================\n");
    printf("       __      __\n");
    printf("      /  \\    /  \\       PLAYER VS COMPUTER\n");
    printf("     |    |  |    |\n");
    printf("      \\__/    \\__/\n");
    printf("============================================\n");
    printf("Welcome to the Best of 5 challenge!\n\n");
}

void displayMenu(void)
{
    printf("\n============================================\n");
    printf("                  MAIN MENU\n");
    printf("============================================\n");
    printf("1. Start Game\n");
    printf("2. View Rules\n");
    printf("3. View Score\n");
    printf("4. Exit\n");
    printf("============================================\n");
}

void displayRules(void)
{
    printf("\n============================================\n");
    printf("                    RULES\n");
    printf("============================================\n");
    printf("Rock beats Scissors.\n");
    printf("Scissors beats Paper.\n");
    printf("Paper beats Rock.\n");
    printf("The same choices result in a draw.\n");
    printf("A game has exactly five rounds.\n");
    printf("Each round win earns one point; draws earn no points.\n");
    printf("The player with more points after five rounds wins.\n");
    printf("============================================\n");
}

int getComputerChoice(void)
{
    return rand() % 3 + 1;
}

void displayChoice(int choice)
{
    if (choice == CHOICE_ROCK) {
        printf("ROCK");
    } else if (choice == CHOICE_PAPER) {
        printf("PAPER");
    } else {
        printf("SCISSORS");
    }
}

int findWinner(int playerChoice, int computerChoice)
{
    if (playerChoice == computerChoice) {
        return RESULT_DRAW;
    }

    if ((playerChoice == CHOICE_ROCK &&
         computerChoice == CHOICE_SCISSORS) ||
        (playerChoice == CHOICE_SCISSORS &&
         computerChoice == CHOICE_PAPER) ||
        (playerChoice == CHOICE_PAPER &&
         computerChoice == CHOICE_ROCK)) {
        return RESULT_PLAYER_WIN;
    }

    return RESULT_COMPUTER_WIN;
}

int getNumberInRange(const char prompt[], int minimum, int maximum)
{
    int number;
    int inputStatus;

    while (1) {
        printf("%s", prompt);
        inputStatus = scanf("%d", &number);

        if (inputStatus == EOF) {
            return -1;
        }

        if (inputStatus != 1) {
            printf("Please enter a whole number.\n");
            discardRestOfLine();
            continue;
        }

        discardRestOfLine();

        if (number >= minimum && number <= maximum) {
            return number;
        }

        printf("Please enter a number from %d to %d.\n", minimum, maximum);
    }
}

void discardRestOfLine(void)
{
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
        /* Discard extra characters on the current input line. */
    }
}

void displayScore(int playerScore, int computerScore)
{
    printf("\n============================================\n");
    printf("                 FINAL SCORE\n");
    printf("============================================\n");
    printf("Player   : %d\n", playerScore);
    printf("Computer : %d\n", computerScore);

    if (playerScore > computerScore) {
        printf("\nYOU WON! Great game!\n");
    } else if (computerScore > playerScore) {
        printf("\nCOMPUTER WON. Better luck next time!\n");
    } else {
        printf("\nTHE GAME IS A DRAW!\n");
    }
    printf("============================================\n");
}

void displayHistory(const int playerChoices[], const int computerChoices[],
                    const int results[])
{
    int round;

    printf("\n============================================\n");
    printf("                 ROUND HISTORY\n");
    printf("============================================\n");
    printf("%-8s %-12s %-12s %s\n",
           "ROUND", "PLAYER", "COMPUTER", "RESULT");
    printf("--------------------------------------------\n");

    for (round = 0; round < TOTAL_ROUNDS; round++) {
        printf("%-8d ", round + 1);
        displayChoice(playerChoices[round]);
        printf("%*s", playerChoices[round] == CHOICE_SCISSORS ? 4 : 8, "");
        displayChoice(computerChoices[round]);
        printf("%*s", computerChoices[round] == CHOICE_SCISSORS ? 4 : 8, "");

        if (results[round] == RESULT_PLAYER_WIN) {
            printf("You won\n");
        } else if (results[round] == RESULT_COMPUTER_WIN) {
            printf("Computer won\n");
        } else {
            printf("Draw\n");
        }
    }
    printf("============================================\n");
}

int playGame(const char playerName[])
{
    int playerChoices[TOTAL_ROUNDS];
    int computerChoices[TOTAL_ROUNDS];
    int results[TOTAL_ROUNDS];
    int playerScore = 0;
    int computerScore = 0;
    int round;
    int playerChoice;

    printf("\n============================================\n");
    printf("               NEW BEST OF 5 GAME\n");
    printf("============================================\n");

    for (round = 0; round < TOTAL_ROUNDS; round++) {
        printf("\n--- ROUND %d OF %d ---\n", round + 1, TOTAL_ROUNDS);
        printf("1. Rock\n");
        printf("2. Paper\n");
        printf("3. Scissors\n");

        playerChoice = getNumberInRange("Enter your choice: ", 1, 3);
        if (playerChoice == -1) {
            return 0;
        }

        playerChoices[round] = playerChoice;
        computerChoices[round] = getComputerChoice();
        results[round] = findWinner(playerChoices[round],
                                    computerChoices[round]);

        printf("\n               ROUND RESULT\n");
        printf("--------------------------------------------\n");
        printf("%s chose      : ", playerName);
        displayChoice(playerChoices[round]);
        printf("\nComputer chose : ");
        displayChoice(computerChoices[round]);
        printf("\n");

        if (results[round] == RESULT_PLAYER_WIN) {
            playerScore++;
            printf("\nRESULT: YOU WON!\n");
        } else if (results[round] == RESULT_COMPUTER_WIN) {
            computerScore++;
            printf("\nRESULT: COMPUTER WON!\n");
        } else {
            printf("\nRESULT: IT'S A DRAW!\n");
        }

        printf("Current score: %s %d - Computer %d\n",
               playerName, playerScore, computerScore);
        printf("--------------------------------------------\n");
    }

    displayScore(playerScore, computerScore);
    displayHistory(playerChoices, computerChoices, results);
    lastPlayerScore = playerScore;
    lastComputerScore = computerScore;
    hasCompletedGame = 1;
    return 1;
}

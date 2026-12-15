#include <stdio.h>

void clearScreen(void)
{
    printf("\033[2J\033[H");
}

void waitForEnter(void)
{
    char enterKey;

    /* Consume the newline left by scanf, then wait for the user's Enter. */
    scanf("%c", &enterKey);
    scanf("%c", &enterKey);
}

void showRules(void)
{
    clearScreen();
    printf("============================================================\n");
    printf("                       GAME RULES\n");
    printf("============================================================\n");
    printf("  1. Rock defeats Scissors.\n");
    printf("  2. Scissors defeats Paper.\n");
    printf("  3. Paper defeats Rock.\n");
    printf("  4. Matching choices make a draw.\n");
    printf("  5. A round win earns one point; a draw earns no points.\n");
    printf("  6. The match has five rounds.\n");
    printf("  7. Choices: 1 = Rock, 2 = Paper, 3 = Scissors.\n");
    printf("============================================================\n");
    printf("\nPress Enter to return to the main menu.");
    waitForEnter();
}

int main(void)
{
    char player1Name[30];
    char player2Name[30];
    char playAgain;
    int player1Choices[5];
    int player2Choices[5];
    int roundWinners[5];
    int menuChoice;
    int round;
    int choice;
    int player1Score;
    int player2Score;
    int drawCount;
    int matchNumber;
    int lastPlayer1Score;
    int lastPlayer2Score;
    int lastDrawCount;
    int hasPreviousMatch;
    int i;

    matchNumber = 0;
    lastPlayer1Score = 0;
    lastPlayer2Score = 0;
    lastDrawCount = 0;
    hasPreviousMatch = 0;

    clearScreen();
    printf("============================================================\n");
    printf("        ____  _____  ____ _  __   ____  _____ ____\n");
    printf("       |  _ \\| ____|/ ___| |/ /  |  _ \\| ____/ ___|\n");
    printf("       | |_) |  _| | |   | ' /   | |_) |  _| \\___ \\\n");
    printf("       |  _ <| |___| |___| . \\   |  __/| |___ ___) |\n");
    printf("       |_| \\_\\_____|\\____|_|\\_\\  |_|   |_____|____/\n");
    printf("============================================================\n");
    printf("             TWO-PLAYER PASS-AND-PLAY GAME\n");
    printf("============================================================\n\n");
    printf("Enter Player 1 name (one word, up to 29 characters): ");
    scanf("%29s", player1Name);
    printf("Enter Player 2 name (one word, up to 29 characters): ");
    scanf("%29s", player2Name);

    while (1)
    {
        clearScreen();
        printf("============================================================\n");
        printf("                     MAIN MENU\n");
        printf("============================================================\n");
        printf("  1. Start Game\n");
        printf("  2. View Rules\n");
        printf("  3. View Previous Scores\n");
        printf("  4. Exit\n");
        printf("------------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &menuChoice);

        switch (menuChoice)
        {
            case 1:
                playAgain = 'y';

                while (playAgain == 'y' || playAgain == 'Y')
                {
                    player1Score = 0;
                    player2Score = 0;
                    drawCount = 0;
                    matchNumber = matchNumber + 1;

                    for (round = 0; round < 5; round = round + 1)
                    {
                        clearScreen();
                        printf("============================================================\n");
                        printf("                         ROUND %d\n", round + 1);
                        printf("============================================================\n");
                        printf("\nPLAYER 1: %s\n", player1Name);
                        printf("  1. ROCK\n");
                        printf("  2. PAPER\n");
                        printf("  3. SCISSORS\n");
                        printf("Enter your choice: ");

                        do
                        {
                            scanf("%d", &choice);
                            if (choice < 1 || choice > 3)
                            {
                                printf("Invalid choice. Enter 1, 2, or 3: ");
                            }
                        }
                        while (choice < 1 || choice > 3);

                        player1Choices[round] = choice;

                        clearScreen();
                        printf("============================================================\n");
                        printf("                 PASS-AND-PLAY PRIVACY\n");
                        printf("============================================================\n");
                        printf("\nPlease pass the device to Player 2.\n");
                        printf("Press Enter when Player 2 is ready.");
                        waitForEnter();

                        clearScreen();
                        printf("============================================================\n");
                        printf("                         ROUND %d\n", round + 1);
                        printf("============================================================\n");
                        printf("\nPLAYER 2: %s\n", player2Name);
                        printf("  1. ROCK\n");
                        printf("  2. PAPER\n");
                        printf("  3. SCISSORS\n");
                        printf("Enter your choice: ");

                        do
                        {
                            scanf("%d", &choice);
                            if (choice < 1 || choice > 3)
                            {
                                printf("Invalid choice. Enter 1, 2, or 3: ");
                            }
                        }
                        while (choice < 1 || choice > 3);

                        player2Choices[round] = choice;
                        clearScreen();

                        printf("============================================================\n");
                        printf("                 ROUND %d - RESULT\n", round + 1);
                        printf("============================================================\n");
                        printf("\n%s chose: ", player1Name);
                        switch (player1Choices[round])
                        {
                            case 1:
                                printf("ROCK\n");
                                break;
                            case 2:
                                printf("PAPER\n");
                                break;
                            case 3:
                                printf("SCISSORS\n");
                                break;
                        }

                        printf("%s chose: ", player2Name);
                        switch (player2Choices[round])
                        {
                            case 1:
                                printf("ROCK\n");
                                break;
                            case 2:
                                printf("PAPER\n");
                                break;
                            case 3:
                                printf("SCISSORS\n");
                                break;
                        }

                        if (player1Choices[round] == player2Choices[round])
                        {
                            roundWinners[round] = 0;
                            drawCount = drawCount + 1;
                            printf("\nResult: This round is a DRAW.\n");
                        }
                        else if ((player1Choices[round] == 1 &&
                                  player2Choices[round] == 3) ||
                                 (player1Choices[round] == 2 &&
                                  player2Choices[round] == 1) ||
                                 (player1Choices[round] == 3 &&
                                  player2Choices[round] == 2))
                        {
                            roundWinners[round] = 1;
                            player1Score = player1Score + 1;
                            printf("\nResult: %s wins this round.\n", player1Name);
                        }
                        else
                        {
                            roundWinners[round] = 2;
                            player2Score = player2Score + 1;
                            printf("\nResult: %s wins this round.\n", player2Name);
                        }

                        printf("\nCurrent score: %s %d  -  %s %d\n",
                               player1Name, player1Score,
                               player2Name, player2Score);
                        if (round < 4)
                        {
                            printf("\nPress Enter to continue to the next round.");
                            waitForEnter();
                        }
                    }

                    printf("\n============================================================\n");
                    printf("                    FINAL SCOREBOARD\n");
                    printf("============================================================\n");
                    printf("Total rounds : 5\n");
                    printf("%-12s : %d\n", player1Name, player1Score);
                    printf("%-12s : %d\n", player2Name, player2Score);
                    printf("Draws        : %d\n", drawCount);
                    printf("------------------------------------------------------------\n");

                    if (player1Score > player2Score)
                    {
                        printf("MATCH WINNER: %s\n", player1Name);
                    }
                    else if (player2Score > player1Score)
                    {
                        printf("MATCH WINNER: %s\n", player2Name);
                    }
                    else
                    {
                        printf("MATCH RESULT: THE MATCH IS A DRAW.\n");
                    }

                    lastPlayer1Score = player1Score;
                    lastPlayer2Score = player2Score;
                    lastDrawCount = drawCount;
                    hasPreviousMatch = 1;

                    printf("============================================================\n");
                    printf("\nPlay another five-round match? (y/n): ");
                    scanf(" %c", &playAgain);
                }
                break;

            case 2:
                showRules();
                break;

            case 3:
                clearScreen();
                printf("============================================================\n");
                printf("               PREVIOUS MATCH SCORE\n");
                printf("============================================================\n");
                if (hasPreviousMatch == 0)
                {
                    printf("\nNo completed match is available yet.\n");
                }
                else
                {
                    printf("\nMatch number: %d\n", matchNumber);
                    printf("Total rounds: 5\n");
                    printf("%s: %d points\n", player1Name, lastPlayer1Score);
                    printf("%s: %d points\n", player2Name, lastPlayer2Score);
                    printf("Draws: %d\n", lastDrawCount);
                    printf("\nRound history:\n");
                    for (i = 0; i < 5; i = i + 1)
                    {
                        printf("  Round %d: ", i + 1);
                        if (roundWinners[i] == 0)
                        {
                            printf("Draw\n");
                        }
                        else if (roundWinners[i] == 1)
                        {
                            printf("%s won\n", player1Name);
                        }
                        else
                        {
                            printf("%s won\n", player2Name);
                        }
                    }
                }
                printf("============================================================\n");
                printf("\nPress Enter to return to the main menu.");
                waitForEnter();
                break;

            case 4:
                clearScreen();
                printf("============================================================\n");
                printf("Thank you for playing, %s and %s!\n", player1Name, player2Name);
                printf("============================================================\n");
                return 0;

            default:
                printf("\nInvalid menu choice. Enter a number from 1 to 4.\n");
                printf("Press Enter to return to the menu.");
                waitForEnter();
        }
    }
}

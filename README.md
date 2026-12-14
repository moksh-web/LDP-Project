# Rock Paper Scissors - C Console Game

A beginner-friendly, single-file Rock Paper Scissors game written in standard C. Play five rounds against the computer, review the round history, and replay from the menu.

## Features

- Player-versus-computer gameplay with a randomly generated computer choice.
- Best of five: each game always contains five rounds.
- One point for a round win; a draw gives neither player a point.
- Input validation for menu items, round choices, and replay options.
- Final score, winner announcement, and a five-round history table.
- Welcome screen, rules, main menu, and replay option.
- Uses only standard C library headers: `stdio.h`, `stdlib.h`, and `time.h`.

## Project files

```text
rock-paper-scissors/
|-- main.c
`-- README.md
```

## Compile and run

### GCC on Linux or macOS

```sh
gcc -std=c99 -Wall -Wextra -pedantic main.c -o rock_paper_scissors
./rock_paper_scissors
```

### GCC on Windows

Open Command Prompt, PowerShell, or the VS Code terminal in the folder containing `main.c`:

```powershell
gcc -std=c99 -Wall -Wextra -pedantic main.c -o rock_paper_scissors.exe
.\rock_paper_scissors.exe
```

If `gcc` is not recognized, install a C compiler such as MinGW-w64 and add its `bin` folder to `PATH`.

### Code::Blocks

Create a Console Application project in C, add `main.c`, then build and run. Ensure the project language is C, not C++.

### VS Code

Install a C compiler and the C/C++ extension, open this folder, and run the compile commands above in the integrated terminal. The extension provides editing support; the compiler builds the program.

## How to play

1. Start the program and enter your name (one word).
2. Select **Start Game** from the main menu.
3. Enter `1` for Rock, `2` for Paper, or `3` for Scissors in each round.
4. After five rounds, check the final score and history.
5. Choose whether to play another game. Choosing no returns to the main menu; choose **View Score** to see the last completed game's score, or Exit to close the program.

Rules:

- Rock beats Scissors.
- Scissors beats Paper.
- Paper beats Rock.
- Identical choices are a draw.

## Code walkthrough

### Headers and constants

`stdio.h` supplies console input/output functions, `stdlib.h` supplies `rand()` and `srand()`, and `time.h` supplies `time()`. The `#define` constants give names to the five-round limit, the three choices, and the three possible results. This avoids scattering unexplained numeric values throughout the program.

### `main()`

`main()` displays the welcome screen, reads the player's name, seeds the random-number generator once, and controls the repeating main-menu loop. It sends the player to the game, rules, score information, or exit path. The most recently completed game's scores are kept in two file-scope variables so the menu's **View Score** option can display them. If input ends (for example, end-of-file is sent to the program), it exits cleanly.

### Screen and rules functions

- `displayWelcome()` prints the title and ASCII welcome art.
- `displayMenu()` prints the four main-menu options.
- `displayRules()` explains how choices and points work.

These `void` functions display information and do not need to return a value.

### Input and random-choice functions

- `getNumberInRange(prompt, minimum, maximum)` repeatedly reads an integer until it is in range. It reports non-numeric and out-of-range input instead of allowing an invalid choice into the game. It returns `-1` if input has ended.
- `discardRestOfLine()` consumes extra characters up to the end of the current input line. This prevents leftover input from being mistaken for the next answer.
- `getComputerChoice()` returns a number from 1 through 3 using `rand() % 3 + 1`.

`srand((unsigned int)time(NULL))` is called once in `main()`. The current time changes the random-number sequence between program runs. Calling `srand()` before every round is avoided because nearby time values could produce repeated sequences.

### Choice and winner functions

- `displayChoice(choice)` prints the name of the selected move.
- `findWinner(playerChoice, computerChoice)` compares the two choices and returns a result code: draw, player win, or computer win.

The draw is checked first. Then the three winning combinations for the player are checked. If neither condition applies, the computer has won.

### Game, score, and history functions

- `playGame(playerName)` runs exactly five rounds. Three one-dimensional arrays store the player's choices, computer's choices, and each round's result. The function increments scores for wins, prints each round, then displays the final score and history. It returns `0` only if input ends before the game is complete.
- `displayScore(playerScore, computerScore)` prints both totals and announces the overall result.
- `displayHistory(playerChoices, computerChoices, results)` loops over the arrays and prints a row for each of the five rounds.

The scores being counted during a game are local to `playGame()`, so every replay starts at zero rather than carrying points from the previous game. When a game is complete, its totals are copied to the saved last-game scores for the menu.

## Functions used

| Function | Kind | Purpose |
|---|---|---|
| `main()` | User-defined / program entry point | Controls setup, menu navigation, replay, and exit. |
| `printf()` | Standard library | Displays prompts, headings, choices, scores, and results. |
| `scanf()` | Standard library | Reads the player's name and numeric choices. |
| `getchar()` | Standard library | Reads and discards leftover input characters. |
| `rand()` | Standard library | Produces a pseudo-random number for the computer's choice. |
| `srand()` | Standard library | Seeds the pseudo-random number generator. |
| `time()` | Standard library | Provides a changing seed value based on the current time. |
| `displayWelcome()` | User-defined | Prints the welcome screen. |
| `displayMenu()` | User-defined | Prints the main menu. |
| `displayRules()` | User-defined | Prints the game rules. |
| `getComputerChoice()` | User-defined | Selects the computer's move. |
| `displayChoice()` | User-defined | Converts a choice number into readable text. |
| `findWinner()` | User-defined | Determines the outcome of one round. |
| `getNumberInRange()` | User-defined | Validates numeric input within a requested range. |
| `discardRestOfLine()` | User-defined | Clears unused characters on an input line. |
| `playGame()` | User-defined | Runs the rounds, stores history, and updates scores. |
| `displayScore()` | User-defined | Prints the final score and overall result. |
| `displayHistory()` | User-defined | Prints the round-by-round results table. |

## C concepts used

| C concept | Application in this game |
|---|---|
| `printf()` and `scanf()` | Display the interface and read the name and choices. |
| Arithmetic operators | `rand() % 3 + 1` maps a random value to choices 1-3; `round + 1` displays round numbers; `score++` awards a point. |
| One-dimensional arrays | Keep the five player choices, five computer choices, and five outcomes until the history is printed. |
| Strings (character arrays) | Store the player's name and pass text such as prompts to functions. |
| Conditional statements | Validate input, determine round winners, choose score messages, and navigate the menu. |
| Loops | Repeat menu interaction, retry invalid input, run five rounds, and print history rows. |
| User-defined functions | Separate display, input validation, winner determination, scoring, and game logic into understandable tasks. |
| Pseudo-random numbers | Select the computer's choice with `rand()`, initialized by `srand()` and `time()`. |

The program deliberately does not use unrelated syllabus topics such as matrices, prime numbers, Fibonacci sequences, or recursion.

## Sample output

Computer choices are random, so your output will differ. A shortened example:

```text
============================================
       ROCK PAPER SCISSORS
============================================
       __      __
      /  \    /  \       PLAYER VS COMPUTER
     |    |  |    |
      \__/    \__/
============================================
Welcome to the Best of 5 challenge!

Enter your name: Asha

Welcome, Asha! Let's play.

============================================
                  MAIN MENU
============================================
1. Start Game
2. View Rules
3. View Score
4. Exit
============================================
Enter your choice: 1

--- ROUND 1 OF 5 ---
1. Rock
2. Paper
3. Scissors
Enter your choice: 1

               ROUND RESULT
--------------------------------------------
Asha chose      : ROCK
Computer chose : SCISSORS

RESULT: YOU WON!
Current score: Asha 1 - Computer 0
--------------------------------------------

... rounds 2 through 5 ...

                 FINAL SCORE
============================================
Player   : 3
Computer : 1

YOU WON! Great game!
============================================

                 ROUND HISTORY
============================================
ROUND    PLAYER       COMPUTER     RESULT
--------------------------------------------
1        ROCK         SCISSORS     You won
2        PAPER        ROCK         You won
3        ROCK         ROCK         Draw
4        SCISSORS     PAPER        You won
5        PAPER        SCISSORS     Computer won
============================================

Do you want to play again?
1. Yes
2. No
Enter your choice:
```

## Viva questions and answers

1. **Why is `rand()` used?**  
   It generates a pseudo-random integer that the game uses to choose the computer's move.

2. **What does `rand() % 3 + 1` do?**  
   The remainder operation produces 0, 1, or 2; adding 1 maps those values to choices 1, 2, or 3.

3. **What is the purpose of `srand()`?**  
   It initializes the pseudo-random number generator so the sequence can start from a different seed.

4. **Why is `time()` used with `srand()`?**  
   `time(NULL)` gives the current time, which is used as a seed so runs started at different times usually have different sequences.

5. **Why call `srand()` only once?**  
   Re-seeding repeatedly, especially with time values that have not changed, can repeat or reduce the variety of results.

6. **How does the program determine who wins a round?**  
   `findWinner()` first checks for equal choices, then checks the three combinations where the player wins. The remaining unequal combinations are computer wins.

7. **How are arrays used in the project?**  
   Three arrays each hold five values: the player's choices, computer's choices, and the result of each round.

8. **Why are user-defined functions helpful?**  
   They split the program into named tasks, making it easier to read, explain, test, and maintain.

9. **How does the scoring system work?**  
   A player win increments `playerScore`; a computer win increments `computerScore`; a draw increments neither.

10. **How do loops control the game?**  
    A `for` loop runs the five rounds and the history display. `while` loops keep the menu running and repeat input prompts until valid input is entered.

11. **What does `findWinner()` return for a draw?**  
    It returns `RESULT_DRAW`, whose value is zero.

12. **Why are constants defined with `#define`?**  
    Named constants make values such as the number of rounds and choice codes clearer and easier to update.

13. **What does input validation prevent?**  
    It rejects letters where a number is expected and numbers outside the allowed range, preventing invalid moves or menu options.

14. **Why is `playerName` declared as a character array?**  
    C stores strings in arrays of characters. The size of 50 allows up to 49 name characters plus the terminating null character.

15. **What does “Best of 5” mean in this program?**  
    The game always plays five rounds. The player with more round wins at the end is the overall winner; equal scores mean an overall draw.

## Upload to GitHub and get a public link

1. Sign in to [GitHub](https://github.com/) and create a new repository, for example `rock-paper-scissors-c`. Set its visibility to **Public**. Do not initialize it with another README if you already have this one.
2. Open a terminal in the folder containing `main.c` and `README.md`, then run:

   ```sh
   git init
   git add main.c README.md
   git commit -m "Add Rock Paper Scissors C game"
   git branch -M main
   git remote add origin https://github.com/YOUR-USERNAME/rock-paper-scissors-c.git
   git push -u origin main
   ```

3. Replace `YOUR-USERNAME` with your GitHub username. GitHub may ask you to authenticate.
4. Your public project link will be:

   ```text
   https://github.com/YOUR-USERNAME/rock-paper-scissors-c
   ```

The `git add` command includes only the source and README, not a compiled executable.

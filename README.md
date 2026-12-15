# Rock Paper Scissors — C Pass-and-Play

A beginner-friendly, two-player Rock Paper Scissors terminal game made for a first-year B.Tech C programming project. Both players use the same device. Player 1's choice is cleared from the visible screen before Player 2 takes their turn.

## Features

- Two human players; there is no computer opponent.
- Welcome screen, player names, menu, rules, and formatted result screens.
- Five rounds per match and replay support.
- Choice validation for numeric values outside `1` to `3`.
- One point for a round win and zero points for a draw.
- Round history stored in three one-dimensional arrays.
- Previous Scores displays the latest completed match and its round winners.
- Visible-screen clearing uses ANSI escape sequences printed with `printf()`.

## Files

- `main.c` — complete source code.

## Requirements and limitations

- Compile with a C compiler such as GCC.
- Enter names as one word, up to 29 characters. For example, enter `Moksh`, not `Moksh Kumar`.
- When asked for a choice or menu option, enter a number. The game re-prompts for numeric choices outside the allowed range. Text where a number is expected is not supported by this syllabus-limited input version.
- The game keeps the latest match's scores and round-winner history in memory. It does not write files, so information is lost when the program exits.
- ANSI screen clearing works in terminals that support ANSI escape sequences. If the terminal does not support ANSI, the escape codes may be shown as text.
- Clearing the visible screen is **not secure erasure**. A person may be able to retrieve earlier input by scrolling through terminal history or using terminal logging. This is a friendly pass-and-play privacy measure, not cryptographic privacy.

## Compile and run with GCC

Open a terminal in the folder containing `main.c`.

### Linux or macOS

```sh
gcc -std=c99 -Wall -Wextra -pedantic main.c -o rps
./rps
```

### Windows (MinGW GCC)

```powershell
gcc -std=c99 -Wall -Wextra -pedantic main.c -o rps.exe
.\rps.exe
```

The Windows Terminal and recent Windows console hosts generally support ANSI escape sequences. If screen clearing does not work in a particular terminal, use a terminal with ANSI support.

## How to play

1. Start the program and enter both player names.
2. Select **Start Game** from the menu.
3. Player 1 enters `1` (Rock), `2` (Paper), or `3` (Scissors).
4. The visible terminal is cleared. Pass the device to Player 2 and press Enter when ready.
5. Player 2 enters a choice. The game then reveals both choices and the round result.
6. Play all five rounds. The final screen shows the match score and winner (or a match draw).
7. Type `y` to play another match, or `n` to return to the menu. Choose **View Previous Scores** to see the latest completed match.

## Syllabus mapping

| Syllabus topic | Use in this project |
|---|---|
| `printf()` and `scanf()` | All prompts, menus, input, and formatted output |
| Arithmetic operations | Incrementing rounds, points, draws, and match count |
| One-dimensional arrays | Five rounds of both players' choices and each round's winner |
| Strings / character arrays | Player names and replay input |
| `if-else` | Choice validation, round winner, and final match winner |
| `switch-case` | Main menu and converting numeric choices into displayed names |
| Basic loops | Menu loop, five-round loop, validation loop, and replay loop |

The project intentionally does not force in prime numbers, Fibonacci, swapping, time conversion, recursion, patterns, or two-dimensional arrays. Those topics are not needed for this game.

## Program walkthrough

### 1. Header and helper functions

`#include <stdio.h>` supplies the required `printf()` and `scanf()` functions. No other header or library function is used.

`clearScreen()` prints the ANSI “clear screen” and “move cursor to top-left” sequences. It does not call `system()`.

`waitForEnter()` reads the newline left in the input stream by the preceding `scanf()`, then waits for the user's Enter key. It uses only `scanf()` and a `char`.

`showRules()` clears the visible screen, prints the rules, and waits before returning to the menu. These small user-defined functions group repeated display behavior into understandable sections.

### 2. Names and menu

The two name arrays hold the players' names. The format width in `scanf("%29s", ...)` limits each name to 29 characters, leaving room for the string-ending character in the 30-character array. `%s` reads one word, so names cannot include spaces.

The `while (1)` loop keeps showing the main menu. `switch (menuChoice)` selects Start Game, View Rules, Previous Scores, or Exit. The `default` case handles a menu number outside the listed options.

### 3. Five-round match and privacy

The replay loop resets both scores and the draw count for each new match. The `for` loop runs with round indexes `0` through `4`, which are the five valid positions in each history array.

For each round:

1. Player 1 enters a number. A `do-while` loop repeats until it is in the range `1` to `3`.
2. That choice is copied into `player1Choices[round]`.
3. `clearScreen()` clears the visible terminal; the program does not print Player 1's choice on the handoff screen.
4. Player 2 receives the device and presses Enter. The game then asks Player 2 to enter a choice.
5. The second choice is stored in `player2Choices[round]`. Only after both choices are recorded does the game clear the screen and reveal both selections.

The choices remain in the program's memory, but the second player does not see Player 1's selection on the active screen. This cannot prevent someone from retrieving input by scrolling through terminal history.

### 4. Round winner logic

Both choices use the same numeric coding: `1` means Rock, `2` means Paper, and `3` means Scissors.

- If the values are equal, the round is a draw and `roundWinners[round]` is set to `0`.
- Player 1 wins if the pair is Rock/Scissors, Paper/Rock, or Scissors/Paper. The winner entry is set to `1`.
- Otherwise, Player 2 wins and the winner entry is set to `2`.

Because each choice has already been validated, these cases cover all possible pairs.

### 5. Scoring and final result

A round win adds one to that player's score. A draw increments `drawCount` and adds no points. At the end of five rounds, an `if-else` comparison of the two scores decides the match winner. Equal scores mean that the whole match is a draw.

### 6. Round history arrays

Each array has five integer positions, one per round:

| Array | Stored value at index `round` |
|---|---|
| `player1Choices[round]` | Player 1's choice (`1`, `2`, or `3`) |
| `player2Choices[round]` | Player 2's choice (`1`, `2`, or `3`) |
| `roundWinners[round]` | `0` for draw, `1` for Player 1, `2` for Player 2 |

For example, index `0` stores Round 1, and index `4` stores Round 5. The Previous Scores menu uses `roundWinners` to print the latest match's round-by-round results.

### 7. Variable guide

| Variable | Purpose |
|---|---|
| `player1Name`, `player2Name` | Character arrays containing each player's one-word name |
| `playAgain` | Character used to decide whether to start another match |
| `player1Choices[5]` | Player 1's choice for each of the five rounds |
| `player2Choices[5]` | Player 2's choice for each of the five rounds |
| `roundWinners[5]` | Winner code for each round: `0`, `1`, or `2` |
| `menuChoice` | Number selected from the main menu |
| `round` | Current array index and round counter, from `0` to `4` |
| `choice` | Temporary input variable used while validating a player's move |
| `player1Score`, `player2Score` | Points for the current match |
| `drawCount` | Number of drawn rounds in the current match |
| `matchNumber` | Number of matches started during this program run |
| `lastPlayer1Score`, `lastPlayer2Score` | Scores saved for the latest completed match |
| `lastDrawCount` | Number of draws saved for the latest completed match |
| `hasPreviousMatch` | `0` until a match finishes, then `1` |
| `i` | Loop counter used to print the five round-history entries |
| `enterKey` | Temporary character used by `waitForEnter()` |

## Sample output: one complete match

This example uses Moksh and Aanya. Each round-result view appears after both players submit their choices; the Player 1 selection is not printed before the reveal.

```text
Enter Player 1 name (one word, up to 29 characters): Moksh
Enter Player 2 name (one word, up to 29 characters): Aanya

                     MAIN MENU
  1. Start Game
  2. View Rules
  3. View Previous Scores
  4. Exit
Enter your choice: 1

                         ROUND 1
PLAYER 1: Moksh
  1. ROCK
  2. PAPER
  3. SCISSORS
Enter your choice: 1

                 PASS-AND-PLAY PRIVACY
Please pass the device to Player 2.
Press Enter when Player 2 is ready.

                         ROUND 1
PLAYER 2: Aanya
  1. ROCK
  2. PAPER
  3. SCISSORS
Enter your choice: 3

                 ROUND 1 - RESULT
Moksh chose: ROCK
Aanya chose: SCISSORS

Result: Moksh wins this round.
Current score: Moksh 1  -  Aanya 0

[Rounds 2–5 follow the same pass-and-play sequence.]

                    FINAL SCOREBOARD
Total rounds : 5
Moksh        : 3
Aanya        : 1
Draws        : 1
------------------------------------------------------------
MATCH WINNER: Moksh

Play another five-round match? (y/n): n
```

The sample abbreviates rounds 2–5 for readability; the program displays each of those rounds in the same format as Round 1.

## How to explain the project to your professor

You can present it in this order:

1. “This is a two-player, five-round Rock Paper Scissors game written in C.”
2. “I use `scanf()` for choices and validate them to allow only 1, 2, or 3.”
3. “Player 1's choice is stored in an array. I clear the visible screen with ANSI sequences printed by `printf()`, then hand the device to Player 2.”
4. “After Player 2 enters a choice, I compare the two numbers using `if-else` conditions and store the round winner in a history array.”
5. “A round win adds one point; a draw adds no points. At the end I compare total scores and display the match result.”
6. “The arrays keep the latest five-round history in memory. This beginner version does not use files, so scores are not saved after exiting.”

Be prepared to mention that terminal clearing only hides text from the active screen. It is not secure against terminal scrollback or logging.

## Viva questions and answers

1. **What is the purpose of `stdio.h`?**  
   It declares standard input/output functions used here, including `printf()` and `scanf()`.

2. **Why are there three history arrays?**  
   The arrays separately store Player 1's moves, Player 2's moves, and the winner of each round.

3. **Why does each history array have five elements?**  
   A match contains five rounds, so one array position is needed for each round.

4. **What does an array index represent in this program?**  
   The index identifies the round: index `0` is Round 1 and index `4` is Round 5.

5. **How are Rock, Paper, and Scissors represented?**  
   As integers: `1` for Rock, `2` for Paper, and `3` for Scissors.

6. **How does the program reject an invalid move?**  
   A `do-while` loop asks again while the entered numeric value is less than `1` or greater than `3`.

7. **How does the program know that a round is a draw?**  
   It checks whether both stored choices are equal.

8. **How does Player 1 win a round?**  
   Player 1 wins for Rock against Scissors, Paper against Rock, or Scissors against Paper.

9. **Why is there an `else` after checking Player 1's winning combinations?**  
   Once equality and all Player 1 winning combinations are excluded, every remaining valid combination is a Player 2 win.

10. **How is the score calculated?**  
    The winner's score increases by one. A draw increases the draw counter but neither player's score.

11. **How does pass-and-play privacy work?**  
    The first selection is stored, the visible screen is cleared, and then the device is handed to Player 2. The selections are revealed only after both turns.

12. **Does clearing the terminal guarantee the first move is secret?**  
    No. It clears the active display only; scrollback, logs, or other system features may retain earlier input.

13. **What is the role of the `for` loop?**  
    It repeats the round process exactly five times and visits each history-array index.

14. **What happens when the match scores are equal?**  
    The program reports that the overall match is a draw.

15. **Why are scores not available after the program closes?**  
    They are stored only in variables and arrays in memory. This version does not use file handling.

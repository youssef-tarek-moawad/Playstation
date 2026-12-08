# Playstation
# Board Games Framework – CS213 Assignment 3

## 1. Project Overview

This project is developed as part of the CS213 Object-Oriented Programming course.

The main objective is to design and implement a reusable Board Game Framework using C++. The framework provides a common structure for developing and running different board games through a unified application.

The project demonstrates the use of Object-Oriented Programming principles, including:
- Inheritance
- Encapsulation
- Abstraction
- Polymorphism

## 2. Team Members

| Name | University ID |
|---|---|
| Ibrahim Alaa | 20240007 |
| Jana Mahmoud | 20250159 |
| Mahmoud Sayed | 20250603 |
| Youssef Tarek | 20250773 |

## 3. Framework Components

The framework consists of several main classes:

- **Board:** Represents the game board and manages its state.
- **Move:** Represents a player's move.
- **Player:** Provides the common structure for different player types.
- **RandomPlayer:** Implements a computer-controlled player that selects moves randomly.
- **ConsoleUI:** Handles user interaction through the console.
- **GameEngine:** Controls the game flow, turns, and game status.

## 4. Implemented Games

### 4.1 Numerical Tic-Tac-Toe
Implemented by: Ibrahim Alaa.
- A 3×3 Numerical Tic-Tac-Toe game.
- Each player can have a maximum of three numbers on the board.
- When a player places a fourth number, their oldest number is removed.
- Player 1 chooses a numerical set, and Player 2 receives the opposite set.
Note: Instead of X and O, players use numbers. For example, Player 1 uses odd numbers (1, 3, 5, ...) and Player 2 uses even numbers (2, 4, 6, ...).

### 4.2 Infinity Tic-Tac-Toe
Implemented by: Jana Mahmoud.

- A 3×3 Tic-Tac-Toe game.
- Each player can have a maximum of three symbols on the board.
- When a player places a fourth symbol, their oldest symbol is removed.
- Player 1 chooses X or O, and Player 2 receives the opposite symbol.

## 5. Team Contributions

| Team Member | Contribution |
|---|---|
| Ibrahim Alaa | Board and Move classes; Numerical Tic-Tac-Toe game. |
| Jana Mahmoud | Player and RandomPlayer classes; Infinity Tic-Tac-Toe game. |
| Mahmoud Sayed | UI and ConsoleUI classes; testing and code review. |
| Youssef Tarek | GameEngine and class relationships; menu and game integration. |

## 6. Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- Git and GitHub

## 7. How to Run

1. Clone or download the project repository.
2. Open the project using a compatible C++ development environment.
3. Build the project.
4. Run the application.
5. Select a game from the main menu.

## 8. Project Structure

The project contains the framework implementation, individual game implementations, and the main application used to integrate and run the games.

## 9. Acknowledgment

This project was developed as part of the CS213 course. We would like to thank our course instructor for the guidance and support throughout the assignment.

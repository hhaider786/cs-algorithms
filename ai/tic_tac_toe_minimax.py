# CS201: Artificial Intelligence — Assignment 02: Min-Max Algorithm
# Information Technology University, Lahore | Fall 2021
# Muhammad Haider Mustafa | BSCS19032
#
# Implements a Tic-Tac-Toe AI using the Minimax algorithm.
# The computer plays optimally — it will never lose.
#
# Board encoding:  0 = empty,  Computer = +1,  Human = -1
# Minimax returns: [best_row, best_col, best_score]

from math import inf as infinity
from random import choice
import platform
import numpy as np
from os import system

Human    = -1
Computer = +1
draw     = 0

# 3x3 board: 0 = empty, +1 = computer, -1 = human
board = np.zeros((3, 3), dtype=np.int32)


def evaluate(curr_state):
    if wins(curr_state, Computer):
        return +1
    elif wins(curr_state, Human):
        return -1
    else:
        return 0


def wins(state, player):
    # Check all rows, columns, and both diagonals
    win_states = [
        [state[0][0], state[0][1], state[0][2]],
        [state[1][0], state[1][1], state[1][2]],
        [state[2][0], state[2][1], state[2][2]],
        [state[0][0], state[1][0], state[2][0]],
        [state[0][1], state[1][1], state[2][1]],
        [state[0][2], state[1][2], state[2][2]],
        [state[0][0], state[1][1], state[2][2]],
        [state[2][0], state[1][1], state[0][2]],
    ]
    return [player, player, player] in win_states


def game_over(curr_state):
    return wins(curr_state, Human) or wins(curr_state, Computer)


def empty_cells(curr_state):
    cells = []
    for x, row in enumerate(curr_state):
        for y, cell in enumerate(row):
            if cell == 0:
                cells.append([x, y])
    return cells


def valid_move(x, y):
    return [x, y] in empty_cells(board)


def set_move(x, y, player):
    if valid_move(x, y):
        board[x][y] = player
        return True
    return False


def minimax(curr_state, depth, player):
    # Output: [best_row, best_col, best_score]
    if player == Computer:
        best = [-1, -1, -infinity]
    else:
        best = [-1, -1, +infinity]

    if depth == 0 or game_over(curr_state):
        score = evaluate(curr_state)
        return [-1, -1, score]

    for cell in empty_cells(curr_state):
        x, y = cell[0], cell[1]
        curr_state[x][y] = player
        score = minimax(curr_state, depth - 1, -player)
        curr_state[x][y] = 0
        score[0], score[1] = x, y

        if player == Computer:
            if score[2] > best[2]:
                best = score
        else:
            if score[2] < best[2]:
                best = score

    return best


def clean():
    os_name = platform.system().lower()
    if 'windows' in os_name:
        system('cls')
    else:
        system('clear')


def printBoard(curr_state, comp_choice, human_choice):
    chars = {
        -1: human_choice,
        +1: comp_choice,
        0: ' '
    }
    str_line = '---------------'

    print('\n' + str_line)
    for row in curr_state:
        for cell in row:
            symbol = chars[cell]
            print(f'| {symbol} |', end='')
        print('\n' + str_line)


def computer_turn(comp_choice, human_choice):
    depth = len(empty_cells(board))
    if depth == 0 or game_over(board):
        return

    clean()
    print(f'Computer turn [{comp_choice}]')
    printBoard(board, comp_choice, human_choice)

    if depth == 9:
        # First move: pick a random cell (any is equally optimal)
        x = choice([0, 1, 2])
        y = choice([0, 1, 2])
    else:
        move = minimax(board, depth, Computer)
        x, y = move[0], move[1]

    set_move(x, y, Computer)


def human_turn(comp_choice, human_choice):
    depth = len(empty_cells(board))
    if depth == 0 or game_over(board):
        return

    moves = {
        1: [0, 0], 2: [0, 1], 3: [0, 2],
        4: [1, 0], 5: [1, 1], 6: [1, 2],
        7: [2, 0], 8: [2, 1], 9: [2, 2],
    }

    clean()
    print(f'Human turn [{human_choice}]')
    printBoard(board, comp_choice, human_choice)

    move = -1
    while move < 1 or move > 9:
        try:
            move = int(input('Use numpad (1-9): '))
            coord = moves[move]
            if not set_move(coord[0], coord[1], Human):
                print('Invalid move — cell already taken')
                move = -1
        except (ValueError, KeyError):
            print('Invalid input')
            move = -1


def main():
    clean()
    h_choice = ''  # X or O
    c_choice = ''  # X or O
    first = ''     # if human is the first

    # Human chooses X or O to play
    h_choice = input('Choose X or O\nChosen: ').upper()

    # Setting computer's choice
    if h_choice == 'X':
        c_choice = 'O'
    else:
        c_choice = 'X'

    # Ask human want to start first: Y or N
    clean()

    first = input('First to start?[y/n]: ').upper()

    while len(empty_cells(board)) > 0 and not game_over(board):
        if first == 'N':
            computer_turn(c_choice, h_choice)
            first = ''

        human_turn(c_choice, h_choice)
        computer_turn(c_choice, h_choice)

    if wins(board, Human):
        clean()
        print(f'Human turn [{h_choice}]')
        printBoard(board, c_choice, h_choice)
        print('YOU WIN!')
    elif wins(board, Computer):
        clean()
        print(f'Computer turn [{c_choice}]')
        printBoard(board, c_choice, h_choice)
        print('YOU LOSE!')
    else:
        clean()
        printBoard(board, c_choice, h_choice)
        print('DRAW!')


if __name__ == '__main__':
    main()

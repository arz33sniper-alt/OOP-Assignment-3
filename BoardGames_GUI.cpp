#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <memory>
#include <string>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include "xoBoard.h"
#include "FiveByFiveXO_Game.h"
#include "WordXO_Game.h"
#include "PyramidXO_Game.h"
#include "TicTacToe4x4_Game.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "NumericalXO_Game.h"

HWND g_cells[6][7];
HWND g_gameBox;
HWND g_modeBox;
HWND g_inputLabel;
HWND g_inputBox;
HWND g_statusText;
HFONT g_cellFont;
HFONT g_uiFont;

int g_currentGame = 0;
int g_rows = 3;
int g_cols = 3;
int g_selRow = -1;
int g_selCol = -1;

std::unique_ptr<bgf::GameEngine<char>> g_charGame;
std::unique_ptr<bgf::GameEngine<int>> g_intGame;

void LayoutBoard() {
    int size = 115;
    if (g_cols == 7) size = 58;
    else if (g_cols == 5 && g_rows == 5) size = 74;
    else if (g_cols == 5 && g_rows == 3) size = 78;
    else if (g_cols == 4) size = 90;

    int gap = 6;
    int totalW = g_cols * size + (g_cols - 1) * gap;
    int startX = (484 - totalW) / 2;
    int startY = 135;

    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            bool visible = (r < g_rows && c < g_cols);
            if (visible && g_currentGame == 5 && g_charGame) {
                const auto board = g_charGame->get_board().get_display_matrix();
                if (board[r][c] == '#') visible = false;
            }
            if (visible && g_currentGame == 10 && !DiamondBoard::is_playable(r, c)) {
                visible = false;
            }

            if (visible) {
                MoveWindow(g_cells[r][c], startX + c * (size + gap), startY + r * (size + gap), size, size, TRUE);
                ShowWindow(g_cells[r][c], SW_SHOW);
            } else {
                ShowWindow(g_cells[r][c], SW_HIDE);
            }
        }
    }
}

void UpdateScreen(HWND hwnd) {
    if (g_currentGame == 11) {
        const auto board = g_intGame->get_board().get_display_matrix();
        bool isOver = (g_intGame->get_status() != bgf::GameStatus::IN_PROGRESS);

        for (int r = 0; r < g_rows; r++) {
            for (int c = 0; c < g_cols; c++) {
                std::string text = (board[r][c] == 0) ? " " : std::to_string(board[r][c]);
                SetWindowTextA(g_cells[r][c], text.c_str());
                EnableWindow(g_cells[r][c], !isOver);
            }
        }

        if (isOver) {
            std::string msg = g_intGame->get_status_message();
            SetWindowTextA(g_statusText, msg.c_str());
            MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
        } else {
            bool isOdd = (g_intGame->get_current_player().get_symbol() % 2 != 0);
            std::string turn = "Turn: " + g_intGame->get_current_player().get_name() +
                               (isOdd ? " (Odd)" : " (Even)");
            SetWindowTextA(g_statusText, turn.c_str());
        }
        return;
    }

    const auto board = g_charGame->get_board().get_display_matrix();
    bool isOver = (g_charGame->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < g_rows; r++) {
        for (int c = 0; c < g_cols; c++) {
            char ch = board[r][c];
            if (g_currentGame == 2 && !isOver && ch != ' ') {
                ch = '?';
            }
            char label[2] = { ch, '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !isOver);
        }
    }

    if (isOver) {
        std::string msg = g_charGame->get_status_message();
        if (g_currentGame == 3) {
            const FiveByFiveBoard* b5 = dynamic_cast<const FiveByFiveBoard*>(&g_charGame->get_board());
            if (b5) {
                msg += "  (X: " + std::to_string(b5->count_three_in_a_row('X')) +
                       " | O: " + std::to_string(b5->count_three_in_a_row('O')) + ")";
            }
        }
        SetWindowTextA(g_statusText, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    } else {
        std::string turn = "Turn: " + g_charGame->get_current_player().get_name();
        if (g_currentGame == 6 && g_selRow != -1) {
            turn = "Move (" + std::to_string(g_selRow) + "," + std::to_string(g_selCol) + ") -> click neighbor";
        }
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

void StartGame(HWND hwnd) {
    g_currentGame = (int)SendMessageA(g_gameBox, CB_GETCURSEL, 0, 0);
    int mode = (int)SendMessageA(g_modeBox, CB_GETCURSEL, 0, 0);
    g_selRow = -1;
    g_selCol = -1;

    bool isWord = (g_currentGame == 4);
    bool isNumerical = (g_currentGame == 11);
    if (isWord) {
        SetWindowTextA(g_inputLabel, "Letter:");
        SetWindowTextA(g_inputBox, "A");
    } else if (isNumerical) {
        SetWindowTextA(g_inputLabel, "Number:");
        SetWindowTextA(g_inputBox, "1");
    }
    ShowWindow(g_inputLabel, (isWord || isNumerical) ? SW_SHOW : SW_HIDE);
    ShowWindow(g_inputBox, (isWord || isNumerical) ? SW_SHOW : SW_HIDE);

    g_charGame.reset();
    g_intGame.reset();

    if (isNumerical) {
        auto board = std::make_shared<NumericalBoard>();
        auto p1 = std::make_shared<bgf::Player<int>>("Player 1", 1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<int>> p2;
        if (mode == 2) p2 = std::make_shared<bgf::Player<int>>("Player 2", 2, bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<int>>("Random Bot", 2);

        g_rows = board->get_rows();
        g_cols = board->get_columns();
        g_intGame = std::make_unique<bgf::GameEngine<int>>(board, std::array{ p1, p2 }, nullptr);
        LayoutBoard();
        UpdateScreen(hwnd);
        return;
    }

    std::shared_ptr<bgf::Board<char>> board;
    std::shared_ptr<bgf::Player<char>> p1;
    std::shared_ptr<bgf::Player<char>> p2;

    if (g_currentGame == 0) {
        board = std::make_shared<XOBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<XOMinimaxPlayer>("Smart AI", 'O');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
        else p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else if (g_currentGame == 1) {
        board = std::make_shared<InfinityXOBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 2) p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
    } else if (g_currentGame == 2) {
        board = std::make_shared<xoBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 2) p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
    } else if (g_currentGame == 3) {
        board = std::make_shared<FiveByFiveBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<FiveByFiveAIPlayer>("Smart AI", 'O');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
        else p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else if (g_currentGame == 4) {
        board = std::make_shared<WordBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player 1", '1', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<WordAIPlayer>("Smart AI", '2');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", '2');
        else p2 = std::make_shared<bgf::Player<char>>("Player 2", '2', bgf::PlayerType::HUMAN);
    } else if (g_currentGame == 5) {
        board = std::make_shared<PyramidBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 2) p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
    } else if (g_currentGame == 6) {
        board = std::make_shared<Board4x4>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 2) p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
        else p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
    } else if (g_currentGame == 7) {
        board = std::make_shared<SUSBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player S", 'S', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<SUSSmartPlayer>("Smart AI", 'U');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'U');
        else p2 = std::make_shared<bgf::Player<char>>("Player U", 'U', bgf::PlayerType::HUMAN);
    } else if (g_currentGame == 8) {
        board = std::make_shared<FourInRowBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<FourInRowSmartPlayer>("Smart AI", 'O');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
        else p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else if (g_currentGame == 9) {
        board = std::make_shared<MisereBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<MisereMinimaxPlayer>("Smart AI", 'O');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
        else p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    } else {
        board = std::make_shared<DiamondBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<DiamondMinimaxPlayer>("Smart AI", 'O');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", 'O');
        else p2 = std::make_shared<bgf::Player<char>>("Player O", 'O', bgf::PlayerType::HUMAN);
    }

    g_rows = board->get_rows();
    g_cols = board->get_columns();
    g_charGame = std::make_unique<bgf::GameEngine<char>>(board, std::array{ p1, p2 }, nullptr);

    LayoutBoard();
    UpdateScreen(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_uiFont = CreateFontA(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_cellFont = CreateFontA(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_gameBox = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
            18, 14, 240, 260, hwnd, (HMENU)1, nullptr, nullptr);
        SendMessageA(g_gameBox, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"1. Classic X-O (3x3)");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"2. Infinity Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"3. Memory Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"4. 5x5 Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"5. Word Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"6. Pyramid Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"7. 4x4 Moving Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"8. SUS (3x3)");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"9. Four-in-a-row (6x7)");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"10. Misere Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"11. Diamond Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"12. Numerical Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_SETCURSEL, 0, 0);

        g_modeBox = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
            268, 14, 198, 150, hwnd, (HMENU)2, nullptr, nullptr);
        SendMessageA(g_modeBox, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Smart AI");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Random");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"2 Players (Human)");
        SendMessageA(g_modeBox, CB_SETCURSEL, 0, 0);

        HWND startBtn = CreateWindowA("BUTTON", "Start / Restart Game", WS_VISIBLE | WS_CHILD,
            18, 50, 448, 30, hwnd, (HMENU)3, nullptr, nullptr);
        SendMessageA(startBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_statusText = CreateWindowA("STATIC", "Turn: Player X", WS_VISIBLE | WS_CHILD | SS_CENTER,
            18, 92, 310, 26, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_inputLabel = CreateWindowA("STATIC", "Letter:", WS_CHILD,
            340, 94, 68, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_inputLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_inputBox = CreateWindowA("EDIT", "A", WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE,
            412, 90, 52, 26, hwnd, (HMENU)4, nullptr, nullptr);
        SendMessageA(g_inputBox, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_inputBox, EM_SETLIMITTEXT, 1, 0);

        for (int r = 0; r < 6; r++) {
            for (int c = 0; c < 7; c++) {
                int id = 100 + (r * 7 + c);
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_CHILD,
                    0, 0, 58, 58, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
                SendMessageA(g_cells[r][c], WM_SETFONT, (WPARAM)g_cellFont, TRUE);
            }
        }

        StartGame(hwnd);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);
        int notify = HIWORD(wParam);

        if (id == 3 || ((id == 1 || id == 2) && notify == CBN_SELCHANGE)) {
            StartGame(hwnd);
            return 0;
        }

        if (id >= 100 && id < 142) {
            int row = (id - 100) / 7;
            int col = (id - 100) % 7;

            if (g_currentGame == 11) {
                char buf[4] = {};
                GetWindowTextA(g_inputBox, buf, 4);
                if (!std::isdigit(static_cast<unsigned char>(buf[0])) || buf[0] == '0') {
                    MessageBoxA(hwnd, "Enter a digit (1-9) first!", "Invalid Number", MB_OK);
                    return 0;
                }
                int num = buf[0] - '0';
                if (g_intGame->submit_move(bgf::Move<int>(row, col, num))) {
                    g_intGame->step_ai();
                    UpdateScreen(hwnd);
                } else {
                    MessageBoxA(hwnd, "Invalid move! Check empty cell, odd/even turn, and unused number.", "Invalid Move", MB_OK);
                }
                return 0;
            }

            char sym = g_charGame->get_current_player().get_symbol();

            if (g_currentGame == 6) {
                const auto board = g_charGame->get_board().get_display_matrix();
                if (board[row][col] == sym) {
                    g_selRow = row;
                    g_selCol = col;
                    UpdateScreen(hwnd);
                    return 0;
                }
                if (g_selRow == -1) {
                    MessageBoxA(hwnd, "First click one of your own pieces, then click an empty adjacent cell.", "Select Piece", MB_OK);
                    return 0;
                }
                int fromCode = g_selRow * 10 + g_selCol;
                int toCode = row * 10 + col;
                if (g_charGame->submit_move(bgf::Move<char>(fromCode, toCode, sym))) {
                    g_selRow = -1;
                    g_selCol = -1;
                    g_charGame->step_ai();
                    UpdateScreen(hwnd);
                }
                return 0;
            }

            if (g_currentGame == 4) {
                char buf[4] = {};
                GetWindowTextA(g_inputBox, buf, 4);
                if (!std::isalpha(static_cast<unsigned char>(buf[0]))) {
                    MessageBoxA(hwnd, "Enter one letter (A-Z) first!", "Invalid Letter", MB_OK);
                    return 0;
                }
                sym = static_cast<char>(std::toupper(static_cast<unsigned char>(buf[0])));
            }

            if (g_charGame->submit_move(bgf::Move<char>(row, col, sym))) {
                g_charGame->step_ai();
                UpdateScreen(hwnd);
            }
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "FCAIGamesGUI";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("FCAIGamesGUI", "FCAI Board Games Suite - GUI (All 12 Games)",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 500, 585,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}

#define NOMINMAX
#include <windows.h>
#include <cctype>
#include <memory>
#include <string>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "InfinityXO_Game.h"
#include "xoBoard.h"
#include "FiveByFiveXO_Game.h"
#include "WordXO_Game.h"

HWND g_cells[5][5];
HWND g_gameBox;
HWND g_modeBox;
HWND g_letterLabel;
HWND g_letterInput;
HWND g_statusText;
HFONT g_cellFont;
HFONT g_uiFont;

int g_currentGame = 0;
int g_rows = 3;
int g_cols = 3;
std::unique_ptr<bgf::GameEngine<char>> g_game;

void LayoutBoard() {
    int size = (g_rows == 5) ? 72 : 112;
    int gap = 6;
    int totalW = g_cols * size + (g_cols - 1) * gap;
    int startX = (430 - totalW) / 2;
    int startY = 135;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (r < g_rows && c < g_cols) {
                MoveWindow(g_cells[r][c], startX + c * (size + gap), startY + r * (size + gap), size, size, TRUE);
                ShowWindow(g_cells[r][c], SW_SHOW);
            } else {
                ShowWindow(g_cells[r][c], SW_HIDE);
            }
        }
    }
}

void UpdateScreen(HWND hwnd) {
    const auto board = g_game->get_board().get_display_matrix();
    bool isOver = (g_game->get_status() != bgf::GameStatus::IN_PROGRESS);

    for (int r = 0; r < g_rows; r++) {
        for (int c = 0; c < g_cols; c++) {
            char label[2] = { board[r][c], '\0' };
            SetWindowTextA(g_cells[r][c], label);
            EnableWindow(g_cells[r][c], !isOver);
        }
    }

    if (isOver) {
        std::string msg = g_game->get_status_message();
        if (g_currentGame == 3) {
            const FiveByFiveBoard* b5 = dynamic_cast<const FiveByFiveBoard*>(&g_game->get_board());
            if (b5) {
                msg += "  (X: " + std::to_string(b5->count_three_in_a_row('X')) +
                       " | O: " + std::to_string(b5->count_three_in_a_row('O')) + ")";
            }
        }
        SetWindowTextA(g_statusText, msg.c_str());
        MessageBoxA(hwnd, msg.c_str(), "Game Over", MB_OK);
    } else {
        std::string turn = "Turn: " + g_game->get_current_player().get_name();
        SetWindowTextA(g_statusText, turn.c_str());
    }
}

void StartGame(HWND hwnd) {
    g_currentGame = (int)SendMessageA(g_gameBox, CB_GETCURSEL, 0, 0);
    int mode = (int)SendMessageA(g_modeBox, CB_GETCURSEL, 0, 0);

    bool isWord = (g_currentGame == 4);
    ShowWindow(g_letterLabel, isWord ? SW_SHOW : SW_HIDE);
    ShowWindow(g_letterInput, isWord ? SW_SHOW : SW_HIDE);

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
    } else {
        board = std::make_shared<WordBoard>();
        p1 = std::make_shared<bgf::Player<char>>("Player 1", '1', bgf::PlayerType::HUMAN);
        if (mode == 0) p2 = std::make_shared<WordAIPlayer>("Smart AI", '2');
        else if (mode == 1) p2 = std::make_shared<bgf::RandomPlayer<char>>("Random Bot", '2');
        else p2 = std::make_shared<bgf::Player<char>>("Player 2", '2', bgf::PlayerType::HUMAN);
    }

    g_rows = board->get_rows();
    g_cols = board->get_columns();
    g_game = std::make_unique<bgf::GameEngine<char>>(board, std::array{ p1, p2 }, nullptr);

    LayoutBoard();
    UpdateScreen(hwnd);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_uiFont = CreateFontA(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_cellFont = CreateFontA(38, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_gameBox = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
            18, 14, 195, 200, hwnd, (HMENU)1, nullptr, nullptr);
        SendMessageA(g_gameBox, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"1. Classic X-O (3x3)");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"2. Infinity Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"3. Memory Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"4. 5x5 Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_ADDSTRING, 0, (LPARAM)"5. Word Tic-Tac-Toe");
        SendMessageA(g_gameBox, CB_SETCURSEL, 0, 0);

        g_modeBox = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST,
            222, 14, 190, 150, hwnd, (HMENU)2, nullptr, nullptr);
        SendMessageA(g_modeBox, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Smart AI");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"Human vs Random");
        SendMessageA(g_modeBox, CB_ADDSTRING, 0, (LPARAM)"2 Players (Human)");
        SendMessageA(g_modeBox, CB_SETCURSEL, 0, 0);

        HWND startBtn = CreateWindowA("BUTTON", "Start / Restart Game", WS_VISIBLE | WS_CHILD,
            18, 50, 394, 30, hwnd, (HMENU)3, nullptr, nullptr);
        SendMessageA(startBtn, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_statusText = CreateWindowA("STATIC", "Turn: Player X", WS_VISIBLE | WS_CHILD | SS_CENTER,
            18, 92, 260, 26, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_statusText, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_letterLabel = CreateWindowA("STATIC", "Letter:", WS_CHILD,
            290, 94, 52, 24, hwnd, nullptr, nullptr, nullptr);
        SendMessageA(g_letterLabel, WM_SETFONT, (WPARAM)g_uiFont, TRUE);

        g_letterInput = CreateWindowA("EDIT", "A", WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE,
            345, 90, 45, 26, hwnd, (HMENU)4, nullptr, nullptr);
        SendMessageA(g_letterInput, WM_SETFONT, (WPARAM)g_uiFont, TRUE);
        SendMessageA(g_letterInput, EM_SETLIMITTEXT, 1, 0);

        for (int r = 0; r < 5; r++) {
            for (int c = 0; c < 5; c++) {
                int id = 100 + (r * 5 + c);
                g_cells[r][c] = CreateWindowA("BUTTON", " ", WS_CHILD,
                    0, 0, 70, 70, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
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

        if (id >= 100 && id < 125) {
            int row = (id - 100) / 5;
            int col = (id - 100) % 5;
            char sym = g_game->get_current_player().get_symbol();

            if (g_currentGame == 4) {
                char buf[4] = {};
                GetWindowTextA(g_letterInput, buf, 4);
                if (!std::isalpha(static_cast<unsigned char>(buf[0]))) {
                    MessageBoxA(hwnd, "Enter one letter (A-Z) first!", "Invalid Letter", MB_OK);
                    return 0;
                }
                sym = static_cast<char>(std::toupper(static_cast<unsigned char>(buf[0])));
            }

            if (g_game->submit_move(bgf::Move<char>(row, col, sym))) {
                g_game->step_ai();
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

    HWND hwnd = CreateWindowA("FCAIGamesGUI", "FCAI Board Games Suite - GUI",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 446, 575,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}

#include <iostream>
#include <ncurses.h>
#include <string>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

// ==========================================
// KONFIGURASI
// ==========================================

const string GAME_NAME = "BUBBLE SHOOTER";

const int MENU_COUNT = 3;
const int ROWS = 10;
const int BOARD_COLS = 20;

const string menuOptions[MENU_COUNT] = {
    "PLAY GAME",
    "INSTRUCTIONS",
    "EXIT GAME"
};

using Board = char[ROWS][BOARD_COLS];

// ==========================================
// DATA PERMAINAN
// ==========================================

Board board;
int iceHP[ROWS][BOARD_COLS] = {};

int score = 0;
int level = 1;
int shotsRemaining = 20;
bool levelComplete = false;
bool gameOver = false;
bool exitRequested = false;
int highestUnlockedLevel = 1;

int aim = 0;
int shooterCol = BOARD_COLS / 2;
int recoilOffset = 0;

char currentBubble = 'R';
char nextBubble = 'G';

bool isBubble(char tile) {
    return tile == 'R' || tile == 'G' || tile == 'B' ||
           tile == 'Y' || tile == 'P';
}


// ==========================================
// INISIALISASI NCURSES
// ==========================================

void initializeGame() {
    srand(static_cast<unsigned int>(time(nullptr)));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();

    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_YELLOW, COLOR_BLACK);
    init_pair(3, COLOR_WHITE, COLOR_BLACK);
    init_pair(4, COLOR_GREEN, COLOR_BLACK);
    init_pair(5, COLOR_RED, COLOR_BLACK);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(7, COLOR_BLACK, COLOR_CYAN);
    init_pair(8, COLOR_BLACK, COLOR_MAGENTA);
    init_pair(9, COLOR_CYAN, COLOR_BLACK);
    init_pair(10, COLOR_YELLOW, COLOR_BLACK);
}

// ==========================================
// ANIMASI PEMBUKA
// ==========================================

void openingAnimation() {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    string title = GAME_NAME;

    int x = (width - (int)title.length()) / 2;
    int y = height / 2;

    attron(COLOR_PAIR(1) | A_BOLD);

    for (int i = 0; i < (int)title.length(); i++) {
        mvaddch(y, x + i, title[i]);
        refresh();
        napms(55);
    }

    attroff(COLOR_PAIR(1) | A_BOLD);
    napms(700);
}

// ==========================================
// MENU
// ==========================================

void drawMenu(int selected) {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    if (height < 18 || width < 50) {
        mvprintw(0, 0, "Terminal minimal 50 x 18.");
        mvprintw(2, 0, "Perbesar terminal.");
        refresh();
        return;
    }

    box(stdscr, 0, 0);

    // Gelembung dekoratif
    attron(COLOR_PAIR(1) | A_BOLD);
    mvaddch(2, 5, 'o');
    mvaddch(4, 9, 'O');
    mvaddch(3, width - 7, 'O');
    mvaddch(6, width - 11, 'o');
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(6) | A_BOLD);
    mvaddch(5, 6, '*');
    mvaddch(2, width - 12, '*');
    attroff(COLOR_PAIR(6) | A_BOLD);

    // Logo Bubble Shooter
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(3, (width - 13) / 2, "B U B B L E");
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(4, (width - 15) / 2, "S H O O T E R");
    attroff(COLOR_PAIR(2) | A_BOLD);

    // Pemisah
    attron(COLOR_PAIR(3));
    mvhline(6, 4, ACS_HLINE, width - 8);
    attroff(COLOR_PAIR(3));

    // Label menu
    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(8, (width - 6) / 2, "SELECT");
    attroff(COLOR_PAIR(9) | A_BOLD);

    // Pilihan menu
    for (int i = 0; i < MENU_COUNT; i++) {
        int y = 10 + i * 2;
        int x = (width - 30) / 2;

        if (i == selected) {
            attron(COLOR_PAIR(7) | A_BOLD);
            mvprintw(y, x, "  >>  %-22s", menuOptions[i].c_str());
            attroff(COLOR_PAIR(7) | A_BOLD);
        } else {
            attron(COLOR_PAIR(3));
            mvprintw(y, x, "      %-22s", menuOptions[i].c_str());
            attroff(COLOR_PAIR(3));
        }
    }

    attron(COLOR_PAIR(10));
    mvhline(height - 3, 4, ACS_HLINE, width - 8);
    attroff(COLOR_PAIR(10));

    attron(COLOR_PAIR(3));
    mvprintw(height - 2, (width - 39) / 2,
             "UP/DOWN: MOVE   ENTER: SELECT   Q: QUIT");
    attroff(COLOR_PAIR(3));

    refresh();
}

// ==========================================
// INSTRUCTIONS
// ==========================================

void showInstructions() {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    if (height < 18 || width < 50) {
        mvprintw(0, 0, "Terminal minimal 50 x 18.");
        refresh();
        getch();
        return;
    }

    box(stdscr, 0, 0);

    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(2, (width - 16) / 2, "HOW TO PLAY");
    attroff(COLOR_PAIR(9) | A_BOLD);

    attron(COLOR_PAIR(10));
    mvhline(4, 3, ACS_HLINE, width - 6);
    attroff(COLOR_PAIR(10));

    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(6, 5, "GAME CONTROLS");
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(8, 6, "LEFT / RIGHT");
    attroff(COLOR_PAIR(9) | A_BOLD);
    mvprintw(8, 22, "Move the shooter");

    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(10, 6, "SPACE");
    attroff(COLOR_PAIR(9) | A_BOLD);
    mvprintw(10, 22, "Shoot a bubble");

    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(12, 6, "X");
    attroff(COLOR_PAIR(9) | A_BOLD);
    mvprintw(12, 22, "Swap current and next bubble");

    attron(COLOR_PAIR(9) | A_BOLD);
    mvprintw(14, 6, "P / Q");
    attroff(COLOR_PAIR(9) | A_BOLD);
    mvprintw(14, 22, "Pause / Return to menu");

    attron(COLOR_PAIR(10));
    mvhline(height - 4, 3, ACS_HLINE, width - 6);
    attroff(COLOR_PAIR(10));

    attron(COLOR_PAIR(3) | A_BOLD);
    mvprintw(height - 2, (width - 30) / 2, "PRESS ANY KEY TO RETURN");
    attroff(COLOR_PAIR(3) | A_BOLD);

    refresh();
    getch();
}

// ==========================================
// MEMBUAT FORMASI PAPAN
// ==========================================

int getColorCount() {
    if (level <= 3) return 3;
    if (level <= 7) return 4;
    return 5;
}

int getInitialRows() {
    if (level == 1) return 3;
    return 5;
}

void configureLevel() {
    shotsRemaining = 30 - (level - 1) * 2;
    if (level == 7) shotsRemaining = 24;
    if (shotsRemaining < 16) shotsRemaining = 16;
    levelComplete = false;
    gameOver = false;
}

char limitBubbleColors(char bubble) {
    const string allColors = "RGBYP";
    int index = allColors.find(bubble);
    return allColors[index % getColorCount()];
}

char chooseSmartBubble();

void initializeBoard() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            bool active = false;
            iceHP[row][col] = 0;

            if (level == 1 && row < 3) {
                int widths[] = {6, 10, 14};
                int start = (BOARD_COLS - widths[row]) / 2;
                active = col >= start && col < start + widths[row];
            }
            else if (level == 2) {
                active = row < 5 && (
                    (row % 2 == 0 && col >= 1 && col <= 13) ||
                    (row % 2 == 1 && col >= 6 && col <= 18));
            }
            else if (level == 3 && row < 5) {
                int widths[] = {6, 12, 18, 12, 6};
                int start = (BOARD_COLS - widths[row]) / 2;
                active = col >= start && col < start + widths[row];
            }
            else if (level == 4) {
                active = row < 5 && (
                    (row == 0 && col >= 3 && col <= 16) ||
                    (row == 1 && (col <= 5 || col >= 14)) ||
                    (row == 2 && (col <= 5 || col >= 14)) ||
                    (row == 3 && col >= 3 && col <= 16) ||
                    (row == 4 && col >= 8 && col <= 11));
            }
            else if (level >= 5) {
                int patternLevel = level <= 10 ? level : 6 + ((level - 11) % 5);

                if (patternLevel == 5) {
                    active = row < 5 && (
                        (row == 0 && col >= 2 && col <= 17) ||
                        (row == 1 && col >= 4 && col <= 15) ||
                        (row == 2 && col >= 1 && col <= 18) ||
                        (row == 3 && col >= 5 && col <= 14) ||
                        (row == 4 && col >= 2 && col <= 17));
                }
                else if (patternLevel == 6) {
                    active = row < 5 && (
                        (row % 2 == 0 && col >= 1 && col <= 18) ||
                        (row % 2 == 1 && col >= 5 && col <= 14));
                }
                else if (patternLevel == 7) {
                    active = row < 5 && (
                        (col >= 1 && col <= 4) ||
                        (col >= 15 && col <= 18) ||
                        (row == 2 && col >= 5 && col <= 14));
                }
                else if (patternLevel == 8) {
                    if (row < 5) {
                        int widths[] = {4, 10, 16, 10, 4};
                        int start = (BOARD_COLS - widths[row]) / 2;
                        active = col >= start && col < start + widths[row];
                    }
                }
                else if (patternLevel == 9) {
                    active = row < 4 && (
                        (col >= 2 && col <= 4) ||
                        (col >= 8 && col <= 10) ||
                        (col >= 15 && col <= 17));
                }
                else if (patternLevel == 10) {
                    int widths[] = {10, 14, 14, 10};
                    if (row < 4) {
                        int start = (BOARD_COLS - widths[row]) / 2;
                        active = col >= start && col < start + widths[row];
                    }
                }
            }

            if (active) {
                const string palette = "RGBYP";
                int colorIndex = level == 10
                    ? (row + (col / 3)) % getColorCount()
                    : (row * 3 + col / 2 + level) % getColorCount();
                board[row][col] = palette[colorIndex];

                int obstaclePattern = level <= 10 ? level : 6 + ((level - 11) % 5);
                bool stoneLevel = obstaclePattern == 6 || obstaclePattern == 7 || obstaclePattern == 10;
                bool iceLevel = obstaclePattern == 8 || obstaclePattern == 9 || obstaclePattern == 10;

                if (row >= 1 && row <= 4 && stoneLevel &&
                    (row * 11 + col * 7 + obstaclePattern * 3) % 23 == 0 &&
                    !(level == 10 && col >= 8 && col <= 11)) {
                    board[row][col] = '#';
                }
                else if (row >= 1 && row <= 4 && iceLevel &&
                    (row * 5 + col * 9 + obstaclePattern * 4) % 19 == 0 &&
                    !(level == 10 && col >= 8 && col <= 11)) {
                    board[row][col] = '*';
                    iceHP[row][col] = 2;
                }
            } else {
                board[row][col] = ' ';
            }
        }
    }

    aim = 0;
    shooterCol = BOARD_COLS / 2;
    currentBubble = chooseSmartBubble();
    nextBubble = chooseSmartBubble();
}

// WARNA GELEMBUNG
// ==========================================

int getBubbleColor(char bubble) {
    switch (bubble) {
        case 'R': return 5;
        case 'G': return 4;
        case 'B': return 1;
        case 'Y': return 2;
        case 'P': return 6;
        default: return 3;
    }
}

// ==========================================
// MENGGAMBAR PAPAN PERMAINAN
// ==========================================

void drawGame() {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    if (height < 20 || width < 50) {
        mvprintw(0, 0, "Terminal minimal 50 x 20.");
        mvprintw(2, 0, "Perbesar terminal.");
        mvprintw(4, 0, "Tekan Q untuk kembali.");
        refresh();
        return;
    }

    box(stdscr, 0, 0);

    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(1, (width - (int)GAME_NAME.length()) / 2,
             "%s", GAME_NAME.c_str());
    attroff(COLOR_PAIR(1) | A_BOLD);

    mvprintw(2, 3, "LEVEL: %d", level);
    mvprintw(3, 3, "SHOTS REMAINING: %d", shotsRemaining);

    mvprintw(2, width - 17, "SCORE: %d", score);

    int startX = (width - BOARD_COLS * 2) / 2;
    int startY = 4;

    // Papan gelembung dan rintangan
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            char tile = board[row][col];
            int x = startX + col * 2;
            int y = startY + row;

            if (isBubble(tile)) {
                attron(COLOR_PAIR(getBubbleColor(tile)) | A_BOLD);
                mvaddch(y, x, 'O');
                attroff(COLOR_PAIR(getBubbleColor(tile)) | A_BOLD);
            } else if (tile == '#') {
                attron(COLOR_PAIR(3) | A_BOLD);
                mvaddch(y, x, '#');
                attroff(COLOR_PAIR(3) | A_BOLD);
            } else if (tile == '*') {
                attron(COLOR_PAIR(1) | A_BOLD);
                mvaddch(y, x, iceHP[row][col] == 1 ? '+': '*');
                attroff(COLOR_PAIR(1) | A_BOLD);
            } else {
                mvaddch(y, x, '.');
            }
        }
    }

    // Panduan bidik vertikal
    int guideX = startX + shooterCol * 2;

    for (int row = ROWS - 1; row >= 0; row--) {
        if (board[row][shooterCol] != ' ') break;

        attron(COLOR_PAIR(3) | A_DIM);
        mvaddch(startY + row, guideX, ':');
        attroff(COLOR_PAIR(3) | A_DIM);
    }

    attron(COLOR_PAIR(3) | A_DIM);
    mvaddch(startY + ROWS, guideX, ':');
    mvaddch(startY + ROWS + 1, guideX, ':');
    attroff(COLOR_PAIR(3) | A_DIM);

    // Meriam arcade
    int shooterX = startX + shooterCol * 2;
    int shooterY = startY + ROWS + 2 + recoilOffset;

    attron(COLOR_PAIR(3) | A_BOLD);
    mvprintw(shooterY, shooterX - 3, "  /-\\");
    mvprintw(shooterY + 1, shooterX - 3, " /   \\");
    mvprintw(shooterY + 2, shooterX - 3, "|     |");
    mvprintw(shooterY + 3, shooterX - 3, " \\___/");
    attroff(COLOR_PAIR(3) | A_BOLD);

    // Peluru aktif di tengah meriam
    attron(COLOR_PAIR(getBubbleColor(currentBubble)) | A_BOLD);
    mvaddch(shooterY + 2, shooterX, 'O');
    attroff(COLOR_PAIR(getBubbleColor(currentBubble)) | A_BOLD);

    mvprintw(shooterY + 2, width - 16, "NEXT:");

    attron(COLOR_PAIR(getBubbleColor(nextBubble)) | A_BOLD);
    mvaddch(shooterY + 2, width - 8, 'O');
    attroff(COLOR_PAIR(getBubbleColor(nextBubble)) | A_BOLD);

    mvprintw(height - 3, 2,
             "LEFT/RIGHT: Move | SPACE: Shoot | X: Swap | P: Pause | Q: Menu");

    refresh();
}

// ==========================================
// SISTEM MATCH-3 DAN ANIMASI
// ==========================================

using Position = pair<int, int>;

vector<Position> findCluster(int startRow, int startCol) {
    vector<Position> cluster;
    bool visited[ROWS][BOARD_COLS] = {};

    char target = board[startRow][startCol];

    if (!isBubble(target)) return cluster;

    queue<Position> pending;
    pending.push({startRow, startCol});
    visited[startRow][startCol] = true;

    const int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    while (!pending.empty()) {
        Position current = pending.front();
        pending.pop();

        int row = current.first;
        int col = current.second;

        cluster.push_back(current);

        for (int i = 0; i < 8; i++) {
            int nr = row + dr[i];
            int nc = col + dc[i];

            if (nr < 0 || nr >= ROWS ||
                nc < 0 || nc >= BOARD_COLS) {
                continue;
            }

            if (!visited[nr][nc] && board[nr][nc] == target) {
                visited[nr][nc] = true;
                pending.push({nr, nc});
            }
        }
    }

    return cluster;
}

void animatePop(const vector<Position>& cluster) {
    int startX = (getmaxx(stdscr) - BOARD_COLS * 2) / 2;
    const int startY = 4;
    const int minX = startX;
    const int maxX = startX + (BOARD_COLS - 1) * 2;
    const int minY = startY;
    const int maxY = startY + ROWS - 1;

    const int particleDX[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
    const int particleDY[8] = {0, 0, -1, 1, -1, -1, 1, 1};
    const char effects[4] = {'*', '+', 'x', '.'};

    // Partikel mengikuti warna asli setiap gelembung
    for (int frame = 0; frame < 4; frame++) {
        drawGame();

        for (const Position& pos : cluster) {
            int row = pos.first;
            int col = pos.second;
            int centerX = startX + col * 2;
            int centerY = startY + row;
            char bubble = board[row][col];
            int color = getBubbleColor(bubble);

            attron(COLOR_PAIR(color) | A_BOLD);
            mvaddch(centerY, centerX, effects[frame]);

            for (int p = 0; p < 8; p++) {
                int px = centerX + particleDX[p] * (frame + 1);
                int py = centerY + particleDY[p] * (frame + 1);

                if (px >= minX && px <= maxX &&
                    py >= minY && py <= maxY) {
                    mvaddch(py, px, frame < 2 ? '*' : '.');
                }
            }

            attroff(COLOR_PAIR(color) | A_BOLD);
        }

        refresh();
        napms(65);
    }

    // Hapus gelembung setelah efek selesai
    for (const Position& pos : cluster) {
        board[pos.first][pos.second] = ' ';
    }

    score += static_cast<int>(cluster.size()) * 10;

    if (cluster.size() > 3) {
        score += static_cast<int>(cluster.size() - 3) * 20;
    }
}

void removeFloatingBubbles() {
    bool connected[ROWS][BOARD_COLS] = {};
    queue<Position> pending;

    const int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

    // Semua objek di baris atas menjadi penyangga.
    for (int col = 0; col < BOARD_COLS; col++) {
        if (board[0][col] != ' ') {
            connected[0][col] = true;
            pending.push({0, col});
        }
    }

    // Batu dan es juga dapat menjadi penyangga.
    while (!pending.empty()) {
        Position current = pending.front();
        pending.pop();

        for (int i = 0; i < 8; i++) {
            int nr = current.first + dr[i];
            int nc = current.second + dc[i];

            if (nr < 0 || nr >= ROWS ||
                nc < 0 || nc >= BOARD_COLS) {
                continue;
            }

            if (!connected[nr][nc] && board[nr][nc] != ' ') {
                connected[nr][nc] = true;
                pending.push({nr, nc});
            }
        }
    }

    // Hanya gelembung warna yang boleh jatuh.
    vector<Position> floating;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            if (isBubble(board[row][col]) && !connected[row][col]) {
                floating.push_back({row, col});
            }
        }
    }

    if (floating.empty()) return;

    int startX = (getmaxx(stdscr) - BOARD_COLS * 2) / 2;
    int startY = 4;

    // Efek kilatan sebelum gelembung jatuh
    for (int flash = 0; flash < 2; flash++) {
        drawGame();

        for (const Position& pos : floating) {
            char bubble = board[pos.first][pos.second];
            attron(COLOR_PAIR(getBubbleColor(bubble)) | A_BOLD);
            mvaddch(startY + pos.first, startX + pos.second * 2,
                    flash == 0 ? '*' : 'O');
            attroff(COLOR_PAIR(getBubbleColor(bubble)) | A_BOLD);
        }

        refresh();
        napms(70);
    }

    // Animasi jatuh bertahap
    for (int step = 1; step <= 6; step++) {
        drawGame();

        // Sembunyikan posisi awal gelembung
        for (const Position& pos : floating) {
            mvaddch(startY + pos.first,
                    startX + pos.second * 2, ' ');
        }

        // Gambar gelembung pada posisi baru
        for (const Position& pos : floating) {
            int y = startY + pos.first + step;
            char bubble = board[pos.first][pos.second];

            if (y < startY + ROWS) {
                attron(COLOR_PAIR(getBubbleColor(bubble)) | A_BOLD);
                mvaddch(y, startX + pos.second * 2, 'O');
                attroff(COLOR_PAIR(getBubbleColor(bubble)) | A_BOLD);
            }
        }

        refresh();
        napms(65);
    }

    // Hapus gelembung setelah animasi selesai
    for (const Position& pos : floating) {
        board[pos.first][pos.second] = ' ';
    }

    score += static_cast<int>(floating.size()) * 5;
}

bool isBoardEmpty() {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            if (isBubble(board[row][col])) return false;
        }
    }

    return true;
}

// ==========================================
// SISTEM PENEMBAKAN
// ==========================================

char chooseSmartBubble() {
    const char colors[] = { 'R', 'G', 'B', 'Y', 'P' };
    int counts[5] = {};
    int scores[5] = {};

    // Hitung warna yang masih ada di papan.
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            for (int i = 0; i < 5; i++) {
                if (board[row][col] == colors[i]) {
                    counts[i]++;
                }
            }
        }
    }

    // Cari peluang mencocokkan warna pada kolom tembak.
    for (int col = 1; col < BOARD_COLS - 1; col++) {
        int targetRow = -1;

        for (int row = ROWS - 1; row >= 0; row--) {
            if (board[row][col] != ' ') {
                targetRow = row + 1;
                break;
            }

            if (row == 0) targetRow = 0;
        }

        if (targetRow < 0 || targetRow >= ROWS) continue;

        for (int i = 0; i < 5; i++) {
            if (counts[i] == 0) continue;

            int neighbors = 0;

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;

                    int r = targetRow + dr;
                    int c = col + dc;

                    if (r >= 0 && r < ROWS &&
                        c >= 0 && c < BOARD_COLS &&
                        board[r][c] == colors[i]) {
                        neighbors++;
                    }
                }
            }

            int candidateScore = neighbors * 100 + counts[i];

            if (candidateScore > scores[i]) {
                scores[i] = candidateScore;
            }
        }
    }

    int bestScore = -1;
    int candidates[5] = {};
    int candidateCount = 0;

    for (int i = 0; i < 5; i++) {
        if (counts[i] == 0) continue;

        if (scores[i] > bestScore) {
            bestScore = scores[i];
            candidateCount = 0;
        }

        if (scores[i] == bestScore) {
            candidates[candidateCount++] = i;
        }
    }

    if (candidateCount == 0) return currentBubble;

    return colors[candidates[rand() % candidateCount]];
}

void shootBubble() {
    int startX = (getmaxx(stdscr) - BOARD_COLS * 2) / 2;
    int targetRow = -1;

    recoilOffset = 1;
    drawGame();
    napms(85);
    recoilOffset = 0;
    drawGame();

    for (int row = ROWS - 1; row >= 0; row--) {
        if (board[row][shooterCol] != ' ') {
            if (board[row][shooterCol] == '*') {
                iceHP[row][shooterCol]--;

                if (iceHP[row][shooterCol] <= 0) {
                    board[row][shooterCol] = ' ';
                    iceHP[row][shooterCol] = 0;
                    removeFloatingBubbles();
                }

                shotsRemaining--;
                currentBubble = nextBubble;
                nextBubble = chooseSmartBubble();

                if (isBoardEmpty()) {
                    score += 100;
                    levelComplete = true;
                } else if (shotsRemaining <= 0) {
                    gameOver = true;
                }

                drawGame();
                return;
            }

            targetRow = row + 1;
            break;
        }

        drawGame();
        int projectileX = startX + shooterCol * 2;
        int projectileY = 4 + row;

        attron(COLOR_PAIR(getBubbleColor(currentBubble)) | A_BOLD);
        mvaddch(projectileY, projectileX, 'O');
        attroff(COLOR_PAIR(getBubbleColor(currentBubble)) | A_BOLD);
        refresh();
        napms(65);

        if (row == 0) targetRow = 0;
    }

    if (targetRow < 0 || targetRow >= ROWS ||
        board[targetRow][shooterCol] != ' ') {
        gameOver = true;
        return;
    }

    board[targetRow][shooterCol] = currentBubble;
    shotsRemaining--;

    vector<Position> cluster = findCluster(targetRow, shooterCol);

    if (cluster.size() >= 3) {
        animatePop(cluster);
        removeFloatingBubbles();
    }

    currentBubble = nextBubble;
    nextBubble = chooseSmartBubble();

    if (isBoardEmpty()) {
        score += 100;
        levelComplete = true;
    } else if (shotsRemaining <= 0) {
        gameOver = true;
    }

    drawGame();
}

// ==========================================
// PAUSE
// ==========================================

void pauseGame() {
    mvprintw(2, 2, "GAME PAUSED - Press any key to continue");
    refresh();
    getch();
}

// ==========================================
// GAME LOOP TAHAP 2
// ==========================================

int showVictoryScreen() {
    int h, w;

    for (int frame = 0; frame < 20; frame++) {
        clear();
        getmaxyx(stdscr, h, w);
        box(stdscr, 0, 0);

        for (int burst = 0; burst < 3; burst++) {
            int cx = w / 2 + (burst - 1) * 13;
            int cy = h / 2 - 2;
            int radius = frame % 7 + 1;

            attron(COLOR_PAIR(burst == 1 ? 2 : 1) | A_BOLD);
            for (int p = 0; p < 12; p++) {
                int dx = (p % 4 - 2) * radius;
                int dy = (p / 4 - 1) * radius / 2;
                int x = cx + dx;
                int y = cy + dy;

                if (x > 1 && x < w - 1 && y > 1 && y < h - 1)
                    mvaddch(y, x, (frame % 2) ? '*' : '+');
            }
            attroff(COLOR_PAIR(burst == 1 ? 2 : 1) | A_BOLD);
        }

        attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(h / 2 - 5, (w - 10) / 2, "VICTORY!");
        attroff(COLOR_PAIR(2) | A_BOLD);

        attron(COLOR_PAIR(1) | A_BOLD);
        mvprintw(h / 2 + 2, (w - 20) / 2, "LEVEL %d CLEARED!", level);
        attroff(COLOR_PAIR(1) | A_BOLD);

        refresh();
        napms(180);
    }

    clear();
    getmaxyx(stdscr, h, w);
    box(stdscr, 0, 0);

    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(h / 2 - 5, (w - 12) / 2, "* VICTORY *");
    mvprintw(h / 2 - 1, (w - 20) / 2, "SCORE: %d", score);
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(h / 2 + 2, (w - 22) / 2, "LEVEL %d COMPLETED", level);
    attroff(COLOR_PAIR(1) | A_BOLD);

    attron(COLOR_PAIR(7) | A_BOLD);
    mvprintw(h / 2 + 5, (w - 24) / 2, " R - RETRY   N - NEXT ");
    attroff(COLOR_PAIR(7) | A_BOLD);

    refresh();
    int choice;
    do {
        choice = getch();
    } while (choice != 'r' && choice != 'R' &&
             choice != 'n' && choice != 'N');
    return choice;
}

int showDefeatScreen() {
    int h, w;

    for (int frame = 0; frame < 18; frame++) {
        clear();
        getmaxyx(stdscr, h, w);
        box(stdscr, 0, 0);

        attron(COLOR_PAIR(5) | A_BOLD);
        for (int i = 0; i < 45; i++) {
            int x = 2 + (i * 13 + frame * 5) % (w - 4);
            int y = 2 + (i * 3 + frame * 2) % (h - 4);
            mvaddch(y, x, (i % 2) ? 'o' : '.');
        }
        attroff(COLOR_PAIR(5) | A_BOLD);

        attron(COLOR_PAIR(5) | A_BOLD);
        mvprintw(h / 2 - 4, (w - 8) / 2,
                 (frame % 2) ? "DEFEAT!" : "DEFEAT !");
        attroff(COLOR_PAIR(5) | A_BOLD);

        attron(COLOR_PAIR(6) | A_BOLD);
        mvprintw(h / 2 + 1, (w - 22) / 2, "THE BUBBLES WON...");
        attroff(COLOR_PAIR(6) | A_BOLD);

        refresh();
        napms(180);
    }

    clear();
    getmaxyx(stdscr, h, w);
    box(stdscr, 0, 0);

    attron(COLOR_PAIR(5) | A_BOLD);
    mvprintw(h / 2 - 5, (w - 10) / 2, "DEFEAT!");
    attroff(COLOR_PAIR(5) | A_BOLD);

    attron(COLOR_PAIR(6) | A_BOLD);
    mvprintw(h / 2 - 2, (w - 20) / 2, "LEVEL: %d", level);
    mvprintw(h / 2, (w - 20) / 2, "SCORE: %d", score);
    attroff(COLOR_PAIR(6) | A_BOLD);

    attron(COLOR_PAIR(7) | A_BOLD);
    mvprintw(h / 2 + 3, (w - 16) / 2, " R - RETRY ");
    attroff(COLOR_PAIR(7) | A_BOLD);

    attron(COLOR_PAIR(8) | A_BOLD);
    mvprintw(h / 2 + 5, (w - 17) / 2, " E - EXIT GAME ");
    attroff(COLOR_PAIR(8) | A_BOLD);

    refresh();
    int choice;
    do {
        choice = getch();
    } while (choice != 'r' && choice != 'R' &&
             choice != 'e' && choice != 'E');
    return choice;
}
int mapNodeX(int index, int width) {
    int row = 4 - index / 2;
    int slot = index % 2;
    int side = (row % 2 == 0) ? slot : 1 - slot;
    return width / 2 + (side == 0 ? -10 : 10);
}

int mapNodeY(int index, int height) {
    return height / 2 + 6 - (index / 2) * 3;
}

void drawLevelMap(int selected) {
    clear();

    int height, width;
    getmaxyx(stdscr, height, width);

    if (height < 22 || width < 50) {
        mvprintw(0, 0, "Terminal minimal 50 x 22.");
        mvprintw(2, 0, "Perbesar terminal.");
        refresh();
        return;
    }

    box(stdscr, 0, 0);

    int pageStart = ((selected - 1) / 10) * 10 + 1;

    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(2, (width - 12) / 2, "LEVEL MAP");
    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(3));
    mvprintw(3, (width - 24) / 2,
             "ADVENTURE JOURNEY");
    attroff(COLOR_PAIR(3));

    // Jalur penghubung antarlevel
    for (int i = 0; i < 9; i++) {
        int x1 = mapNodeX(i, width);
        int y1 = mapNodeY(i, height);
        int x2 = mapNodeX(i + 1, width);
        int y2 = mapNodeY(i + 1, height);

        attron(COLOR_PAIR(1) | A_BOLD);

        if (y1 == y2) {
            for (int x = min(x1, x2) + 3; x < max(x1, x2) - 2; x++)
                mvaddch(y1, x, ACS_HLINE);
        } else {
            for (int y = min(y1, y2) + 1; y < max(y1, y2); y++)
                mvaddch(y, x1, ACS_VLINE);
        }

        attroff(COLOR_PAIR(1) | A_BOLD);
    }

    // Titik level
    for (int i = 0; i < 10; i++) {
        int number = pageStart + i;
        int x = mapNodeX(i, width);
        int y = mapNodeY(i, height);

        if (number < highestUnlockedLevel) {
            attron(COLOR_PAIR(4) | A_BOLD);
            mvprintw(y, x - 2, "*%02d*", number);
            attroff(COLOR_PAIR(4) | A_BOLD);
        } else if (number == highestUnlockedLevel) {
            attron(COLOR_PAIR(2) | A_BOLD);
            mvprintw(y, x - 2, ">%02d<", number);
            attroff(COLOR_PAIR(2) | A_BOLD);
        } else {
            attron(COLOR_PAIR(3));
            mvprintw(y, x - 2, "[##]");
            attroff(COLOR_PAIR(3));
        }

        if (number == selected) {
            attron(COLOR_PAIR(7) | A_BOLD);
            mvprintw(y - 1, x - 2, "  ^ ");
            attroff(COLOR_PAIR(7) | A_BOLD);
        }
    }

    attron(COLOR_PAIR(3));
    mvprintw(5, 4, "PAGE %d", (pageStart - 1) / 10 + 1);
    mvprintw(height - 4, 3, "* COMPLETED   > CURRENT   [##] LOCKED");
    mvprintw(height - 2, 3, "ARROWS: MOVE  ENTER: PLAY  [ ]: PAGE  Q: BACK");
    attroff(COLOR_PAIR(3));

    refresh();
}

int selectLevel() {
    int selected = highestUnlockedLevel;

    while (true) {
        drawLevelMap(selected);

        int key = getch();
        int pageStart = ((selected - 1) / 10) * 10 + 1;

        switch (key) {
            case KEY_UP:
            case KEY_LEFT:
            case 'w':
            case 'W':
            case 'a':
            case 'A':
                if (selected > pageStart) selected--;
                break;

            case KEY_DOWN:
            case KEY_RIGHT:
            case 's':
            case 'S':
            case 'd':
            case 'D':
                if (selected < pageStart + 9 &&
                    selected < highestUnlockedLevel) {
                    selected++;
                }
                break;

            case '[':
                if (pageStart > 1)
                    selected = pageStart - 1;
                break;

            case ']':
                if (pageStart + 10 <= highestUnlockedLevel)
                    selected = pageStart + 10;
                break;

            case 10:
            case KEY_ENTER:
                return selected;

            case 27:
            case 'q':
            case 'Q':
                return 0;
        }
    }
}

void startGame(int chosenLevel) {
    score = 0;
    level = chosenLevel;
    configureLevel();
    initializeBoard();

    bool playing = true;

    while (playing) {
        drawGame();
        int key = getch();

        switch (key) {
            case KEY_LEFT:
            case 'a':
            case 'A':
                if (shooterCol > 0) shooterCol--;
                break;

            case KEY_RIGHT:
            case 'd':
            case 'D':
                if (shooterCol < BOARD_COLS - 1) shooterCol++;
                break;

            case ' ':
                if (!levelComplete && !gameOver) shootBubble();
                break;

            case 'x':
            case 'X': {
                char temp = currentBubble;
                currentBubble = nextBubble;
                nextBubble = temp;
                break;
            }

            case 'p':
            case 'P':
                pauseGame();
                break;

            case 'q':
            case 'Q':
                playing = false;
                break;
        }

        if (levelComplete) {
            if (level >= highestUnlockedLevel)
                highestUnlockedLevel = level + 1;

            int choice = showVictoryScreen();

            if (choice == 'r' || choice == 'R') {
                configureLevel();
                initializeBoard();
            } else {
                level++;
                configureLevel();
                initializeBoard();
            }
        } else if (gameOver) {
            int choice = showDefeatScreen();

            if (choice == 'r' || choice == 'R') {
                configureLevel();
                initializeBoard();
            } else {
                exitRequested = true;
                playing = false;
            }
        }
    }
}

// ==========================================
// MENU INTERAKTIF
// ==========================================

void mainMenu() {
    int selected = 0;
    bool running = true;

    while (running) {
        drawMenu(selected);

        int key = getch();

        switch (key) {
            case KEY_UP:
            case 'w':
            case 'W':
                selected--;
                if (selected < 0) selected = MENU_COUNT - 1;
                break;

            case KEY_DOWN:
            case 's':
            case 'S':
                selected++;
                if (selected >= MENU_COUNT) selected = 0;
                break;

            case 10:
            case KEY_ENTER:
                if (selected == 0) {
                    int chosenLevel = selectLevel();

                    if (chosenLevel > 0)
                        startGame(chosenLevel);

                    if (exitRequested)
                        running = false;
                } else if (selected == 1) {
                    showInstructions();
                } else if (selected == 2) {
                    running = false;
                }
                break;

            case 'q':
            case 'Q':
                running = false;
                break;
        }
    }
}

// ==========================================
// MAIN
// ==========================================

int main() {
    initializeGame();

    openingAnimation();

    mainMenu();

    clear();
    mvprintw(2, 3, "Thank you for playing BUBBLE SHOOTER!");
    refresh();

    napms(1000);
    endwin();

    return 0;
}

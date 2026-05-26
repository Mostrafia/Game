#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

const int WIDTH = 30;
const int HEIGHT = 15;

struct Entity {
    int x, y;
};

class BalloonGame {
private:
    int playerX;
    vector<Entity> balloons;
    vector<Entity> bullets;
    int score;
    bool gameOver;

    void SpawnBalloon() {
        if (rand() % 10 == 0) {
            Entity newBalloon;
            newBalloon.x = rand() % (WIDTH - 2) + 1;
            newBalloon.y = 0;
            balloons.push_back(newBalloon);
        }
    }

public:
    BalloonGame() {
        playerX = WIDTH / 2;
        score = 0;
        gameOver = false;
        srand(GetTickCount());
    }

    void Draw() {
        COORD coord = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        for (int i = 0; i < WIDTH; i++) cout << "#";
        cout << "\n";

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == 0 || x == WIDTH - 1) {
                    cout << "#";
                }
                else if (y == HEIGHT - 1 && (x == playerX || x == playerX - 1 || x == playerX + 1)) {
                    if (x == playerX - 1) cout << "[";
                    else if (x == playerX) cout << "╦";
                    else if (x == playerX + 1) cout << "]";
                }
                else {
                    bool printed = false;
                    for (const auto& b : balloons) {
                        if (b.x == x && b.y == y) {
                            cout << "O";
                            printed = true;
                            break;
                        }
                    }
                    if (!printed) {
                        for (const auto& bul : bullets) {
                            if (bul.x == x && bul.y == y) {
                                cout << "*";
                                printed = true;
                                break;
                            }
                        }
                    }

                    if (!printed) cout << " ";
                }
            }
            cout << "\n";
        }
        for (int i = 0; i < WIDTH; i++) cout << "#";
        cout << "\n";

        cout << "SCORE: " << score << "   [A/D: Move | Space: Shoot]\n";
    }

    void Input() {
        if (GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState(VK_LEFT) & 0x8000) {
            if (playerX > 2) playerX--;
        }
        if (GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState(VK_RIGHT) & 0x8000) {
            if (playerX < WIDTH - 3) playerX++;
        }
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
            Entity newBullet;
            newBullet.x = playerX;
            newBullet.y = HEIGHT - 2;

            if (bullets.empty() || bullets.back().y < HEIGHT - 4) {
                bullets.push_back(newBullet);
            }
        }
        if (GetAsyncKeyState('X') & 0x8000) {
            gameOver = true;
        }
    }

    void Logic() {
        for (size_t i = 0; i < bullets.size(); ) {
            bullets[i].y--;
            if (bullets[i].y < 0) {
                bullets.erase(bullets.begin() + i);
            } else {
                i++;
            }
        }

        static int speedCounter = 0;
        speedCounter++;
        if (speedCounter % 3 == 0) {
            for (size_t i = 0; i < balloons.size(); ) {
                balloons[i].y++;
                if (balloons[i].y >= HEIGHT - 1) {
                    balloons.erase(balloons.begin() + i);
                } else {
                    i++;
                }
            }
        }

        for (size_t b_idx = 0; b_idx < balloons.size(); b_idx++) {
            for (size_t bul_idx = 0; bul_idx < bullets.size(); bul_idx++) {
                if (balloons[b_idx].x == bullets[bul_idx].x &&
                    (balloons[b_idx].y == bullets[bul_idx].y || balloons[b_idx].y == bullets[bul_idx].y - 1)) {

                    balloons.erase(balloons.begin() + b_idx);
                    bullets.erase(bullets.begin() + bul_idx);
                    score += 10;
                    b_idx--;
                    break;
                }
            }
        }

        SpawnBalloon();
    }

    bool IsGameOver() { return gameOver; }
};

int main() {
    system("cls");

    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);

    BalloonGame game;

    while (!game.IsGameOver()) {
        game.Draw();
        game.Input();
        game.Logic();
        Sleep(30);
    }

    system("cls");
    cout << "==============================\n";
    cout << "          GAME OVER           \n";
    cout << "==============================\n";
    return 0;
}

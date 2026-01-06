#include "FEHLCD.h"
#include "FEHUtility.h"
#include "FEHkeyboard.h"
#include "FEHImages.h"
#include <FEHRandom.h>
#include <vector>
#include <cmath>
#include <chrono>
#include <algorithm>
#include <string>
#include <sstream>
#include <iomanip>

// Start timer
float start_time = TimeNow();

// Define global variables
int x1min = 115, x1max = 215;
int x2min = 0, x2max = 110;
int x3min = 250, x3max = 320;
int y1min = 65, y1max = 95;
int y2min = 100, y2max = 130;
int y3min = 135, y3max = 165;
int y4min = 170, y4max = 200;
int y5min = 210, y5max = 240;
int y6min = 0, y6max = 20;
int x_pos, y_pos;
int player_x = 145, player_y = 100;
int kills = 0;
double best_time = 0.0;
int best_kills = 0;
int hits = 0;

// Define sprites
FEHImage Toad("Toad.png");
FEHImage Goomba("Goomba.png");
FEHImage Map("Map.png");
FEHImage Fire("Fireball.png");

// Goomba struct
struct Enemy{
    int enemy_x;
    int enemy_y;
    bool alive;
};

// Fireball struct
struct Fireball{
    int fire_x;
    int fire_y;
    int dx;
    int dy;
    bool active;
};

// Return to menu function
void ReturnToMenu() {
    LCD.SetFontColor(DEEPSKYBLUE);
    LCD.FillRectangle(0,210,110,30);
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(1.0f);
    LCD.WriteAt("Return", 15, 215);
}

// Timer function
void UpdateTimer() {
    float elapsed_time = TimeNow() - start_time;
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << elapsed_time;
    LCD.SetFontScale(0.5f);
    LCD.SetFontColor(WHITE);
    LCD.WriteAt((std::string("Time: ") + ss.str() + std::string(" s")), 5, 5);
}

// Update kills
void UpdateKills() {
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5f);
    LCD.WriteAt("Kills: " + std::to_string(kills), 5, 30);
}

// Health Bar
void UpdateHealthBar() {
    LCD.SetFontColor(WHITE);
    LCD.DrawRectangle(100, 10, 120, 10);
    LCD.SetFontColor(RED);
    int width = 118 - (hits * 30);
    if (width < 0) width = 0;
    LCD.FillRectangle(101, 11, width, 8);
}

// Game over function
void GameOver() {
    LCD.Clear(BLACK);
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(2.0f);
    LCD.WriteAt("Game Over", 65, 100);
    LCD.SetFontScale(1.0f);
}

// Menu display function
void DisplayMenu() {
    LCD.Clear(BLACK);
    LCD.SetFontColor(DEEPSKYBLUE);
    LCD.FillRectangle(115,65,100,30);
    LCD.FillRectangle(115,100,100,30);
    LCD.FillRectangle(115,135,100,30);
    LCD.FillRectangle(115,170,100,30);

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(2.0f);
    LCD.WriteAt("GOOMBA SMASH", 15, 20);
    LCD.SetFontScale(1.0f);
    LCD.WriteAt("Start", 135, 70);
    LCD.WriteAt("Stats", 135, 105);
    LCD.WriteAt("Instr", 135, 140);
    LCD.WriteAt("Credits", 122, 175);
}

// Map drawing function
void DrawMap() {
    Map.Draw(-15,0);
}

// Enemy function
void DrawEnemies(std::vector<Enemy> &enemies) {
    int spawn_chance = Random.RandInt() % 100;
    if (spawn_chance < 5) {
        Enemy e;
        e.enemy_x = Random.RandInt() % 280 + 20; // random X
        e.enemy_y = Random.RandInt() % 180 + 20; // random Y
        e.alive = true;
        enemies.push_back(e);
        Goomba.Draw(e.enemy_x, e.enemy_y);
    }

    // Enemy movement
    for (auto &enemy : enemies) {
        if (!enemy.alive) continue;

        int direction = Random.RandInt() % 4;
        switch (direction) {
            case 0: { // Move up
                if (enemy.enemy_y > 50) {
                    LCD.SetFontColor(BLACK);
                    LCD.FillRectangle(enemy.enemy_x, enemy.enemy_y, 30, 30);
                    enemy.enemy_y -= 2;
                    Map.Draw(-15,0);
                    UpdateHealthBar();
                    Goomba.Draw(enemy.enemy_x, enemy.enemy_y);
                    Toad.Draw(player_x, player_y);

                    // Redraw other goombas
                    for (auto &e : enemies) {
                        if (e.alive && !(e.enemy_x == enemy.enemy_x && e.enemy_y == enemy.enemy_y)) {
                            Goomba.Draw(e.enemy_x, e.enemy_y);
                        }
                    }
                }
                break;
            }
            case 1: { // Move down
                if (enemy.enemy_y < 170) {
                    LCD.SetFontColor(BLACK);
                    LCD.FillRectangle(enemy.enemy_x, enemy.enemy_y, 30, 30);
                    enemy.enemy_y += 2;
                    Map.Draw(-15,0);
                    UpdateHealthBar();
                    Goomba.Draw(enemy.enemy_x, enemy.enemy_y);
                    Toad.Draw(player_x, player_y);

                    // Redraw other goombas
                    for (auto &e : enemies) {
                        if (e.alive && !(e.enemy_x == enemy.enemy_x && e.enemy_y == enemy.enemy_y)) {
                            Goomba.Draw(e.enemy_x, e.enemy_y);
                        }
                    }
                }
                break;
            }
            case 2: { // Move left
                if (enemy.enemy_x > 50) {
                    LCD.SetFontColor(BLACK);
                    LCD.FillRectangle(enemy.enemy_x, enemy.enemy_y, 30, 30);
                    enemy.enemy_x -= 2;
                    Map.Draw(-15,0);
                    UpdateHealthBar();
                    Goomba.Draw(enemy.enemy_x, enemy.enemy_y);
                    Toad.Draw(player_x, player_y);

                    // Redraw other goombas
                    for (auto &e : enemies) {
                        if (e.alive && !(e.enemy_x == enemy.enemy_x && e.enemy_y == enemy.enemy_y)) {
                            Goomba.Draw(e.enemy_x, e.enemy_y);
                        }
                    }
                }
                break;
            }
            case 3: { // Move right
                if (enemy.enemy_x < 250) {
                    LCD.SetFontColor(BLACK);
                    LCD.FillRectangle(enemy.enemy_x, enemy.enemy_y, 30, 30);
                    enemy.enemy_x += 2;
                    Map.Draw(-15,0);
                    UpdateHealthBar();
                    Goomba.Draw(enemy.enemy_x, enemy.enemy_y);
                    Toad.Draw(player_x, player_y);

                    // Redraw other goombas
                    for (auto &e : enemies) {
                        if (e.alive && !(e.enemy_x == enemy.enemy_x && e.enemy_y == enemy.enemy_y)) {
                            Goomba.Draw(e.enemy_x, e.enemy_y);
                        }
                    }
                }
                break;
            }
        }
    }
}

// Fireball function
void DrawFireballs(std::vector<Enemy> &enemies,std::vector<Fireball> &fireballs) {
    float elapsed_time = TimeNow() - start_time;
    // Fireball spawn chance
    for (auto &enemy : enemies) {
        if (!enemy.alive) continue;
        if (elapsed_time < 60) {
            int spawn_chance = Random.RandInt() % 100;
            if (spawn_chance < 2) {
            Fireball f;
            f.fire_x = enemy.enemy_x + 15;
            f.fire_y = enemy.enemy_y + 15;
       
            if (player_x > enemy.enemy_x && player_y > enemy.enemy_y) {
            f.dx = 1;
            f.dy = 1;
            }
            else if (player_x < enemy.enemy_x && player_y > enemy.enemy_y) {
                f.dx = -1;
                f.dy = 1;
            }
            else if (player_x > enemy.enemy_x && player_y < enemy.enemy_y) {
                f.dx = 1;
                f.dy = -1;
            }
            else {
                f.dx = -1;
                f.dy = -1;
            }

            f.active = true;
            fireballs.push_back(f);
            }
        }
        else if (elapsed_time >= 60 && elapsed_time < 180) {
            int spawn_chance = Random.RandInt() % 100;
            if (spawn_chance < 2) {
            Fireball f;
            f.fire_x = enemy.enemy_x + 15;
            f.fire_y = enemy.enemy_y + 15;
       
            if (player_x > enemy.enemy_x && player_y > enemy.enemy_y) {
                f.dx = 1;
                f.dy = 1;
            }
            else if (player_x < enemy.enemy_x && player_y > enemy.enemy_y) {
                f.dx = -1;
                f.dy = 1;
            }
            else if (player_x > enemy.enemy_x && player_y < enemy.enemy_y) {
                f.dx = 1;
                f.dy = -1;
            }
            else {
                f.dx = -1;
                f.dy = -1;
            }

            f.active = true;
            fireballs.push_back(f);
            }
        }
        else if (elapsed_time >= 180 && elapsed_time < 300) {
            int spawn_chance = Random.RandInt() % 100;
            if (spawn_chance < 4) {
            Fireball f;
            f.fire_x = enemy.enemy_x + 15;
            f.fire_y = enemy.enemy_y + 15;
       
            if (player_x > enemy.enemy_x && player_y > enemy.enemy_y) {
                f.dx = 2;
                f.dy = 2;
            }
            else if (player_x < enemy.enemy_x && player_y > enemy.enemy_y) {
                f.dx = -2;
                f.dy = 2;
            }
            else if (player_x > enemy.enemy_x && player_y < enemy.enemy_y) {
                f.dx = 2;
                f.dy = -2;
            }
            else {
                f.dx = -2;
                f.dy = -2;
            }

            f.active = true;
            fireballs.push_back(f);
            }
        }
    }
}

// Player movement function
void DrawPlayer() {
    // Enemies are local to a single play run
    std::vector<Enemy> enemies;
    std::vector<Fireball> fireballs;

    // Draw initial player and HUD
    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5f);
    UpdateKills();
    UpdateTimer();
    UpdateHealthBar();
    Toad.Draw(player_x, player_y);

    while(true){
        DrawEnemies(enemies);
        DrawFireballs(enemies, fireballs);
        UpdateTimer();
        UpdateKills();
        UpdateHealthBar();

        // Show kills in HUD (UpdateKills uses global kills)
        LCD.SetFontColor(WHITE);
        LCD.SetFontScale(0.5f);
        LCD.WriteAt("Kills: " + std::to_string(kills), 5, 30);

        for (auto &f : fireballs) {
                if (f.active) {

                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }

        if ((Keyboard.isPressed(KEY_UP) && player_y > 50) || (Keyboard.isPressed(KEY_W) && player_y > 50)) {
            LCD.Clear(BLACK);
            player_y = player_y - 9;
            Map.Draw(-15,0);
            Toad.Draw(player_x, player_y);
            UpdateTimer();
            UpdateKills();
            UpdateHealthBar();

            for (auto &e : enemies) {
                if (e.alive) {
                    Goomba.Draw(e.enemy_x, e.enemy_y);
                }
            }
            for (auto &f : fireballs) {
                if (f.active) {

                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }
        }
        else if ((Keyboard.isPressed(KEY_DOWN) && player_y < 190) || (Keyboard.isPressed(KEY_S) && player_y < 190)) {
            LCD.Clear(BLACK);
            player_y = player_y + 9;
            Map.Draw(-15,0);
            Toad.Draw(player_x, player_y);
            UpdateTimer();
            UpdateKills();
            UpdateHealthBar();

            for (auto &e : enemies) {
                if (e.alive) {
                    Goomba.Draw(e.enemy_x, e.enemy_y);
                }
            }
            for (auto &f : fireballs) {
                if (f.active) {
                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }
        }
        else if ((Keyboard.isPressed(KEY_LEFT) && player_x > 20) || (Keyboard.isPressed(KEY_A) && player_x > 20)) {
            LCD.Clear(BLACK);
            player_x = player_x - 12;
            Map.Draw(-15,0);
            Toad.Draw(player_x, player_y);
            UpdateTimer();
            UpdateKills();
            UpdateHealthBar();

            for (auto &e : enemies) {
                if (e.alive) {
                    Goomba.Draw(e.enemy_x, e.enemy_y);
                }
            }
            for (auto &f : fireballs) {
                if (f.active) {
                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }
        }
        else if ((Keyboard.isPressed(KEY_RIGHT) && player_x < 280) || (Keyboard.isPressed(KEY_D) && player_x < 280)) {
            LCD.Clear(BLACK);
            player_x = player_x + 12;
            Map.Draw(-15,0);
            Toad.Draw(player_x, player_y);
            UpdateTimer();
            UpdateKills();
            UpdateHealthBar();

            for (auto &e : enemies) {
                if (e.alive) {
                    Goomba.Draw(e.enemy_x, e.enemy_y);
                }
            }
            for (auto &f : fireballs) {
                if (f.active) {
                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }
        }
        else if (Keyboard.isPressed(KEY_SPACE)) {
            LCD.SetFontColor(SCARLET);
            LCD.DrawCircle(player_x + 12, player_y + 20, 40);
            Sleep(.1);
            LCD.SetFontColor(BLACK);
            LCD.FillCircle(player_x + 12, player_y + 20, 40);
            if (player_x > 268) {
                LCD.FillCircle(0, player_y + 20, 40);
            }
            else if (player_x < 52) {
                LCD.FillCircle(320, player_y + 20, 40);
            }
            else if (player_y > 180) {
                LCD.FillCircle(player_x + 12, 0, 40);
            }
            else if (player_y < 60) {
                LCD.FillCircle(player_x + 12, 220, 40);
            }
            Toad.Draw(player_x, player_y);

            for (auto &e : enemies) {
                if (e.alive) {
                    int dx = (player_x + 15) - (e.enemy_x + 15);
                    int dy = (player_y + 30) - (e.enemy_y + 15);
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 40 * 40) {
                        e.alive = false;
                        LCD.SetFontColor(BLACK);
                        LCD.FillRectangle(e.enemy_x, e.enemy_y, 30, 30);
                        kills++;
                        LCD.SetFontColor(BLACK);
                        LCD.FillRectangle(5, 30, 60, 20);

                        Map.Draw(-15,0);
                        Toad.Draw(player_x, player_y);
                        LCD.SetFontColor(WHITE);
                        LCD.SetFontScale(0.5f);
                        UpdateKills();
                        UpdateHealthBar();
                        UpdateTimer();
                        LCD.SetFontColor(WHITE);
                        LCD.SetFontScale(0.5f);
                        LCD.WriteAt("Kills: " + std::to_string(kills), 5, 30);
                    }
                }
            }
            for (auto &f : fireballs) {
                if (f.active) {
                    LCD.SetFontColor(BLACK);
                    LCD.FillCircle(f.fire_x, f.fire_y, 5);
                    f.fire_x += f.dx;
                    f.fire_y += f.dy;
                    // Draw fireball
                    Fire.Draw(f.fire_x, f.fire_y);

                    // Check collision with player
                    int dx = (player_x + 15) - f.fire_x;
                    int dy = (player_y + 30) - f.fire_y;
                    int distance_squared = dx * dx + dy * dy;
                    if (distance_squared < 230) {
                        hits += 1;
                        UpdateHealthBar();
                        UpdateTimer();
                        f.active = false;
                    }

                    // Deactivate fireball if out of bounds
                    if (f.fire_x < 0 || f.fire_x > 320 || f.fire_y < 0 || f.fire_y > 220) {
                        LCD.SetFontColor(BLACK);
                        LCD.FillCircle(f.fire_x, f.fire_y, 5);
                        f.active = false;
                    }
                }
            }
        }

        if (hits > 3) {
            // Update best stats before quitting
            float elapsed_time = TimeNow() - start_time;
            if (elapsed_time > best_time) best_time = elapsed_time;
            if (kills > best_kills) best_kills = kills;

            GameOver();
            Sleep(1.0);
            return;
        }

        // Break after 300 seconds (win)
        float elapsed_time = TimeNow() - start_time;
        if (elapsed_time > 300.0f) {
            LCD.Clear(BLACK);
            LCD.SetFontColor(WHITE);
            LCD.SetFontScale(1.0f);
            LCD.WriteAt("You Win!", 120, 100);

            if (elapsed_time > best_time) best_time = elapsed_time;
            if (kills > best_kills) best_kills = kills;

            Sleep(1.2);
            return;  // return to PlayGame -> menu
        }

        if (Keyboard.isPressed(KEY_ESCAPE)) {
            float elapsed_time = TimeNow() - start_time;
            if (elapsed_time > best_time) best_time = elapsed_time;
            if (kills > best_kills) best_kills = kills;

            Sleep(0.3);
            return;  // ensures PlayGame() ends cleanly
        }

        Sleep(0.05);
    } // end while

}

// Play game function
void PlayGame() {
    // RESET GAME STATE for a fresh run
    start_time = TimeNow();
    player_x = 145;
    player_y = 100;
    kills = 0;
    hits = 0;        // VERY IMPORTANT – prevents instant death on next game

    LCD.Clear(BLACK);
    DrawMap();
    DrawPlayer();

    // After DrawPlayer returns, PlayGame returns to menu
}

// Stats display function
void DisplayStats(){
    LCD.Clear(BLACK);

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5f);
    LCD.WriteAt("Stats:", 10, 20);
    // Display best time and best kills
    LCD.SetFontScale(0.5f);
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1) << best_time;
    LCD.WriteAt((std::string("Best Time: ") + ss.str() + std::string(" s")), 10, 50);
    LCD.WriteAt((std::string("Best Kills: ") + std::to_string(best_kills)), 10, 80);

    ReturnToMenu();
}

// Instructions display function
void DisplayInstructions() {
    LCD.Clear(BLACK);

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5f);
    LCD.WriteAt("Instructions:", 10, 20);
    LCD.WriteAt("1. Avoid enemies and their projectiles", 10, 50);
    LCD.WriteAt("2. Pass through doors to enter other rooms", 10, 80);
    LCD.WriteAt("3. Survive and kill enemies to gain score", 10, 110);
    LCD.WriteAt("4. Survive 5 minutes to win!", 10, 140);

    ReturnToMenu();
}

// Credits display function
void DisplayCredits() {
    LCD.Clear(BLACK);

    LCD.SetFontColor(WHITE);
    LCD.SetFontScale(0.5f);
    LCD.WriteAt("Credits:", 10, 20);
    LCD.WriteAt("Developers: Lucas Brand and Liam Lang", 10, 50);
    LCD.WriteAt("Special Thanks: Kim, Julia, Kate", 10, 80);
    LCD.WriteAt("Instructor: Paul Clingan", 10, 110);
    LCD.WriteAt("The Ohio State University", 10, 140);

    ReturnToMenu();
}

// Main function
int main(){
    start_time = TimeNow(); // Reset timer at start of program
    // Main menu loop: display menu and handle touches repeatedly
    auto waitTouch = [&](int &x, int &y){
        while (!LCD.Touch(&x, &y)) {}
        while (LCD.Touch(&x, &y)) {}
    };

    while (true) {
        DisplayMenu();

        waitTouch(x_pos, y_pos);

        // Only consider touches inside the menu columns
        if ((x_pos >= x1min) && (x_pos <= x1max)) {
            // Game Start
            if ((y_pos >= y1min) && (y_pos <= y1max)) {

                PlayGame();

                // Wait for return-to-menu touch when DrawPlayer/PlayGame finished
                waitTouch(x_pos, y_pos);
                if ((x_pos >= x3min) && (x_pos <= x3max) && (y_pos >= y6min) && (y_pos <= y6max)) {
                    continue; // back to menu
                }
            }
            // Stats
            else if ((y_pos >= y2min) && (y_pos <= y2max)) {

                DisplayStats();

                waitTouch(x_pos, y_pos);
                if ((x_pos >= x2min) && (x_pos <= x2max) && (y_pos >= y5min) && (y_pos <= y5max)) {
                    continue;
                }
            }
            // Instructions
            else if ((y_pos >= y3min) && (y_pos <= y3max)) {

                DisplayInstructions();

                waitTouch(x_pos, y_pos);
                if ((x_pos >= x2min) && (x_pos <= x2max) && (y_pos >= y5min) && (y_pos <= y5max)) {
                    continue;
                }
            }
            // Credits
            else if ((y_pos >= y4min) && (y_pos <= y4max)) {

                DisplayCredits();

                waitTouch(x_pos, y_pos);
                if ((x_pos >= x2min) && (x_pos <= x2max) && (y_pos >= y5min) && (y_pos <= y5max)) {
                    continue;
                }
            }
        }
    }

    return 0;
}
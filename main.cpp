#include <iostream>
#include <cmath>
#include <raylib.h>
#include <string>

using namespace std;

const int SCREEN_WIDTH = 1000;
const int SCREEN_HEIGHT = 1000;

const int GRID_HEIGHT = 100;
const int GRID_WIDTH = 100; 

int typing_progress = 0;
float timer = 0;
float fastest_time = 0;
string what_to_type = "this will test how fast you type dude";
string what_is_typed = "";


int DrawGrid() {
    int amount_of_grids_width = std::floor(SCREEN_WIDTH/GRID_WIDTH);
    int amount_of_grids_height = floor(SCREEN_HEIGHT/GRID_HEIGHT);
    for (int i = 0; i < amount_of_grids_width; i++) {
        DrawLine(i*GRID_WIDTH,0,i*GRID_WIDTH,SCREEN_HEIGHT,WHITE);
    }
    for (int i = 0; i < amount_of_grids_width; i++) {
        DrawLine(0,i*GRID_HEIGHT,SCREEN_WIDTH,i*GRID_HEIGHT,WHITE);
    }
    return 0;
}
int DrawWhatToType(string what_to_type,string typed) {
    DrawText(what_to_type.c_str(),10,10,40,RED);
    DrawText(typed.c_str(),10,10,40,GREEN);
    return 0;
}
int ResetGame() {
    what_is_typed = "";
    typing_progress = 0;
    timer = 0;
    return 0;
}
int CheckTyped() {
    int key = GetCharPressed();
    char letter = what_to_type.at(typing_progress);
    std::cout << "Letter : " + std::to_string(letter) << std::endl;
    std::cout << "Letter  you typed : " + std::to_string(key) << std::endl;
    char expected = what_to_type[typing_progress];
    if (int(letter) == key) {
       what_is_typed += expected;
    } else {
        what_is_typed += ("_");
    }
    typing_progress += 1;
    return 0;
}
int Backspace() {
    if (typing_progress > 0) {
        what_is_typed.pop_back();
        typing_progress -= 1;
    } else if (typing_progress == 0) {
        what_is_typed = "";
    }
    return 0;
}
bool CheckIfWon() {
    if (what_is_typed == what_to_type) {
        return true;
    }
    return false;
}
int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "WPM Test");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    bool started = false;
    bool game_over = false;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        if (started) {  
            if (CheckIfWon()) {
                game_over = true;
                if (fastest_time == 0 || timer < fastest_time) {
                    fastest_time=timer;
                }
            }
            if (!game_over) {
                if (GetKeyPressed() != 0) {
                    if (IsKeyDown(KEY_BACKSPACE)) {
                        Backspace();
                    } else {
                        CheckTyped();
                    }
                    
                }
                timer++;
            }
            if (IsKeyPressed(KEY_TAB)) {
                started=false;
                game_over=false;
                ResetGame();
            }
        } else {
            if (GetKeyPressed() != 0) {
                started = true;
                CheckTyped();
            }
        }
        //Timer
        DrawText(std::to_string(timer/float(GetFPS())).c_str(),800,20,36,WHITE);
        DrawText(std::to_string(fastest_time/float(GetFPS())).c_str(),800,56,36,WHITE);
        //WPM
        string Wpm = "WPM : " + to_string(std::max(0,int(std::round((26/((timer/60))/5)*60))));
        DrawText(Wpm.c_str(),750,90,36,WHITE);
        DrawGrid();
        DrawWhatToType(what_to_type,what_is_typed);
        EndDrawing();
    }
}
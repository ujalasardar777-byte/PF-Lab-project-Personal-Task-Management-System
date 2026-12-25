#include "raylib.h"
#include <fstream>
#include <string>
using namespace std;
const int MAX_TASKS = 8;
// ---------- 1. Save all tasks in a file ----------
void saveTasks(string names[], int category[], int done[], int count) {
    ofstream file("taskflow_data.txt");
    for (int i = 0; i < count; i++) {
        file << names[i] << endl;
        file << category[i] << " " << done[i] << endl;
    }
}
// ---------- 2. Read tasks from the file ----------
int loadTasks(string names[], int category[], int done[]) {
    ifstream file("taskflow_data.txt");
    int count = 0;
    while (count < MAX_TASKS && getline(file, names[count])) {
        file >> category[count] >> done[count];
        file.ignore();                  // skip to the next line
        count++;
    }
    return count;
}
// ---------- 3. Delete one task ----------
void deleteTask(string names[], int category[], int done[], int *count, int index) {
    for (int i = index; i < *count - 1; i++) {     // shift tasks up
        names[i] = names[i + 1];
        category[i] = category[i + 1];
        done[i] = done[i + 1];
    }
    (*count)--;
}
Font font;                              // writing style
// writes text with our font
void write(const char *text, float x, float y, float size, Color color) {
    DrawTextEx(font, text, { x, y }, size, 0, color);
}
// ---------- 4. Draw a button, return true if clicked ----------
bool button(float x, float y, float width, const char *text, Color color) {
    Rectangle box = { x, y, width, 36 };
    DrawRectangleRec(box, color);
    write(text, x + 10, y + 9, 18, WHITE);
    return CheckCollisionPointRec(GetMousePosition(), box) &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

int main() {
    string names[MAX_TASKS];
    int category[MAX_TASKS];            // 0 = Work, 1 = Personal
    int done[MAX_TASKS];                // 0 = Pending, 1 = Completed
    int count = loadTasks(names, category, done);

    string input = "";                  // text in the typing box
    int newCategory = 0;
    int editIndex = -1;                 // -1 means we are not editing
    int view = 0;                       // which filter is selected

    const char *categoryNames[2] = { "Work", "Personal" };
    const char *viewNames[5] = { "All", "Pending", "Completed", "Work", "Personal" };
    Color back = { 13, 18, 33, 255 };
    Color card = { 30, 40, 66, 255 };

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);      // window can be resized
    InitWindow(900, 650, "TaskFlow Pro");
    font = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", 40, 0, 0);
    SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);   // smooth text
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // ----- make everything bigger with the window -----
        float scaleX = GetScreenWidth() / 900.0f;
        float scaleY = GetScreenHeight() / 650.0f;
        float scale = scaleX;
        if (scaleY < scaleX) scale = scaleY;
        SetMouseScale(1 / scale, 1 / scale);        // so clicks still match
        Camera2D camera = { { 0, 0 }, { 0, 0 }, 0, scale };

        // ----- typing -----
        int key = GetCharPressed();
        if (key >= 32 && key <= 126 && input.length() < 28) {
            input += (char)key;
        }
        if (IsKeyPressed(KEY_BACKSPACE) && input.length() > 0) {
            input.pop_back();
        }

        BeginDrawing();
        ClearBackground(back);
        BeginMode2D(camera);
        write("TaskFlow Pro", 30, 20, 34, SKYBLUE);

        // ----- add or edit a task -----
        DrawRectangle(30, 75, 500, 36, card);
        if (input == "") write("Type task name...", 40, 84, 18, GRAY);
        else write(input.c_str(), 40, 84, 18, WHITE);

        if (button(545, 75, 130, categoryNames[newCategory], card)) {
            newCategory = 1 - newCategory;
        }

        const char *addText = "Add Task";
        if (editIndex != -1) addText = "Save";

        if (button(690, 75, 180, addText, BLUE) && input != "") {
            if (editIndex != -1) {                  // edit old task
                names[editIndex] = input;
                category[editIndex] = newCategory;
                editIndex = -1;
                input = "";
            } else if (count < MAX_TASKS) {         // add new task
                names[count] = input;
                category[count] = newCategory;
                done[count] = 0;
                count++;
                input = "";
            }
            saveTasks(names, category, done, count);
        }

        // ----- progress -----
        int completed = 0;
        for (int i = 0; i < count; i++) {
            completed += done[i];
        }
        write(TextFormat("Total: %d   Completed: %d   Pending: %d",
                 count, completed, count - completed), 30, 130, 20, LIGHTGRAY);

        // ----- filter buttons -----
        for (int i = 0; i < 5; i++) {
            Color color = card;
            if (view == i) color = BLUE;
            if (button(30 + i * 130, 170, 120, viewNames[i], color)) {
                view = i;
            }
        }

        // ----- task list -----
        int y = 230;
        int deleteIndex = -1;
        for (int i = 0; i < count; i++) {
            if (view == 1 && done[i] == 1) continue;
            if (view == 2 && done[i] == 0) continue;
            if (view == 3 && category[i] == 1) continue;
            if (view == 4 && category[i] == 0) continue;

            DrawRectangle(30, y, 840, 46, card);

            const char *mark = "Done?";
            if (done[i] == 1) mark = "Done";
            if (button(40, y + 5, 80, mark, done[i] ? DARKGREEN : DARKGRAY)) {
                done[i] = 1 - done[i];
                saveTasks(names, category, done, count);
            }

            write(names[i].c_str(), 140, y + 14, 20, WHITE);
            write(categoryNames[category[i]], 580, y + 14, 18, SKYBLUE);

            if (button(690, y + 5, 70, "Edit", BLUE)) {
                editIndex = i;
                input = names[i];
                newCategory = category[i];
            }
            if (button(775, y + 5, 85, "Delete", MAROON)) {
                deleteIndex = i;
            }
            y += 52;
        }

        if (deleteIndex != -1) {
            deleteTask(names, category, done, &count, deleteIndex);
            saveTasks(names, category, done, count);
            editIndex = -1;
            input = "";
        }

        EndMode2D();
        EndDrawing();
    }
    UnloadFont(font);
    CloseWindow();
    return 0;
}
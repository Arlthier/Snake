#include "raylib.h"
#include "raymath.h"
#include <cmath>

constexpr float EYE_HEIGHT  = 1.7f;
constexpr float SPEED       = 15.0f;
constexpr float SENSITIVITY = 0.003f;

int main()
{
    InitWindow(800, 600, "Shooter3D");
    SetTargetFPS(60);
    DisableCursor();

    Vector3 position{ 0.0f, 0.0f, 6.0f };
    float yaw = 0.0f;
    float pitch = 0.0f;
    float headtimer = 0.0f;
    float walklerp = 0.0f;

    bool showDebug = true;

    Camera3D camera{};
    camera.up = Vector3{ 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        Vector2 mouse = GetMouseDelta();
        yaw   -= mouse.x * SENSITIVITY;
        pitch -= mouse.y * SENSITIVITY;
        pitch = Clamp(pitch, -1.5f, 1.5f);
        Vector3 up = {0.0f, 1.0f, 0.0f};
        Vector3 move = { };
        Vector3 yawDir = Vector3RotateByAxisAngle((Vector3){0, 0, -1}, up, yaw);
        Vector3 right  = Vector3Normalize(Vector3CrossProduct(yawDir, up));
        Vector3 look   = Vector3RotateByAxisAngle(yawDir, right, pitch);
        camera.target = Vector3Add(camera.position, look);
        if (IsKeyDown(KEY_W)) move = Vector3Add(move, yawDir);
        if (IsKeyDown(KEY_S)) move = Vector3Subtract(move, yawDir);
        if (IsKeyDown(KEY_D)) move = Vector3Add(move, right);
        if (IsKeyDown(KEY_A)) move = Vector3Subtract(move, right);
        if (IsKeyPressed(KEY_F3)) showDebug = !showDebug;
        if (Vector3Length(move) > 0.0f) {
            move = Vector3Scale(Vector3Normalize(move), SPEED * dt);
            position = Vector3Add(position, move);
        }
        bool walking = Vector3Length(move) > 0.0f;
        if (walking) {headtimer += dt * 5.0f;}
        walklerp = Lerp(walklerp, walking ? 1.0f : 0.0f, dt * 10.0f);
        float bobside = sinf(headtimer * PI) * 0.2f;
        float bobup = fabsf(cosf(headtimer * PI)) * 0.20f;
        camera.position = Vector3{
            position.x + right.x * bobside * walklerp, 
            position.y + EYE_HEIGHT + bobup * walklerp,
            position.z + right.z * bobside * walklerp
        };
        camera.target = Vector3Add(camera.position, look);
        BeginDrawing();
            ClearBackground(SKYBLUE);
            BeginMode3D(camera);
                DrawPlane(Vector3{ 0, 0, 0 }, Vector2{ 50, 50 }, LIGHTGRAY);
                DrawGrid(50, 1.0f);
                DrawCube(Vector3{ 0, 1, 0 }, 2.0f, 2.0f, 2.0f, RED);
                if (showDebug) {
                    Vector3 feet{ position.x, 0.02f, position.z };
                    DrawLine3D(feet, Vector3Add(feet, Vector3Scale(yawDir, 2.0f)), RED);
                    DrawLine3D(feet, Vector3Add(feet, Vector3Scale(right, 2.0f)), BLUE);
                }
            EndMode3D();
            if (showDebug) {
                DrawRectangle(5, 5, 330, 150, Fade(BLACK, 0.5f));
                DrawText(TextFormat("FPS: %d", GetFPS()), 15, 15, 10, WHITE);
                DrawText(TextFormat("XYZ: %.2f / %.2f / %.2f", position.x, position.y, position.z), 15, 30, 10, WHITE);
                DrawText(TextFormat("Yaw: %.1f graus", yaw * RAD2DEG), 15, 45, 10, WHITE);
                DrawText(TextFormat("Pitch: %.1f graus", pitch * RAD2DEG), 15, 60, 10, WHITE);
                DrawText(TextFormat("Forward: %.2f / %.2f / %.2f", yawDir.x, yawDir.y, yawDir.z), 15, 80, 10, WHITE);
                DrawText(TextFormat("right: %.2f / %.2f / %.2f", right.x, right.y, right.z), 15, 95, 10, WHITE);
                DrawText(TextFormat("move: %.2f / %.2f / %.2f", move.x, move.y, move.z), 15, 110, 10, WHITE);
                DrawText(TextFormat("looking: %.2f / %.2f / %.2f", look.x, look.y, look.z), 15, 125, 10, WHITE);
            }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
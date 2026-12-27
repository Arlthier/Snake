#include <raylib.h>
#include <raymath.h>
#include <math.h>

#define EYE_HEIGHT 1.7f
#define SPEED 15.0f
#define SENSITIVITY 0.009f
#define MAX_PELLETS 200
#define PELLETS_PER_SHOT 8
#define PELLET_SPEED 50.0f
#define PELLET_SPREAD 0.6f
#define PELLET_LIFE 1.5f
#define FIRE_DELAY 0.8f

typedef struct{
    Vector3 pos;
    Vector3 vel;
    float life;
    bool active;
}Pellet;

bool showDebug = true;

int main(void) {
    InitWindow(800, 600, "Shooter3D");
    SetTargetFPS(60);
    DisableCursor();

    Camera3D camera = {0};
    camera.position = (Vector3){0.0f, 1.7f, 6.0f};
    camera.target = (Vector3){0.0f, 1.7f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
            
    Vector3 position = {0.0f, 0.0f, 6.0f};
    float yaw = 0.0f;
    float pitch = 0.0f;
    float headtimer = 0.0f;
    float walklerp = 0.0f;

    Pellet pellets[MAX_PELLETS] = {0};
    Vector3 gunPos = {3.0f, 0.5f, 0.0f};
    bool gunOnGround = true;
    bool hasGun = false;
    int ammo = 0;
    float fireTimer = 0.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Vector2 mouseDelta = GetMouseDelta();
        yaw -= mouseDelta.x * SENSITIVITY;
        pitch -= mouseDelta.y * SENSITIVITY;
        pitch = Clamp(pitch, -1.5f, 1.5f);
        Vector3 up = {0.0f, 1.0f, 0.0f};
        Vector3 yawDir = Vector3RotateByAxisAngle((Vector3){0, 0, -1}, up, yaw);
        Vector3 right = Vector3Normalize(Vector3CrossProduct(yawDir, up));
        Vector3 move = {0};
            if (IsKeyDown(KEY_W)) move = Vector3Add(move, yawDir);
            if (IsKeyDown(KEY_S)) move = Vector3Subtract(move, yawDir);
            if (IsKeyDown(KEY_D)) move = Vector3Add(move, right);
            if (IsKeyDown(KEY_A)) move = Vector3Subtract(move, right);
            if (IsKeyPressed(KEY_F3)) showDebug = !showDebug;
            if (Vector3Length(move) > 0.0f)
            {
                move = Vector3Scale(Vector3Normalize(move), SPEED * dt);
                position = Vector3Add(position, move);
            }
        bool canPickup = gunOnGround && Vector3Distance(position, gunPos) < 2.0f;
        if (gunOnGround && Vector3Distance(position, gunPos) < 1.0f){
            gunOnGround = false;
            hasGun = true;
            ammo = 8;
        }

        bool walking = (Vector3Length(move) > 0.0f);
        if (walking) {headtimer += dt * 5.0f;} 
            walklerp = Lerp(walklerp, walking ? 1.0f : 0.0f, 10.0f * dt);
        float bobside = sinf(headtimer * PI) * 0.2f;
        float bobup = fabsf(cosf(headtimer * PI)) * 0.20f;
        camera.position = (Vector3){
            position.x + right.x * bobside * walklerp, 
            position.y + EYE_HEIGHT + bobup * walklerp,
            position.z + right.z * bobside * walklerp
        };
        Vector3 look = {-sinf(yaw) * cosf(pitch), sinf(pitch), - cosf(yaw) * cosf(pitch)};
        camera.target = Vector3Add(camera.position, look); 
        fireTimer -= dt;
        if (hasGun && ammo > 0 && fireTimer <= 0.0f && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            fireTimer = FIRE_DELAY;
            ammo--;

            Vector3 camRight = Vector3Normalize(Vector3CrossProduct(look, (Vector3){0, 1, 0}));
            Vector3 camUp = Vector3CrossProduct(camRight, look);

            int spawned = 0;
            for (int i = 0; i < MAX_PELLETS && spawned < PELLETS_PER_SHOT; i++)
            {
                if (pellets[i].active) continue;

                float sx = GetRandomValue(-100, 100) / 100.0f * PELLET_SPREAD;
                float sy = GetRandomValue(-100, 100) / 100.0f * PELLET_SPREAD;

                Vector3 offset = Vector3Add(Vector3Scale(camRight, sx), Vector3Scale(camUp, sy));
                Vector3 dir = Vector3Normalize(Vector3Add(look, offset));

                pellets[i].pos = Vector3Add(camera.position, Vector3Scale(look, 0.5f));
                pellets[i].vel = Vector3Scale(dir, PELLET_SPEED);
                pellets[i].life = PELLET_LIFE;
                pellets[i].active = true;
                spawned++;
            }
        }
        for (int i = 0; i < MAX_PELLETS; i++)
        {
            if (!pellets[i].active) continue;

            pellets[i].pos = Vector3Add(pellets[i].pos, Vector3Scale(pellets[i].vel, dt));
            pellets[i].vel.y -= 5.0f * dt;   // gravidade leve
            pellets[i].life -= dt;

            if (pellets[i].life <= 0.0f || pellets[i].pos.y <= 0.0f)
                pellets[i].active = false;
        }
        
        BeginDrawing();
            ClearBackground(SKYBLUE);
            BeginMode3D(camera);
                DrawPlane((Vector3){0.0f, 0.0f, 0.0f}, (Vector2){50.0f, 50.0f}, LIGHTGRAY);
                DrawGrid(50, 1.0f);
                DrawCube((Vector3){0.0f, 1.0f, 0.0f}, 2.0f, 2.0f, 2.0f, RED);
                if (gunOnGround){
                    DrawCube(gunPos, 0.2f, 0.2f, 1.0f, DARKBROWN);
                    DrawCubeWires(gunPos, 0.2f, 0.2f, 1.0f, BLACK);
                }
                if (showDebug){
                    Vector3 feet = {position.x, 0.02f, position.z};
                    DrawLine3D(feet, Vector3Add(feet, Vector3Scale(yawDir, 2.0f)), RED);
                    DrawLine3D(feet, Vector3Add(feet, Vector3Scale(right, 2.0f)), BLUE);
                }
                for (int i = 0; i < MAX_PELLETS; i++){
                    if (pellets[i].active) DrawSphere(pellets[i].pos, 0.05f, RED);
                }
            EndMode3D();
                DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 2, WHITE);
                if (hasGun) DrawText(TextFormat("Municao: %d", ammo), 10, GetScreenHeight() - 30, 20, WHITE);
            if (showDebug){
                DrawRectangle(5, 5, 330, 150, Fade(BLACK, 0.5f));
                DrawText(TextFormat("FPS: %d", GetFPS()), 15, 15, 10, WHITE);
                DrawText(TextFormat("XYZ: %.2f / %.2f / %.2f", position.x, position.y, position.z), 15, 30, 10, WHITE);
                DrawText(TextFormat("Yaw: %.1f graus (%.3f rad)", yaw * RAD2DEG, yaw), 15, 45, 10, WHITE);
                DrawText(TextFormat("Pitch: %.1f graus (%.3f rad)", pitch * RAD2DEG, pitch), 15, 60, 10, WHITE);
                DrawText(TextFormat("forward: %.2f / %.2f / %.2f", yawDir.x, yawDir.y, yawDir.z), 15, 80, 10, WHITE);
                DrawText(TextFormat("right:   %.2f / %.2f / %.2f", right.x, right.y, right.z), 15, 95, 10, WHITE);
                DrawText(TextFormat("move:    %.2f / %.2f / %.2f", move.x, move.y, move.z), 15, 110, 10, WHITE);
                DrawText(TextFormat("olhando: %.2f / %.2f / %.2f", look.x, look.y, look.z), 15, 125, 10, WHITE);
            }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
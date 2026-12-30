/*
 * 2D Space Shooter (window version, raylib)
 * Build: gcc Group01_gui.c -o shooter_gui -lraylib -lm
 */
#include <math.h>
#include <stdio.h>
#include <raylib.h>

#define SCREEN_W      800
#define SCREEN_H      600
#define PLAYER_Y      540
#define MAX_BULLETS   60
#define MAX_ENEMIES   8
#define MAX_PARTICLES 300
#define MAX_STARS     100
#define MAX_HEALTH    5
#define SCORE_FILE    "highscore.txt"

typedef enum { MENU, PLAYING, PAUSED, GAME_OVER } State;
typedef struct { Vector2 pos, vel; bool active; } Bullet;
typedef struct { Vector2 pos; float speed; bool active; } Enemy;
typedef struct { Vector2 pos, vel; float life; Color color; } Particle;

static Bullet bullets[MAX_BULLETS];
static Enemy enemies[MAX_ENEMIES];
static Particle particles[MAX_PARTICLES];
static Vector2 stars[MAX_STARS];
static Vector2 powerUp;
static bool powerUpActive, powerUpHeals;
static float playerX, fireTimer, spawnTimer, tripleTimer, comboTimer, shake;
static int health, score, level, combo, highScore;
static Sound shootSound, boomSound, hurtSound, powerSound;

/* Creates a short sound in code, so no audio files are needed. */
static Sound makeSound(float startHz, float endHz, float seconds)
{
    static short data[22050];
    int i, count = (int)(seconds * 22050);
    float phase = 0;

    for (i = 0; i < count; i++) {
        float t = (float)i / count;
        phase += (startHz + (endHz - startHz) * t) / 22050;
        data[i] = (short)((fmodf(phase, 1.0f) < 0.5f ? 4000 : -4000) * (1 - t));
    }
    return LoadSoundFromWave((Wave){ count, 22050, 16, 1, data });
}

static int loadHighScore(void)
{
    int value = 0;
    FILE *file = fopen(SCORE_FILE, "r");

    if (file != NULL) {
        if (fscanf(file, "%d", &value) != 1)
            value = 0;
        fclose(file);
    }
    return value;
}

static void saveHighScore(int value)
{
    FILE *file = fopen(SCORE_FILE, "w");

    if (file != NULL) {
        fprintf(file, "%d", value);
        fclose(file);
    }
}

static void newGame(void)
{
    int i;

    for (i = 0; i < MAX_BULLETS; i++) bullets[i].active = false;
    for (i = 0; i < MAX_ENEMIES; i++) enemies[i].active = false;
    for (i = 0; i < MAX_PARTICLES; i++) particles[i].life = 0;

    playerX = SCREEN_W / 2;
    health = MAX_HEALTH;
    level = 1;
    score = combo = 0;
    fireTimer = spawnTimer = tripleTimer = comboTimer = shake = 0;
    powerUpActive = false;
}

static void explode(Vector2 pos, Color color)
{
    int i, made = 0;

    for (i = 0; i < MAX_PARTICLES && made < 25; i++) {
        if (particles[i].life <= 0) {
            Vector2 vel = { GetRandomValue(-200, 200), GetRandomValue(-200, 200) };
            particles[i] = (Particle){ pos, vel, 0.6f, color };
            made++;
        }
    }
}

static void fireBullet(float sideSpeed)
{
    int i;

    for (i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
            bullets[i] = (Bullet){ { playerX, PLAYER_Y - 20 }, { sideSpeed, -600 }, true };
            return;
        }
    }
}

static void spawnEnemy(void)
{
    int i;

    for (i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) {
            enemies[i].pos = (Vector2){ GetRandomValue(30, SCREEN_W - 30), -20 };
            enemies[i].speed = GetRandomValue(80, 130) + level * 12;
            enemies[i].active = true;
            return;
        }
    }
}

static void destroyEnemy(Enemy *enemy)
{
    enemy->active = false;
    explode(enemy->pos, ORANGE);
    PlaySound(boomSound);

    /* Quick kills in a row multiply the points, up to x5 */
    combo = combo < 5 ? combo + 1 : 5;
    comboTimer = 2;
    score += 10 * combo;

    if (!powerUpActive && GetRandomValue(1, 8) == 1) {
        powerUp = enemy->pos;
        powerUpHeals = GetRandomValue(0, 1);
        powerUpActive = true;
    }
}

static void update(float dt)
{
    Vector2 player = { playerX, PLAYER_Y };
    int i, j;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  playerX -= 420 * dt;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerX += 420 * dt;
    if (playerX < 25) playerX = 25;
    if (playerX > SCREEN_W - 25) playerX = SCREEN_W - 25;

    fireTimer -= dt;
    if (IsKeyDown(KEY_SPACE) && fireTimer <= 0) {
        fireBullet(0);
        if (tripleTimer > 0) {
            fireBullet(-150);
            fireBullet(150);
        }
        PlaySound(shootSound);
        fireTimer = 0.18f;
    }

    tripleTimer -= dt;
    comboTimer -= dt;
    if (comboTimer <= 0) combo = 0;

    level = 1 + score / 300;
    spawnTimer -= dt;
    if (spawnTimer <= 0) {
        spawnEnemy();
        spawnTimer = fmaxf(0.35f, 1.3f - level * 0.1f);
    }

    for (i = 0; i < MAX_BULLETS; i++) {
        Bullet *b = &bullets[i];
        if (!b->active) continue;

        b->pos.x += b->vel.x * dt;
        b->pos.y += b->vel.y * dt;
        if (b->pos.y < 0) b->active = false;

        for (j = 0; j < MAX_ENEMIES && b->active; j++) {
            if (enemies[j].active && CheckCollisionCircles(b->pos, 4, enemies[j].pos, 18)) {
                b->active = false;
                destroyEnemy(&enemies[j]);
            }
        }
    }

    for (i = 0; i < MAX_ENEMIES; i++) {
        Enemy *e = &enemies[i];
        if (!e->active) continue;

        e->pos.y += e->speed * dt;

        /* Ramming the player or getting past costs one health */
        if (CheckCollisionCircles(e->pos, 16, player, 18) || e->pos.y > SCREEN_H) {
            e->active = false;
            explode(e->pos, RED);
            PlaySound(hurtSound);
            health--;
            combo = 0;
            shake = 0.3f;
        }
    }

    if (powerUpActive) {
        powerUp.y += 120 * dt;
        if (CheckCollisionCircles(powerUp, 14, player, 20)) {
            if (!powerUpHeals) tripleTimer = 8;
            else if (health < MAX_HEALTH) health++;
            powerUpActive = false;
            PlaySound(powerSound);
        } else if (powerUp.y > SCREEN_H) {
            powerUpActive = false;
        }
    }
}

/* Background stars and explosions keep moving on every screen. */
static void updateEffects(float dt)
{
    int i;

    for (i = 0; i < MAX_STARS; i++) {
        stars[i].y += (20 + i % 3 * 30) * dt;
        if (stars[i].y > SCREEN_H) stars[i].y = 0;
    }
    for (i = 0; i < MAX_PARTICLES; i++) {
        if (particles[i].life <= 0) continue;
        particles[i].pos.x += particles[i].vel.x * dt;
        particles[i].pos.y += particles[i].vel.y * dt;
        particles[i].life -= dt;
    }
    shake = fmaxf(0, shake - dt);
}

static void centerText(const char *text, int y, int size, Color color)
{
    DrawText(text, (SCREEN_W - MeasureText(text, size)) / 2, y, size, color);
}

static void drawWorld(void)
{
    int i;

    for (i = 0; i < MAX_STARS; i++)
        DrawCircleV(stars[i], 1 + i % 3 * 0.5f, GRAY);

    for (i = 0; i < MAX_BULLETS; i++)
        if (bullets[i].active)
            DrawRectangle(bullets[i].pos.x - 2, bullets[i].pos.y - 8, 4, 14, YELLOW);

    for (i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;
        Vector2 p = enemies[i].pos;
        DrawTriangle((Vector2){ p.x - 20, p.y - 14 }, (Vector2){ p.x, p.y + 18 },
                     (Vector2){ p.x + 20, p.y - 14 }, RED);
        DrawCircle(p.x, p.y - 5, 5, ORANGE);
    }

    for (i = 0; i < MAX_PARTICLES; i++)
        if (particles[i].life > 0)
            DrawCircleV(particles[i].pos, 3, Fade(particles[i].color, particles[i].life / 0.6f));

    if (powerUpActive) {
        DrawCircleV(powerUp, 14, powerUpHeals ? GREEN : PURPLE);
        DrawText(powerUpHeals ? "+" : "3", powerUp.x - 5, powerUp.y - 10, 20, WHITE);
    }

    /* Player ship with a flickering engine flame */
    DrawCircle(playerX, PLAYER_Y + 18, GetRandomValue(4, 8), ORANGE);
    DrawTriangle((Vector2){ playerX, PLAYER_Y - 24 }, (Vector2){ playerX - 22, PLAYER_Y + 16 },
                 (Vector2){ playerX + 22, PLAYER_Y + 16 }, SKYBLUE);
    DrawCircle(playerX, PLAYER_Y, 6, DARKBLUE);
}

static void drawInterface(State state)
{
    int i;

    DrawText(TextFormat("Score: %d", score), 15, 12, 24, WHITE);
    DrawText(TextFormat("Level: %d", level), 15, 40, 20, LIGHTGRAY);
    DrawText(TextFormat("Best: %d", highScore), 650, 12, 20, LIGHTGRAY);
    for (i = 0; i < MAX_HEALTH; i++)
        DrawRectangle(650 + i * 27, 40, 22, 12, i < health ? GREEN : DARKGRAY);

    if (combo > 1)
        centerText(TextFormat("COMBO x%d", combo), 15, 24, GOLD);
    if (tripleTimer > 0)
        centerText(TextFormat("TRIPLE SHOT %.0f", ceilf(tripleTimer)), 45, 20, PURPLE);

    if (state == MENU) {
        centerText("SPACE SHOOTER", 180, 60, SKYBLUE);
        centerText("Press ENTER to start", 290, 24, WHITE);
        centerText("A/D or arrows: move    SPACE: shoot    P: pause    ESC: quit", 340, 18, GRAY);
        centerText("Green: repair    Purple: triple shot", 370, 18, GRAY);
    } else if (state == PAUSED) {
        centerText("PAUSED", 260, 50, WHITE);
    } else if (state == GAME_OVER) {
        centerText("GAME OVER", 200, 60, RED);
        centerText(TextFormat("Score: %d", score), 290, 30, WHITE);
        if (score > 0 && score >= highScore)
            centerText("NEW HIGH SCORE!", 330, 24, GOLD);
        centerText("Press ENTER to play again", 390, 22, LIGHTGRAY);
    }
}

int main(void)
{
    State state = MENU;
    int i;

    InitWindow(SCREEN_W, SCREEN_H, "Space Shooter");
    InitAudioDevice();
    SetTargetFPS(60);

    shootSound = makeSound(900, 300, 0.08f);
    boomSound  = makeSound(200, 40, 0.25f);
    hurtSound  = makeSound(120, 60, 0.4f);
    powerSound = makeSound(400, 1200, 0.3f);

    for (i = 0; i < MAX_STARS; i++)
        stars[i] = (Vector2){ GetRandomValue(0, SCREEN_W), GetRandomValue(0, SCREEN_H) };
    newGame();
    highScore = loadHighScore();

    while (!WindowShouldClose()) {
        float dt = fminf(GetFrameTime(), 0.05f);

        if ((state == MENU || state == GAME_OVER) && IsKeyPressed(KEY_ENTER)) {
            newGame();
            state = PLAYING;
        } else if (IsKeyPressed(KEY_P)) {
            if (state == PLAYING) state = PAUSED;
            else if (state == PAUSED) state = PLAYING;
        }

        if (state != PAUSED)
            updateEffects(dt);

        if (state == PLAYING) {
            update(dt);
            if (score > highScore) {
                highScore = score;
                saveHighScore(highScore);
            }
            if (health <= 0)
                state = GAME_OVER;
        }

        Camera2D camera = { .zoom = 1 };
        if (shake > 0)
            camera.offset = (Vector2){ GetRandomValue(-6, 6), GetRandomValue(-6, 6) };

        BeginDrawing();
        ClearBackground((Color){ 10, 10, 30, 255 });
        BeginMode2D(camera);
        if (state != MENU)
            drawWorld();
        else
            for (i = 0; i < MAX_STARS; i++) DrawCircleV(stars[i], 1, GRAY);
        EndMode2D();
        drawInterface(state);
        EndDrawing();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}

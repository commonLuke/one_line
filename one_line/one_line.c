#include <stdio.h>
#include "raylib.h"

int main()
{
    int screen_width = 1920;
    int screen_height = 1080;

    struct Sprite
    {
        Texture2D texture;
        Vector2 position;
        Rectangle rect;
        Rectangle hitbox;
        float rotation;
        float size;
        int active;
    };

    float floor_y = screen_height * 0.60f;

    int level_data[] = {
        0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0,
        2, 2, 0, 0, 2, 0, 2, 0, 0, 2, 2, 2, 1, 1, 0, 0, 2, 2, 2, 2, 1, 1,
        1, 1, 1, 0, 3
    };

    int level_data_indexer = 0;
    int obstacle_timer = 120;
    int level_data_len = sizeof(level_data) / sizeof(level_data[0]);
    int ground_texture_offset = 80;
    int jump_height = 16;

    float player_rotation_rate = 3.0f;
    float y_speed = 1.0f;
    float y_velocity = 0.5f;

    int game_over = 0;
    int you_win = 0;
    int game_started = 0;

    struct Sprite player;
    struct Sprite background;
    struct Sprite ground;
    struct Sprite vignette;
    struct Sprite win_trigger;
    struct Sprite blocks[20] = {0};
    struct Sprite spikes[20] = {0};

    InitWindow(screen_width, screen_height, "Like and Subscribe");

    player.texture = LoadTexture("assets/sprites/player.png");
    player.position = (Vector2){screen_width / 5, 10};
    player.rect = (Rectangle){
        0,
        0,
        player.texture.width,
        player.texture.height
    };
    player.rotation = 225.0f;
    player.size = screen_height / 7;

    background.texture = LoadTexture("assets/sprites/background.png");
    background.position = (Vector2){0, 0};

    ground.texture = LoadTexture("assets/sprites/ground.png");
    ground.position = (Vector2){0, floor_y + ground_texture_offset};

    vignette.texture = LoadTexture("assets/sprites/vignette_texture.png");
    vignette.position = (Vector2){0, 0};

    Texture2D spike_tex = LoadTexture("assets/sprites/spike.png");
    Texture2D block_tex = LoadTexture("assets/sprites/block.png");

    win_trigger.active = 0;

    SetTargetFPS(120);

    while (!WindowShouldClose())
    {
        if (!game_started && IsKeyPressed(KEY_SPACE))
        {
            game_started = 1;
        }

        if (!game_over && !you_win)
        {
            background.position.x -= 7;
            ground.position.x -= 14.4f;
            ground.position.y = floor_y + ground_texture_offset;

            if (background.position.x < -screen_width)
            {
                background.position.x = 0;
            }

            float bs = player.size * 0.9f;
            float current_floor_y = floor_y;

            for (int i = 0; i < 20; i++)
            {
                if (blocks[i].active)
                {
                    float block_land_y =
                        blocks[i].position.y - bs - player.size / 2;

                    if (player.position.x + player.size / 2 > blocks[i].position.x &&
                        player.position.x - player.size / 2 <
                            blocks[i].position.x + bs &&
                        player.position.y <= blocks[i].position.y)
                    {
                        if (block_land_y < current_floor_y)
                        {
                            current_floor_y = block_land_y;
                        }
                    }
                }
            }

            if (player.position.y <= current_floor_y)
            {
                y_speed += y_velocity;
                player.position.y += y_speed;
                player.rotation += player_rotation_rate;
            }
            else
            {
                player.rotation = (int)(player.rotation / 90) * 90;
            }

            player.hitbox = (Rectangle){
                player.position.x - player.size / 2,
                player.position.y - player.size / 2,
                player.size,
                player.size
            };

            if (game_started)
            {
                obstacle_timer -= 1;

                for (int i = 0; i < 20; i++)
                {
                    if (spikes[i].active)
                    {
                        spikes[i].position.x -= 14.4f;

                        float sw =
                            bs * spikes[i].texture.width /
                            spikes[i].texture.height;

                        float hw = sw * 0.6f;

                        spikes[i].hitbox = (Rectangle){
                            spikes[i].position.x + (sw - hw) / 2,
                            spikes[i].position.y - bs,
                            hw,
                            bs
                        };

                        if (spikes[i].position.x < -200)
                        {
                            spikes[i].active = 0;
                        }
                    }
                }

                for (int i = 0; i < 20; i++)
                {
                    if (blocks[i].active)
                    {
                        blocks[i].position.x -= 14.4f;

                        if (blocks[i].position.x < -200)
                        {
                            blocks[i].active = 0;
                        }
                    }
                }

                if (win_trigger.active)
                {
                    win_trigger.position.x -= 14.4f;

                    win_trigger.hitbox = (Rectangle){
                        win_trigger.position.x,
                        win_trigger.position.y - player.size,
                        player.size * 0.5f,
                        player.size
                    };
                }

                for (int i = 0; i < 20; i++)
                {
                    if (spikes[i].active &&
                        CheckCollisionRecs(player.hitbox, spikes[i].hitbox))
                    {
                        game_over = 1;
                    }
                }

                if (win_trigger.active &&
                    CheckCollisionRecs(player.hitbox, win_trigger.hitbox))
                {
                    you_win = 1;
                }

                if (obstacle_timer <= 0)
                {
                    if (level_data[level_data_indexer] == 1)
                    {
                        for (int i = 0; i < 20; i++)
                        {
                            if (!spikes[i].active)
                            {
                                spikes[i].texture = spike_tex;
                                spikes[i].rect = (Rectangle){
                                    0,
                                    0,
                                    spike_tex.width,
                                    spike_tex.height
                                };

                                spikes[i].position.x = screen_width;
                                spikes[i].position.y = ground.position.y;
                                spikes[i].active = 1;

                                break;
                            }
                        }

                        obstacle_timer = (int)(
                            (float)player.size * 0.9f *
                            spike_tex.width / spike_tex.height /
                            14.4f +
                            0.5f
                        );
                    }
                    else if (level_data[level_data_indexer] == 2)
                    {
                        for (int i = 0; i < 20; i++)
                        {
                            if (!blocks[i].active)
                            {
                                blocks[i].texture = block_tex;
                                blocks[i].rect = (Rectangle){
                                    0,
                                    0,
                                    block_tex.width,
                                    block_tex.height
                                };

                                blocks[i].position.x = screen_width;
                                blocks[i].position.y = ground.position.y;
                                blocks[i].active = 1;

                                break;
                            }
                        }

                        obstacle_timer = (int)(
                            (float)player.size * 0.9f / 14.4f +
                            0.5f
                        );
                    }
                    else if (level_data[level_data_indexer] == 3)
                    {
                        win_trigger.position.x = screen_width;
                        win_trigger.position.y = ground.position.y;
                        win_trigger.active = 1;
                        obstacle_timer = 120;
                    }
                    else
                    {
                        obstacle_timer = 120;
                    }

                    level_data_indexer =
                        (level_data_indexer + 1) % level_data_len;
                }

                if (IsKeyDown(KEY_SPACE) &&
                    player.position.y > current_floor_y)
                {
                    player.position.y -= 1;
                    y_speed = -jump_height;
                    player.position.y += y_speed;
                }
            }
        }

        if ((game_over || you_win) && IsKeyPressed(KEY_R))
        {
            game_over = 0;
            you_win = 0;
            game_started = 0;

            player.position = (Vector2){screen_width / 5, 10};
            player.rotation = 225.0f;

            y_speed = 1;
            level_data_indexer = 0;
            obstacle_timer = 120;

            background.position.x = 0;
            ground.position.x = 0;
            win_trigger.active = 0;

            for (int i = 0; i < 20; i++)
            {
                spikes[i].active = 0;
                blocks[i].active = 0;
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);

        DrawTexture(
            background.texture,
            background.position.x,
            0,
            WHITE
        );

        if (background.position.x < 0)
        {
            DrawTexture(
                background.texture,
                background.position.x + screen_width,
                0,
                WHITE
            );
        }

        if (ground.position.x < -screen_width)
        {
            ground.position.x = 0;
        }

        if (ground.position.x < 0)
        {
            DrawTexture(
                ground.texture,
                ground.position.x + screen_width,
                ground.position.y,
                WHITE
            );
        }

        DrawTexture(
            ground.texture,
            ground.position.x,
            ground.position.y,
            WHITE
        );

        for (int i = 0; i < 20; i++)
        {
            if (blocks[i].active)
            {
                DrawTexturePro(
                    blocks[i].texture,
                    blocks[i].rect,
                    (Rectangle){
                        blocks[i].position.x,
                        blocks[i].position.y - player.size * 0.9f,
                        player.size * 0.9f,
                        player.size * 0.9f
                    },
                    (Vector2){0, 0},
                    0,
                    WHITE
                );
            }
        }

        for (int i = 0; i < 20; i++)
        {
            if (spikes[i].active)
            {
                DrawTexturePro(
                    spikes[i].texture,
                    spikes[i].rect,
                    (Rectangle){
                        spikes[i].position.x,
                        spikes[i].position.y - player.size * 0.9f,
                        player.size * 0.9f *
                            spikes[i].texture.width /
                            spikes[i].texture.height,
                        player.size * 0.9f
                    },
                    (Vector2){0, 0},
                    0,
                    WHITE
                );
            }
        }

        DrawTexturePro(
            player.texture,
            player.rect,
            (Rectangle){
                player.position.x,
                player.position.y,
                player.size,
                player.size
            },
            (Vector2){
                player.size / 2,
                player.size / 2
            },
            player.rotation,
            WHITE
        );

        DrawTexture(vignette.texture, 0, 0, WHITE);

        if (!game_started)
        {
            DrawText(
                "Press Space to Start",
                screen_width / 2 - 200,
                screen_height / 2 - 30,
                60,
                WHITE
            );
        }

        if (game_over)
        {
            DrawText(
                "GAME OVER",
                screen_width / 2 - 100,
                screen_height / 2 - 40,
                120,
                RED
            );

            DrawText(
                "Press R to restart",
                screen_width / 2 - 100,
                screen_height / 2 + 80,
                60,
                WHITE
            );
        }

        if (you_win)
        {
            DrawText(
                "YOU WIN!",
                screen_width / 2 - 100,
                screen_height / 2 - 40,
                120,
                GREEN
            );

            DrawText(
                "Press R to play again",
                screen_width / 2 - 100,
                screen_height / 2 + 80,
                60,
                WHITE
            );
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

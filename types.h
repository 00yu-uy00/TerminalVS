#ifndef TYPES_H
#define TYPES_H
#include <stdbool.h>

#define MAX_BULLETS 20
#define MAX_ENEMIES 10

typedef enum{
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

// エンティティ共通構造
typedef struct
{
    float x, y;
    int hp;
    bool active;
    char symbol;
} Entity;

// プレイヤー構造
typedef struct {
    Entity base;
    int level;
    int exp;
    int next_level_exp;
    int kill_count;
    Direction face_dir;
} Player;

// 初期攻撃弾の構造体
typedef struct{
    Entity base;
    float vx, vy;
} Bullet;

// 敵の構造体
typedef struct{
    Entity base;
    float speed;
} Enemy;

#endif
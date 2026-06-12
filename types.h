#ifndef TYPES_H
#define TYPES_H
#include <stdbool.h>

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
} Player;
#endif
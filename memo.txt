#define SCREEN_WIDTH  80   // 幅
#define SCREEN_HEIGHT 40   // 高さ
#define MAX_ENEMIES   100  // 敵の最大出現数
#define MAX_BULLETS   50   // 攻撃最大存在数
#define TICK_MS       30   // 1フレームの待機時間
#define ENEMY_SPEED   0.1  // 敵の移動速度係数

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


#include <raylib.h>
#include <wave.h>


typedef struct arrow {
    Vector2 position;
    Vector2 velocity;
    float v0x;
    float v0y;
    float angle;
    int damage;
    Texture2D texture;
    Enemy *target;
    int state;
    float timer;
} Arrow;

void InitArrows();
void ShootArrow(Enemy *archer, Enemy *enemy);
void DrawArrows();
void UpdateArrows();
void UnloadArrows();
void IncreaseArrowDamage(int playerID, int amount);




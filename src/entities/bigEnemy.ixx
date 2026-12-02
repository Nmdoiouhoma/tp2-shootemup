export module big_enemy;

import enemy;
import vector2;

export namespace shootemup {
    class BigEnemy : public Enemy {
    public:
        explicit BigEnemy(Vector2 position);

    private:
        static constexpr EnemyStats stats_{.width = 60.0F, .height = 60.0F, .speed = 40.0F, .health = 3, .points = 30, .sprite = EnemySprite::Big};
    };
}

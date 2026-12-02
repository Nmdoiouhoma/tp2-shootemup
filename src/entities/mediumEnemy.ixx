export module medium_enemy;

import enemy;
import vector2;

export namespace shootemup {
    class MediumEnemy : public Enemy {
    public:
        explicit MediumEnemy(Vector2 position);

    private:
        static constexpr EnemyStats stats_{.width = 40.0F, .height = 40.0F, .speed = 70.0F, .health = 2, .points = 20, .sprite = EnemySprite::Medium};
    };
}

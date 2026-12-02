export module small_enemy;
import enemy;
import vector2;

export namespace shootemup {
    class SmallEnemy : public Enemy {
    public:
        explicit SmallEnemy(Vector2 position);

        void update(float deltaSeconds) override;

    private:
        static constexpr EnemyStats stats_{.width = 25.0F, .height = 25.0F, .speed = 150.0F, .health = 1, .points = 10, .sprite = EnemySprite::Small};
        static constexpr float horizontalSpeed_{100.0F};
        static constexpr float zigzagDuration_{0.5F};
        float zigzagTimer_{0.0F};
        float direction_{1.0F};
    };
}

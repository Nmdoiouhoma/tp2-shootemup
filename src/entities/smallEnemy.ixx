export module small_enemy;
import enemy;
import vector2;

export namespace shootemup {
    class SmallEnemy : public Enemy {
    public:
        explicit SmallEnemy(Vector2 position);

    private:
        static constexpr EnemyStats stats_{.width = 25.0F, .height = 25.0F, .speed = 150.0F, .health = 1, .points = 10};
    };
}

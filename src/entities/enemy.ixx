export module enemy;
import vector2;
import rectangle;

export namespace shootemup {
    enum class EnemySprite {
        Small,
        Medium,
        Big,
    };

    struct EnemyStats {
        float width;
        float height;
        float speed;
        int health;
        int points;
        EnemySprite sprite;
    };

    class Enemy {
    protected:
        explicit Enemy(Vector2 position, EnemyStats stats);

        void moveHorizontally(float distance);

    public:
        virtual void update(float deltaSeconds);

        virtual ~Enemy() = default;

        bool isOffScreen(float screenHeight) const;

        float getHeight() const;

        float getWidth() const;

        float getX() const;

        float getY() const;

        int getPoints() const;

        static float getMaxWidth();

        static float getMaxHeight();

        Rectangle getBounds() const;

        void destroy();

        bool isDestroyed() const;

        void hit();

        static constexpr float maxWidth_{60.0F};
        static constexpr float maxHeight_{60.0F};

        EnemySprite getSprite() const;

    private:
        Vector2 position_{0.0F, 0.0F};
        float height_{};
        float width_{};
        float speed_{0.0F};
        int health_{};
        int points_{};
        bool destroyed_{false};
        EnemySprite sprite_{};
    };
}

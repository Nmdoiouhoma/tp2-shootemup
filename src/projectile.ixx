export module projectile;
import std;
import vector2;
import rectangle;

export namespace shootemup {
    class Projectile {
    public:
        explicit Projectile(Vector2 position);

        Rectangle getBounds() const;

        float getX() const;

        float getY() const;

        float getWidth() const;

        float getHeight() const;

        bool isOffScreen() const;

        bool isDestroyed() const;

        void destroy();

        void update(float deltaSeconds);

    private:
        Vector2 position_{0.0F, 0.0F};
        float height_{15.0F};
        float width_{5.0F};
        static constexpr float speed_{600.0F};
        bool destroyed_{false};
    };
}

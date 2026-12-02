export module player;

import std;
import vector2;
import rectangle;

export namespace shootemup {
    class Player {
    public:
        Player(float screenWidth, float screenHeight);

        Rectangle getBounds() const;

        void move(float dx, float dy);

        void update(float directionX, float directionY, float deltaSeconds);

        float getX() const;

        float getY() const;

        float getWidth() const;

        float getHeight() const;

        void activateTripleShot();

        bool hasTripleShot() const;

    private:
        Vector2 position_{};
        float width_{50.0F};
        float height_{50.0F};
        float speed_{300.0F};
        float tripleShotTimer_{0.0F};
        float screenWidth_{};
        float screenHeight_{};

        static constexpr float bottomMargin_{20.0F};
        static constexpr float tripleShotDuration_{5.0F};
    };
}

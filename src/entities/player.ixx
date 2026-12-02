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

        void activateShield();

        bool hasShield() const;

        void activateFiveShot();

        bool hasFiveShot() const;

        void activateSpeed();

        bool hasSpeed() const;

    private:
        Vector2 position_{};
        float width_{50.0F};
        float height_{50.0F};
        float speed_{300.0F};
        float tripleShotTimer_{0.0F};
        float shieldTimer_{0.0F};
        float fiveShotTimer_{0.0F};
        float speedTimer_{0.0F};
        float screenWidth_{};
        float screenHeight_{};

        static constexpr float bottomMargin_{20.0F};
        static constexpr float tripleShotDuration_{5.0F};
        static constexpr float shieldDuration_{5.0F};
        static constexpr float fiveShotDuration_{5.0F};
        static constexpr float speedDuration_{5.0F};
        static constexpr float speedBoost_{1.5F};
    };
}

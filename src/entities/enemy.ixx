export module enemy;
import vector2;
import rectangle;

export namespace shootemup {
    enum class EnemyType {
        Small,
        Medium,
        Big,
    };

    class Enemy {
    public:
        explicit Enemy(Vector2 position, EnemyType type);

        void update(float deltaSeconds);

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

        static constexpr float bigHeight_{60.0F};
        static constexpr float bigWidth_{60.0F};

        static constexpr float maxWidth_{bigWidth_};
        static constexpr float maxHeight_{bigHeight_};

    private:
        Vector2 position_{0.0F, 0.0F};
        float height_{40.0F};
        float width_{40.0F};
        float speed_{0.0F};
        int health_{};
        int points_{};

        static constexpr int smallHealth_{1};
        static constexpr int mediumHealth_{2};
        static constexpr int bigHealth_{3};

        static constexpr int smallPoints_{10};
        static constexpr int mediumPoints_{20};
        static constexpr int bigPoints_{30};

        static constexpr float smallSpeed_{150.0F};
        static constexpr float mediumSpeed_{70.0F};
        static constexpr float bigSpeed_{40.0F};

        static constexpr float smallHeight_{25.0F};
        static constexpr float smallWidth_{25.0F};

        static constexpr float mediumHeight_{40.0F};
        static constexpr float mediumWidth_{40.0F};

        bool destroyed_{false};
    };
}

export module input;
import std;
import vector2;

export namespace shootemup {
    class Input {
    public:
        void update();

        [[nodiscard]] bool quitRequested() const;

        [[nodiscard]] bool firePressed() const;

        [[nodiscard]] bool restartPressed() const;

        [[nodiscard]] bool pausePressed() const;

        [[nodiscard]] bool upPressed() const;

        [[nodiscard]] bool downPressed() const;

        [[nodiscard]] Vector2 direction() const;

    private:
        bool quitRequested_{false};
        bool firePressed_{false};
        bool restartPressed_{false};
        bool pausePressed_{false};
        bool upPressed_{false};
        bool downPressed_{false};
    };
}

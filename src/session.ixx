export module session;

import std;

export namespace shootemup {
    class GameSession {
    public:
        void addPoints(int points);

        void loseLife();

        bool isOver() const;

        int getScore() const;

        int getLives() const;

        void reset();

    private:
        static constexpr int startingLives_{3};
        int lives_{startingLives_};
        int score_{0};
    };
}

export module session;

import std;

export namespace shootemup {
    class GameSession {
    public:
        void addDestroyedEnemies(int count);

        void loseLife();

        bool isOver() const;

        int getScore() const;

        int getLives() const;

        void reset();

    private:
        static constexpr int pointsPerEnemy_{10};
        static constexpr int startingLives_{3};
        int lives_{startingLives_};
        int score_{0};
    };
}

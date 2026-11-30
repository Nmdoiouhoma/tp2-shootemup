export module application;
import std;
import sdl;
import player;
import projectile;
import window;
import vector2;
import enemy;
import collision;
import spawner;

export namespace shootemup {
    enum class GameState {
        Playing,
        GameOver,
    };

    class Application {
    public:
        Application();

        void run();

    private:
        void handleEvents();

        void update(float deltaSeconds);

        void restart();

        void updatePlayer(float deltaSeconds);

        void updateObjects(float deltaSeconds);

        void handleCollisions();

        void removeDeadObjects();

        void handleEnemiesPassed();

        void render();

        static constexpr int screenWidth_{800};
        static constexpr int screenHeight_{600};

        static constexpr int pointsPerEnemy_{10};
        static constexpr int startingLives_{3};

        SdlContext sdlContext_;
        window::Window window_;
        Spawner spawner_;
        Player player_;
        std::vector<Projectile> projectiles_{};
        std::vector<Enemy> enemies_;
        bool isRunning_{true};
        std::chrono::steady_clock::time_point previousTime_{std::chrono::steady_clock::now()};
        CollisionManager collisionManager_{};
        int lives_{startingLives_};
        int score_{0};
        GameState gameState_{GameState::Playing};
    };
}

export module application;
import std;
import sdl;
import player;
import projectile;
import window;
import vector2;
import enemy;
import collision;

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

        void spawnEnemies(float deltaSeconds);

        void handleEnemiesPassed();

        void render();

        static constexpr int screenWidth_{800};
        static constexpr int screenHeight_{600};
        static constexpr float minimumSpawnInterval_{0.3F};
        static constexpr float spawnIntervalDecrease_{0.02F};
        float currentSpawnInterval_{spawnInterval_};

        std::mt19937 randomEngine_{std::random_device{}()};
        std::uniform_real_distribution<float> spawnX_{0.0F, (static_cast<float>(screenWidth_ - 40.0F))};
        std::uniform_int_distribution<int> spawnType_{0, 2};

        static constexpr float spawnInterval_{1.0F};
        static constexpr int pointsPerEnemy_{10};
        static constexpr int startingLives_{3};

        SdlContext sdlContext_;
        window::Window window_;
        Player player_;
        std::vector<Projectile> projectiles_{};
        std::vector<Enemy> enemies_;
        float spawnTimer_{0.0F};
        bool isRunning_{true};
        std::chrono::steady_clock::time_point previousTime_{std::chrono::steady_clock::now()};
        CollisionManager collisionManager_{};
        int lives_{startingLives_};
        int score_{0};
        GameState gameState_{GameState::Playing};
    };
}

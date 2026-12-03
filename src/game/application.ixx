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
import session;
import input;
import item;
import item_spawner;
import texture;
import rectangle;
import best_scores;
import color;

export namespace shootemup {
    enum class GameState {
        Playing,
        GameOver,
        Paused,
        Menu,
    };

    enum class Difficulty {
        Easy,
        Medium,
        Hard,
        SuddenDeath,
        TimeAttack,
        NoBonus,
        InfernalWave,
    };

    struct DifficultySettings {
        float speedEnemy{1.0F};
        float spawnEnemy{1.0F};
        int lives{3};
        // Durée de la partie en secondes ; 0 = pas de limite de temps
        float timeLimit{0.0F};
        bool dropsItems{true};
        // Intervalle minimal entre deux apparitions d'ennemis, en secondes
        float minimumSpawnInterval{0.3F};
        bool onlyBigEnemies{false};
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

        const Texture &itemTexture(ItemType type) const;

        DifficultySettings difficultySettings() const;

        std::string_view difficultyName() const;

        bool isTimeUp() const;

        std::span<const std::string_view> currentOptions() const;

        static constexpr int screenWidth_{800};
        static constexpr int screenHeight_{600};
        static constexpr float tripleShotSpacing_{15.0F};
        static constexpr float slowDuration_{5.0F};
        static constexpr float slowFactor_{0.5F};
        static constexpr std::array difficulties_{Difficulty::Easy, Difficulty::Medium, Difficulty::Hard, Difficulty::SuddenDeath, Difficulty::TimeAttack, Difficulty::NoBonus, Difficulty::InfernalWave};
        static constexpr std::array<std::string_view, 7> mainMenuOptions_{"Facile", "Moyen", "Difficile", "Mort Subite", "Contre la montre", "Sans bonus", "Vague infernale"};
        static constexpr std::array<std::string_view, 3> pauseOptions_{"Reprendre", "Recommencer", "Retour menu"};
        static constexpr std::array<std::string_view, 2> gameOverOptions_{"Recommencer", "Retour menu"};

        SdlContext sdlContext_;
        Window window_;
        Spawner spawner_;
        Player player_;
        GameSession session_;
        Input input_;
        std::vector<Projectile> projectiles_{};
        std::vector<std::unique_ptr<Enemy> > enemies_;

        bool isRunning_{true};
        std::chrono::steady_clock::time_point previousTime_{std::chrono::steady_clock::now()};
        CollisionManager collisionManager_{};
        GameState gameState_{GameState::Menu};
        std::vector<Item> items_{};
        ItemSpawner itemSpawner_{};
        float slowTimer_{0.0F};
        Texture playerTexture_;
        Texture backgroundTexture_;
        Texture projectileTexture_;
        Texture extraLifeTexture_;
        Texture tripleShotTexture_;
        Texture smallEnemyTexture_;
        Texture mediumEnemyTexture_;
        Texture bigEnemyTexture_;
        Texture shieldTexture_;
        Texture fiveShotTexture_;
        Texture speedTexture_;
        Texture bombTexture_;
        Texture slowTexture_;
        Texture menuBackgroundTexture_;
        Difficulty difficulty_{Difficulty::Medium};
        std::size_t selection_{0};
        BestScores bestScores_{"best_scores.json"};
        bool newRecord_{false};
        float remainingTime_{0.0F};
    };
}

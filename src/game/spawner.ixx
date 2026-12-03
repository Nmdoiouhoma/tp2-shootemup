export module spawner;
import std;
import vector2;
import enemy;
import small_enemy;
import medium_enemy;
import big_enemy;

export namespace shootemup {
    class Spawner {
    public:
        explicit Spawner(float screenWidth);

        void spawnEnemies(float deltaSeconds, std::vector<std::unique_ptr<Enemy> > &enemies);

        void reset(float minimumSpawnInterval, bool onlyBigEnemies);

    private:
        static constexpr float spawnIntervalDecrease_{0.02F};
        static constexpr float spawnInterval_{1.0F};

        float minimumSpawnInterval_{0.3F};
        bool onlyBigEnemies_{false};
        float currentSpawnInterval_{spawnInterval_};
        float spawnTimer_{0.0F};

        std::uniform_real_distribution<float> spawnX_;
        std::uniform_int_distribution<int> spawnType_{0, 2};
        std::mt19937 randomEngine_{std::random_device{}()};
        std::uniform_real_distribution<float> spawnDelayFactor_{0.5F, 1.5F};
        float nextSpawnDelay_{spawnInterval_};
    };
}

module spawner;

namespace shootemup {
    Spawner::Spawner(float screenWidth) : spawnX_{0.0F, screenWidth - Enemy::getMaxWidth()} {
    }

    void Spawner::spawnEnemies(float deltaSeconds, std::vector<Enemy> &enemies) {
        spawnTimer_ += deltaSeconds;
        if (spawnTimer_ > nextSpawnDelay_) {
            const Vector2 startPosition{spawnX_(randomEngine_), -Enemy::getMaxHeight()};
            const EnemyType type{static_cast<EnemyType>(spawnType_(randomEngine_))};
            enemies.push_back(Enemy{startPosition, type});
            spawnTimer_ = 0.0F;
            currentSpawnInterval_ -= spawnIntervalDecrease_;
            currentSpawnInterval_ = std::max(currentSpawnInterval_, minimumSpawnInterval_);
            nextSpawnDelay_ = currentSpawnInterval_ * spawnDelayFactor_(randomEngine_);
        }
    }

    void Spawner::reset() {
        spawnTimer_ = 0.0F;
        currentSpawnInterval_ = spawnInterval_;
        nextSpawnDelay_ = spawnInterval_;
    }
}

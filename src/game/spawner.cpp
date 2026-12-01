module spawner;
import small_enemy;
import medium_enemy;
import big_enemy;

namespace shootemup {
    Spawner::Spawner(float screenWidth) : spawnX_{0.0F, screenWidth - Enemy::getMaxWidth()} {
    }

    void Spawner::spawnEnemies(float deltaSeconds, std::vector<std::unique_ptr<Enemy> > &enemies) {
        spawnTimer_ += deltaSeconds;
        if (spawnTimer_ > nextSpawnDelay_) {
            const Vector2 startPosition{spawnX_(randomEngine_), -Enemy::getMaxHeight()};

            switch (spawnType_(randomEngine_)) {
                case 0:
                    enemies.push_back(std::make_unique<SmallEnemy>(startPosition));
                    break;
                case 1:
                    enemies.push_back(std::make_unique<MediumEnemy>(startPosition));
                    break;
                default:
                case 2:
                    enemies.push_back(std::make_unique<BigEnemy>(startPosition));
                    break;
            }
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

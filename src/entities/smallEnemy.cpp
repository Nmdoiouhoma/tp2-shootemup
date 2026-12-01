module small_enemy;

namespace shootemup {
    SmallEnemy::SmallEnemy(Vector2 position) : Enemy{position, stats_} {
    }

    void SmallEnemy::update(float deltaSeconds) {
        Enemy::update(deltaSeconds);
        moveHorizontally(deltaSeconds * horizontalSpeed_ * direction_);
        zigzagTimer_ += deltaSeconds;

        if (zigzagTimer_ > zigzagDuration_) {
            direction_ *= -1.0F;
            zigzagTimer_ = 0.0F;
        }
    }
}

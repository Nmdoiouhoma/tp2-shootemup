module enemy;
namespace shootemup {
    Enemy::Enemy(Vector2 position, EnemyStats stats) : position_{position}, height_{stats.height}, width_{stats.width},
                                                       speed_{stats.speed}, health_{stats.health},
                                                       points_{stats.points}, sprite_{stats.sprite} {
    }

    void Enemy::update(float deltaSeconds) {
        position_.y += speed_ * deltaSeconds;
    }

    bool Enemy::isOffScreen(float screenHeight) const {
        return position_.y > screenHeight;
    }

    float Enemy::getHeight() const {
        return height_;
    }

    float Enemy::getWidth() const {
        return width_;
    }

    float Enemy::getX() const {
        return position_.x;
    }

    float Enemy::getY() const {
        return position_.y;
    }

    int Enemy::getPoints() const {
        return points_;
    }

    float Enemy::getMaxHeight() {
        return maxHeight_;
    }

    float Enemy::getMaxWidth() {
        return maxWidth_;
    }

    Rectangle Enemy::getBounds() const {
        Rectangle rectangle{position_.x, position_.y, width_, height_};
        return rectangle;
    }

    void Enemy::destroy() {
        destroyed_ = true;
    }

    bool Enemy::isDestroyed() const {
        return destroyed_;
    }

    void Enemy::moveHorizontally(float distance) {
        position_.x += distance;
    }

    void Enemy::hit() {
        health_--;

        if (health_ <= 0) {
            destroy();
        }
    }

    EnemySprite Enemy::getSprite() const {
        return sprite_;
    }
}

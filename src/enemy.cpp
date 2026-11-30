module enemy;
namespace shootemup {
    Enemy::Enemy(Vector2 position, EnemyType type) : position_{position} {
        switch (type) {
            case EnemyType::Small:
                speed_ = smallSpeed_;
                height_ = smallHeight_;
                width_ = smallWidth_;
                health_ = smallHealth_;
                points_ = smallPoints_;
                break;
            case EnemyType::Medium:
                speed_ = mediumSpeed_;
                height_ = mediumHeight_;
                width_ = mediumWidth_;
                health_ = mediumHealth_;
                points_ = mediumPoints_;
                break;
            case EnemyType::Big:
                speed_ = bigSpeed_;
                height_ = bigHeight_;
                width_ = bigWidth_;
                health_ = bigHealth_;
                points_ = bigPoints_;
                break;
        }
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

    void Enemy::hit() {
        health_--;

        if (health_ <= 0) {
            destroy();
        }
    }
}

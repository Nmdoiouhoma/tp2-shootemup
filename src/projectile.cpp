module projectile;

namespace shootemup {
    Projectile::Projectile(Vector2 position) : position_{position} {
        position_.x -= width_ / 2.0F;
    }

    void Projectile::update(float deltaSeconds) {
        position_.y -= speed_ * deltaSeconds;
    }

    bool Projectile::isOffScreen() const {
        return position_.y + height_ < 0.0F;
    }

    float Projectile::getX() const {
        return position_.x;
    }

    float Projectile::getY() const {
        return position_.y;
    }

    float Projectile::getWidth() const {
        return width_;
    }

    float Projectile::getHeight() const {
        return height_;
    }

    Rectangle Projectile::getBounds() const {
        Rectangle rectangle{position_.x, position_.y, width_, height_};
        return rectangle;
    }

    void Projectile::destroy() {
        destroyed_ = true;
    }

    bool Projectile::isDestroyed() const {
        return destroyed_;
    }
}

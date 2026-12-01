module player;

namespace shootemup {
    Player::Player(float screenWidth, float screenHeight) : screenWidth_{screenWidth}, screenHeight_{screenHeight} {
        position_.x = (screenWidth_ - width_) / 2;
        position_.y = screenHeight_ - height_ - bottomMargin_;
    }

    void Player::move(float dx, float dy) {
        position_.x += dx;
        position_.y += dy;
        position_.x = std::clamp(position_.x, 0.0F, screenWidth_ - width_);
        position_.y = std::clamp(position_.y, 0.0F, screenHeight_ - height_);
    }

    float Player::getX() const {
        return position_.x;
    }

    float Player::getY() const {
        return position_.y;
    }

    float Player::getWidth() const {
        return width_;
    }

    float Player::getHeight() const {
        return height_;
    }

    void Player::update(float directionX, float directionY, float deltaSeconds) {
        const float dx{speed_ * directionX * deltaSeconds};
        const float dy{speed_ * directionY * deltaSeconds};
        move(dx, dy);
    }

    Rectangle Player::getBounds() const {
        Rectangle rectangle{position_.x, position_.y, width_, height_};
        return rectangle;
    }
}

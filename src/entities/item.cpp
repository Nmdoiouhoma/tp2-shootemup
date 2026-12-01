module item;

namespace shootemup {
    Item::Item(Vector2 position, ItemType type) : position_(position), type_(type) {
    }

    void Item::update(float deltaSeconds) {
        position_.x += speed_ * deltaSeconds;
    }

    bool Item::isOffScreen(float screenHeight) const {
        return position_.y < screenHeight;
    }

    Rectangle Item::getBounds() const {
        Rectangle rectangle{position_.x, position_.y, width_, height_};
        return rectangle;
    }

    void Item::destroy() {
        destroyed_ = true;
    }
}

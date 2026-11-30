export module enemy;
import vector2;
import rectangle;

export namespace shootemup {

    enum class EnemyType {
        Small,
        Medium,
        Big,
    };

    class Enemy {
        public:
        explicit Enemy(Vector2 position, EnemyType type) : position_{position} {
            switch (type) {
                case EnemyType::Small:
                    speed_ = smallSpeed_;
                    height_ = smallHeight_;
                    width_ = smallWidth_;
                    break;
                case EnemyType::Medium:
                    speed_ = mediumSpeed_;
                    height_ = mediumHeight_;
                    width_ = mediumWidth_;
                    break;
                case EnemyType::Big:
                    speed_ = bigSpeed_;
                    height_ = bigHeight_;
                    width_ = bigWidth_;
                    break;
            }
        }
        void update(float deltaSeconds) {
            position_.y +=  speed_ * deltaSeconds;
        }

        bool isOffScreen(float screenHeight) const {
            return position_.y > screenHeight;
        }

        float getHeight() const {
            return height_;
        }

        float getWidth() const {
            return width_;
        }
        float getX() const {
            return position_.x;
        }
        float getY() const {
            return position_.y;
        }

        Rectangle getBounds() const {
            Rectangle rectangle{position_.x, position_.y, width_, height_};
            return rectangle;
        }

        void destroy() {
            destroyed_ = true;
        }

        bool isDestroyed() const {
            return destroyed_;
        }

        private:
        Vector2 position_{0.0F, 0.0F};
        float height_{40.0F};
        float width_{40.0F};
        float speed_{0.0F};

        static constexpr float smallSpeed_{150.0F};
        static constexpr float mediumSpeed_{70.0F};
        static constexpr float bigSpeed_{40.0F};

        static constexpr float smallHeight_{25.0F};
        static constexpr float smallWidth_{25.0F};

        static constexpr float mediumHeight_{40.0F};
        static constexpr float mediumWidth_{40.0F};

        static constexpr float bigHeight_{60.0F};
        static constexpr float bigWidth_{60.0F};
        bool destroyed_{false};
    };
}

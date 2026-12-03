module session;

namespace shootemup {
    void GameSession::addPoints(int points) {
        score_ += points;
    }

    void GameSession::loseLife() {
        lives_--;
    }

    bool GameSession::isOver() const {
        return lives_ <= 0;
    }

    int GameSession::getScore() const {
        return score_;
    }

    void GameSession::reset(int startingLives) {
        score_ = 0;
        lives_ = startingLives;
    }

    int GameSession::getLives() const {
        return lives_;
    }

    void GameSession::gainLife() {
        lives_ = std::min(lives_ + 1, maximumLives_);
    }
}

module session;

namespace shootemup {
    void GameSession::addDestroyedEnemies(int count) {
        score_ += pointsPerEnemy_* count;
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

    void GameSession::reset() {
        score_ = 0;
        lives_ = startingLives_;
    }

    int GameSession::getLives() const {
        return lives_;
    }
}

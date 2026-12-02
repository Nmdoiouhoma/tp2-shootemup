module application;

namespace shootemup {
    Application::Application()
        : window_{"Shoot'em up", screenWidth_, screenHeight_}, spawner_{static_cast<float>(screenWidth_)},
          player_{screenWidth_, screenHeight_}, playerTexture_{window_.loadTexture("player.png")},
          backgroundTexture_{window_.loadTexture("background.png")}, projectileTexture_{
              window_.loadTexture("projectile.png")
          }, extraLifeTexture_{window_.loadTexture("extra_life.png")},
          tripleShotTexture_{window_.loadTexture("triple_shot.png")},
          smallEnemyTexture_{window_.loadTexture("small_enemy.png")},
          mediumEnemyTexture_{window_.loadTexture("medium_enemy.png")},
          bigEnemyTexture_{window_.loadTexture(("big_enemy.png"))} {
    }

    void Application::run() {
        while (isRunning_) {
            const auto currentTime{std::chrono::steady_clock::now()};
            const std::chrono::duration<float> elapsed{currentTime - previousTime_};
            previousTime_ = currentTime;

            handleEvents();

            if (gameState_ == GameState::Playing) {
                update(elapsed.count());
            }
            render();
            std::this_thread::sleep_for(std::chrono::milliseconds{16});
        }
    }

    void Application::handleEvents() {
        input_.update();
        if (input_.quitRequested()) {
            isRunning_ = false;
        }
        if (input_.firePressed() && gameState_ == GameState::Playing) {
            const float projectileX{player_.getX() + player_.getWidth() / 2.0F};
            const float projectileY{player_.getY()};
            const Vector2 startPosition{projectileX, projectileY};
            projectiles_.push_back(Projectile{startPosition});

            if (player_.hasTripleShot()) {
                const Vector2 leftPosition{projectileX - tripleShotSpacing_, projectileY};
                const Vector2 rightPosition{projectileX + tripleShotSpacing_, projectileY};
                projectiles_.push_back(Projectile{leftPosition});
                projectiles_.push_back(Projectile{rightPosition});
            }
        }
        if (input_.restartPressed() && gameState_ == GameState::GameOver) {
            restart();
        }
    }

    void Application::update(float deltaSeconds) {
        updatePlayer(deltaSeconds);
        updateObjects(deltaSeconds);
        handleCollisions();
        handleEnemiesPassed();
        if (session_.isOver()) {
            gameState_ = GameState::GameOver;
        }
        removeDeadObjects();
        spawner_.spawnEnemies(deltaSeconds, enemies_);
    }

    void Application::restart() {
        session_.reset();
        gameState_ = GameState::Playing;
        player_ = Player{screenWidth_, screenHeight_};
        projectiles_.clear();
        enemies_.clear();
        spawner_.reset();
        items_.clear();
    }

    void Application::updatePlayer(float deltaSeconds) {
        const Vector2 direction{input_.direction()};
        player_.update(direction.x, direction.y, deltaSeconds);
    }

    void Application::updateObjects(float deltaSeconds) {
        for (auto &projectile: projectiles_) {
            projectile.update(deltaSeconds);
        }
        for (auto &enemy: enemies_) {
            enemy->update(deltaSeconds);
        }
        for (auto &item: items_)
            item.update(deltaSeconds);
    }

    void Application::handleCollisions() {
        const int earnedPoints{collisionManager_.handleProjectilesHitEnemies(projectiles_, enemies_)};
        session_.addPoints(earnedPoints);
        itemSpawner_.dropItems(enemies_, items_);
        const auto collectedTypes{collisionManager_.collectItems(player_, items_)};
        for (const auto &type: collectedTypes) {
            switch (type) {
                case ItemType::ExtraLife: {
                    session_.gainLife();
                    break;
                }
                case ItemType::TripleShot: {
                    player_.activateTripleShot();
                    break;
                }
            }
        }

        if (collisionManager_.isPlayerHit(player_, enemies_)) {
            session_.loseLife();
        }
    }

    void Application::removeDeadObjects() {
        std::erase_if(projectiles_, [](const Projectile &projectile) {
            return projectile.isOffScreen() || projectile.isDestroyed();
        });
        std::erase_if(enemies_, [](const auto &enemy) {
            return enemy->isOffScreen(screenHeight_) || enemy->isDestroyed();
        });

        std::erase_if(items_, [](const auto &item) {
            return item.isOffScreen(screenHeight_) || item.isDestroyed();
        });
    }

    void Application::handleEnemiesPassed() {
        for (const auto &enemy: enemies_) {
            if (enemy->isOffScreen(screenHeight_)) {
                session_.loseLife();
            }
        }
    }

    void Application::render() {
        window_.clear();
        const Rectangle screen{0.0F, 0.0F, static_cast<float>(screenWidth_), static_cast<float>(screenHeight_)};
        window_.drawTexture(backgroundTexture_, screen);
        window_.drawTexture(playerTexture_, player_.getBounds());

        for (const auto &projectile: projectiles_) {
            window_.drawTexture(projectileTexture_, projectile.getBounds());
        }

        for (const auto& enemy : enemies_) {
            switch (enemy->getSprite()) {
                case EnemySprite::Small: {
                    window_.drawTexture(smallEnemyTexture_, enemy->getBounds());
                    break;
                }
                case EnemySprite::Medium: {
                    window_.drawTexture(mediumEnemyTexture_, enemy->getBounds());
                    break;
                }
                case EnemySprite::Big: {
                    window_.drawTexture(bigEnemyTexture_, enemy->getBounds());
                    break;
                }
            }
        }

        for (const auto &item: items_) {
            const Texture &texture{item.getItemType() == ItemType::ExtraLife ? extraLifeTexture_ : tripleShotTexture_};
            window_.drawTexture(texture, item.getBounds());
        }

        if (gameState_ == GameState::Playing) {
            const std::string scoreText{std::format("Score : {}", session_.getScore())};
            const std::string livesText{std::format("Vies : {}", session_.getLives())};
            window_.drawText(scoreText, 10.0F, 10.0F, 2.0F);
            window_.drawText(livesText, 10.0F, 30.0F, 2.0F);
        }

        if (gameState_ == GameState::GameOver) {
            const float titleX{(screenWidth_ - window_.textWidth("GAME OVER", 4.0F)) / 2};
            window_.drawText("GAME OVER", titleX, 280.0F, 4.0F);
            const std::string scoreText{std::format("Score : {}", session_.getScore())};
            const float scoreX{(screenWidth_ - window_.textWidth(scoreText, 2.0F)) / 2};
            window_.drawText(scoreText, scoreX, 330.0F, 2.0F);
        }
        window_.present();
    }
}

module application;

namespace shootemup {
    Application::Application()
        : window_{"Shoot'em up", screenWidth_, screenHeight_}, spawner_{static_cast<float>(screenWidth_)},
          player_{screenWidth_, screenHeight_}, playerTexture_{window_.loadTexture("player.png")},
          backgroundTexture_{window_.loadTexture("background.png")},
          projectileTexture_{window_.loadTexture("projectile.png")},
          extraLifeTexture_{window_.loadTexture("extra_life.png")},
          tripleShotTexture_{window_.loadTexture("triple_shot.png")},
          smallEnemyTexture_{window_.loadTexture("small_enemy.png")},
          mediumEnemyTexture_{window_.loadTexture("medium_enemy.png")},
          bigEnemyTexture_{window_.loadTexture("big_enemy.png")},
          shieldTexture_{window_.loadTexture("shield.png")},
          fiveShotTexture_{window_.loadTexture("five_shot.png")},
          speedTexture_{window_.loadTexture("speed.png")},
          bombTexture_{window_.loadTexture("bomb.png")},
          slowTexture_{window_.loadTexture("slow.png")},
          menuBackgroundTexture_{window_.loadTexture("menu_background.png")} {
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

            if (player_.hasFiveShot()) {
                for (const float offset: {-2.0F, -1.0F, 1.0F, 2.0F}) {
                    const Vector2 position{projectileX + offset * tripleShotSpacing_, projectileY};
                    projectiles_.push_back(Projectile{position});
                }
            }
        }

        const auto options{currentOptions()};
        if (input_.upPressed() && selection_ > 0) {
            --selection_;
        }

        if (input_.downPressed() && selection_ + 1 < options.size()) {
            ++selection_;
        }

        if (input_.restartPressed()) {
            switch (gameState_) {
                case GameState::Menu: {
                    difficulty_ = difficulties_[selection_];
                    restart();
                    break;
                }
                case GameState::Paused: {
                    if (selection_ == 0) {
                        gameState_ = GameState::Playing;
                    } else if (selection_ == 1) {
                        restart();
                    } else {
                        gameState_ = GameState::Menu;
                        selection_ = 0;
                    }
                    break;
                }
                case GameState::GameOver: {
                    if (selection_ == 0) {
                        restart();
                    } else {
                        gameState_ = GameState::Menu;
                        selection_ = 0;
                    }
                    break;
                }
                case GameState::Playing: {
                    break;
                }
            }
        }

        if (input_.pausePressed()) {
            if (gameState_ == GameState::Paused) {
                gameState_ = GameState::Playing;
            } else if (gameState_ == GameState::Playing) {
                gameState_ = GameState::Paused;
                selection_ = 0;
            }
        }
    }

    std::span<const std::string_view> Application::currentOptions() const {
        switch (gameState_) {
            case GameState::Menu: {
                return mainMenuOptions_;
            }
            case GameState::Paused: {
                return pauseOptions_;
            }
            case GameState::GameOver: {
                return gameOverOptions_;
            }
            case GameState::Playing: {
                return {};
            }
        }
        return {};
    }

    void Application::update(float deltaSeconds) {
        updatePlayer(deltaSeconds);
        updateObjects(deltaSeconds);
        handleCollisions();
        handleEnemiesPassed();
        if (difficultySettings().timeLimit > 0.0F) {
            remainingTime_ = std::max(remainingTime_ - deltaSeconds, 0.0F);
        }
        if (session_.isOver() || isTimeUp()) {
            gameState_ = GameState::GameOver;
            selection_ = 0;
            newRecord_ = bestScores_.submit(difficultyName(), session_.getScore());
        }
        removeDeadObjects();
        spawner_.spawnEnemies(deltaSeconds * difficultySettings().spawnEnemy, enemies_);
    }

    void Application::restart() {
        const DifficultySettings settings{difficultySettings()};
        session_.reset(settings.lives);
        gameState_ = GameState::Playing;
        player_ = Player{screenWidth_, screenHeight_};
        projectiles_.clear();
        enemies_.clear();
        spawner_.reset(settings.minimumSpawnInterval, settings.onlyBigEnemies);
        items_.clear();
        slowTimer_ = 0.0F;
        remainingTime_ = settings.timeLimit;
    }

    void Application::updatePlayer(float deltaSeconds) {
        const Vector2 direction{input_.direction()};
        player_.update(direction.x, direction.y, deltaSeconds);
    }

    void Application::updateObjects(float deltaSeconds) {
        for (auto &projectile: projectiles_) {
            projectile.update(deltaSeconds);
        }
        slowTimer_ = std::max(slowTimer_ - deltaSeconds, 0.0F);
        const float enemyDeltaSeconds{
            (slowTimer_ > 0.0F ? deltaSeconds * slowFactor_ : deltaSeconds) * difficultySettings().speedEnemy
        };
        for (auto &enemy: enemies_) {
            enemy->update(enemyDeltaSeconds);
        }
        for (auto &item: items_)
            item.update(deltaSeconds);
    }

    void Application::handleCollisions() {
        const int earnedPoints{collisionManager_.handleProjectilesHitEnemies(projectiles_, enemies_)};
        session_.addPoints(earnedPoints);
        if (difficultySettings().dropsItems) {
            itemSpawner_.dropItems(enemies_, items_);
        }
        const auto collectedTypes{collisionManager_.collectItems(player_, items_)};
        for (const auto &type: collectedTypes) {
            switch (type) {
                case ItemType::ExtraLife: {
                    if (difficulty_ != Difficulty::SuddenDeath) {
                        session_.gainLife();
                    }
                    break;
                }
                case ItemType::TripleShot: {
                    player_.activateTripleShot();
                    break;
                }
                case ItemType::Shield: {
                    player_.activateShield();
                    break;
                }
                case ItemType::FiveShot: {
                    player_.activateFiveShot();
                    break;
                }
                case ItemType::Speed: {
                    player_.activateSpeed();
                    break;
                }
                case ItemType::Slow: {
                    slowTimer_ = slowDuration_;
                    break;
                }
                case ItemType::Bomb: {
                    for (auto &enemy: enemies_) {
                        session_.addPoints(enemy->getPoints());
                        enemy->destroy();
                    }
                    break;
                }
            }
        }

        if (collisionManager_.isPlayerHit(player_, enemies_) && !player_.hasShield()) {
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

    const Texture &Application::itemTexture(ItemType type) const {
        switch (type) {
            case ItemType::ExtraLife: {
                return extraLifeTexture_;
            }
            case ItemType::TripleShot: {
                return tripleShotTexture_;
            }
            case ItemType::Shield: {
                return shieldTexture_;
            }
            case ItemType::FiveShot: {
                return fiveShotTexture_;
            }
            case ItemType::Speed: {
                return speedTexture_;
            }
            case ItemType::Bomb: {
                return bombTexture_;
            }
            case ItemType::Slow: {
                return slowTexture_;
            }
        }
        return extraLifeTexture_;
    }

    DifficultySettings Application::difficultySettings() const {
        switch (difficulty_) {
            case Difficulty::Easy: {
                return DifficultySettings{.speedEnemy = 0.75F, .spawnEnemy = 0.75F};
            }
            case Difficulty::Medium: {
                return DifficultySettings{};
            }
            case Difficulty::Hard: {
                return DifficultySettings{.speedEnemy = 1.3F, .spawnEnemy = 1.5F};
            }
            case Difficulty::SuddenDeath: {
                return DifficultySettings{.speedEnemy = 1.3F, .spawnEnemy = 1.5F, .lives = 1};
            }
            case Difficulty::TimeAttack: {
                return DifficultySettings{.timeLimit = 60.0F};
            }
            case Difficulty::NoBonus: {
                return DifficultySettings{.dropsItems = false};
            }
            case Difficulty::InfernalWave: {
                return DifficultySettings{
                    .speedEnemy = 1.5F, .spawnEnemy = 1.5F, .minimumSpawnInterval = 0.1F, .onlyBigEnemies = true
                };
            }
        }
        return DifficultySettings{};
    }

    std::string_view Application::difficultyName() const {
        switch (difficulty_) {
            case Difficulty::Easy: {
                return mainMenuOptions_[0];
            }
            case Difficulty::Medium: {
                return mainMenuOptions_[1];
            }
            case Difficulty::Hard: {
                return mainMenuOptions_[2];
            }
            case Difficulty::SuddenDeath: {
                return mainMenuOptions_[3];
            }
            case Difficulty::TimeAttack: {
                return mainMenuOptions_[4];
            }
            case Difficulty::NoBonus: {
                return mainMenuOptions_[5];
            }
            case Difficulty::InfernalWave: {
                return mainMenuOptions_[6];
            }
        }
        return mainMenuOptions_[1];
    }

    bool Application::isTimeUp() const {
        return difficultySettings().timeLimit > 0.0F && remainingTime_ <= 0.0F;
    }

    void Application::render() {
        window_.clear();
        const Rectangle screen{0.0F, 0.0F, static_cast<float>(screenWidth_), static_cast<float>(screenHeight_)};
        const Texture &background{gameState_ == GameState::Menu ? menuBackgroundTexture_ : backgroundTexture_};
        window_.drawTexture(background, screen);

        if (gameState_ != GameState::Menu) {
            window_.drawTexture(playerTexture_, player_.getBounds());

            for (const auto &projectile: projectiles_) {
                window_.drawTexture(projectileTexture_, projectile.getBounds());
            }

            for (const auto &enemy: enemies_) {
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
                window_.drawTexture(itemTexture(item.getItemType()), item.getBounds());
            }
        }

        if (gameState_ == GameState::Playing || gameState_ == GameState::Paused) {
            const std::string scoreText{std::format("Score : {}", session_.getScore())};
            const std::string livesText{std::format("Vies : {}", session_.getLives())};
            window_.drawText(scoreText, 10.0F, 10.0F, 2.0F);
            window_.drawText(livesText, 10.0F, 30.0F, 2.0F);
            const std::string recordText{std::format("Record : {}", bestScores_.get(difficultyName()))};
            window_.drawText(recordText, 10.0F, 50.0F, 2.0F);
            if (difficultySettings().timeLimit > 0.0F) {
                const int seconds{static_cast<int>(std::ceil(remainingTime_))};
                const std::string timeText{std::format("Temps : {}", seconds)};
                window_.drawText(timeText, 10.0F, 70.0F, 2.0F);
            }
        }

        if (gameState_ == GameState::Paused) {
            const float pauseX{(screenWidth_ - window_.textWidth("PAUSE", 4.0F)) / 2};
            window_.drawText("PAUSE", pauseX, 200.0F, 4.0F);
        }

        if (gameState_ == GameState::GameOver) {
            const std::string_view title{isTimeUp() ? "TEMPS ECOULE" : "GAME OVER"};
            const float titleX{(screenWidth_ - window_.textWidth(title, 4.0F)) / 2};
            window_.drawText(title, titleX, 200.0F, 4.0F);
            const std::string scoreText{std::format("Score : {}", session_.getScore())};
            const float scoreX{(screenWidth_ - window_.textWidth(scoreText, 2.0F)) / 2};
            window_.drawText(scoreText, scoreX, 250.0F, 2.0F);
        }

        if (gameState_ == GameState::Menu) {
            const float menuTitleX{(screenWidth_ - window_.textWidth("SHOOT'EM UP", 4.0F)) / 2};
            window_.drawText("SHOOT'EM UP", menuTitleX, 200.0F, 4.0F);
            // Panneau noir semi-transparent derrière les choix et le record, pour les détacher du fond
            window_.fillRectangle(Rectangle{200.0F, 270.0F, 400.0F, 300.0F}, Color{0, 0, 0, 170});
        }

        const auto options{currentOptions()};
        for (std::size_t index{0}; index < options.size(); ++index) {
            const std::string label{index == selection_ ? std::format("> {} <", options[index]) : std::string{options[index]}};
            const float labelX{(screenWidth_ - window_.textWidth(label, 2.0F)) / 2};
            const float labelY{290.0F + static_cast<float>(index) * 32.0F};
            const Color labelColor{index == selection_ ? yellow : white};
            window_.drawText(label, labelX, labelY, 2.0F, labelColor);
        }

        if (gameState_ == GameState::Menu) {
            const std::string recordText{std::format("Record : {}", bestScores_.get(mainMenuOptions_[selection_]))};
            const float recordX{(screenWidth_ - window_.textWidth(recordText, 2.0F)) / 2};
            window_.drawText(recordText, recordX, 530.0F, 2.0F);
        }

        if (gameState_ == GameState::GameOver) {
            const std::string recordText{std::format("Record : {}", bestScores_.get(difficultyName()))};
            const float recordX{(screenWidth_ - window_.textWidth(recordText, 2.0F)) / 2};
            window_.drawText(recordText, recordX, 420.0F, 2.0F);

            if (newRecord_) {
                const float newRecordX{(screenWidth_ - window_.textWidth("NOUVEAU RECORD !", 2.0F)) / 2};
                window_.drawText("NOUVEAU RECORD !", newRecordX, 450.0F, 2.0F);
            }
        }

        window_.present();
    }
}

module collision;

namespace shootemup {
    bool intersects(Rectangle first, Rectangle second) {
        //cas 1
        if (first.x + first.width <= second.x) {
            return false;
        }

        // cas 2
        if (first.x >= second.x + second.width) {
            return false;
        }

        //cas 3
        if (first.y + first.height <= second.y) {
            return false;
        }

        // cas 4
        if (first.y >= second.y + second.height) {
            return false;
        }
        return true;
    }

    int CollisionManager::handleProjectilesHitEnemies(std::vector<Projectile> &projectiles,
                                                      std::vector<std::unique_ptr<Enemy> > &enemies) {
        auto points{0};
        for (auto &projectile: projectiles) {
            for (auto &enemy: enemies) {
                if (intersects(projectile.getBounds(), enemy->getBounds()) && !enemy->isDestroyed() && !projectile.
                    isDestroyed()) {
                    projectile.destroy();
                    enemy->hit();
                    if (enemy->isDestroyed()) {
                        points += enemy->getPoints();
                    }
                }
            }
        }
        return points;
    }

    bool CollisionManager::isPlayerHit(const Player &player, std::vector<std::unique_ptr<Enemy> > &enemies) const {
        for (auto &enemy: enemies) {
            if (intersects(player.getBounds(), enemy->getBounds())) {
                enemy->destroy();
                return true;
            }
        }
        return false;
    }

    std::vector<ItemType> CollisionManager::collectItems(const Player &player, std::vector<Item> &items) {
        std::vector<ItemType> collectedTypes{};
        for (auto &item: items) {
            if (intersects(item.getBounds(), player.getBounds()) && !item.isDestroyed()) {
                item.destroy();
                collectedTypes.push_back(item.getItemType());
            }
        }
        return collectedTypes;
    }
}

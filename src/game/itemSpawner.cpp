module item_spawner;

namespace shootemup {
    void ItemSpawner::dropItems(const std::vector<std::unique_ptr<Enemy> > &enemies, std::vector<Item> &items) {
        for (const auto &enemy: enemies) {
            if (enemy->isDestroyed() && dropChance_(randomEngine_)) {
                const auto type{typeChance_(randomEngine_) ? ItemType::ExtraLife : ItemType::TripleShot};
                items.push_back(Item{Vector2{enemy->getX(), enemy->getY()}, type});
            }
        }
    }
}

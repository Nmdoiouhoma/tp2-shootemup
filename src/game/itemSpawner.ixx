export module item_spawner;
import std;
import vector2;
import enemy;
import item;

export namespace shootemup {
    class ItemSpawner {
    public:
        void dropItems(const std::vector<std::unique_ptr<Enemy> > &enemies, std::vector<Item> &items);

    private:
        std::mt19937 randomEngine_{std::random_device{}()};
        std::bernoulli_distribution dropChance_{0.2};
        static constexpr std::array itemTypes_{ItemType::ExtraLife, ItemType::TripleShot, ItemType::Shield, ItemType::FiveShot, ItemType::Bomb, ItemType::Speed, ItemType::Slow};
        std::uniform_int_distribution<std::size_t> typeChoice_{0, itemTypes_.size() - 1};
    };
}

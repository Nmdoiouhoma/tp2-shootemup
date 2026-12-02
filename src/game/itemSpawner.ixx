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
        std::bernoulli_distribution typeChance_{0.5};
    };
}

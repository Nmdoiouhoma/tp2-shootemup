export module collision;
import std;
import player;
import projectile;
import enemy;
import rectangle;
import item;

export namespace shootemup {
    bool intersects(Rectangle first, Rectangle second);

    class CollisionManager {
    public:
        int handleProjectilesHitEnemies(std::vector<Projectile> &projectiles,
                                        std::vector<std::unique_ptr<Enemy> > &enemies);

        bool isPlayerHit(const Player &player, std::vector<std::unique_ptr<Enemy> > &enemies) const;

        std::vector<ItemType> collectItems(const Player &player, std::vector<Item> &items);
    };
}

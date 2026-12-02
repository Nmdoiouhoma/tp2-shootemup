export module item;
import vector2;
import rectangle;

export namespace shootemup {
    enum class ItemType {
        ExtraLife,
        TripleShot,
        Shield,
        FiveShot,
        Speed,
        Bomb,
        Slow,
    };

    class Item {
    public:
        explicit Item(Vector2 position, ItemType type);

        void update(float deltaSeconds);

        Rectangle getBounds() const;

        bool isOffScreen(float screenHeight) const;

        void destroy();

        bool isDestroyed() const;

        ItemType getItemType() const;

    private:
        Vector2 position_{0.0F, 0.0F};
        ItemType type_{};
        bool destroyed_{false};
        static constexpr float speed_{100.0F};
        static constexpr float width_{20.0F};
        static constexpr float height_{20.0F};
    };
}

export module item;
import vector2;
import rectangle;

export namespace shootemup {
    enum class ItemType {
        ExtraLife,
    };

    class Item {
    public:
        explicit Item(Vector2 position, ItemType type);

        void update(float deltaTime);

        Rectangle getBounds() const;

        bool isOffScreen(float screenHeight) const;

        void destroy();

        bool isDestroyed() const;

        ItemType getItemType() const;

    private:
        Vector2 position_{0.0F, 0.0F};
        ItemType type_{};
        bool destroyed_{false};
        float speed_{100.0F};
        float width_{20.0F};
        float height_{20.0F};
    };
}
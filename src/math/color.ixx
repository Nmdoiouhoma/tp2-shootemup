export module color;
import std;

export namespace shootemup {
    struct Color {
        std::uint8_t red{};
        std::uint8_t green{};
        std::uint8_t blue{};
        std::uint8_t alpha{255};
    };

    inline constexpr Color white{255, 255, 255};
    inline constexpr Color black{0, 0, 0};
    inline constexpr Color yellow{255, 220, 60};
}

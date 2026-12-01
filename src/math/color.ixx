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
    inline constexpr Color red{220, 40, 40};
    inline constexpr Color yellow{240, 220, 40};
}

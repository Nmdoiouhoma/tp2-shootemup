module;
#include <SDL3/SDL.h>

export module window;
import std;
import rectangle;
import color;

export namespace shootemup {
    class Window {
    public:
        Window(std::string_view title, int width, int height);

        void clear();

        void drawRectangle(Rectangle rectangle, Color color = white);

        void drawText(std::string_view text, float x, float y, float scale);

        void present();

        float textWidth(std::string_view text, float scale);

    private:
        std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window_;
        std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer_;
    };
}

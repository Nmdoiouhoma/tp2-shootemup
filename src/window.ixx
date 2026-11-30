module;
#include <SDL3/SDL.h>

export module window;
import std;
import rectangle;

export namespace window {
    class Window {
    public:
        Window(std::string_view title, int width, int height);

        void clear();

        void drawRectangle(shootemup::Rectangle rectangle);

        void drawText(std::string_view text, float x, float y, float scale);

        void present();

        float textWidth(std::string_view text, float scale);

    private:
        std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window_;
        std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer_;
    };
}

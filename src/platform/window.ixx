module;
#include <SDL3/SDL.h>

export module window;
import std;
import rectangle;
import texture;
import color;

export namespace shootemup {
    class Window {
    public:
        Window(std::string_view title, int width, int height);

        void clear();

        void drawText(std::string_view text, float x, float y, float scale, Color color = white);

        void present();

        float textWidth(std::string_view text, float scale);

        Texture loadTexture(const std::string &fileName);

        void drawTexture(const Texture &texture, Rectangle rectangle);

        void fillRectangle(Rectangle rectangle, Color color);

    private:
        std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window_;
        std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer_;
    };
}

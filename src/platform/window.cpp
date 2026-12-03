module;
#include <SDL3/SDL.h>
module window;

namespace shootemup {
    Window::Window(std::string_view title, int width, int height)
        : window_{
              SDL_CreateWindow(std::string{title}.c_str(), width, height, SDL_WINDOW_FULLSCREEN), &SDL_DestroyWindow
          },
          renderer_{SDL_CreateRenderer(window_.get(), nullptr), &SDL_DestroyRenderer} {
        if (!window_) {
            throw std::runtime_error{SDL_GetError()};
        }
        if (!renderer_) {
            throw std::runtime_error{SDL_GetError()};
        }

        SDL_SetRenderLogicalPresentation(renderer_.get(), width, height, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    }

    void Window::clear() {
        SDL_SetRenderDrawColor(renderer_.get(), black.red, black.green, black.blue, black.alpha);
        SDL_RenderClear(renderer_.get());
    }

    void Window::drawText(std::string_view text, float x, float y, float scale, Color color) {
        SDL_SetRenderScale(renderer_.get(), scale, scale);
        SDL_SetRenderDrawColor(renderer_.get(), color.red, color.green, color.blue, color.alpha);
        SDL_RenderDebugText(renderer_.get(), x / scale, y / scale, std::string{text}.c_str());
        SDL_SetRenderScale(renderer_.get(), 1.0F, 1.0F);
    }

    void Window::present() {
        SDL_RenderPresent(renderer_.get());
    }

    float Window::textWidth(std::string_view text, float scale) {
        return SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE * scale * static_cast<float>(text.size());
    }

    Texture Window::loadTexture(const std::string &fileName) {
        const std::string fullPath{std::string{SDL_GetBasePath()} + "assets/" + fileName};
        return Texture{renderer_.get(), fullPath};
    }

    void Window::drawTexture(const Texture &texture, Rectangle rectangle) {
        const SDL_FRect sdlRectangle{rectangle.x, rectangle.y, rectangle.width, rectangle.height};
        SDL_RenderTexture(renderer_.get(), texture.get(), nullptr, &sdlRectangle);
    }

    void Window::fillRectangle(Rectangle rectangle, Color color) {
        const SDL_FRect sdlRectangle{rectangle.x, rectangle.y, rectangle.width, rectangle.height};
        SDL_SetRenderDrawBlendMode(renderer_.get(), SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer_.get(), color.red, color.green, color.blue, color.alpha);
        SDL_RenderFillRect(renderer_.get(), &sdlRectangle);
    }
}

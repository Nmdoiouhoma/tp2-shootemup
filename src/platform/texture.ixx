module;
#include <SDL3/SDL.h>

export module texture;
import std;

export namespace shootemup {
    class Texture {
    public:
        Texture(SDL_Renderer *renderer, const std::string &path);

        SDL_Texture *get() const;

    private:
        std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> texture_;
    };
}

module;
#include <SDL3/SDL.h>
module texture;

namespace shootemup {
    Texture::Texture(SDL_Renderer *renderer, const std::string &path)
        : texture_{nullptr, &SDL_DestroyTexture} {
        const std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> surface{
            SDL_LoadPNG(path.c_str()), &SDL_DestroySurface
        };
        if (!surface) {
            throw std::runtime_error{SDL_GetError()};
        }

        texture_.reset(SDL_CreateTextureFromSurface(renderer, surface.get()));
        if (!texture_) {
            throw std::runtime_error{SDL_GetError()};
        }
    }

    SDL_Texture *Texture::get() const {
        return texture_.get();
    }
}

module;
#include <SDL3/SDL.h>

module sdl;

namespace shootemup {
    SdlContext::SdlContext() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            throw std::runtime_error{SDL_GetError()};
        }
    }

    SdlContext::~SdlContext() {
        SDL_Quit();
    }
}

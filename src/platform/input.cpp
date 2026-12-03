module;
#include <SDL3/SDL.h>

module input;

namespace shootemup {
    void Input::update() {
        quitRequested_ = false;
        firePressed_ = false;
        restartPressed_ = false;
        pausePressed_ = false;
        upPressed_ = false;
        downPressed_ = false;

        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                quitRequested_ = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.scancode) {
                    case SDL_SCANCODE_ESCAPE:
                        quitRequested_ = true;
                        break;
                    case SDL_SCANCODE_SPACE:
                        firePressed_ = true;
                        break;
                    case SDL_SCANCODE_RETURN:
                        restartPressed_ = true;
                        break;
                    case SDL_SCANCODE_P:
                        pausePressed_ = true;
                        break;
                    case SDL_SCANCODE_UP:
                        upPressed_ = true;
                        break;
                    case SDL_SCANCODE_DOWN:
                        downPressed_ = true;
                        break;
                    default:
                        break;
                }
            }
        }
    }

    bool Input::quitRequested() const {
        return quitRequested_;
    }

    bool Input::firePressed() const {
        return firePressed_;
    }

    bool Input::restartPressed() const {
        return restartPressed_;
    }

    bool Input::pausePressed() const {
        return pausePressed_;
    }

    bool Input::downPressed() const {
        return downPressed_;
    }

    bool Input::upPressed() const {
        return upPressed_;
    }

    Vector2 Input::direction() const {
        const bool *keys{SDL_GetKeyboardState(nullptr)};
        Vector2 direction{};

        if (keys[SDL_SCANCODE_LEFT]) {
            direction.x -= 1.0F;
        }
        if (keys[SDL_SCANCODE_RIGHT]) {
            direction.x += 1.0F;
        }
        if (keys[SDL_SCANCODE_UP]) {
            direction.y -= 1.0F;
        }
        if (keys[SDL_SCANCODE_DOWN]) {
            direction.y += 1.0F;
        }
        return direction;
    }
}

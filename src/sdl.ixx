export module sdl;

import std;

export namespace shootemup {
    class SdlContext {
    public:
        SdlContext();

        ~SdlContext();

        SdlContext(const SdlContext &) = delete;

        SdlContext &operator=(const SdlContext &) = delete;
    };
}

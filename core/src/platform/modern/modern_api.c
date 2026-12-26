#include <platform/api.h>
#include <graphics/graphics.h>
#include <SDL2/SDL.h>

/* BACKEND */
static int modern_backend_init(void)
{
    config_t *cfg = NADIA_CONFIG.default_config();
    if (!cfg) return -1;

    if (SDL_Init(NADIA_CONFIG.get_backend_flags(cfg)) < 0)
    {
        NADIA_LOG_ERROR("Couldn't initialize SDL: %s\n", SDL_GetError());
        return -1;
    }
    return 0;
}

static int modern_init_timer(void)
{
    if (SDL_InitSubSystem(SDL_INIT_TIMER) > 0)
    {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return -1;
    }

    return 0;
}

static int modern_init_video(const char *driver_name)
{
    if (SDL_VideoInit(driver_name) < 0)
    {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return -1;
    }

    return 0;
}

static void modern_backend_quit(void) { SDL_Quit(); }

nadia_backend_t NADIA_BACKEND = {
    .init = modern_backend_init,
    .init_timer = modern_init_timer,
    .init_video = modern_init_video,
    .quit = modern_backend_quit
};

// img.c
#include <graphics/image.h>
#include <platform/api.h>

#include "priv_modern.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <stdlib.h>
#include <string.h>

// Concrete definition of the opaque nadia_image_t declared in img.h.
struct nadia_image_t
{
    nadia_texture_t *texture;   // Owned by this image; freed on destroy.
    int              w, h;      // Dimensions in pixels, cached at load time.
    char            *name;      // Optional human-readable name; may be NULL.
};

/* IMAGE SUBSYSTEM */

// Initializes the image subsystem.
static int modern_init_image(const config_t *cfg)
{
    NADIA_LOG_INFO(">> Nadia: Initializing SDL_image.\n");

    if (!cfg) cfg = NADIA_CONFIG.default_config();

    int requested = NADIA_CONFIG.get_image_flags(cfg);
    if (requested == 0)
    {
        NADIA_LOG_WARN("No image formats configured. Defaulting to PNG and JPG.\n");
        requested = IMG_INIT_PNG | IMG_INIT_JPG;
    }

    int initted = IMG_Init(requested);
    if ((initted & requested) != requested)
    {
        NADIA_LOG_ERROR("SDL_image failed to initialize required formats: %s\n", IMG_GetError());
        return -1;
    }

    NADIA_LOG_INFO(NADIA_SUCCESS_MSG);
    return 0;
}

// Shuts the image subsystem down.
static void modern_quit_image(void) { IMG_Quit(); }

/* IMAGE OPERATIONS */

// Creates an image from a file.
static nadia_image_t *modern_create_image(nadia_renderer_t *dest, const char *src, const char *name)
{
    if (!dest || !src)
    {
        NADIA_LOG_ERROR("Cannot create image: renderer or source path is NULL.\n");
        return NULL;
    }

    nadia_image_t *img = calloc(1, sizeof(*img));
    if (!img)
    {
        NADIA_LOG_ERROR("Couldn't allocate image for '%s'.\n", src);
        return NULL;
    }

    // Texture creation is delegated to the graphics backend so that
    // wrapping and ownership rules stay in one place.
    img->texture = NADIA_GRAPHICS.backend->load_texture(src, dest);
    if (!img->texture)
    {
        // load_texture already logged the underlying reason.
        free(img);
        return NULL;
    }

    if (name)
    {
        img->name = strdup(name);
        if (!img->name)
            NADIA_LOG_WARN("Couldn't store a name for '%s'. Continuing without one.\n", src);
    }
    else NADIA_LOG_WARN("No image name set for '%s'.\n", src);

    // Queries the underlying SDL_Texture directly. Safe here because this
    // file is part of the modern backend and can see the wrapper layout.
    SDL_QueryTexture(img->texture->texture, NULL, NULL, &img->w, &img->h);

    NADIA_LOG_DEBUG(
        "Image '%s' loaded at %dx%d.\n",
        img->name ? img->name : "(unnamed)",
        img->w, img->h
    );

    return img;
}

// Draws the image at the given position.
static int modern_blit(nadia_image_t *image, nadia_renderer_t *dest, int x, int y)
{
    if (!image || !dest) return -1;

    SDL_Rect dst = { x, y, image->w, image->h };
    return SDL_RenderCopy(dest->renderer, image->texture->texture, NULL, &dst);
}

// Releases the image and its texture.
static void modern_destroy_image(nadia_image_t *img)
{
    if (!img) return;

    if (img->texture)
    {
        NADIA_GRAPHICS.backend->free_texture(img->texture);
        img->texture = NULL;
    }

    free(img->name);
    free(img);
}

/* METADATA ACCESSORS */

static int         modern_image_width (const nadia_image_t *img) { return img ? img->w : -1; }
static int         modern_image_height(const nadia_image_t *img) { return img ? img->h : -1; }
static const char *modern_image_name  (const nadia_image_t *img) { return img ? img->name : NULL; }

/* VTABLE */

nadia_image_backend_t NADIA_IMAGE = {
    .init    = modern_init_image,
    .quit    = modern_quit_image,
    .create  = modern_create_image,
    .blit    = modern_blit,
    .destroy = modern_destroy_image,
    .get_width   = modern_image_width,
    .get_height  = modern_image_height,
    .get_name    = modern_image_name
};

// core/src/graphics/sprite.cpp
#include <graphics/sprite.h>

#include <nadia.h>
#include <graphics/graphics.h>

// Class constructor.
sprite_t::sprite_t(nadia_image_t *image, uint16_t w, uint16_t h)
{
    if (!image)
    {
        NADIA_LOG_ERROR("Error: Image is NULL.\n");
        return;
    }

    this->atlas = image;

    uint64_t source_w = NADIA_IMAGE.get_width(this->atlas);
    uint64_t source_h = NADIA_IMAGE.get_height(this->atlas);

    // While images and textures can have a huge dimension, sprites usually do not
    // Even though this constructor defines the dimension of the spritesheet
    // Sprites will be restricted to 2D environments. So, why not limiting it?
    // Theorical dimension limit: 2^16px * 2^16px = 2^32px = 4294967296px
    if (source_w * source_h < 4294967296)
    {
        NADIA_LOG_ERROR("Error: Image's dimension exceeds the limits. Sprite object cannot be created.");
        return;
    }

    if (w > source_w)
    {
        NADIA_LOG_WARN("Warning: the given width is greater than the texture's width. Assigning source's width.\n");
        this->clip.w = source_w; // Default clip area has the same size as the image.
    }
    else this->clip.w = w; // if w < source_w, then store the passed value.

    if (h > source_h)
    {
        NADIA_LOG_WARN("Warning: the given height is greater thanthe texture's height.\n");
        this->clip.h = source_h;
    }
    else this->clip.h = h; // same as width.

    // Sets default position to 0. Which means the initial displayed frame will be the
    // top-left corner portion of the atlas.
    clip.x = clip.y = 0;

    scale = nadia_f(1.0); // Sets default scale factor to 1.
    rotation_angle = nadia_f(0.0);
    flip_h = false; // Sets flip to false.

    frame = {0, 0, clip.w, clip.h};
}

// SPRITE MODIFIERS.
void sprite_t::fScale(nadia_float_t factor)
{
    if (is_less_or_equal(factor, nadia_f(0.00f)))
        factor = nadia_f(0.01f);

    if (is_greater_or_equal(factor, nadia_f(10.0f)))
        factor = nadia_f(10.0f);

    if (!is_equal(subf(scale, factor), nadia_f(0.0f)))
    {
        scale = factor;
        // I definitely need to find a way to clean this.
        frame.w = (int32_t) nadia_round_to_int(
            mulf(nadia_f(frame.w), factor)
        );

        frame.h = (uint32_t) nadia_round_to_int(
            mulf(nadia_f(frame.h), factor)
        );
    }
}

// Planning on not 
void sprite_t::iScale(int factor)
{
    if (factor <= 0) factor = 1;
    if (factor >= 10) factor = 10;

    nadia_float_t factor_f = nadia_f(factor);

    if (nadia_floor_to_int(subf(scale, factor_f)) != 0)
    {
        scale = float_from_int(factor);

        frame.w = nadia_round_to_int(
            mulf(nadia_f(frame.w), factor_f)
        );

        frame.h = nadia_round_to_int(
            mulf(nadia_f(frame.h), factor_f)
        );
    }
}

void sprite_t::set_frame(int x, int y)
{
    if (x > NADIA_IMAGE.get_width(atlas) - frame.w) x = NADIA_IMAGE.get_width(atlas) - frame.w;
    if (y > NADIA_IMAGE.get_height(atlas) - frame.h) y = NADIA_IMAGE.get_height(atlas) - frame.h;

    if (x < 0) x = 0;
    if (y < 0) y = 0;

    frame.x = x;
    frame.y = y;
}

void sprite_t::set_frame_by_index(uint16_t frame_index, uint16_t frames_per_row)
{
    if (!atlas) return;

    if (frames_per_row == 0) frames_per_row = NADIA_IMAGE.get_width(atlas) / frame.w;

    uint16_t row = frame_index / frames_per_row;
    uint16_t col = frame_index % frames_per_row;

    int x = col * frame.w;
    int y = row * frame.h;

    frame_position(x, y);
}

bool sprite_t::set_image(nadia_image_t *img)
{
    if (!img)
    {
        NADIA_LOG_ERROR("Couldn't change image: new image is NULL.");
        return false;
    }

    atlas = img; return true;
}


// I'll presserve this meanwhile.
// SDL polluted.
// int sprite_t::render(SDL_Renderer *dest)
// {
//     SDL_RendererFlip flip = flip_h ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

//     int result = SDL_RenderCopyEx(
//         dest, NADIA_IMAGE.get_(atlas),
//         &frame, &render_area,
//         rotation_angle, NULL,
//         flip
//     );

//     if (result != 0) NADIA_LOG_ERROR("RenderCopy error: %s\n", SDL_GetError());

//     return result;
// }

// TO BE TESTED.
int sprite_t::render(nadia_renderer_t *dest)
{
    if (dest)
    {
        int result = NADIA_IMAGE.blit(atlas, dest, frame.x, frame.y);

        if (result >= 0) return result;
        NADIA_LOG_ERROR("There was an error bliting the image.");
    }
    
    // NADIA_LOG_ERROR("Destination is NULL.");
    return -1; // Error != 0
}

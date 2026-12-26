#pragma once

#ifndef SPRITE_H
#define SPRITE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <graphics/image.h>
#include <platform/math/mathlib.h>

class sprite_t
{
    private:
        // Atlas refers to the spritesheet image file that will be converted into a texture
        // and be clipped at rendering time.
        nadia_image_t *atlas;

        // Clip area. Indicates to the renderer which zone of the atlas must be copied in the framebuffer.
        SDL_Rect        clip; // SDL Pollution here.
        // Destination area. Indicates
        SDL_Rect        frame; // Same here.

        nadia_float_t   scale; // Scale factor.
        nadia_float_t   rotation_angle; // Please use radians.

        int         base_w, base_h; // Base width and height, we'll apply scale over these variables.
        bool        flip_h;

    public:
    // Getter zone.
        SDL_Point get_position()
        { return {clip.x, clip.y}; }

        int get_width()
        { return clip.w; }

        int get_height()
        { return clip.h; }

        SDL_Point get_frame_position()
        { return {frame.x, frame.y}; }

        int get_frame_width()
        { return frame.w; }

        int get_frame_height()
        { return frame.h; }

        // img_t *get_atlas()
        // { return atlas; }

        nadia_float_t get_scale() { return scale; }

    // Setter zone.
        void position(int x, int y)
        { clip.x = x; clip.y = y; };

        void frame_position(int x, int y)
        { frame.x = x; frame.y = y; }

        void frame_dimensions(int w, int h)
        { frame.w = w; frame.h = h; }

        void dimensions(int w, int h)
        {
            frame.w = w; frame.h = h;
            clip.w = nadia_round_to_int(mulf(float_from_int(frame.w), scale));
            clip.h = nadia_round_to_int(mulf(float_from_int(frame.h), scale));
        }

        void flip_horizontally(bool flip)
        { flip_h = flip; }

        void fScale(nadia_float_t factor);

        void iScale(int factor);

        void set_frame(int x, int y);

        void set_frame_by_index(uint16_t frame_index, uint16_t frames_per_row = 0);

        bool set_image(nadia_image_t *img);

        int render(nadia_renderer_t *dest); // To be re-implemented.

        sprite_t();
    
        // Image file, sprite's width and height.
        sprite_t(nadia_image_t *image, uint16_t w, uint16_t h);
};

#endif // End of SPRITE_H

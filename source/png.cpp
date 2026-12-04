#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include <GLES2/gl2.h>
#ifdef __ORBIS__
#include <user_mem.h> 
#endif
#include "defines.h"

/////// png
#include <png.h>
#include <string.h>
#include <stdlib.h>
// Disable HDR and linear support in stb_image to avoid including math.h
// (OpenOrbis toolchain math.h has signbit conflicts)
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// Use stb_image_write for PNG writing
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

/// png format
GLuint load_texture(
    const GLsizei width, const GLsizei height,
    const GLenum  type,  const GLvoid *pixels)
{
    // create new OpenGL texture
    GLuint texture_object_id;
    glGenTextures(1, &texture_object_id);
    glBindTexture(GL_TEXTURE_2D, texture_object_id);
    // set texture filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // generate texture from bitmap data

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    // don't create MipMaps, we must assert npot2!
    // glGenerateMipmap(GL_TEXTURE_2D);
    // release and return texture
    glBindTexture(GL_TEXTURE_2D, 0);

//    log_info("width: %d, height: %d, type: %d, pixels: %p", width, height, type, pixels);

    return texture_object_id;
}
/* externed */ 
vec2 tex_size; // last loaded png size as (w, h)
/// textures
GLuint load_png_asset_into_texture(const char* relative_path)
{  
    int w = 0, h = 0, comp= 0;
    unsigned char* image = stbi_load(relative_path, &w, &h, &comp, STBI_rgb_alpha);
    if(image == nullptr){
        log_debug( "%s(%s) FAILED!", __FUNCTION__, relative_path);
        return 0;
    }

    GLuint tex = load_texture(w, h, comp, image);
    log_info("loaded %s(%s) as %d", __FUNCTION__, relative_path, tex);
    stbi_image_free(image);
    return tex;
}

void load_png_cover_data_into_texture(struct AppIcon::ImageData& data, std::atomic<bool>& needs_loaded, std::atomic<GLuint>& tex)
{
    if (!data.data) {
        log_debug("%s(%p) FAILED!", __FUNCTION__, data.data.get());
        return;
    }

    tex = load_texture(data.w, data.h, data.comp, data.data.get());
    log_info("loaded %s(%p) as %d", __FUNCTION__, data.data.get(), tex.load());

    data.data.reset();  // Release the unique_ptr, freeing the memory
    needs_loaded = false;
}

GLuint load_png_data_into_texture(const char* data, int size)
{
    int w = 0, h = 0, comp = 0;
    unsigned char* image = stbi_load_from_memory(reinterpret_cast<const stbi_uc*>(data), size, &w, &h, &comp, STBI_rgb_alpha);
    if (image == nullptr) {
        log_debug("%s(data, %d) FAILED!", __FUNCTION__, size);
        return 0;
    }

    GLuint tex = load_texture(w, h, comp, image);
    log_info("loaded %s(data, %d) as %d", __FUNCTION__, size, tex);
    stbi_image_free(image);
    return tex;
}
// with int (u32)
void setRGB(unsigned char *ptr, int *val)
{
    unsigned char *c = (unsigned char *)val;

    ptr[0] = *c++; ptr[1] = *c++; ptr[2] = *c++;
}

int writeImage(char* filename, int width, int height, int *buffer, const char* title)
{
    (void)title; // unused with stb_image_write

    // Allocate memory for RGB data (3 bytes per pixel)
    unsigned char *rgb_data = (unsigned char*)malloc(3 * width * height);
    if (!rgb_data) {
        log_error("Could not allocate memory for RGB data");
        return 1;
    }

    // Convert RGBA buffer to RGB (flipping vertically)
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int src_idx = (height - 1 - y) * width + x; // flip vertically
            int dst_idx = y * width + x;
            setRGB(&rgb_data[dst_idx * 3], &buffer[src_idx]);
        }
    }

    // Write PNG using stb_image_write
    int result = stbi_write_png(filename, width, height, 3, rgb_data, width * 3);

    free(rgb_data);

    if (result == 0) {
        log_error("Failed to write PNG file: %s", filename);
        return 1;
    }

    return 0;
}


bool is_png_vaild(const char *relative_path, int *width, int *height) {
    // Load the image with stb_image
    int channels;
    unsigned char *data = stbi_load(relative_path, width, height, &channels, 0);
    // Check if the image was loaded successfully
    if (data) {
        stbi_image_free(data);
        return true;
    } else {
        return false;
    }
}

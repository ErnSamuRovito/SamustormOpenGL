#pragma once

#include <glad/glad.h>
#include <stb/stb_image.h>

#include <iostream>
#include <string>

class Texture
{
public:
    unsigned int ID;

    Texture(const char* path)
    {
        glGenTextures(1, &ID);
        glBindTexture(GL_TEXTURE_2D, ID);

        // Texture wrapping
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        // Texture filtering
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        int width;
        int height;
        int nrChannels;

        // OpenGL usa normalmente l'origine in basso,
        // mentre le immagini hanno spesso l'origine in alto.
        stbi_set_flip_vertically_on_load(true);

        unsigned char* data = stbi_load(
            path,
            &width,
            &height,
            &nrChannels,
            0
        );

        if (data)
        {
            GLenum format;

            if (nrChannels == 1)
                format = GL_RED;
            else if (nrChannels == 3)
                format = GL_RGB;
            else if (nrChannels == 4)
                format = GL_RGBA;
            else
            {
                std::cout << "Unsupported texture format: "
                    << path << std::endl;

                stbi_image_free(data);
                return;
            }

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                format,
                width,
                height,
                0,
                format,
                GL_UNSIGNED_BYTE,
                data
            );

            glGenerateMipmap(GL_TEXTURE_2D);

            std::cout << "Texture loaded: "
                << path << std::endl;
        }
        else
        {
            std::cout << "Failed to load texture: "
                << path << std::endl;

            std::cout << "stb_image error: "
                << stbi_failure_reason()
                << std::endl;
        }

        stbi_image_free(data);
    }

    ~Texture()
    {
        glDeleteTextures(1, &ID);
    }

    void bind(unsigned int unit) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, ID);
    }

    void unbind() const
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
};
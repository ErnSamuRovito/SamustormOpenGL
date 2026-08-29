#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform int mode; // 0: Normal, 1: Inversion, 2: Grayscale, 3: Sharpen, 4: Blur, 5: Edge Detection

const float offset = 1.0 / 300.0;

void main()
{
    if (mode == 0) // Normale
    {
        FragColor = texture(screenTexture, TexCoords);
    }
    else if (mode == 1) // Inversione
    {
        FragColor = vec4(vec3(1.0 - texture(screenTexture, TexCoords)), 1.0);
    }
    else if (mode == 2) // Grayscale
    {
        vec4 texColor = texture(screenTexture, TexCoords);
        float average = 0.2126 * texColor.r + 0.7152 * texColor.g + 0.0722 * texColor.b;
        FragColor = vec4(average, average, average, 1.0);
    }
    else // Kernel (3x3)
    {
        vec2 offsets[9] = vec2[](
            vec2(-offset,  offset), // top-left
            vec2( 0.0f,    offset), // top-center
            vec2( offset,  offset), // top-right
            vec2(-offset,  0.0f),   // center-left
            vec2( 0.0f,    0.0f),   // center-center
            vec2( offset,  0.0f),   // center-right
            vec2(-offset, -offset), // bottom-left
            vec2( 0.0f,   -offset), // bottom-center
            vec2( offset, -offset)  // bottom-right    
        );

        float kernel[9];

        if (mode == 3) // Sharpen
        {
            kernel = float[](
                -1, -1, -1,
                -1,  9, -1,
                -1, -1, -1
            );
        }
        else if (mode == 4) // Blur
        {
            kernel = float[](
                1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0,
                2.0 / 16.0, 4.0 / 16.0, 2.0 / 16.0,
                1.0 / 16.0, 2.0 / 16.0, 1.0 / 16.0
            );
        }
        else if (mode == 5) // Edge Detection
        {
            kernel = float[](
                 1,  1,  1,
                 1, -8,  1,
                 1,  1,  1
            );
        }

        vec3 sampleTex[9];
        for(int i = 0; i < 9; i++)
        {
            sampleTex[i] = vec3(texture(screenTexture, TexCoords.st + offsets[i]));
        }

        vec3 col = vec3(0.0);
        for(int i = 0; i < 9; i++)
        {
             col += sampleTex[i] * kernel[i];
        }

        FragColor = vec4(col, 1.0);
    }
}
#version 330 core

out vec4 FragColor;
in vec2 TexCoords;
uniform sampler2D texture_diffuse1;
uniform bool selected;

void main()
{
    vec4 color = texture(texture_diffuse1, TexCoords);

    if (selected)
    {
        color.rgb = mix(color.rgb, vec3(1.0, 0.8, 0.0), 0.5);
    }

    FragColor = color;
}
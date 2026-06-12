#shader vertex
#version 330 core

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texCoord;
out vec2 v_TexCoord;
uniform float u_Offset;

uniform mat4 u_MVP;


void main()
{
gl_Position = u_MVP * vec4(position.x + u_Offset, position.y, 0.0, 1.0);    v_TexCoord = texCoord;
}

#shader fragment
#version 330 core

layout(location = 0) out vec4 color;
uniform sampler2D u_Texture;
in vec2 v_TexCoord;

void main()
{
    vec4 texColor = texture(u_Texture, v_TexCoord);
    color = texColor;
}
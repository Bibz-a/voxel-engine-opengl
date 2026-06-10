#shader vertex
#version 330 core

		layout(location = 0) in vec4 position;
uniform float u_Offset;
void main()
{
    gl_Position = vec4(position.x + u_Offset,
                       position.y,
                       0.0,
                       1.0);
}

#shader fragment

#version 330 core

layout(location = 0) out vec4 color;
uniform vec4 u_Color;

void main()
{
		color = u_Color; //rgba - red, green, blue, alpha (transparency)
};
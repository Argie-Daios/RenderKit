#version 450

layout(location = 0) in vec2 v_Position;

out vec4 vColor;

void main()
{
	vColor = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	gl_Position =  vec4(v_Position, 0.0f, 1.0f);
}
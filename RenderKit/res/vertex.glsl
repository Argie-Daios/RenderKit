#version 450

layout(location = 0) in vec4 v_Position;
layout(location = 1) in vec4 v_Color;

out vec4 vColor;

uniform mat4 u_ViewProjectionMatrix;
uniform mat4 u_ModelMatrix;

void main()
{
	vColor = v_Color;
	gl_Position = u_ViewProjectionMatrix * v_Position;
}
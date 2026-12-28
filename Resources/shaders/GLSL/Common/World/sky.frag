#version 460 core

layout(std140, binding = 2) uniform World_UB {
	mat4 u_ViewMatrix;
	mat4 u_ProjectionMatrix;
	ivec2 u_WorldSize;
	float u_GlobalLightValue;
};

layout (location = 0) in vec2 v_uv;
layout (location = 0) out vec4 v_FragColor;

void main() {
	vec3 color = vec3(1.0, 1.0, 1.0);
	if (v_uv.y < 0.4) {
		color = color * 0.0;
	}
	color = color * (1.0 - v_uv.y / 0.6);

    v_FragColor = vec4(color, 1.0);
}
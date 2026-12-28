#version 460 core

layout(std140, binding = 2) uniform World_UB {
	mat4 u_ViewMatrix;
	mat4 u_ProjectionMatrix;
	ivec2 u_WorldSize;
	float u_GlobalLightValue;
};

layout (binding = 0) uniform sampler2DArray u_textures[9];

layout (location = 0) out vec4 v_FragColor;

layout (location = 0) in vec2 v_GlobalPos;
layout (location = 1) in vec2 v_TexUV;
layout (location = 2) flat in uint v_TexArrayID;
layout (location = 3) flat in uint v_TexID;

void main() {
    vec4 texColor = texture(u_textures[v_TexArrayID], vec3(v_TexUV, float(v_TexID)));
    vec3 final_color = texColor.rgb * u_GlobalLightValue;
    float alpha = texColor.a;
    v_FragColor = vec4(final_color, alpha);
}
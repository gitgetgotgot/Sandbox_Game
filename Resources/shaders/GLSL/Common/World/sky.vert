#version 460 core

#ifdef VULKAN
    #define VERTEX_ID gl_VertexIndex
#else
    #define VERTEX_ID gl_VertexID
#endif

layout (location = 0) out vec2 v_uv;

void main() {
	const vec2 POS[6] = vec2[](
        vec2(-1.0, -1.0),
        vec2(-1.0,  1.0),
        vec2( 1.0,  1.0),
        vec2(-1.0, -1.0),
        vec2( 1.0,  1.0),
        vec2( 1.0, -1.0)
    );

    const vec2 UV[6] = vec2[](
        vec2(0.0, 0.0),
        vec2(0.0, 1.0),
        vec2(1.0, 1.0),
        vec2(0.0, 0.0),
        vec2(1.0, 1.0),
        vec2(1.0, 0.0)
    );

    const vec2 pos = POS[VERTEX_ID];
    const vec2 uv  = UV[VERTEX_ID];

	gl_Position = vec4(pos, 0.0, 1.0);
    v_uv = uv;
}
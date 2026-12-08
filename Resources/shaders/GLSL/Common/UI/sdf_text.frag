#version 460 core

layout (location = 0) out vec4 v_FragColor;

layout (location = 0) in vec2 v_TexUV;
layout (location = 1) in vec4 v_TextColor;

layout (binding = 0) uniform sampler2DArray u_textures[9];

void main() {
    // take last sampler that contains SDF text atlases
    // for now only one atlas is used in project, so index = 0.0
    float dist = texture(u_textures[8], vec3(v_TexUV, 0.0)).r;
    
    // Automatic antialiasing based on screen-space derivative
    float width = fwidth(dist);
    
    // text border (in atlases sd is normalized from 0 to 1)
    float threshold = 0.5;
    
    // smooth edges of main text
    float alpha = smoothstep(threshold - width, threshold + width, dist);
    
    // smooth edges of outline
    float outlineWidth = 0.25;
    vec3 outlineColor = vec3(0.0, 0.0, 0.0);
    float outlineAlpha = smoothstep(threshold - outlineWidth - width, threshold - outlineWidth + width, dist);
    
    // Use opaque/base colors for mixing, then apply shared alpha
    // Blend glyph fill over outline using glyph mask (alpha)
    vec3 rgb = mix(outlineColor, v_TextColor.rgb, alpha);

    // Combined coverage mask: outline covers up to outlineAlpha, glyph fills inside
    float coverage = max(outlineAlpha, alpha) * v_TextColor.a;

    v_FragColor = vec4(rgb, coverage);
}
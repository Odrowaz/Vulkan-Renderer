#version 450

layout(location = 0) in vec2 FragUV;

layout(binding = 0) uniform sampler2D ScreenTex;

layout(location = 0) out vec4 OutColor;

void main() {
    vec4 color = texture(ScreenTex, FragUV);
    float gray = dot(color.rgb, vec3(0.299, 0.587, 0.114));
    OutColor = vec4(vec3(gray), 1.0);
}

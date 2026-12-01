#version 330 core
layout(location = 0)in vec2 position;
layout(location = 1)in vec3 color;
out vec4 oColor;
uniform mat3 transform;
void main(){
    vec3 finalPos = transform * vec3(position, 1.0f);
    gl_Position = vec4(finalPos, 1.0);
    oColor = vec4(color, 1.0);
}
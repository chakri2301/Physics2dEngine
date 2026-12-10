#version 330 core
out vec4 FragColor;
in vec3 color;
in vec2 FragPos;
void main()
{
    if(dot(FragPos, FragPos) < 0.25){
    FragColor = vec4(color, 1.0f);
    }else{
        discard;
    }
}

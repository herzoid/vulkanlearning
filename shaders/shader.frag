#version 450

layout(binding = 0) uniform UniformBufferObject {
  mat4 model;
  mat4 view;
  mat4 proj;
  vec3 cameraPos;
  vec3 lightDir;
} ubo;

layout(binding = 1) uniform sampler2D texSampler;

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;
layout(location = 2) in vec3 fragNormal;
layout(location = 3) in vec3 fragPos;

layout(location = 0) out vec4 outColor;

void main() {
  vec3 albedo = texture(texSampler, fragTexCoord).rgb;
  
  // vec3 lightPos = ubo.lightPos.xyz;  
  vec3 lightColor = vec3(1.0, 1.0, 1.0); 
  
  vec3 N = normalize(fragNormal);
  vec3 L = normalize(-ubo.lightDir.xyz);

  vec3 V = normalize(ubo.cameraPos.xyz - fragPos);
  vec3 H = normalize(L + V);
  
  float spec = pow(max(dot(N, H), 0.0), 32.0) * 0.5;
  vec3 specular = spec * lightColor;
  
  float diff = max(dot(N, L), 0.0);
  vec3 diffuse = diff * lightColor;
  
  vec3 ambient = vec3(0.05);
  
  vec3 result = (ambient + diffuse + specular) * albedo;
  // outColor = texture(texSampler, fragTexCoord);
  outColor = vec4(result, 1.0);
  // outColor = vec4(N*0.5 + 0.5, 1.0);
}

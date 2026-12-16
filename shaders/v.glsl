#version 330

layout(location = 0) in vec3 pos;			// Model-space position
layout(location = 1) in vec3 norm;		    // Model-space face normal
layout(location = 2) in vec2 uv;	        // Texture coordinates
layout(location = 3) in vec3 tangent;	    // Right vector in tangent space
layout(location = 4) in vec3 bitangent;	    // Forward vector in tangent space

smooth out vec3 fragPos;
smooth out vec3 fragNorm;	// Model-space interpolated normal
smooth out vec2 fragUV;         // Interpolated texture coordinates


uniform mat4 xform;			// Model-to-clip space transform

uniform mat4 modelMat;		// Model-to-world transform matrix
uniform mat4 viewProjMat;	// World-to-clip transform matrix

void main() {
	// Transform vertex position
		
	// Get world-space position and normal
	fragPos = vec3(modelMat * vec4(pos, 1.0));
	fragNorm = vec3(modelMat * vec4(norm, 0.0));

	// Output clip-space position
	fragUV = uv;

	gl_Position = viewProjMat * vec4(fragPos, 1.0);
}


// void main()
// {
//     fragNorm = mat3(transpose(inverse(modelMat))) * face_norm;
//     fragPos = vec3(modelMat * vec4(pos, 1.0));
//     gl_Position = viewProjMat* vec4(fragPos, 1.0);
// } 

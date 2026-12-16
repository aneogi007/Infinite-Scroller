#define NOMINMAX
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "skybox.hpp"
#include <filesystem>
#include "util.hpp"
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb/stb_image.h"

GLuint Skybox::shader = 0;
GLuint Skybox::objshader = 0;
GLuint Skybox::VAO = 0;				// Vertex array object
GLuint Skybox::VBUF = 0;				// Vertex buffer
GLuint Skybox::modelLoc = 0;			// Location of the xform matrix
GLuint Skybox::viewLoc = 0;
GLuint Skybox::projLoc = 0;
GLuint Skybox::sboxLoc = 0;

Skybox::Skybox() {
    num = 0;
    initShader();
    
    
    std::vector<std::string> faces{
        std::filesystem::path("skybox/sky2/right.jpg").string(),
        std::filesystem::path("skybox/sky2/left.jpg").string(),
        std::filesystem::path("skybox/sky2/top.jpg").string(),
        std::filesystem::path("skybox/sky2/bottom.jpg").string(),
        std::filesystem::path("skybox/sky2/front.jpg").string(),
        std::filesystem::path("skybox/sky2/back.jpg").string()
    };
    std::cout << faces[0];
    cubemapTexture = loadCubemap(faces);

    initGeometry();
    
}

void Skybox::drawBox() {

    glUseProgram(objshader);
    glUniform1i(glGetUniformLocation(shader, "skybox"), 0);
    glUseProgram(0);



    glUseProgram(shader);
    glUniform1i(glGetUniformLocation(shader, "skybox"), 0); 
    //Shader
    //shader.use
    //glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    
    //glm::mat4 model = glm::mat4(1.0f);

    //glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);
    glEnable(GL_DEPTH_CLAMP);
    
   

    


    view = glm::mat4(glm::mat3(view));
    //glUniform3fv(modelLoc, 1, glm::value_ptr(model));
    //glUniform3fv(sboxLoc, 1, glm::value_ptr(num));
    
    // glUniform3fv(viewLoc, 1, glm::value_ptr(view));
    // glUniform3fv(projLoc, 1, glm::value_ptr(proj));

     //glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, view);
    //glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, proj);

    glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, &proj[0][0]);

    //skybox Cube
    glBindVertexArray(VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
    //glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glDisable(GL_DEPTH_CLAMP);
    glUseProgram(0);

}

void Skybox::rotateZ(float speed) {
	view = glm::rotate(view, glm::radians(speed), glm::vec3(1.0f, 0.0f, 0.0f));
}




unsigned int Skybox::loadCubemap(std::vector<std::string> faces) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    for(unsigned int i = 0; i < faces.size(); i++) {
        unsigned char *data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
        if (data) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            stbi_image_free(data);
            std::cout << "loadded \n";

        } else {
            std::cout << "THERE WAS AN ERROR \n";
        }
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    return textureID;
}

void Skybox::initShader() {
	std::vector<GLuint> shaders;
	shaders.push_back(compileShader(GL_VERTEX_SHADER, "shaders/skybox_v.glsl"));
	shaders.push_back(compileShader(GL_FRAGMENT_SHADER, "shaders/skybox_f.glsl"));
	shader = linkProgram(shaders);
	// Cleanup extra state
	for (auto s : shaders)
		glDeleteShader(s);
	shaders.clear();

    //modelLoc = glGetUniformLocation(shader, "model");
    viewLoc = glGetUniformLocation(shader, "view");
	projLoc = glGetUniformLocation(shader, "projection");
    sboxLoc = glGetUniformLocation(shader, "skybox");

    std::vector<GLuint> shaders2;
    shaders2.push_back(compileShader(GL_VERTEX_SHADER, "shaders/v.glsl"));
	shaders2.push_back(compileShader(GL_FRAGMENT_SHADER, "shaders/f.glsl"));
	objshader = linkProgram(shaders2);
	// Cleanup extra state
	for (auto s : shaders2)
		glDeleteShader(s);
	shaders2.clear();

    

	// Get uniform locations
	//colorLoc = glGetUniformLocation(shader, "color");
	//xformLoc = glGetUniformLocation(shader, "xform");
}

void Skybox::initGeometry() {
    // Skybox Geometry

	// std::vector<glm::vec2> pointIconVerts = {
	// 	{  0.0f,    0.5f   }, { -0.354f,  0.354f },
	// 	{ -0.354f,  0.354f }, { -0.5f,    0.0f   },
	// 	{ -0.5f,    0.0f   }, { -0.354f, -0.354f },
	// 	{ -0.354f, -0.354f }, {  0.0f,   -0.5f   },
	// 	{  0.0f,   -0.5f   }, {  0.354f, -0.354f },
	// 	{  0.354f, -0.354f }, {  0.5f,    0.0f   },
	// 	{  0.5f,    0.0f   }, {  0.354f,  0.354f },
	// 	{  0.354f,  0.354f }, {  0.0f,    0.5f   },

	// 	{  0.0f,    0.7f   }, {  0.0f,    1.0f   },
	// 	{ -0.495f,  0.495f }, { -0.707f,  0.707f },
	// 	{ -0.7f,    0.0f   }, { -1.0f,    0.0f   },
	// 	{ -0.495f, -0.495f }, { -0.707f, -0.707f },
	// 	{  0.0f,   -0.7f   }, {  0.0f,   -1.0f   },
	// 	{  0.495f, -0.495f }, {  0.707f, -0.707f },
	// 	{  0.7f,    0.0f   }, {  1.0f,    0.0f   },
	// 	{  0.495f,  0.495f }, {  0.707f,  0.707f }
	// };
	// vcountPoint = (GLuint)pointIconVerts.size();

	// Combine verts into a single buffer
	// std::vector<glm::vec2> verts;
	// verts.reserve(vcountPoint + vcountDir);
	// verts.insert(verts.end(), pointIconVerts.begin(), pointIconVerts.end());
	// verts.insert(verts.end(), directionIconVerts.begin(), directionIconVerts.end());
    float skyBoxVertices[] = {
        // positions          
        -1.0f,  1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f, -1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,

        -1.0f, -1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f, -1.0f,  1.0f,
        -1.0f, -1.0f,  1.0f,

        -1.0f,  1.0f, -1.0f,
         1.0f,  1.0f, -1.0f,
         1.0f,  1.0f,  1.0f,
         1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f,  1.0f,
        -1.0f,  1.0f, -1.0f,

        -1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f, -1.0f,
         1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f,  1.0f,
         1.0f, -1.0f,  1.0f
    };
	// Create vertex array object
	glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBUF);
	glBindVertexArray(VAO);

	// Send geometry to vertex buffer
	glBindBuffer(GL_ARRAY_BUFFER, VBUF);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyBoxVertices),
		&skyBoxVertices, GL_STATIC_DRAW);

	// Specify vertex format
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,3 * sizeof(float), (void*)0);

	// Reset state
	// glBindVertexArray(0);
	// glBindBuffer(GL_ARRAY_BUFFER, 0);
}



// float cubeVertices[] = {
//     -0.5f,  -0.5f,  -0.5f,  0.0f,   0.0f,
//      0.5f,  -0.5f,  -0.5f,  1.0f,   0.0f,
//      0.5f,   0.5f,  -0.5f,  1.0f,   1.0f,
//      0.5f,   0.5f,  -0.5f,  1.0f,   1.0f,
//     -0.5f,   0.5f,  -0.5f,  0.0f,   1.0f,
//     -0.5f,  -0.5f,  -0.5f,  0.0f,   0.0f,

//     -0.5f,  -0.5f,   0.5f,  0.0f,   0.0f,
//      0.5f,  -0.5f,   0.5f,  1.0f,   0.0f,
//      0.5f,   0.5f,   0.5f,  1.0f,   1.0f,
//      0.5f,   0.5f,   0.5f,  1.0f,   1.0f,
//     -0.5f,   0.5f,   0.5f,  0.0f,   1.0f,
//     -0.5f,  -0.5f,   0.5f,  0.0f,   0.0f,

//     -0.5f,   0.5f,   0.5f,  1.0f,   0.0f,
//     -0.5f,   0.5f,  -0.5f,  1.0f,   1.0f,
//     -0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
//     -0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
//     -0.5f,  -0.5f,   0.5f,  0.0f,   0.0f,
//     -0.5f,   0.5f,   0.5f,  1.0f,   0.0f,

//      0.5f,   0.5f,   0.5f,  1.0f,   0.0f,
//      0.5f,   0.5f,  -0.5f,  1.0f,   1.0f,
//      0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
//      0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
//      0.5f,  -0.5f,   0.5f,  0.0f,   0.0f,
//      0.5f,   0.5f,   0.5f,  1.0f,   0.0f,

//     -0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
//      0.5f,  -0.5f,  -0.5f,  1.0f,   1.0f,
//      0.5f,  -0.5f,   0.5f,  1.0f,   0.0f,
//      0.5f,  -0.5f,   0.5f,  1.0f,   0.0f,
//     -0.5f,  -0.5f,   0.5f,  0.0f,   0.0f,
//     -0.5f,  -0.5f,  -0.5f,  0.0f,   1.0f,
        
//     -0.5f,   0.5f,  -0.5f,  0.0f,   1.0f,
//      0.5f,   0.5f,  -0.5f,  1.0f,   1.0f,
//      0.5f,   0.5f,   0.5f,  1.0f,   0.0f,
//      0.5f,   0.5f,   0.5f,  1.0f,   0.0f,
//     -0.5f,   0.5f,   0.5f,  0.0f,   0.0f,
//     -0.5f,   0.5f,  -0.5f,  0.0f,   1.0f
// };






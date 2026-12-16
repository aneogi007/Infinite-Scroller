#ifndef SKYBOX_HPP
#define SKYBOX_HPP

#include <string>
#include <array>
#include <vector>
#include <map>
#include <glm/glm.hpp>
#include "gl_core_3_3.h"


class Skybox {
public:
    Skybox();

    void drawBox();

    void initShader();
    void initGeometry();

    unsigned int loadCubemap(std::vector<std::string> faces);

    void setViewProj(glm::mat4 newview, glm::mat4 newproj) {
            view = newview; 
            proj = newproj;
        }

    void rotateZ(float speed);
	
	// Render a graphical representation of the light source

	// Accessors

	// Modifiers



protected:

    //float hello[] = {  1.0f , 1.0f };
    glm::mat4 view;
    glm::mat4 proj;
    int num = 0;

    //shader stuffs
    static GLuint objshader;
    static GLuint sboxLoc;
    static GLuint shader;
    static GLuint VAO;				// Vertex array object
	static GLuint VBUF;				// Vertex buffer
    unsigned int cubemapTexture;

    static GLuint modelLoc;			// Location of the xform matrix
	static GLuint viewLoc;
	static GLuint projLoc;
   
};

#endif

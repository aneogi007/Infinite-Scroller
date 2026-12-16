#define NOMINMAX
#include <iostream>
#include <fstream>
#include <sstream>
#include "glstate.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "util.hpp"
#include < GL/freeglut.h>
#define GLT_IMPLEMENTATION
#define GLT_MANUAL_VIEWPORT
#include "text/gltext.h"


// Constructor
GLState::GLState() :
	shader(0),
	modelMatLoc(0),
	viewProjMatLoc(0),
	camGround(GROUND_VIEW),
    camOverhead(OVERHEAD_VIEW),
	camPosLoc(0),
	objColorLoc(0),
	ambStrLoc(0),
	diffStrLoc(0),
	specStrLoc(0),
	specExpLoc(0),
	objTypeLoc(0),

	sky(),
	
	countText(-0.3, 2.5, -4, 4),
	menuText(-4, 1.2, 0, 6),
	menuNameText(-6, -8, -5, 1),
	menuSpeedText(-6, -9, -5, 1),
	menuControlText(-6, -10, -5, 1),

	welcomeText(-2.2, 1.7, 0, 4),
	hyperspaceText(-4.4, -1, 0, 4),
	movementText(-5.9, -7, -5, 1),
	returnText(-5.6, -8, -5, 1),
	enterText(-4.9, -9, -5, 1),

	overText(-5, 0, 0, 4),
	highscoreText(-4.6, -5, -5, 1),
	scoreText(-3, -6, -4, 1)

	

	{}

// Destructor
GLState::~GLState() {
	// Release OpenGL resources
	if (shader)	glDeleteProgram(shader);
}

// Called when OpenGL context is created (some time after construction)
void GLState::initializeGL() {
	// General settings
	glm::vec3 bgColor;
	bgColor.r = 0;
	bgColor.g = 0;
	bgColor.b = 0;
	bgColor /= 255.0f;
	glClearColor(bgColor.r, bgColor.g, bgColor.b, 1.0);
	glClearDepth(1.0f);
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);

	// Initialize OpenGL state
	initShaders();

	// Create lights
	lights.resize(Light::MAX_LIGHTS);

	// Create the scene
	scene = std::unique_ptr<Scene>(new Scene());
	initMenuState();

	proj = (whichCam == GROUND_VIEW) ? camGround.getProj() : camOverhead.getProj();
	view = (whichCam == GROUND_VIEW) ? camGround.getView() : camOverhead.getView();
	int i = 0;
	for (int v1 = 0; v1 < 4; v1++) {
		for (int v2 = 0; v2 < 4; v2++) {
			Textview[i] = (GLfloat)(view[v1][v2]);
			i++;
		}
	}
	i = 0;
	for (int v1 = 0; v1 < 4; v1++) {
		for (int v2 = 0; v2 < 4; v2++) {
			Textproj[i] = (GLfloat)(proj[v1][v2]);
			i++;
		}
	}
	init = true;
	sky.setViewProj(view, proj);	
	view = glm::rotate(view, glm::radians(-10.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	textures.load();
	textures.prepareDepthMap();
}

// Called when window requests a screen redraw
void GLState::paintGL() {

	if (gState == MENU) {
		runMenu();
	} else if (gState == GAME) {
		runGame();
	} else if (gState == WELCOME) {
		runWelcome();
	} else if (gState == OVER) {
		runOver();
	}
}

void GLState::runWelcome() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	sky.drawBox();
	sky.rotateZ(.01);
	
	glUseProgram(shader);

	glm::mat4 xform(1.0f);
	glm::mat4 viewProjMat(1.0f);
		
		welcomeText.drawText("WELCOME TO", Textview, Textproj, 0.9f, 0.9f, 0.9f, 1.0f, 0.05);

		hyperspaceText.drawText("HYPERSPACE", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.1);

		movementText.drawText("Use A & D to move Left & Right", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.05);

		enterText.drawText("Press ENTER to continue", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.05);

		returnText.drawText("Use M to return to the menu", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.05);


	glUseProgram(0);
}

void GLState::runOver() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	sky.drawBox();
	sky.rotateZ(.01);

	glUseProgram(shader);

	glm::mat4 xform(1.0f);
	glm::mat4 viewProjMat(1.0f);

	
	std::string highscoreString = "High Score:";
	highscoreString += std::to_string(highScore / 1000);
	
	std::string scoreString = "Score: ";
	scoreString += std::to_string(score / 1000);

	//welcomeText.drawText("WELCOME TO", Textview, Textproj, 0.9f, 0.9f, 0.9f, 1.0f, 0.05);

	overText.drawText("GAME OVER", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.13);

	// highscoreText.drawText(highscoreString, Textview, Textproj, 0.9f, 0.9f, 0.5f, 1.0f, 0.08);
	// scoreText.drawText(scoreString, Textview, Textproj, 0.9f, 0.9f, 0.5f, 1.0f, 0.08);

	highscoreText.drawText(highscoreString, Textview, Textproj, 0.9f, 0.9f, 0.9f, 1.0f, 0.08);
	scoreText.drawText(scoreString, Textview, Textproj, 0.9f, 0.9f, 0.9f, 1.0f, 0.08);



	enterText.drawText("Press ENTER to continue", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.05);

	returnText.drawText("Use M to return to the menu", Textview, Textproj, 0.9f, 0.9f, 0.05f, 1.0f, 0.05);


	glUseProgram(0);
}

void GLState::runMenu() {
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	sky.drawBox();
	sky.rotateZ(.01);

	glUseProgram(shader);

	// Activate textures and pass them to the shader
	textures.activeTextures();
	//textures.activeDepthMap();
	GLuint texUnitLoc0, texUnitLoc1, texUnitLoc2, texUnitLoc3, texUnitLoc4;;
	texUnitLoc0 = glGetUniformLocation(shader, "xwingtex");
	texUnitLoc1 = glGetUniformLocation(shader, "tietex");
	texUnitLoc4 = glGetUniformLocation(shader, "tie2tex");

	glUniform1i(texUnitLoc0, 0);
	glUniform1i(texUnitLoc1, 1);
	glUniform1i(texUnitLoc4, 4);


	glm::mat4 xform(1.0f);
	glm::mat4 viewProjMat(1.0f);

	{
	auto ships = scene->getShips();
	glUniform1i(objTypeLoc, (int)0);

	auto& meshObj = ships[getCurrentSpaceShip()];

	if (meshObj->getModelType() == "X-WING") {
		//std::cout << "we r luke \n";
		glUniform1i(objTypeLoc, (int)1);

	} else if (meshObj->getModelType() == "TIE Advanced x1") {
		//std::cout << "we r luke \n";
		glUniform1i(objTypeLoc, (int)2);
		
	} else if (meshObj->getModelType() == "TIE-FIGHTER") {
		//std::cout << "we r luke \n";
		glUniform1i(objTypeLoc, (int)5);
	}

	meshObj->rotateCC(0.1);
	
	glm::mat4 modelMat = meshObj->getModelMat();
	
	xform = proj * view * modelMat;  // opengl does matrix multiplication from right to left
	
	viewProjMat = proj * view;
	glUniformMatrix4fv(modelMatLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
	glUniformMatrix4fv(viewProjMatLoc, 1, GL_FALSE, glm::value_ptr(viewProjMat));
	// Draw the mesh
	glUniform3fv(objColorLoc, 1, glm::value_ptr(meshObj->getObjColor()));
	meshObj->draw();
	// Creating text

	menuText.drawText("CHOOSE YOUR VEHICLE", Textview, Textproj, 0.0f, 0.0f, 0.0f, 0.0f, 0.05);
	menuNameText.drawText(meshObj->getModelType(), Textview, Textproj, 0, 0, 0, 0, 0.05);
	menuSpeedText.drawText(meshObj->getSpeedText(), Textview, Textproj, 0, 0, 0, 0, 0.05);
	menuControlText.drawText(meshObj->getControlText(), Textview, Textproj, 0, 0, 0, 0, 0.05);
	}
	glUseProgram(0);
}

void GLState::initMenuState() {
	auto ships = scene->getShips();
	currentSpaceShip = 0;
	lastship = currentSpaceShip;
	for (auto& meshObj : ships) {	
		meshObj->setModelMat(meshObj->getMenuMat());
	}

}

void GLState::initGameState() {
	currentSpaceShip = lastship;
	auto ships = scene->getShips();
	auto obstacles = scene->getObstacles();
	for (auto& meshObj : ships) {	
		meshObj->initShipGame();
	}
	for (auto& meshObj : obstacles) {
		meshObj->initObstacleGame();
	}
	mapVelocity = 0.06f;
	score = 0;

}

void GLState::runGame() {
	//std::cout << "This is keyPress" << keyPressTime <<"\n";
	// Clear the color and depth buffers
	counter++;
	if (!crash) {
		score++;
	}

	if (keyPress == true) {
		keyPressTime++;
	}

	if (keyPress == false) {
		keyPressTime = 0;
	}

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	sky.drawBox();
	sky.rotateZ(mapVelocity / 3.0f);

	

	// Set shader to draw with
	glUseProgram(shader);

	textures.activeTextures();
	//textures.activeDepthMap();
	GLuint texUnitLoc0, texUnitLoc1, texUnitLoc2, texUnitLoc3, texUnitLoc4;
	texUnitLoc0 = glGetUniformLocation(shader, "xwingtex");
	texUnitLoc1 = glGetUniformLocation(shader, "tietex");
	texUnitLoc2 = glGetUniformLocation(shader, "trench1");
	texUnitLoc3 = glGetUniformLocation(shader, "trench2");
	texUnitLoc4 = glGetUniformLocation(shader, "tie2tex");

	glUniform1i(texUnitLoc0, 0);
	glUniform1i(texUnitLoc1, 1);
	glUniform1i(texUnitLoc2, 2);
	glUniform1i(texUnitLoc3, 3);
	glUniform1i(texUnitLoc4, 4);

	glm::mat4 xform(1.0f);
	// Construct a transformation matrix for the camera
	glm::mat4 viewProjMat(1.0f);

	auto objects = scene->getSceneObjects();

	auto ships = scene->getShips();

	auto obstacles = scene->getObstacles();

	auto floors = scene->getFloors();

	if(crash) {
		mapVelocity = .035f;
		if (counter % 50 == 0) {
			if (currentSpaceShip < crashIndex) {
				lastship = currentSpaceShip;
				ships[crashIndex]->setModelMat( ships[currentSpaceShip]->getModelMat() );
				currentSpaceShip = crashIndex;
			} else if (currentSpaceShip < 7) {				
				ships[currentSpaceShip + 1]->setModelMat( ships[currentSpaceShip]->getModelMat() );
				currentSpaceShip++;
			} else if (currentSpaceShip == 7) {
				if (counter % 2000) {
					gState = OVER;
					crash = false;
				}
			} 
		}
	}
	
	{
		auto& meshObj = ships[getCurrentSpaceShip()];
		
		// if (meshObj->inDragState()) {
		// 	meshObj->continueDrag();
		// } 

		// if (isMovingLeft() && !meshObj->inDragState() && !isMovingRight()) {
		// 	meshObj->moveLeft(meshObj->getShipSpeed());
		// } else if (isMovingRight() && !meshObj->inDragState()) {
		// 	meshObj->moveRight(meshObj->getShipSpeed());
		// }
		if (!crash) {
			meshObj->smartMove();
		} else {
			meshObj->moveBack(mapVelocity);
		}
		
		glm::mat4 modelMat = meshObj->getModelMat();
		
		xform = proj * view * modelMat;  // opengl does matrix multiplication from right to left
		
		viewProjMat = proj * view;
		glUniformMatrix4fv(modelMatLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
		glUniformMatrix4fv(viewProjMatLoc, 1, GL_FALSE, glm::value_ptr(viewProjMat));

		// Draw the mesh
		
		if (meshObj->getModelType() == "X-WING") {
			glUniform1i(objTypeLoc, (int)1);
		} else if (meshObj->getModelType() == "TIE Advanced x1") {
			glUniform1i(objTypeLoc, (int)2);
			
		} else if (meshObj->getModelType() == "TIE-FIGHTER") {
		//std::cout << "we r luke \n";
			glUniform1i(objTypeLoc, (int)5);
		}
		meshObj->draw();
		// Creating text
	}
	glUniform1i(objTypeLoc, (int)0);

	
	detectCollision(obstacles[0], obstacles[1], 0);
	for (auto& meshObj : obstacles) {
		meshObj->moveBack(mapVelocity * 3.0f);
		if (!meshObj->isdestroyed()) {
			detectCollision((ships[getCurrentSpaceShip()]),(meshObj), 1);
			
		}
		if (meshObj->isdestroyed()) {
			continue;
		}
		
		glm::mat4 modelMat = meshObj->getModelMat();
		xform = proj * view * modelMat;  // opengl does matrix multiplication from right to left
		
		viewProjMat = proj * view;
		glUniformMatrix4fv(modelMatLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
		glUniformMatrix4fv(viewProjMatLoc, 1, GL_FALSE, glm::value_ptr(viewProjMat));

		glm::vec3 camPos = glm::vec3(glm::inverse(view)[3]);
		glUniform3fv(camPosLoc, 1, glm::value_ptr(camPos));
		glUniform3fv(objColorLoc, 1, glm::value_ptr(meshObj->getObjColor()));
		glUniform1i(objTypeLoc, (int)5);
		// Draw the mesh
		meshObj->draw();
	}
	glUniform1i(objTypeLoc, (int)0);

	for (auto& meshObj : floors) {
		
		//meshObj->moveBack(mapVelocity);
		meshObj->rotateback(mapVelocity);

		glm::mat4 modelMat = meshObj->getModelMat();
		xform = proj * view * modelMat;  // opengl does matrix multiplication from right to left
		
		viewProjMat = proj * view;
		glUniformMatrix4fv(modelMatLoc, 1, GL_FALSE, glm::value_ptr(modelMat));
		glUniformMatrix4fv(viewProjMatLoc, 1, GL_FALSE, glm::value_ptr(viewProjMat));

		glm::vec3 camPos = glm::vec3(glm::inverse(view)[3]);
		glUniform3fv(camPosLoc, 1, glm::value_ptr(camPos));

		// Draw the mesh
		glUniform3fv(objColorLoc, 1, glm::value_ptr(meshObj->getObjColor()));
		if (meshObj->getModelType() == "trench1") {
		//std::cout << "we r luke \n";
			glUniform1i(objTypeLoc, (int)3);
		} else if (meshObj->getModelType() == "trench2") {
			//std::cout << "we r luke \n";
			glUniform1i(objTypeLoc, (int)4);
			
		}
		meshObj->draw();
		glUniform1i(objTypeLoc, (int)0);

	}
	
	countText.drawText(std::to_string(score / 1000), Textview, Textproj,  0.9f, 0.9f, 0.05f, 1.0f, 0.05);
	if (score % 100 == 0) {
		if (!crash) {
			mapVelocity += 0.0001f;
		}
	}

	glUseProgram(0);


}




// Read config file
void GLState::parseLights() {
	
		// Read the file contents into a string stream	
	float ambStr, diffStr, specStr, specExp;
	ambStr = 0.7;
	diffStr = 0.9;
	specStr = 0.8;
	specExp = 64.0;
	glm::vec3 objColor;
	objColor.r = 120;
	objColor.g = 188;
	objColor.b = 196;
	objColor /= 255.0f;
	// Set material properties
	setAmbientStrength(ambStr);
	setDiffuseStrength(diffStr);
	setSpecularStrength(specStr);
	setSpecularExponent(specExp);
	setObjectColor(objColor);

	// Read number of lights
	unsigned int numLights = 1;

	int enabled, type;
	enabled = 1;
	type = 0;
	glm::vec3 lightColor, lightPos;
	
	lightColor.r = 246;
	lightColor.g = 241;
	lightColor.b = 231;
	lightColor /= 255.0f;

	lightPos.x = 0.0;
	lightPos.y = -1.0;
	lightPos.z = -3.0;

	lights[0].setEnabled((bool)enabled);
	lights[0].setType((Light::LightType)type);
	lights[0].setColor(lightColor);
	lights[0].setPos(lightPos);
	for (int k = 1; k < 8; k++) {
		lights[k].setEnabled(false);
	}


}







// Called when window is resized
void GLState::resizeGL(int w, int h) {
	// Tell OpenGL the new dimensions of the window
	camGround.setWH(w, h);
	camOverhead.setWH(w, h);
	glViewport(0, 0, w, h);
}

// Get object color
glm::vec3 GLState::getObjectColor() const {
	
	glm::vec3 objColor;
	glGetUniformfv(shader, objColorLoc, glm::value_ptr(objColor));
	return objColor;
}

// Get ambient strength
float GLState::getAmbientStrength() const {
	float ambStr;
	glGetUniformfv(shader, ambStrLoc, &ambStr);
	return ambStr;
}

// Get diffuse strength
float GLState::getDiffuseStrength() const {
	float diffStr;
	glGetUniformfv(shader, diffStrLoc, &diffStr);
	return diffStr;
}

// Get specular strength
float GLState::getSpecularStrength() const {
	float specStr;
	glGetUniformfv(shader, specStrLoc, &specStr);
	return specStr;
}

// Get specular exponent
float GLState::getSpecularExponent() const {
	float specExp;
	glGetUniformfv(shader, specExpLoc, &specExp);
	return specExp;
}

// Set object color
void GLState::setObjectColor(glm::vec3 color) {
	// Update value in shader
	glUseProgram(shader);
	glUniform3fv(objColorLoc, 1, glm::value_ptr(color));
	glUseProgram(0);
}

// Set ambient strength
void GLState::setAmbientStrength(float ambStr) {
	// Update value in shader
	glUseProgram(shader);
	glUniform1f(ambStrLoc, ambStr);
	glUseProgram(0);
}

// Set diffuse strength
void GLState::setDiffuseStrength(float diffStr) {
	// Update value in shader
	glUseProgram(shader);
	glUniform1f(diffStrLoc, diffStr);
	glUseProgram(0);
}

// Set specular strength
void GLState::setSpecularStrength(float specStr) {
	// Update value in shader
	glUseProgram(shader);
	glUniform1f(specStrLoc, specStr);
	glUseProgram(0);
}

// Set specular exponent
void GLState::setSpecularExponent(float specExp) {
	// Update value in shader
	glUseProgram(shader);
	glUniform1f(specExpLoc, specExp);
	glUseProgram(0);
}

// Create shaders and associated state
void GLState::initShaders() {
	// Compile and link shader files
	std::vector<GLuint> shaders;
	shaders.push_back(compileShader(GL_VERTEX_SHADER, "shaders/v.glsl"));
	shaders.push_back(compileShader(GL_FRAGMENT_SHADER, "shaders/f.glsl"));
	shader = linkProgram(shaders);
	// Cleanup extra state
	for (auto s : shaders)
		glDeleteShader(s);
	shaders.clear();

	// Get uniform locations
	modelMatLoc = glGetUniformLocation(shader, "modelMat");
	viewProjMatLoc = glGetUniformLocation(shader, "viewProjMat");

	camPosLoc = glGetUniformLocation(shader, "camPos");
	objColorLoc = glGetUniformLocation(shader, "objColor");
	ambStrLoc = glGetUniformLocation(shader, "ambStr");
	diffStrLoc = glGetUniformLocation(shader, "diffStr");
	specStrLoc = glGetUniformLocation(shader, "specStr");
	specExpLoc = glGetUniformLocation(shader, "specExp");

	objTypeLoc = glGetUniformLocation(shader, "objType");

	// Bind lights uniform block to binding index
	glUseProgram(shader);
	GLuint lightBlockIndex = glGetUniformBlockIndex(shader, "LightBlock");
	glUniformBlockBinding(shader, lightBlockIndex, Light::BIND_PT);
	glUseProgram(0);
}



bool GLState::detectCollision(std::shared_ptr<Mesh> ship, std::shared_ptr<StaticObstacle> obstacle, int i) {
	glm::vec2 shipCoord = ship->getCurrentPosition();
	glm::vec2 obstacleCoord = obstacle->getCurrentPosition();

	shipCoord.x = shipCoord.x - (ship->getwidth() / 2);
	shipCoord.y = shipCoord.y + (ship->getheight() / 2);
	
	obstacleCoord.x = obstacleCoord.x - (ship->getwidth() / 2);
	obstacleCoord.y = obstacleCoord.y + (ship->getheight() / 2);

	if ((shipCoord.x + ship->getwidth()) >= obstacleCoord.x
	&& shipCoord.x <= (obstacleCoord.x + obstacle->getwidth())
	&& (shipCoord.y + ship->getheight()) >= obstacleCoord.y
	&& shipCoord.y <= (obstacleCoord.y + obstacle->getheight())) {
		obstacle->setdestroyed(true);
		if (i == 1) {
			counter = 0;
			crash = true;
			std::cout << "COLLISION DETECTED " << ", ";
			if (score > highScore) {
				highScore = score;
			}
			return true;
		} else {
			return true;
		}
	}
	return false;
}

#ifndef GLSTATE_HPP
#define GLSTATE_HPP

#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <glm/glm.hpp>
#include "gl_core_3_3.h"
#include "camera.hpp"
#include "scene.hpp"
#include "light.hpp"
#include "gtext.hpp"
#include "skybox.hpp"
#include "texture.hpp"

// Manages OpenGL state, e.g. camera transform, objects, shaders
class GLState {
public:
	GLState();
	~GLState();
	// Disallow copy, move, & assignment
	GLState(const GLState& other) = delete;
	GLState& operator=(const GLState& other) = delete;
	GLState(GLState&& other) = delete;
	GLState& operator=(GLState&& other) = delete;

	// Callbacks
	void initializeGL();
	void paintGL();
	void resizeGL(int w, int h);

	// ParseLights
	void parseLights();

	std::unique_ptr<Scene> scene;	// Pointer to the scene object

	// Camera access
	inline CameraType getCamType() { return whichCam; }
	inline Camera& getCamera(const CameraType camType = GROUND_VIEW) {
		return (camType == GROUND_VIEW) ? camGround : camOverhead;
	}
	inline void switchCam() {  // switch between the two cameras
		whichCam = (whichCam == GROUND_VIEW) ? OVERHEAD_VIEW : GROUND_VIEW;
	}

	//light array
	std::vector<Light> lights;		// Lights

	//object properties
	// Object properties
	float getAmbientStrength() const;
	float getDiffuseStrength() const;
	float getSpecularStrength() const;
	float getSpecularExponent() const;
	glm::vec3 getObjectColor() const;
	void setAmbientStrength(float ambStr);
	void setDiffuseStrength(float diffStr);
	void setSpecularStrength(float specStr);
	void setSpecularExponent(float specExp);
	void setObjectColor(glm::vec3 color);
	
	//PLAYER OBJECT
	//SpaceShip
	inline int getCurrentSpaceShip() const { return currentSpaceShip; }
	inline void setCurrentSpaceShip(int newShip) { 
		currentSpaceShip = newShip;
		lastship = currentSpaceShip;
		 }

	inline int getGround() const { return Ground; }

	//movement speed
	inline float getMoveStep() { return moveStep; }

	inline float getPlayerSpeed() { return playerSpeed; }
	inline void setPlayerSpeed(float newSpeed) { playerSpeed = newSpeed; }

	
	bool isMovingRight() { return movingRight; }
	void setMovingRight(bool isMoving) { movingRight = isMoving; }
	

	bool isMovingLeft() { return movingLeft; }
	void setMovingLeft(bool isMoving) { movingLeft = isMoving; }


	void setKeyPress(bool isPress) { keyPress = isPress; }
	int getKeyPressTime() { return keyPressTime; }

	

	

	enum gameState {
		MENU = 0,
		GAME = 1,
		WELCOME = -1,
		OVER = 2
	};
	
	void initGameState();
	void initMenuState();
	void setGameState(gameState state) { gState = state ;} 
	gameState getGameState() { return (gameState)gState; }

	void runMenu();
	void runWelcome();
	void runGame();
	void runOver();

protected:
	bool init;
	// Initialization
	void initShaders();

	// //helper funcs
	// std::string trim(const std::string& line);
	// std::string getNextLine(std::istream& istr);
	// std::string preprocessFile(std::string filename);

	// Shader state
	GLuint shader;		// GPU shader program
	GLuint depthShader;
	GLuint modelMatDepthLoc;
	GLuint lightSpaceMatDepthLoc;

	GLuint lightSpaceMatLoc;
	

	GLuint modelMatLoc;	// Model-to-world matrix location
	GLuint viewProjMatLoc; // World-to-clip matrix location

	GLuint camPosLoc;		// Camera position location
	GLuint objColorLoc;		// Object color
	GLuint ambStrLoc;		// Ambient strength location
	GLuint diffStrLoc;		// Diffuse strength location
	GLuint specStrLoc;		// Specular strength location
	GLuint specExpLoc;		// Specular exponent location
	GLuint objTypeLoc; 

	Gtext countText;
	Gtext menuText;
	Gtext menuNameText;
	Gtext menuSpeedText;
	Gtext menuControlText;

	Gtext welcomeText;
	Gtext hyperspaceText;
	Gtext movementText;
	Gtext enterText;
	Gtext returnText;

	Gtext overText;
	Gtext scoreText;
	Gtext highscoreText;

	Skybox sky;
	//textures
	Texture textures;


	// cameras:
	Camera camGround, camOverhead;
	CameraType whichCam = GROUND_VIEW;  // which camera is active currently

	
	int gState = WELCOME;

	// Index of SpaceShip
	unsigned int lastship = 0;
	unsigned int currentSpaceShip = 0;
	unsigned int Ground = 0;

	float moveStep = 0.5f;  // Move step

	//MOVING BACKGROUND PARAMETERS
	// Floor Position and Velocity Vector
	float mapVelocity = 0.06f;

	//Player Speed
	float playerSpeed = 0.02f;

	bool movingRight = false;
	bool movingLeft = false;
	
	bool detectCollision(std::shared_ptr<Mesh> ship, std::shared_ptr<StaticObstacle> obstacle, int i);

	float keyPress = false;
	int keyPressTime = 0;

	glm::mat4 proj, view;
	GLfloat Textview[16];
	GLfloat Textproj[16];

	int score = 0;

	bool crash = false;

	int crashIndex = 3;

	int highScore = 0;

	int counter = 0;

};

#endif

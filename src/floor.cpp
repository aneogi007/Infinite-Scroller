#define NOMINMAX
#include "floor.hpp"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>
#include <sstream>


void Floor::moveBack(float speed) {
	glm::mat4 newModelMat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, speed)) * getModelMat();
	
	if (getCurrentPosition().y >= Zconstraint) {
		newModelMat = spawnMat;
	}

    setModelMat(newModelMat);
}

void Floor::rotateback(float speed) {
	//modelMat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, speed, 0.0f)) * getModelMat();
	
	
	//std::cout<< "THIS IS POS Y" << modelMat[3][1] << "\n";
	//modelMat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -1000.0f, 0.0f)) * getModelMat();
	modelMat = glm::rotate(modelMat, glm::radians(-speed), glm::vec3(1.0f, 0.0f, 0.0f));
	currRotate = currRotate + speed;
	if (currRotate > 20) {
		currRotate = -40;
		modelMat = spawnMat;
	}
	//modelMat = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 1000.0f, 0.0f)) * getModelMat();
}
#define NOMINMAX
#include <iostream>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "scene.hpp"
using namespace std;
namespace fs = std::filesystem;

std::string trim(const std::string& line);

void Scene::parseScene() {  // TODO: rewrite
	fs::path modelsDir = "models";					// Models directory
	fs::path sceneFile = modelsDir / "scene.txt";	// Scene file
	ifstream istr;
	istr.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try {
		// Read the number of objects in the scene
		istr.open(sceneFile);
		istr >> nObj;
		
		for (int i = 0; i < nObj; i++) {
			// Skip any lines that don't contain ".obj" (e.g. whitespace)
			string line;
			std::size_t found = std::string::npos;
			while (found == std::string::npos) {
				getline(istr, line);
				found = line.find(".obj");
			}

			// Load the mesh
			string objFilename = trim(line);
			string modelName = objFilename.substr(0, objFilename.size()-4);

			// TODO: read the rotation and translation of the mesh

			//read matrix in form of 
			//  __				     __
			// | 	rXx, rYx, rZx, 0   |
			// | 	rXy, rYy, rZy, 0   |
			// | 	rXz, rYz, rZz, 0   |
			// |__  tx,  ty,  tz,  1 __|
			//

			float rXx, rXy, rXz, rYx, rYy, rYz, rZx, rZy, rZz, tx, ty, tz;
			istr >> rXx >> rXy >> rXz >>  rYx >> rYy >> rYz >> rZx >> rZy >> rZz >> tx >> ty >> tz;

			glm::mat4 model = glm::mat4(
				rXx, rYx, rZx, 0,   
			 	rXy, rYy, rZy, 0,  
			 	rXz, rYz, rZz, 0,  
			  	tx,  ty,  tz,  1 
			);

			if (modelName == "vader") {
				float s = 0.06;
            	float a = 0.0005;
            	float d = 0.00005;
            	float t = -0.14;
				float height = 0.7f;
				float width = 1.2f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), s, a, d, t, height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("TIE Advanced x1");
				mesh->setSpeedText("Speed: -----");
				mesh->setControlText("Control: --");
				model[3][1] = -1.3;
				model[3][2] = -2;
				model[2][2] = -1;
				model = glm::scale(model, glm::vec3(2.0f, 2.0f, 2.0f));
				mesh->setMenuMat(model);
				glm::vec3 newColor;
				newColor.r = 58.0f;
				newColor.g = 58.0f;
				newColor.b = 58.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "luke") {
				float s = 0.05;
            	float a = 0.0001;
            	float d = 0.000001;
            	float t = 0.08;
				float height = 0.8f;
				float width = 1.9f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), s, a, d, t, height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("X-WING");
				mesh->setSpeedText("Speed: ---");
				mesh->setControlText("Control: ----");
				model[3][1] = -1.9;
				model[3][2] = -2;
				model[2][2] = 1;
				model = glm::scale(model, glm::vec3(2.0f, 2.0f, 2.0f));
				mesh->setMenuMat(model);
				glm::vec3 newColor;
				newColor.r = 240.0f;
				newColor.g = 240.0f;
				newColor.b = 240.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "tie") {
				float s = 0.03;
            	float a = 0.00004;
            	float d = 0.00005;
            	float t = -0.11;
				float height = 0.8f;
				float width = 1.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), s, a, d, t, height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("TIE-FIGHTER");
				mesh->setSpeedText("Speed: --");
				mesh->setControlText("Control: -----");
				model[3][1] = -2.3;
				model[3][2] = -2;
				model[2][2] = -1;
				model = glm::scale(model, glm::vec3(2.0f, 2.0f, 2.0f));
				mesh->setMenuMat(model);
				glm::vec3 newColor;
				newColor.r = 240.0f;
				newColor.g = 240.0f;
				newColor.b = 240.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "luke2") {
				float speed = .01f;
				float drag = 1.0f;
				float height = 3.0f;
				float width = 2.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				glm::vec3 newColor;
				newColor.r = 255.0f;
				newColor.g = 69.0f;
				newColor.b = 0.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "luke3") {
				float speed = .01f;
				float drag = 1.0f;
				float height = 3.0f;
				float width = 2.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("X-WING");
				mesh->setSpeedText("Speed: ---");
				mesh->setControlText("Control: ----");
				model[3][1] = -2.7;
				model[3][2] = -2;
				glm::vec3 newColor;
				newColor.r = 255.0f;
				newColor.g = 69.0f;
				newColor.b = 0.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
				mesh->setMenuMat(model);
			} else if (modelName == "luke4") {
				float speed = .01f;
				float drag = 1.0f;
				float height = 3.0f;
				float width = 2.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("X-WING");
				mesh->setSpeedText("Speed: ---");
				mesh->setControlText("Control: ----");
				model[3][1] = -2.7;
				model[3][2] = -2;
				mesh->setMenuMat(model);
								glm::vec3 newColor;
				newColor.r = 255.0f;
				newColor.g = 69.0f;
				newColor.b = 0.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "luke5") {
				float speed = .01f;
				float drag = 1.0f;
				float height = 3.0f;
				float width = 2.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("X-WING");
				mesh->setSpeedText("Speed: ---");
				mesh->setControlText("Control: ----");
				model[3][1] = -2.7;
				model[3][2] = -2;
				mesh->setMenuMat(model);
				glm::vec3 newColor;
				newColor.r = 255.0f;
				newColor.g = 69.0f;
				newColor.b = 0.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			} else if (modelName == "luke6") {
				float speed = .01f;
				float drag = 1.0f;
				float height = 3.0f;
				float width = 2.0f;
				auto mesh = std::shared_ptr<Ship>(new Ship((modelsDir / objFilename).string(), height, width));  // construct the mesh
				ships.push_back(mesh);  // store the mesh
				mesh->setModelMat(model);
				mesh->setSpawnMat(model);
				mesh->setModelType("X-WING");
				mesh->setSpeedText("Speed: ---");
				mesh->setControlText("Control: ----");
				model[3][1] = -2.7;
				model[3][2] = -2;
				mesh->setMenuMat(model);
				glm::vec3 newColor;
				newColor.r = 255.0f;
				newColor.g = 69.0f;
				newColor.b = 0.0f;
				newColor /= 255.0f;
				mesh->setColor(newColor);
			}else if (modelName == "tieobs") {
				
				int numObstacles = 2;
				for (int j = 0; j < numObstacles; j++) {
					auto mesh = std::shared_ptr<StaticObstacle>(new StaticObstacle((modelsDir / objFilename).string()));  // construct the mesh
					obstacles.push_back(mesh);  // store the mesh
					mesh->setModelMat(model);
					mesh->setModelType(modelName);
					mesh->setSpawnMat(model);
					mesh->setNewSpawn();
					glm::vec3 newColor;
					newColor.r = 58.0f;
					newColor.g = 58.0f;
					newColor.b = 58.0f;
					newColor /= 255.0f;
					mesh->setColor(newColor);
				}
			} else if (modelName == "panelTest") {
				float r = 6.0f;
				int numFloors = 9;
				//float diffZ = -120.0f;
				for (int j = 0; j < numFloors; j++) {
					auto mesh = std::shared_ptr<Floor>(new Floor((modelsDir / objFilename).string()));  // construct the mesh
					mesh->setModelMat(model);
					mesh->rotateback(-40.0f);
					mesh->setSpawn(mesh->getModelMat());
					mesh->rotateback(r);
					r += 6.0f;

					
					mesh->setModelType("trench1");
					floors.push_back(mesh);  // store the mesh
					//diffZ = diffZ + 17.00f;
					glm::vec3 newColor;
					newColor.r = 93.0f;
					newColor.g = 93.0f;
					newColor.b = 93.0f;
					newColor /= 255.0f;
					mesh->setColor(newColor);
				} 
			} else if (modelName == "panelTest2") {
				float r = 0.0f;
				int numFloors = 1;
				//float diffZ = -120.0f;
				for (int j = 0; j < numFloors; j++) {
					auto mesh = std::shared_ptr<Floor>(new Floor((modelsDir / objFilename).string()));  // construct the mesh
					mesh->setModelMat(model);
					mesh->rotateback(-40.0f);
					mesh->setSpawn(mesh->getModelMat());
					mesh->rotateback(r);

					mesh->setModelType("trench2");
					floors.push_back(mesh);  // store the mesh
					//diffZ = diffZ + 17.00f;
					glm::vec3 newColor;
					newColor.r = 93.0f;
					newColor.g = 93.0f;
					newColor.b = 93.0f;
					newColor /= 255.0f;
					mesh->setColor(newColor);
				}
			} 
		}
	}
	catch (const std::exception& e) {
		// Construct an error message and throw again
		std::stringstream ss;
		ss << "Failed to read " << sceneFile << ": " << e.what();
		throw std::runtime_error(ss.str());
	}
}

void Scene::printMat3(const glm::mat3 mat) {
	for (int i = 0; i < 3; i++) {  // copy the rotation matrix
		for (int j = 0; j < 3; j++) {
			std::cout << mat[i][j] << " ";
		}
		std::cout << "\n";
	}
	std::cout << std::endl;
}

void Scene::printMat4(const glm::mat4 mat) {
	for (int i = 0; i < 4; i++) {  // copy the rotation matrix
		for (int j = 0; j < 4; j++) {
			std::cout << mat[i][j] << " ";
		}
		std::cout << "\n";
	}
	std::cout << std::endl;
}

// Trim leading and trailing whitespace
std::string trim(const std::string& line) {
	const std::string whitespace = " \t\r\n";
	auto first = line.find_first_not_of(whitespace);
	if (first == std::string::npos)
		return "";
	auto last = line.find_last_not_of(whitespace);
	auto range = last - first + 1;
	return line.substr(first, range);
}

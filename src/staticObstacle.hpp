#ifndef STATICOBSTACLE_HPP
#define STATICOBSTACLE_HPP

#include "mesh.hpp"

class StaticObstacle: public Mesh {
    public:
        
        StaticObstacle(std::string filename) : 
         Mesh(filename) {

            objColor.r = 120;
            objColor.g = 188;
            objColor.b = 196;
            objColor /= 255.0f;
            height = 2.0;
            width = 2.0;
         }

        //for player movement left to right
        void moveBack(float speed);
        void setNewSpawn();

        inline void setSpawnMat(const glm::mat4 model) { spawnMat = model; }
	    inline glm::mat4 getSpawnMat() { return spawnMat; }
        
        float isdestroyed() { return destroyed; }
	    void setdestroyed(bool flag) { destroyed = flag; }
        
        void initObstacleGame();

    protected:

        std::string obsName;

        glm::mat4 spawnMat = glm::mat4(1.0f);

        float Zconstraint = 20.0f;
	    bool destroyed = false;


    private:
};

#endif

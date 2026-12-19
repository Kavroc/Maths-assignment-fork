#pragma once

#include "GameObject2D.h"
#include <random>

class Asteroids : public GameObject2D
{
private:
	float mass;
	glm::vec2 velocity;
	float angleChangePerSecond, respawnTimer;

	std::mt19937 gen;
	std::uniform_real_distribution<float> randomDirectionX, randomDirectionY, normDistX, normDistY;
	std::uniform_int_distribution<int> spawnPos;
	//float x, y;
public:
	Asteroids(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, glm::vec2 initVelocity, float mass, float angleChangePerSecond);

	void update(double tDelta) override;
};
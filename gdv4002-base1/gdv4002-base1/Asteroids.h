#pragma once

#include "GameObject2D.h"
#include <random>

class Asteroids : public GameObject2D
{
private:
	float mass;
	glm::vec2 velocity;
	float angleChangePerSecond;

	std::mt19937 gen;
	std::uniform_real_distribution<float> randomDirectionX, randomDirectionY;
	//float x, y;
public:
	Asteroids(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, glm::vec2 initVelocity, float mass, float angleChangePerSecond);

	void update(double tDelta) override;
};
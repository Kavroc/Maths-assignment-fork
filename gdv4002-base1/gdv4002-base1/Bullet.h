#pragma once

#include "GameObject2D.h"

class Bullet : public GameObject2D
{
private:
	float mass, directionX, directionY;
	glm::vec2 velocity;

public:
	Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, glm::vec2 initVelocity, float mass);

	//~Bullet();

	void update(double tDelta) override;
};
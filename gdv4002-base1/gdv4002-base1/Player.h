#pragma once

#include "GameObject2D.h"
#include <bitset>


class Player : public GameObject2D
{
private:
	float mass, shootTimer, directionX, directionY, bulletX, bulletY;
	glm::vec2 velocity;
	GLuint bulletTexture;
public:
	Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, float mass);

	void update(double tDelta) override;

	//static float bulletOrientation;
};
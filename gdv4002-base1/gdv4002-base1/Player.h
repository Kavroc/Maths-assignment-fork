#pragma once

#include "GameObject2D.h"
#include <bitset>


class Player : public GameObject2D
{
private:
	float mass;
	glm::vec2 velocity;
	float directionX;
	float directionY;
public:
	Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass);

	void update(double tDelta) override;
};
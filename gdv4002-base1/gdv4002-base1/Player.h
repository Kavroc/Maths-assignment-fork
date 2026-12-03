#pragma once

#include "GameObject2D.h"
#include <bitset>


class Player : public GameObject2D
{
private:
	float speed;
	float directionX;
	float directionY;
public:
	Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initSpeed);

	void update(double tDelta) override;
};
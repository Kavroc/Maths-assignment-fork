#pragma once

#include "GameObject2D.h"
#include <glm/glm.hpp>

class Enemy : public GameObject2D
{
private:
	float phaseAngle;
	float phaseVelocity;

public:
	Enemy(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, float initPhase, float initPhaseVelocity);

	void update(double tDelta) override;
};
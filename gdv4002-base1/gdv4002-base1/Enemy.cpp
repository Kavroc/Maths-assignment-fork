#include "Enemy.h"

Enemy::Enemy(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, float initPhase, float initPhaseVelocity) : GameObject2D(initPosition, initOrientation, initSize, initTextureID, initActive, initTriggered)
{
	phaseAngle = initPhase;
	phaseVelocity = initPhaseVelocity;
}

void Enemy::update(double tDelta)
{
	position.y = sinf(phaseAngle);
	phaseAngle += phaseVelocity * tDelta;
}
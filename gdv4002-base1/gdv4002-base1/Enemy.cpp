#include "Enemy.h"

Enemy::Enemy(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initPhase, float initPhaseVelocity) : GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	phaseAngle = initPhase;
	phaseVelocity = initPhaseVelocity;
}

void Enemy::update(double tDelta)
{
	position.y = sinf(phaseAngle);
	phaseAngle += phaseVelocity * tDelta;
}
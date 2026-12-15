#include "Bullet.h"
#include "Player.h"
#include "Engine.h"

extern glm::vec2 gravity;

Bullet::Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity, float mass) : GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	this->mass = mass;

	//orientation = Player::bulletOrientation;
	directionX = cos(orientation);
	directionY = sin(orientation);

	velocity = glm::vec2(directionX, directionY);
}

void Bullet::update(double tDelta)
{
	glm::vec2 F = gravity;

	glm::vec2 acceleration = F * (1.0f / mass);

	velocity += acceleration * (float)tDelta;

	position += velocity * 3.0f * (float)tDelta;
}
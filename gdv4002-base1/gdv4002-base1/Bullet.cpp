#include "Bullet.h"
#include "Player.h"
#include "Engine.h"

extern glm::vec2 gravity;

Bullet::Bullet(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, glm::vec2 initVelocity, float mass) : GameObject2D(initPosition, initOrientation, initSize, initTextureID, initActive, initTriggered)
{
	this->mass = mass;
	this->triggered = triggered;

	//orientation = Player::bulletOrientation;
}

void Bullet::update(double tDelta)
{
	if (active)
	{
		if (!triggered)
		{
			directionX = cos(orientation);
			directionY = sin(orientation);

			velocity = glm::vec2(directionX, directionY);

			triggered = true;
		}
		glm::vec2 F = gravity;

		glm::vec2 acceleration = F * (1.0f / mass);

		velocity += acceleration * (float)tDelta;

		position += velocity * (float)tDelta;
	}
	
	else
	{
		position = glm::vec2(100.0f, 0.0f);
	}
}
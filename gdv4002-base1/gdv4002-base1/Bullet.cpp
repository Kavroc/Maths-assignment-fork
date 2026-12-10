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

	position += velocity * (float)tDelta;


	

	//if (position.y < (-getViewplaneHeight() / 2.0f) - 0.25f)
	//{
	//	deleteObject(this);
	//}
	//if (position.y > getViewplaneHeight() / 2.0f + 0.25f)
	//{
	//	deleteObject(this);
	//}
	//if (position.x < -getViewplaneWidth() / 2.0f - 0.25f)
	//{
	//	deleteObject(this);
	//}
	//if (position.x > getViewplaneWidth() / 2.0f + 0.25f)
	//{
	//	deleteObject(this);
	//}
}
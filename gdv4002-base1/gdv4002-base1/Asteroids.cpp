#include "Asteroids.h"
#include "Engine.h"

extern glm::vec2 gravity;

using namespace std;

Asteroids::Asteroids(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, glm::vec2 initVelocity, float mass, float angleChangePerSecond) : GameObject2D(initPosition, initOrientation, initSize, initTextureID, initActive, initTriggered)
{
	this->mass = mass;

	respawnTimer = 0.0f;

	random_device rd;

	// Standard mersenne_twister_engine seeded with rd() - mt19937 is a high-quality pseudo-random number generator
	gen = mt19937(rd());

	randomDirectionX = uniform_real_distribution<float>(-1, 1);
	randomDirectionY = uniform_real_distribution<float>(-1, 1);

	velocity = glm::vec2(randomDirectionX(gen), randomDirectionY(gen));

	this->angleChangePerSecond = angleChangePerSecond;
}

void Asteroids::update(double tDelta)
{
	if (active)
	{
		glm::vec2 F = gravity;

		glm::vec2 acceleration = F * (1.0f / mass);

		velocity += acceleration * (float)tDelta;

		position += velocity * (float)tDelta;

		orientation += angleChangePerSecond * (float)tDelta;

		//Wrapping
		if (position.y < (-getViewplaneHeight() / 2.0f) - 0.25f)
		{
			position.y += getViewplaneHeight() + 0.75f;
		}
		if (position.y > getViewplaneHeight() / 2.0f + 0.25f)
		{
			position.y += -getViewplaneHeight() - 0.75f;
		}
		if (position.x < -getViewplaneWidth() / 2.0f - 0.25f)
		{
			position.x += getViewplaneWidth() + 0.75f;
		}
		if (position.x > getViewplaneWidth() / 2.0f + 0.25f)
		{
			position.x += -getViewplaneHeight() - 0.75f;
		}
	}
}
#include "Asteroids.h"
#include "Engine.h"

extern glm::vec2 gravity;

Asteroids::Asteroids(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, glm::vec2 initVelocity, float mass, float angleChangePerSecond) : GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	this->mass = mass;

	//std::random_device rd;
		
	//gen = std::mt19937(rd());

	//randomDirectionX = std::uniform_real_distribution<float>(-100, 100);
	//randomDirectionY = std::uniform_real_distribution<float>(-100, 100);

	std::vector<int> direction(2);

	std::generate(direction.begin(), direction.end(), []() {
		return rand() % 100;
		});

	//for (auto i : direction)
	//	velocity = glm::vec2(direction, direction);



	//printf("%f", randomDirectionY);

	//velocity = direction;

	this->angleChangePerSecond = angleChangePerSecond;
}

void Asteroids::update(double tDelta)
{
	glm::vec2 F = gravity;

	glm::vec2 acceleration = F * (1.0f / mass);

	velocity += acceleration * (float)tDelta;

	position += velocity * (float)tDelta;

	orientation += angleChangePerSecond * (float)tDelta;
}
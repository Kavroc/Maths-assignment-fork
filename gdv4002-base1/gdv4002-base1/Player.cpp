#include "Player.h"
#include "Keys.h"
#include "Engine.h"
#include "Bullet.h"
#include <bitset>

extern glm::vec2 gravity;
extern std::bitset<9> keys;

Player::Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, bool initActive, bool initTriggered, float mass) :GameObject2D(initPosition, initOrientation, initSize, initTextureID, initActive, initTriggered)
{
	this->mass = mass;

	velocity = glm::vec2(0.0f, 0.0f); // Default to 0 velocity

	shootTimer = 0;
}

void Player::update(double tDelta)
{
	if (!active) return;

	shootTimer += tDelta;

	glm::vec2 F = glm::vec2(0.0f, 0.0f);

	const float thrust = 2.0f;

	directionX = cos(orientation);
	directionY = sin(orientation);

	// Accumulate forces
	if (keys.test(Key::W) == true || keys.test(Key::UP) == true)
	{
		F.x += directionX * thrust;
		F.y += directionY * thrust;
	}
	if (keys.test(Key::S) == true || keys.test(Key::DOWN) == true)
	{
		F.x += -directionX * thrust;
		F.y += -directionY * thrust;
	}
	if (keys.test(Key::A) == true || keys.test(Key::LEFT) == true)
	{
		orientation += 5 * (float)tDelta;
	}
	if (keys.test(Key::D) == true || keys.test(Key::RIGHT) == true)
	{
		orientation -= 5 * (float)tDelta;
	}
	if (keys.test(Key::SPACE) == true)
	{
		if (shootTimer >= 0.5f)
		{
			//bulletTexture = loadTexture("Resources\\Textures\\spaceBullet.png");

			//Bullet* bullet = new Bullet(position, orientation, glm::vec2(0.25f, 0.25f), bulletTexture, true, velocity, mass);

			//addObject("bullet", bullet);

			GameObjectCollection bullets = getObjectCollection("bullet");

			for (int i = 0; i < bullets.objectCount; i++)
			{
				if (bullets.objectArray[i]->active == false)
				{
					bullets.objectArray[i]->position = position;
					bullets.objectArray[i]->orientation = orientation;
					bullets.objectArray[i]->size = glm::vec2(0.25f, 0.25f);
					bullets.objectArray[i]->active = true;
					bullets.objectArray[i]->triggered = false;
				}
			}
			shootTimer = 0;
		}
	}

	F += gravity;

	// Add impulse force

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

	// Calculate acceleration. If F = M*A, A = F/M

	glm::vec2 a = F * (1.0f / mass);

	// Intergrate to get new velocity

	velocity += a * (float)tDelta;

	// Intergrate to get new position

	position += velocity * (float)tDelta;
}
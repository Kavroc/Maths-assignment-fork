#include "Player.h"
#include "Keys.h"
#include "Engine.h"
#include <bitset>

extern glm::vec2 gravity;
extern std::bitset<9> keys;


Player::Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float mass) :GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	this->mass = mass;

	velocity = glm::vec2(0.0f, 0.0f); // Default to 0 velocity
}

void Player::update(double tDelta)
{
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

	F += gravity;

	// Add impulse force
	if (position.y < -getViewplaneHeight() / 2.0f)
	{
		F += glm::vec2(0.0f, 10.0f);
	}
	if (position.y > getViewplaneHeight() / 2.0f)
	{
		F += glm::vec2(0.0f, -10.0f);
	}
	if (position.x < -getViewplaneHeight() / 2.0f)
	{
		F += glm::vec2(10.0f, 0.0f);
	}
	if (position.x > getViewplaneHeight() / 2.0f)
	{
		F += glm::vec2(-10.0f, 0.0f);
	}

	// Calculate acceleration. If F = M*A, A = F/M

	glm::vec2 a = F * (1.0f / mass);

	// Intergrate to get new velocity

	velocity += a * (float)tDelta;

	// Intergrate to get new position

	position += velocity * (float)tDelta;



	

	//if (keys.test(Key::W) == true)
	//{
	//	position.x += directionX * speed * (float)tDelta;
	//	position.y += directionY * speed * (float)tDelta;
	//}
	//if (keys.test(Key::S) == true)
	//{
	//	position.x -= directionX * speed * (float)tDelta;
	//	position.y -= directionY * speed * (float)tDelta;
	//}
	//if (keys.test(Key::A) == true)
	//{
	//}
	//if (keys.test(Key::D) == true)
	//{
	//}
}
#include "Player.h"
#include "Keys.h"
#include <bitset>

extern std::bitset<5> keys;


Player::Player(glm::vec2 initPosition, float initOrientation, glm::vec2 initSize, GLuint initTextureID, float initSpeed) :GameObject2D(initPosition, initOrientation, initSize, initTextureID)
{
	speed = initSpeed;
}

void Player::update(double tDelta)
{
	directionX = cos(orientation);
	directionY = sin(orientation);

	if (keys.test(Key::W) == true)
	{
		position.x += directionX * speed * (float)tDelta;
		position.y += directionY * speed * (float)tDelta;
	}
	if (keys.test(Key::S) == true)
	{
		position.x -= directionX * speed * (float)tDelta;
		position.y -= directionY * speed * (float)tDelta;
	}
	if (keys.test(Key::A) == true)
	{
		orientation += 5 * (float)tDelta;
	}
	if (keys.test(Key::D) == true)
	{
		orientation -= 5 * (float)tDelta;
	}
}
#include "Emitter.h"
#include "Engine.h"
#include "Snowflake.h"
#include "Asteroids.h"

using namespace std;

Emitter::Emitter(glm::vec2 initPosition, glm::vec2 initSize, float emitTimeInterval, bool initTriggered) : GameObject2D(initPosition, 0.0f, initSize, 0, true, triggered)
{
	this->emitTimeInterval = emitTimeInterval;
	emitCounter = emitTimeInterval;

	particleNumber = 0;

	for (int i = 0; i < 8; i++)
	{
	//	string path = "Resources\\Textures\\Snow\\snowflake" + to_string(i + 1) + string(".png");
	//	snowflakes[i] = loadTexture(path.c_str());
		snowflakes[i] = loadTexture("Resources\\Textures\\Asteroid.png");
	}

	// Obtain a seed for the random number engine
	random_device rd;


	gen = mt19937(rd());

	spriteDist = uniform_int_distribution<int>(0, 7);
	normDist = uniform_real_distribution<float>(-1.0f, 1.0f);
	massDist = uniform_real_distribution<float>(0.005f, 0.08f);
	scaleDist = uniform_real_distribution<float>(0.25f, 0.5f);
}

void Emitter::render()
{

}

void Emitter::update(double tDelta)
{
	emitCounter += (float)tDelta;

	while (emitCounter >= emitTimeInterval && particleNumber < 5)
	{
		emitCounter -= emitTimeInterval;

		float x = position.x + normDist(gen) * size.x;
		float y = position.y + normDist(gen) * size.y;
		float scale = scaleDist(gen);
		float mass = massDist(gen);
		float rotationSpeed = glm::radians(normDist(gen) * 45.0f);
		int spriteIndex = spriteDist(gen);


		Asteroids* s1 = new Asteroids(glm::vec2(x, y), 0.0f, glm::vec2(scale, scale), snowflakes[spriteIndex], true, true, glm::vec2(0.0f, 0.0f), mass, rotationSpeed);

		addObject("asteroid", s1);

		particleNumber++;
	}
}
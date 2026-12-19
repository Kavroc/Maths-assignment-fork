#pragma once

#include "GameObject2D.h"
#include <random>

class Emitter : public GameObject2D
{
private:
	float emitTimeInterval;
	float emitCounter;
	
	GLuint snowflakes[8];
	std::mt19937 gen;
	std::uniform_int_distribution<int> spriteDist;
	std::uniform_real_distribution<float> normDist;
	std::uniform_real_distribution<float> massDist, scaleDist;

public:
	Emitter(glm::vec2 initPosition, glm::vec2 initSize, float emitTimeInterval, bool initTriggered);
	unsigned long long particleNumber;

	void update(double tDelta) override;
	void render() override;
};
#include "Engine.h"
#include "Keys.h"
#include "Player.h"
#include "Enemy.h"

// Function prototypes
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
std::bitset<5> keys;

// Global Variables


int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//

	GLuint playerTexture = loadTexture("Resources\\Textures\\player1_ship.png");

	Player* mainPlayer = new Player(glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, 1.0f);

	addObject("player", mainPlayer);

	GLuint enemyTexture = loadTexture("Resources\\Textures\\alien01.png");

	Enemy* enemy1 = new Enemy(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(45.0f));
	
	Enemy* enemy2 = new Enemy(glm::vec2(1.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(90.0f));

	Enemy* enemy3 = new Enemy(glm::vec2(2.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), enemyTexture, 0.0f, glm::radians(60.0f));

	addObject("enemy1", enemy1);
	addObject("enemy2", enemy2);
	addObject("enemy3", enemy3);

	//
	// Set callback functions
	//
	setKeyboardHandler(myKeyboardHandler);
	listGameObjectKeys();
	listObjectCounts();

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

/*

void myUpdate(GLFWwindow* window, double tDelta)
{
	GameObjectCollection enemies = getObjectCollection("enemy");

	for (int i = 0; i < enemies.objectCount; i++)
	{
		enemies.objectArray[i]->position.y = sinf(enemyPhase[i]); // Assume phase is stored in radians so no conversion needed

		enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;
	}


	static float playerSpeed = 1.0f; // Distance per second
	static float playerRotation = 5.0f; // Rotation per second

	float directionX = cos(player->orientation);
	float directionY = sin(player->orientation);

	if (keys.test(Key::W) == true) {
		player->position.x += directionX * (float)tDelta;
		player->position.y += directionY * (float)tDelta;
	}
	else if (keys.test(Key::S) == true) {
		player->position.x -= directionX * (float)tDelta;
		player->position.y -= directionY * (float)tDelta;
	}
	else if (keys.test(Key::A) == true) {
		player->orientation += playerRotation * (float)tDelta;
	}
	else if (keys.test(Key::D) == true) {
		player->orientation -= playerRotation * (float)tDelta;
	}
}

*/

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	// Check if the key was just pressed
	if (action == GLFW_PRESS)
	{
		// Now check what key was pressed
		switch (key)
		{
		case GLFW_KEY_ESCAPE:
			// If escape was pressed, tell GLFW we want to close the window (and quit)
			glfwSetWindowShouldClose(window, true);
		
		case GLFW_KEY_W:
			keys[Key::W] = true;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = true;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = true;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = true;
			break;
		}
	}
	// If not pressed, check the key that has just been released
	else if (action == GLFW_RELEASE)
	{
		// Handle key release events
		switch (key)
		{
		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;
		}
	}
}
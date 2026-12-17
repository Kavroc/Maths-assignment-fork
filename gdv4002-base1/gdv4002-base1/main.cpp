#include "Engine.h"
#include "Keys.h"
#include "Player.h"
#include "Enemy.h"
#include "Asteroids.h"
#include "Emitter.h"
#include "Bullet.h"
//#include "glPrint.h"

// Function prototypes
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
void deleteSnowflakes(GLFWwindow* window, double tDelta);
//void myRender(GLFWwindow* window);
std::bitset<9> keys;

// Global Variables
glm::vec2 gravity = glm::vec2(0.0f, 0.0f);

GLuint myFontNormal = 0;
GLuint myFontUnderline = 0;

Emitter* emitter = nullptr;

GLuint bullets[10];

int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//myFontNormal = glBuildFont(L"Consolas", 24);
	//myFontUnderline = glBuildFont(L"Aptos", 24, GLFONT_STYLE::BOLD | GLFONT_STYLE::UNDERLINE);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthFunc(GL_ALWAYS);

	//
	// Setup game scene objects here
	//

	GLuint playerTexture = loadTexture("Resources\\Textures\\PlayerShip.png");

	Player* mainPlayer = new Player(glm::vec2(-1.5f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), playerTexture, true, 1.0f);

	addObject("player", mainPlayer);

	//GLuint asteroidTexture = loadTexture("Resources\\Textures\\asteroid.png");

	//Asteroids* asteroid = new Asteroids(glm::vec2(0.0f, 0.0f), 0.0f, glm::vec2(0.5f, 0.5f), asteroidTexture, glm::vec2(1.0f, 0.0f), 1.0f, 1.0f);

	//addObject("asteroid", asteroid);


	emitter = new Emitter(glm::vec2(0.0f, getViewplaneHeight() / 2.0f * 1.2f), glm::vec2(getViewplaneHeight() / 2.0f, 0.0f), 0.05f);

	addObject("emitter", emitter);

	GLuint bulletTexture = loadTexture("Resources\\Textures\\spaceBullet.png");

	Bullet* bullet = new Bullet(glm::vec2(100.0f, 0.0f), 0.0f, glm::vec2(0.25f, 0.25f), bulletTexture, false, glm::vec2(0.0f, 0.0f), 1.0f);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);
	addObject("bullet", bullet);

	//
	// Set callback functions
	//
	setKeyboardHandler(myKeyboardHandler);
	setUpdateFunction(deleteSnowflakes, false);
	//setRenderFunction(myRender);
	listGameObjectKeys();
	listObjectCounts();

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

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

		case GLFW_KEY_UP:
			keys[Key::UP] = true;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = true;
			break;

		case GLFW_KEY_DOWN:
			keys[Key::DOWN] = true;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = true;
			break;

		case GLFW_KEY_LEFT:
			keys[Key::LEFT] = true;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = true;
			break;

		case GLFW_KEY_RIGHT:
			keys[Key::RIGHT] = true;
			break;

		case GLFW_KEY_SPACE:
			keys[Key::SPACE] = true;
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

		case GLFW_KEY_UP:
			keys[Key::UP] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_DOWN:
			keys[Key::DOWN] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;

		case GLFW_KEY_LEFT:
			keys[Key::LEFT] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;

		case GLFW_KEY_RIGHT:
			keys[Key::RIGHT] = false;
			break;

		case GLFW_KEY_SPACE:
			keys[Key::SPACE] = false;
			break;
		}
	}
}

void deleteSnowflakes(GLFWwindow* window, double tDelta)
{
	GameObject2D* player = getObject("player");
	if (player == nullptr)
	{
		return;
	}
	GameObjectCollection asteroids = getObjectCollection("asteroid");
	GameObjectCollection bullets = getObjectCollection("bullet");
	
	for (int i = 0; i < asteroids.objectCount; i++)
	{
		if (asteroids.objectArray[i] == nullptr)
		{
			continue;
		}

		if (asteroids.objectArray[i]->position.x - player->position.x < 0.2f && asteroids.objectArray[i]->position.x - player->position.x > 0.0f && asteroids.objectArray[i]->position.y - player->position.y < 0.2f && asteroids.objectArray[i]->position.y - player->position.y > 0.0f)
		{
			//deleteObject(player);
			player->active = false;
			player->position = glm::vec2(100.0f, 0.0f);
		}

		for (int b = 0; b < bullets.objectCount; b++)
		{
			if (bullets.objectArray[b] == nullptr)
			{
				continue;
			}

			if (asteroids.objectArray[i]->position.x - bullets.objectArray[b]->position.x < 0.3f && asteroids.objectArray[i]->position.x - bullets.objectArray[b]->position.x > 0.0f && asteroids.objectArray[i]->position.y - bullets.objectArray[b]->position.y < 0.3f && asteroids.objectArray[i]->position.y - bullets.objectArray[b]->position.y > 0.0f)
			{
				//emitter->particleNumber -= 1;
				//deleteObject(bullets.objectArray[b]);
				//deleteObject(asteroids.objectArray[i]);

				bullets.objectArray[b]->active = false;
				bullets.objectArray[b]->position = glm::vec2(100.0f, 0.0f);

				asteroids.objectArray[i]->active = false;
				asteroids.objectArray[i]->position = glm::vec2(-100.0f, 0.0f);
			}
		}
	}

	for (int b = 0; b < bullets.objectCount; b++)
	{
		if (bullets.objectArray[b] == nullptr)
		{
			continue;
		}

		if (bullets.objectArray[b]->position.y < (-getViewplaneHeight() / 2.0f) - 0.25f)
		{
			//deleteObject(bullets.objectArray[b]);
			bullets.objectArray[b]->active = false;
			bullets.objectArray[b]->position = glm::vec2(100.0f, 0.0f);
		}
		if (bullets.objectArray[b]->position.y > getViewplaneHeight() / 2.0f + 0.25f)
		{
			//deleteObject(bullets.objectArray[b]);
			bullets.objectArray[b]->active = false;
			bullets.objectArray[b]->position = glm::vec2(100.0f, 0.0f);
		}
		if (bullets.objectArray[b]->position.x < -getViewplaneWidth() / 2.0f - 0.25f)
		{
			//deleteObject(bullets.objectArray[b]);
			bullets.objectArray[b]->active = false;
			bullets.objectArray[b]->position = glm::vec2(100.0f, 0.0f);
		}
		if (bullets.objectArray[b]->position.x > getViewplaneWidth() / 2.0f + 0.25f)
		{
			//deleteObject(bullets.objectArray[b]);
			bullets.objectArray[b]->active = false;
			bullets.objectArray[b]->position = glm::vec2(100.0f, 0.0f);
		}
	}

	
	/*GameObjectCollection snowflakes = getObjectCollection("snowflakes");

	for (int i = 0; i < snowflakes.objectCount; i++)
	{
		if (snowflakes.objectArray[i]->position.y < -(getViewplaneHeight() / 2.0f))
		{
			deleteObject(snowflakes.objectArray[i]);
		}
	}*/
}

//void myRender(GLFWwindow* window)
//{
//	glSetCurrentFont(myFontUnderline);
//	glColor3f(1.0f, 1.0f, 1.0f);
//	glRasterPos2f(0.0f, 0.0f);
//	glPrint("Hello, world");
//}
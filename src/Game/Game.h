#pragma once

#include <SDL.h>

const int FPS = 60;
const int MILLISECS_PER_FREAME = 1000 / FPS;

class Game {
private:
	SDL_Window* window_m = {};
	SDL_Renderer* renderer_m = {};
	bool isRunning_m = {};
	int width_m = {};
	int height_m = {};
	int millisecsPreviousFrame = {};

public:
	Game();
	~Game();

	void Setup();
	void Initialize();
	void ProcessInput();
	void Update();
	void Render();
	void Run();
	void Destroy();
};
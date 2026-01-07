#include "Game.h"
#include <SDL_image.h>
#include <glm/glm.hpp>
#include "../Logger/Logger.h"
//#include <iostream>

Game::Game()
{
	Logger::log("in game constructor\n");
}

Game::~Game()
{
	Logger::log("in game destructor\n");
}

glm::vec2 playerPos = {};
glm::vec2 playerVel = {};

void Game::Setup()
{
	playerPos = glm::vec2(10, 10);
	playerVel = glm::vec2(100.0, 0.0);
}

void Game::Initialize()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
	{
		Logger::err("init Error: " + static_cast<std::string>(SDL_GetError()));
		return;
	}

	//SDL_DisplayMode displayMode;
	//SDL_GetCurrentDisplayMode(0, &displayMode);

	width_m = 1920; // displayMode.w;
	height_m = 1080; // displayMode.h;

	window_m = SDL_CreateWindow(
		NULL, 
		SDL_WINDOWPOS_CENTERED, 
		SDL_WINDOWPOS_CENTERED, 
		width_m, height_m,
		SDL_WINDOW_BORDERLESS
	);
	if (!window_m)
	{
		Logger::err("window Error: " + static_cast<std::string>(SDL_GetError()) + '\n');
		return;
	}

	renderer_m = SDL_CreateRenderer(window_m, -1, 0);
	if (!renderer_m)
	{
		Logger::err("renderer Error: " + static_cast<std::string>(SDL_GetError()) + '\n');
		return;
	}

	Logger::log(width_m);
	Logger::log(height_m);
	SDL_SetWindowFullscreen(window_m, SDL_WINDOW_FULLSCREEN);
	Logger::log(width_m);
	Logger::log(height_m);

	isRunning_m = true;
}

void Game::ProcessInput()
{
	SDL_Event sdlEvent;
	while (SDL_PollEvent(&sdlEvent))
	{
		switch (sdlEvent.type)
		{
		case SDL_QUIT:
		{
			isRunning_m = false;
		} break;
		case SDL_KEYDOWN:
		{
			if (sdlEvent.key.keysym.sym == SDLK_ESCAPE)
			{
				isRunning_m = false;
			}
		} break;
		}
	}
}

void Game::Update()
{
	// comment out to uncap the FPS of the game
	int timeToWaste = MILLISECS_PER_FREAME - (SDL_GetTicks() - millisecsPreviousFrame );
	if (timeToWaste > 0 && timeToWaste < MILLISECS_PER_FREAME)
	{
		SDL_Delay(timeToWaste);
	}
	// ---

	double deltaTime = (SDL_GetTicks() - millisecsPreviousFrame) / 1000.0f;

	millisecsPreviousFrame = SDL_GetTicks();

	playerPos += playerVel * glm::vec2(deltaTime, deltaTime);
}

void Game::Render()
{
	SDL_SetRenderDrawColor(renderer_m, 21, 21, 21, 255);
	SDL_RenderClear(renderer_m);

	SDL_Surface* surface = IMG_Load("./assets/images/tank-tiger-right.png");
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer_m, surface);
	SDL_FreeSurface(surface);

	SDL_Rect dstRect = { 
		static_cast<int>(playerPos.x),
		static_cast<int>(playerPos.y),
		32,
		32 };

	SDL_RenderCopy(renderer_m, texture, nullptr, &dstRect);
	SDL_DestroyTexture(texture);

	SDL_RenderPresent(renderer_m);
}

void Game::Run()
{
	Setup();
	while (isRunning_m)
	{
		ProcessInput();
		Update();
		Render();
	}
}

void Game::Destroy()
{
	SDL_DestroyRenderer(renderer_m);
	SDL_DestroyWindow(window_m);
	SDL_Quit();
}

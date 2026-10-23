#pragma once

#include<iostream>
#include<SDL.h>
#include<SDL_image.h>

#include"Renderer.h"
#include"GameSaver.h"

class Window{

	public:

		bool init(), update(SDL_Event&);
		void close();
	
	private:

		SDL_Window* wind = nullptr;
		Renderer* renderer = nullptr;
		GameState* mode = nullptr;

};

bool Window::init(){

	wind=SDL_CreateWindow("Ain't so", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
							391, 294, SDL_WINDOW_SHOWN);
	
	renderer = new Renderer(wind);

	mode = new GameSaver(renderer);

	if(wind!=nullptr&&renderer!=nullptr&&mode!=nullptr) return true; else return false;
};

bool Window::update(SDL_Event& arg){

	mode->update(arg);
	
	return true;

};

void Window::close(){

	SDL_DestroyWindow(wind); wind = nullptr;

	delete renderer; renderer = nullptr;
	delete mode; mode = nullptr;

};

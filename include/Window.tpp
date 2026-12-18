
Window::Window(const Application& app):
	app(app)
{}

bool Window::init(){
	wind = SDL_CreateWindow("Ain't so", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
							391, 294, SDL_WINDOW_SHOWN);
	ren = SDL_CreateRenderer(wind, -1, SDL_RENDERER_ACCELERATED);
	SDL_SetRenderDrawColor(ren, 0xFF, 0xFF, 0xFF, 0xFF);

	mode = new GameSaver(renderer);

	if(wind!=nullptr&&ren!=nullptr&&mode!=nullptr) return true; else return false;
};

bool Window::update(SDL_Event& arg){
	mode->update(arg);
	
	return true;
};

void Window::close(){
	SDL_DestroyWindow(wind); wind = nullptr;
	SDL_DestroyRenderer(ren); ren = nullptr;

	delete mode; mode = nullptr;
};

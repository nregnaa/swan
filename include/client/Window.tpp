
Window::Window(const Application& app):
	app(app),
	state(app)
{}

bool Window::init(){
	wind = SDL_CreateWindow("Ain't so", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
							391, 294, SDL_WINDOW_SHOWN);
	ren = SDL_CreateRenderer(wind, -1, SDL_RENDERER_ACCELERATED);
	SDL_SetRenderDrawColor(ren, 0xFF, 0xFF, 0xFF, 0xFF);

	if(wind!=nullptr&&ren!=nullptr&&mode!=nullptr) return true; else return false;

	Matrix<double> terrain = state.snapshot.Context.();
	Renderer = TerrainRenderer(terrain.rows(), terrain.columns());

	return true;
};

void Window::update(){
};

void Window::render(){
	SDL_RenderClear(ren);
	Renderer.draw(*ren, state.snapshot);
	SDL_RenderPresent(ren);
};

void Window::close(){
	SDL_DestroyWindow(wind); wind = nullptr;
	SDL_DestroyRenderer(ren); ren = nullptr;
};

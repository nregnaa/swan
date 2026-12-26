
template<ApplicationConcept Application>
Window<Application>::Window(Application& app):
	app(app)
{}

template<ApplicationConcept Application>
bool Window<Application>::init(){
	wind = SDL_CreateWindow("Ain't so", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
							960, 540, SDL_WINDOW_SHOWN);
	if(!wind)
		return false;


	ren = SDL_CreateRenderer(wind, -1, SDL_RENDERER_ACCELERATED);
	if(!ren){
		SDL_DestroyWindow(wind); wind = nullptr;
		return false;
	}

	SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

	return true;
};

template<ApplicationConcept Application>
void Window<Application>::update(SDL_Event& event){
	if(activeView)
		activeView->handleEvent(event);
};

template<ApplicationConcept Application>
void Window<Application>::render(){
	SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
	SDL_RenderClear(ren);

	if(activeView)
		activeView->render(*ren);

	SDL_RenderPresent(ren);
};

template<ApplicationConcept Application>
void Window<Application>::close(){
	activeView.reset();

	SDL_DestroyRenderer(ren); ren = nullptr;
	SDL_DestroyWindow(wind); wind = nullptr;
};

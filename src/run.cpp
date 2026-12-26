#include <SDL_image.h>
#include "applications/StochasticTerrain.h"
#include <chrono>
#include <thread>

#include "client/Window.h"
#include "client/TerrainView.h"

int main(int argc, char* argv[]){

    //create instance
	StochasticTerrain app(40, 40);
	Window window(app);

    //SDL initialization
    if(SDL_Init(SDL_INIT_VIDEO)!=-1&&IMG_Init(IMG_INIT_PNG)){
    
		//load instance window
        window.init();

    }else{
		SDL_Quit();
		return 0;
	}

	window.switchView<TerrainView<StochasticTerrain>>();

    //game loop
	bool run = true;
	SDL_Event event;

	using namespace std::chrono_literals;

	auto nextUpdate = std::chrono::steady_clock::now();
	auto nextRender = nextUpdate;
		
	while(run){

        //updates window surface
		while(SDL_PollEvent(&event)!=0){
			if(event.type == SDL_QUIT)
				run = false;

			window.update(event);
		}

    	auto now = std::chrono::steady_clock::now();

    	if(now >= nextUpdate){
        	app.update();
        	nextUpdate += 100ms;
    	}

    	if(now >= nextRender){
        	window.render();
        	nextRender += 8333us;
    	}

    	std::this_thread::sleep_until(
        	std::min(nextUpdate, nextRender)
    	);

	}

    //close up
    window.close(); SDL_Quit(); IMG_Quit();

}

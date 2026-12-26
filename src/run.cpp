#include "include/applications/"
#include "include/client/Window.h"

int main(int argc, char* argv[]){

    //create instance
	StochasticTerrain app(100, 100);
	Window<StochasticTerrain, TerrainObserver, TerrainRenderer> window(app);

    //SDL initialization
    if(SDL_Init(SDL_INIT_VIDEO)!=-1&&IMG_Init(IMG_INIT_PNG)){
    
		//load instance window
        window.init();

    }

    //game loop
	bool run = true;
	SDL_Event event;
	while(run){

		app.update();

        //updates window surface
		while(SDL_PollEvent(&event)!=0){
			if(event.type == SDL_QUIT)
				run = false;
			window.update(event);
		}
		
		window.render();

	}

    //close up
    window.close(); SDL_Quit(); IMG_Quit();

}

#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

using namespace std;


struct popup_options{
  string font_path;
  SDL_Color color;
  double timeout;
  string text;
  string window_name;
};

int parse_flags(int argc,char** argv,popup_options *options);

int main(int argc,char **argv){
	if(argc == 1)return -1;
  
	popup_options options = {
		.font_path = "",
		.color = {255,255,255,255},
		.timeout = 1,
		.text = "hi",
		.window_name = "popup"
	};

	parse_flags(argc,argv,&options);

	SDL_Init(SDL_INIT_VIDEO);
	TTF_Init();

	SDL_Event event;

	SDL_Window* window = SDL_CreateWindow(options.window_name.c_str(),SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,800,400,SDL_WINDOW_POPUP_MENU | SDL_WINDOW_SHOWN);
	SDL_Renderer* renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);

	TTF_Font* font = TTF_OpenFont(options.font_path.c_str(),80);
	if (font == NULL)return -1;

	const char* text = options.text.c_str();
	double sleep_in_seconds=options.timeout;


	SDL_Color font_color = options.color;
	SDL_Surface *surface = TTF_RenderText_Solid(font,text,font_color);

	SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer,surface);

	int text_width;
	int text_height;

	SDL_QueryTexture(texture,NULL,NULL,&text_width,&text_height);
	SDL_Rect text_rect = {25,25,text_width,text_height};

	SDL_Rect rect = {0,0,100,10};
	
	SDL_SetWindowSize(window,text_width+50,text_height+50);
	SDL_SetWindowPosition(window,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED);

	SDL_RenderCopy(renderer,texture,NULL,&text_rect);
	SDL_RenderPresent(renderer);

	usleep(1000000 * sleep_in_seconds);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	TTF_CloseFont(font);
	TTF_Quit();
}


int parse_flags(int argc,char** argv,popup_options *options){
  if(argc ==1) return -1;
  for(int i=1;i<argc;i++){
    if(strcmp(argv[i],"-h")==0 || strcmp(argv[i],"-help")==0){
      printf("-f  [font path]\n");
      printf("-c  [red] [green] [blue]\n");
      printf("-t  [displayed text]\n");
      printf("-w  [window title]\n");
      printf("-to [timeout]\n");
  
    }
    if(strcmp(argv[i],"-f")==0){
      if(i+1 >= argc){
        printf("please provide a value for the -f flag\n");
      }
      options->font_path = string(argv[i+1]);
    }

    if(strcmp(argv[i],"-c")==0){
      if(i+3 >= argc){
        printf("please provide values for the -c flag\n");
      }
      options->color = {
          (Uint8)strtol(argv[i+1],NULL,10),
          (Uint8)strtol(argv[i+2],NULL,10),
          (Uint8)strtol(argv[i+3],NULL,10),
          255
      };
    }
    if(strcmp(argv[i],"-t")==0){
      if(i+1 >= argc){
        printf("please provide a value for the -t flag\n");
      }
      options->text = string(argv[i+1]);
    }
    if(strcmp(argv[i],"-w")==0){
      if(i+1 >= argc){
        printf("please provide a value for the -w flag\n");
      }
      options->window_name = string(argv[i+1]);
    }
    if(strcmp(argv[i],"-to")==0){
      if(i+1 >= argc){
        printf("please provide a value for the -to flag\n");
      }
      options->timeout = strtod(argv[i+1],NULL);
    }
  }
  return 0;
}

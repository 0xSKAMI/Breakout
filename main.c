#include <SDL3/SDL.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define HEIGHT 600
#define WIDTH 500
#define TITLE "Breakout"
#define BALL_SIZE 15.0
#define PADLE_SIZE 20.0
#define PADLE_LENGTH 100.0
#define PADLE_PADDING 50.0
#define START_BUTTON_LENGTH 200.0
#define START_BUTTON_HEIGHT 130.0
#define QUIT_BUTTON_LENGTH 200.0
#define QUIT_BUTTON_HEIGHT 130.0

float start_button_x = WIDTH/2 - START_BUTTON_LENGTH/2;
float start_button_y = HEIGHT/2 - HEIGHT/4 - START_BUTTON_HEIGHT/2;
float quit_button_x = WIDTH/2 - QUIT_BUTTON_LENGTH/2;
float quit_button_y = HEIGHT/2 + HEIGHT/4 - QUIT_BUTTON_HEIGHT/2;
float padle_x = WIDTH/2 - PADLE_LENGTH/2;
float padle_y = HEIGHT - PADLE_PADDING;
float ball_x = WIDTH/2 - BALL_SIZE/2;
float ball_y = HEIGHT/2 - BALL_SIZE/2;
bool exist[] = {};
int white[] = {255, 255, 255};
int red[] = {255, 0, 0};
int green[] = {0, 255, 0};
int blue[] = {0, 0, 255};
int* colors[] = {white, red, green, blue};
float ball_m_y = 0.7;
float ball_m_x = 0.7;

SDL_FRect* createBlocks() {
  SDL_FRect* blocks = (SDL_FRect*)malloc(25 * sizeof(SDL_FRect));
  int blockNumber = -1;
  int falsecount = 0;
  
  struct SDL_FRect block;
    for (int i = 0; i < 5; i++) {
      for (int o = 0; o < 5; o++) {
	if(exist[blockNumber + 1] == false){
	  block.x = 50 + i * 100 - (WIDTH/5 - 30)/2;
	  block.y = 2 * (PADLE_SIZE - 4) * (o + 0.5);
	  block.w = WIDTH/5 - 30;
	  block.h = PADLE_SIZE - 4;

	  blockNumber++;
	  blocks[blockNumber] = block;
	}else{
	  block.x = 0;
	  block.y = 0;
	  block.w = 0;
	  block.h = 0;
	  
	  blockNumber++;
	  blocks[blockNumber] = block;

	  falsecount++;
	}
      }
    };


    if(falsecount == 25) {
      return blocks;
    } else{
      return blocks;
    }
}

void *getKey(void* arg) {
  const bool* something = SDL_GetKeyboardState(NULL);
  Uint64 NOW = SDL_GetPerformanceCounter();
  Uint64 LAST = 0;
  double deltaTime = 0;
  
  while(1) {
    LAST = NOW;
    NOW = SDL_GetPerformanceCounter();
    deltaTime = (double)((NOW - LAST)*1000 / (double)SDL_GetPerformanceFrequency() );
    
    usleep(1000);
    SDL_PumpEvents();
    if(something[SDL_SCANCODE_RIGHT] && padle_x + PADLE_LENGTH <= WIDTH - 1) {
      padle_x = padle_x + 0.7 * deltaTime;
    };
    if(something[SDL_SCANCODE_LEFT] && padle_x >= 1) {
      padle_x = padle_x - 0.7 * deltaTime;
    };
  };
};

int main() {
  Uint64 NOW = SDL_GetPerformanceCounter();
  Uint64 LAST = 0;
  double deltaTime = 0;
  pthread_t keyThread;

  
  if(!SDL_Init(SDL_INIT_VIDEO)){
    fprintf(stderr, "ERROR: There was an init error %s\n", SDL_GetError());
    return 1;
  };
  SDL_Window *displayId = NULL;
  SDL_Renderer *renderer = NULL;

  if(!SDL_CreateWindowAndRenderer(TITLE, WIDTH, HEIGHT, SDL_WINDOW_VULKAN, &displayId, &renderer)){
    fprintf(stderr, "ERROR: Could not create renderer or window  %s\n", SDL_GetError());
    return 1;
  };

  if(!SDL_SetRenderVSync(renderer, 1)){
    fprintf(stderr, "ERROR: Could not do Vsync %s\n", SDL_GetError());
    return 1;
  };
  
  if(!SDL_SetRenderDrawColor(renderer, 50, 50, 50, 0)){
    fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
    return 1;
  };
  
  if(!SDL_RenderClear(renderer)){
    fprintf(stderr, "ERROR: Could not clear window %s\n", SDL_GetError());
    return 1;
  };

  SDL_Event event;
  
  pthread_create(&keyThread, NULL, getKey, NULL);
  
  bool quit = false;

 menu:
  while (!quit){
    while(SDL_PollEvent(&event)){
      if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
         && event.button.x > quit_button_x
         && event.button.x < quit_button_x + QUIT_BUTTON_LENGTH
         && event.button.y > quit_button_y
         && event.button.y < quit_button_y + QUIT_BUTTON_HEIGHT){
        quit = true;
      }else if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN
         && event.button.x > start_button_x
         && event.button.x < start_button_x + START_BUTTON_LENGTH
         && event.button.y > start_button_y
         && event.button.y < start_button_y + START_BUTTON_HEIGHT){
        LAST = NOW;
        NOW = SDL_GetPerformanceCounter();
        deltaTime = (double)((NOW - LAST)*1000 / (double)SDL_GetPerformanceFrequency());
        
        padle_x = WIDTH/2 - PADLE_LENGTH/2;
        padle_y = HEIGHT - PADLE_PADDING;
        ball_x = WIDTH/2 - BALL_SIZE/2;
        ball_y = HEIGHT/2 - BALL_SIZE/2;
        ball_m_y = 0.7;
        ball_m_x = 0.7;

        for(int i = 0; i < 25; i++) {
          exist[i] = false;
        };
        
        goto start;
      } else if(event.type == SDL_EVENT_QUIT) quit = true;
    }
    
    if(!SDL_SetRenderDrawColor(renderer, 50, 50, 50, 0)){
      fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
      return 1;
    };
    
    if(!SDL_RenderClear(renderer)){
      fprintf(stderr, "ERROR: Could not clear window %s\n", SDL_GetError());
      return 1;
    };

    struct SDL_FRect start_button = {
      .x = WIDTH/2 - START_BUTTON_LENGTH/2,
      .y = HEIGHT/2 - HEIGHT/4 - START_BUTTON_HEIGHT/2,
      .w = START_BUTTON_LENGTH,
      .h = START_BUTTON_HEIGHT,
    };

    struct SDL_FRect quit_button = {
      .x = WIDTH/2 - QUIT_BUTTON_LENGTH/2,
      .y = HEIGHT/2 + HEIGHT/4 - QUIT_BUTTON_HEIGHT/2,
      .w = QUIT_BUTTON_LENGTH,
      .h = QUIT_BUTTON_HEIGHT,
    };

    if(!SDL_SetRenderDrawColor(renderer, 250, 250, 250, 0)){
      fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
      return 1;
    };
    
    if(!SDL_RenderFillRect(renderer, &start_button)){
      fprintf(stderr, "ERROR: Could not render a start button %s\n", SDL_GetError());
      return 1;
    };

    if(!SDL_RenderFillRect(renderer, &quit_button)){
      fprintf(stderr, "ERROR: Could not render a quit button %s\n", SDL_GetError());
      return 1;
    };

    if(!SDL_RenderPresent(renderer)){
      fprintf(stderr, "ERROR: Could not present rendered object onto the screen %s\n", SDL_GetError());
      return 1;
    };
  }

 start:
  while (!quit){
    LAST = NOW;
    NOW = SDL_GetPerformanceCounter();
    deltaTime = (double)((NOW - LAST)*1000 / (double)SDL_GetPerformanceFrequency());

    while(SDL_PollEvent(&event)){
      if(event.type == SDL_EVENT_QUIT) quit = true;
    }
   
    if(!SDL_SetRenderDrawColor(renderer, 50, 50, 50, 0)){
      fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
      return 1;
    };
    
    if(!SDL_RenderClear(renderer)){
      fprintf(stderr, "ERROR: Could not clear window %s\n", SDL_GetError());
      return 1;
    };
    
    if(!SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255)){
      fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
      return 0;
    };

    ball_x = ball_x + (ball_m_x * deltaTime);
    ball_y = ball_y - (ball_m_y * deltaTime);
    
    if((ball_x + BALL_SIZE >= WIDTH && ball_m_x > 0) || ball_x <= 0 && ball_m_x < 0){
      ball_m_x  = ball_m_x * -1;
    };

    if(ball_y <= 0 && ball_m_y > 0) {
      ball_m_y  = ball_m_y * -1;
    };

    if(ball_y >= HEIGHT){
      goto menu;
    }

    if(ball_y + BALL_SIZE >= padle_y && ball_y <= padle_y + PADLE_SIZE && ball_x + BALL_SIZE >= padle_x && ball_x <= padle_x + PADLE_LENGTH && ball_m_y < 0) {
      ball_m_y = -ball_m_y;
      float temp_ball_m_x = ball_m_x + (padle_x - ball_x)/40;;
      if(temp_ball_m_x > 1.0) temp_ball_m_x = 1.0;
      if(temp_ball_m_x < -1.0) temp_ball_m_x = -1.0;
      ball_m_x = temp_ball_m_x;
    }

    SDL_FRect* blocks = createBlocks();

    for(int i = 0; i < 25; i++) {
      if(ball_y + BALL_SIZE >= blocks[i].y
	 && ball_y <= blocks[i].y + blocks[i].h
	 && ball_x + BALL_SIZE >= blocks[i].x
	 && ball_x <= blocks[i].x + blocks[i].w
	 ){
	ball_m_y  = -ball_m_y;
	exist[i] = true;
      };
    };

    struct SDL_FRect padle = {
      .x = padle_x,
      .y = padle_y,
      .w = PADLE_LENGTH,
      .h = PADLE_SIZE,
    };

    struct SDL_FRect ball = {
      .x = ball_x,
      .y = ball_y,
      .w = BALL_SIZE,
      .h = BALL_SIZE,
    };
      
    if(!SDL_RenderFillRect(renderer, &padle)){
      fprintf(stderr, "ERROR: Could not render a padle %s\n", SDL_GetError());
      return 1;
    };

    if(!SDL_RenderFillRect(renderer, &ball)){
      fprintf(stderr, "ERROR: Could not render a ball %s\n", SDL_GetError());
      return 1;
    };

    for(int i = 0; i < 25; i++) {
      if(!SDL_SetRenderDrawColor(renderer, colors[i%5][0], colors[i%5][1],colors[i%5][2], 0)){
        fprintf(stderr, "ERROR: Could not set draw color  %s\n", SDL_GetError());
        return 1;
      };
          
      if(!SDL_RenderFillRect(renderer, &blocks[i])){
        fprintf(stderr, "ERROR: Could not render boxes %s\n", SDL_GetError());
        return 1;
      }
    }

    free(blocks);
    
    if(!SDL_RenderPresent(renderer)){
      fprintf(stderr, "ERROR: Could not present rendered object onto the screen %s\n", SDL_GetError());
      return 1;
    };
  };
  
  SDL_Quit();
  return 0;
};

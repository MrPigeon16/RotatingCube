#include <SDL2/SDL.h>
#include <SDL2/SDL_log.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <math.h>
#include <stdlib.h>
#include <wchar.h>


#define SIDE_THICKNESS 3
#define WIDTH 1000
#define HEIGTH 800
#define WHITE_COLOR 0xffffffff
#define BLACK_COLOR 0x00000000
#define CUBE_SIDE_LEN 225.0
#define SIDES_AMOUNT 12
#define CUBE_X 400
#define CUBE_Y 300
#define DEG 0.5

int window = 1;

typedef struct
{
    double x0;
    double y0;
    double x1;
    double y1;
    struct Side* next;
}Side;


Side* createSide(int x0, int y0, int x1, int y1)
{
    Side* new_side = (Side*)malloc(sizeof(Side) * 1);
    new_side->x0 = x0;
    new_side->y0 = y0;
    
    new_side->x1 = x1;
    new_side->y1 = y1;

    new_side->next = NULL;
    return new_side;
}

void addSideToCube(Side** head, int x0, int y0, int x1, int y1)
{
    Side* new_side = (Side*)malloc(sizeof(Side) * 1);
    new_side->x0 = x0;
    new_side->y0 = y0;
    new_side->x1 = x1;
    new_side->y1 = y1;
    
    new_side->next = (struct Side*)(*head);
    *head = new_side;

}   


int abs(int number)
{
    return number >= 0 ? number : number * -1;
}


void drawPixel(SDL_Surface* surface, int x, int y)
{
    SDL_Rect pixel = (SDL_Rect){x,y,SIDE_THICKNESS,SIDE_THICKNESS};
    SDL_FillRect(surface, &pixel, WHITE_COLOR);
}


void drawLine(SDL_Surface* surface, int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx - dy;
    int e2;
    while(1)
    {
        drawPixel(surface, x1, y1);
        
        if(x1 == x2 && y1 == y2) break;

        e2 = 2 * err;
        if(e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

Side* createCube(SDL_Surface* surface, int x, int y)
{
    Side* cube = NULL;

    double front_s_x = x - CUBE_SIDE_LEN / 2;
    double front_s_y = y + CUBE_SIDE_LEN / 2;
    
    // Back Squre of the Cube
    addSideToCube(&cube, x, y, x + CUBE_SIDE_LEN, y); 
    addSideToCube(&cube, x, y, x, y + CUBE_SIDE_LEN); 
    addSideToCube(&cube, x + CUBE_SIDE_LEN, y, x + CUBE_SIDE_LEN, y + CUBE_SIDE_LEN); 
    addSideToCube(&cube, x, y + CUBE_SIDE_LEN, x + CUBE_SIDE_LEN, y + CUBE_SIDE_LEN);
    // front Squre of the cube
    addSideToCube(&cube, front_s_x, front_s_y, front_s_x + CUBE_SIDE_LEN, front_s_y); 
    addSideToCube(&cube, front_s_x, front_s_y, front_s_x, front_s_y + CUBE_SIDE_LEN); 
    addSideToCube(&cube, front_s_x + CUBE_SIDE_LEN, front_s_y, front_s_x + CUBE_SIDE_LEN, front_s_y + CUBE_SIDE_LEN); 
    addSideToCube(&cube, front_s_x, front_s_y + CUBE_SIDE_LEN, front_s_x + CUBE_SIDE_LEN, front_s_y + CUBE_SIDE_LEN);   
    // Connetor line bitween the front and back squre
    addSideToCube(&cube, x, y, front_s_x, front_s_y); 
    addSideToCube(&cube, x + CUBE_SIDE_LEN, y + CUBE_SIDE_LEN, front_s_x + CUBE_SIDE_LEN, front_s_y + CUBE_SIDE_LEN); 
    addSideToCube(&cube, x + CUBE_SIDE_LEN, y, front_s_x + CUBE_SIDE_LEN, front_s_y); 
    addSideToCube(&cube, x, y + CUBE_SIDE_LEN, front_s_x , front_s_y + CUBE_SIDE_LEN);
    
    return cube;
}

void printCube(SDL_Surface* surface, Side* cube)
{
    
    SDL_Rect rect = (SDL_Rect){0,0,WIDTH,HEIGTH};
    SDL_FillRect(surface, &rect, BLACK_COLOR);

    Side* temp = cube;
    while(temp != NULL)
    {
        //SDL_Log("%f %f %f %f",temp->x0, temp->y0, temp->x1, temp->y1);
        drawLine(surface,temp->x0, temp->y0, temp->x1, temp->y1);
        temp = (Side*)temp->next;
    }
}

void freeCube(Side* head)
{

    Side* curr = head;
    Side* next_node = NULL;
    while (curr != next_node)
    {
        next_node = curr;
        free(curr);
        curr = next_node;
    }
}

void rotateCube(SDL_Surface* surface, Side* cube)
{
    Side* temp = cube;
    double rads = DEG * (M_PI / 180.0);
    double origin_center_x = CUBE_X + (CUBE_SIDE_LEN / 2);
    double origin_center_y = CUBE_Y + (CUBE_SIDE_LEN / 2);

    while (temp)
    {
        double x, y;
        
        x = temp->x0 - origin_center_x;
        y = temp->y0 - origin_center_y;

        temp->x0 = origin_center_x + (x * cos(rads) - y * sin(rads));
        temp->y0 = origin_center_y + (x * sin(rads) + y * cos(rads));

        
        x = temp->x1 - origin_center_x;
        y = temp->y1 - origin_center_y;

        temp->x1 = origin_center_x + (x * cos(rads) - y * sin(rads));
        temp->y1 = origin_center_y + (x * sin(rads) + y * cos(rads));

        temp = (Side*)temp->next;
    }
}

void handle_input()
{
    SDL_Event e;
    //close the window
    while(SDL_PollEvent(&e))
    {
        if(e.type == SDL_QUIT)
        {
                window = 0;
        }    
    }
}

int main(void)
{
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* cube_window = SDL_CreateWindow(
        "Rotating cube",
        SDL_WINDOWPOS_CENTERED, 
        SDL_WINDOWPOS_CENTERED, 
        WIDTH, 
        HEIGTH, 
        0);
    Side* cube = NULL;
    SDL_Surface* surface = SDL_GetWindowSurface(cube_window);
    
    cube = createCube(surface, CUBE_X, CUBE_Y);
    printCube(surface, cube);
    //rotateCube(surface, cube);
    //SDL_UpdateWindowSurface(cube_window);
    
    while(window)
    {
        handle_input();
        SDL_UpdateWindowSurface(cube_window);
        rotateCube(surface, cube);
        printCube(surface, cube);
        SDL_Delay(20);
    }
    freeCube(cube);
    //SDL_Delay(2000);
    return 0;
}

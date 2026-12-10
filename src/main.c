#include "la.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>


#define LIGHT_BLUE       CLITERAL(Color){ 216,236,255,255 }    
#define LIGHT_RED        CLITERAL(Color){ 247,123,131,1 }      

const int SCREEN_WIDTH = 1000;
const int SCREEN_HEIGHT = 600;
const int MID_SCREEN_WIDTH = SCREEN_WIDTH/2;
const int GROUND = SCREEN_HEIGHT - (20 * SCREEN_HEIGHT)/100;
const int BAR_WIDTH = (40*SCREEN_WIDTH)/100;
const int BAR_HEIGHT = 50;

typedef enum{
    J1,
    J2,
    }Tag;

typedef struct{
    Color base_color;
    Color damaged_color;
    Tag tag;
    V2i coords;
}HealthBar;


typedef enum{
    NEUTRE = 5,
    HAUTG = 7,
    HAUT = 8,
    HAUTD = 9,
    DROIT = 6,
    BASD = 3,
    BAS = 2,
    BASG = 1,
    GAUCHE = 4,
}Direction;

typedef enum{
    NONE,
    POING,
    PIED,
    GPOING,
    GPIED,
} Coup;

typedef struct {
    Direction direction;
    Coup coup;
}Input;


typedef struct {
    Input array[8];
    size_t size;
    char name[256];
}CoupSpecial;

typedef struct {
    CoupSpecial array[256];
    size_t size;
}Moveset;


typedef struct{
    Input array[120];
    size_t start;    
    size_t end;
}Ring;


typedef struct {
    char name[256];
    int max_health;
    Moveset moveset;
}Character;

typedef struct {
    char name[256];
    Character character;
    int health;
    V2i coords;
    Ring ring;
    Tag tag;
}Player;

Ring create_ring(){
    Ring ring;
    ring.start = 0;
    ring.end = 0;
    return ring;
}

HealthBar create_health_bar(Player player){
    HealthBar health_bar;
    health_bar.tag = player.tag;

    const int MARGIN = 10;
    if(player.tag == J1){
        health_bar.coords.x = MARGIN;
        health_bar.coords.y = MARGIN;
        health_bar.base_color = BLUE;
        health_bar.damaged_color = LIGHT_BLUE;
    }else{
        health_bar.coords.x = SCREEN_WIDTH - MARGIN - BAR_WIDTH;
        health_bar.coords.y = MARGIN;
        health_bar.base_color = RED;
        health_bar.damaged_color = LIGHT_RED;
        
    }
    return health_bar;
}

Player create_player(Tag tag,const char* name,Character selected_character,V2i spawn_coords){
    Player player;
    strcpy(player.name,name);
    player.ring = create_ring();
    player.character = selected_character;
    player.health = player.character.max_health;
    player.coords.x = spawn_coords.x;
    player.coords.y = spawn_coords.y;
    player.tag = tag;
    return player;
}

size_t get_diff(Ring ring){
    if(ring.end >= ring.start){
        return ring.end - ring.start;
    }else{
        return (ring.end+120)-ring.start;
    }
}
void ring_offset(Ring *ring){
    size_t diff = get_diff(*ring);    
    if(diff >= 60){
        ring->start = (ring->start+1)%120;
    }
    ring->end = (ring->end+1)%120;
}
Input create_input(Direction direction,Coup coup){
    Input input;
    input.direction = direction;
    input.coup = coup;
    return input;
} 

void add_input(Ring *ring,Input input){
    ring->array[ring->end] = input;
    ring_offset(ring);
}


const Input NO_INPUT= {.direction = NEUTRE,.coup=NONE};

Input get_pressed_input(int pressed){
    switch(pressed){
        case KEY_ONE:
            printf("BASG\n");
            return create_input(BASG,NONE);
        case KEY_TWO:
            printf("BAS\n");
            return create_input(BAS,NONE);
        case KEY_THREE:
            printf("BASD\n");
            return create_input(BASD,NONE);
        case KEY_FOUR:
            printf("GAUCHE\n");
            return create_input(GAUCHE,NONE);
        case KEY_FIVE:
            printf("NEUTRE\n");
            return create_input(NEUTRE,NONE);
        case KEY_SIX:
            printf("DROIT\n");
            return create_input(DROIT,NONE);
        case KEY_SEVEN:
            printf("HAUTG\n");
            return create_input(HAUTG,NONE);
        case KEY_EIGHT:
            printf("HAUT\n");
            return create_input(HAUT,NONE);
        case KEY_NINE:
            printf("HAUTD\n");
            return create_input(HAUTD,NONE);
        case KEY_A:
            printf("POING\n");
            return create_input(NEUTRE,POING);
        case KEY_Z:
            printf("GPOING\n");
            return create_input(NEUTRE,GPOING);
        case KEY_E:
            printf("PIED\n");
            return create_input(NEUTRE,PIED);
        case KEY_R:
            printf("GPIED\n");
            return create_input(NEUTRE,GPIED);
        default:
            return NO_INPUT;
    }

}

// crée les CoupSpecial
// CHARACTER RYU
const CoupSpecial HADOKEN = {
    .array = {
        {BAS,NONE},
        {BASD,NONE},
        {DROIT,NONE},
        {NEUTRE,POING}
    },
    .size = 4,
    .name = "Haadoken!" 
};

const CoupSpecial SHORYUKEN = {
    .array = {
        {DROIT,NONE},
        {BAS,NONE},
        {BASD,NONE},
        {NEUTRE,POING}

    },
    .size = 4,
    .name = "Shooryuken!" 
};

const CoupSpecial TATSUMAKI= {
    .array = {
        {BAS,NONE},
        {BASG,NONE},
        {GAUCHE,NONE},
        {NEUTRE,PIED}
    },
    .size = 4,
    .name = "Tatsumaki Senpukyakui!" 
};
// CHARACTER ..

// crée les Moveset
const Moveset RYU_MOVESET = {
    .array = {
        HADOKEN,
        SHORYUKEN,
        TATSUMAKI
    },
    .size = 3
}; 

// crée les Character
const Character RYU = {
    .name = "Ryu",
    .max_health = 1000,
    .moveset = RYU_MOVESET,
};

Input get_input(Ring ring,size_t i){
    return ring.array[i+ring.start%120];
}

void print_ring(Ring ring){
    size_t diff=get_diff(ring);
    for(size_t i=0;i<diff;i++){
        printf("{%d,%d} ",get_input(ring,i).direction,get_input(ring,i).coup);
    }    
    printf("\n");
}
int compare_input(Input i1,Input i2){
    return i1.coup == i2.coup && i1.direction == i2.direction;
}

int interpretator(Ring ring,CoupSpecial coup_special){
    int j = coup_special.size-1;
    size_t diff=get_diff(ring);
    for(size_t i=diff-1;i<diff;i--){
        Input current_input = get_input(ring,i);
        if(compare_input(current_input,coup_special.array[j])){
            if(j==0){
                return 1;
            }
            j--;
        }else if(compare_input(current_input, NO_INPUT)&& i<diff-1){
            continue;
        }else{
            break;
        }

    }  
    return 0;  
}


int  find_coup_special(Ring ring,Moveset moveset){
    int finded = 0;
    for(size_t i = 0;i < moveset.size;i++){
        finded = interpretator(ring,moveset.array[i]);
        if(finded == 1){
            return i;
        }
    }
    return -1;
}

const int PLAYER_WIDTH = 50; 
const int PLAYER_HEIGHT = 80;
void draw_player(Player player,Color color){
    DrawRectangle(player.coords.x-PLAYER_WIDTH/2,player.coords.y-PLAYER_HEIGHT/2,PLAYER_WIDTH,PLAYER_HEIGHT,color);
    DrawRectangle(player.coords.x,player.coords.y,1,1,WHITE);
}

void draw_health_bar(HealthBar health_bar){
    const int PADDING = 3;

    DrawRectangle(health_bar.coords.x, health_bar.coords.y,BAR_WIDTH, BAR_HEIGHT, WHITE);
    DrawRectangle(health_bar.coords.x + PADDING, health_bar.coords.y + PADDING,BAR_WIDTH - 2*PADDING, BAR_HEIGHT -2*PADDING, health_bar.base_color);
}

const int BASE_DISTANCE_BETWEEN_PLAYER = 100;
const V2i SPAWN_COORDS_J1 = {
    .x = MID_SCREEN_WIDTH - BASE_DISTANCE_BETWEEN_PLAYER,
    .y = GROUND - PLAYER_HEIGHT/2
};

const V2i SPAWN_COORDS_J2 = {
    .x =  MID_SCREEN_WIDTH + BASE_DISTANCE_BETWEEN_PLAYER,
    .y = GROUND - PLAYER_HEIGHT/2
};


int main(){
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "[AoF]Art of Fighting");
    Player player1 = create_player(J1,"J1",RYU,SPAWN_COORDS_J1);
    Player player2 = create_player(J2,"J2",RYU,SPAWN_COORDS_J2);
    HealthBar health_bar1 = create_health_bar(player1);
    HealthBar health_bar2 = create_health_bar(player2);

    //SetTargetFPS(60);  

    while(!WindowShouldClose()){
        int key_pressed = GetKeyPressed();
        Input input = get_pressed_input(key_pressed);
        add_input(&player1.ring,input);
        int id_coup_special = find_coup_special(player1.ring,player1.character.moveset);
        if(id_coup_special > -1){
            printf("%s\n",player1.character.moveset.array[id_coup_special].name);
        }



        BeginDrawing();
        ClearBackground(BLACK);

        draw_health_bar(health_bar1);
        draw_health_bar(health_bar2);
        
        draw_player(player1,BLUE);
        draw_player(player2,RED);
        DrawLine(1,GROUND,SCREEN_WIDTH,GROUND, WHITE);
        EndDrawing();
    }
    CloseWindow();  
    return 0;
}

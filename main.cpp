#include <raylib.h>

using namespace std;

int score_cpu=0;
int score_player=0;

class Ball{
public:
    float x, y;
    int radius;
    int speedx, speedy;
    
    void Reset(){
        x=GetScreenWidth()/2;
        y=GetScreenHeight()/2;
        int choice1[2]={-1,1};
        int choice2[2]={-1,1};
        speedx*=choice1[GetRandomValue(0,1)];
        speedy*=choice2[GetRandomValue(0,1)];
    }

    void Draw(){
        DrawCircle(x, y, radius, WHITE);
    }
    void update(){
        x+=speedx;
        y+=speedy;
        if(y+radius>=GetScreenHeight() || y-radius<=0){
            speedy*=-1;
        }
        if(x+radius>=GetScreenWidth()){
            score_player++;
            Reset();
        }
        if(x-radius<=0){
            score_cpu++;
            Reset();
        }
    }

    
};

class Padlle{
    public:
        float x,y;
        float width,height;
        int speed;
    void Draw(){
        DrawRectangle(x,y,width,height,WHITE);
    }
    void movedown(){
        if(y+height+10<GetScreenHeight()){
            y+=speed;
        }
    }
    void moveup(){
        if(y>10){
            y-=speed;
        }
    }
};

Ball ball;
Padlle player;

class CPU{
    public:
        float x,y;
        float width,height;
        int speed;
    void Draw(){
        DrawRectangle(x,y,width,height,WHITE);
    }
    void Move(){
        if(y+height/2>ball.y){
            y-=speed;
        }
        if(y+height/2<=ball.y){
            y+=speed;
        }
    }
};

CPU cpu;

int main(){
    const int width = 1400;
    const int height = 800;
    InitWindow(width, height, "ping pong");
    SetTargetFPS(60);
    ball.radius=20;
    ball.x=width/2;
    ball.y=height/2;
    ball.speedx=7;
    ball.speedy=7;

    player.width=25;
    player.height=100;
    player.x=10;
    player.y=height/2-player.height/2;
    player.speed=6;

    cpu.width=25;
    cpu.height=100;
    cpu.x=width-cpu.width-10;
    cpu.y=height/2-player.height/2;
    cpu.speed=6;

    // game loop
    while (WindowShouldClose() == false){
        // 1. Event
        if(IsKeyDown(KEY_S)){
            player.movedown();
        }
        if(IsKeyDown(KEY_W)){
            player.moveup();
        }
        cpu.Move();
        // 2. Collisions

        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{player.x,player.y,player.width,player.height})){
            ball.speedx*=-1;
        }
        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{cpu.x,cpu.y,cpu.width,cpu.height})){
            ball.speedx*=-1;
        }

        // 3. Update
        ball.update();
        player.Draw();
        cpu.Draw();

        // 4. Draw
        BeginDrawing();
        ClearBackground(BLACK);
        DrawLine(width/2,0,width/2,height,WHITE);
        ball.Draw();
        DrawText(TextFormat("%i",score_player),width/4-20,20,80,WHITE);
        DrawText(TextFormat("%i",score_cpu),width/2+width/4,20,80,WHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

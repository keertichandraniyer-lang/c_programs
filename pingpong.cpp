#include <raylib.h>
const int width =1280;
const int height =800;
int player_score=0;
int cpu_score=0;
class Ball{
    public:
    float x,y;
    int speed_x,speed_y;
    int radius;
    void Draw(){
        DrawCircle(x,y,radius,WHITE);
    }
    void update(){
        x+=speed_x;
        y+=speed_y;
        if(y+radius>=height || y-radius<=0){
            speed_y*=-1;
        }
        if(x+radius>=width){
            x=width/2;
            y=height/2;
            cpu_score++;
        }
        else if(x-radius<=0){
            x=width/2;
            y=height/2;
            player_score++;
        }
    }

};
class Paddle{
    public:
    float x,y;
    float w,h;
    int speed;
    void Draw(){
        DrawRectangle(x,y,w,h,WHITE);
    }
    void update(){
        if(IsKeyDown(KEY_UP)){
            y-=speed;
        }
        else if(IsKeyDown(KEY_DOWN)){
            y+=speed;
        }
        if(y<=0){
            y=0;   
        }
        else if(y+h>=height){
            y=height-h;
        }
    }
};
class Cpupaddle :public Paddle{
    public:
    void update(int ball_y){
        if(y+h/2<=ball_y){
            y+=speed;
        }
        else if(y+h/2>ball_y){
            y-=speed;
        }
        if(y<=0){
            y=0;   
        }
        else if(y+h>=height){
            y=height-h;
        }
    }

};
int main(){
   
    Ball ball;
    Paddle player;
    Cpupaddle cpu;
    ball.x = width/2;
    ball.y = height/2;
    ball.radius=20;
    ball.speed_x = 4;
    ball.speed_y = 4;
    player.w=20;
    player.h=120;
    player.x=width-30;
    player.y=height/2-player.h/2;
    player.speed=10;
    cpu.w=20;
    cpu.h=120;
    cpu.x=10;
    cpu.y=height/2-cpu.h/2;
    cpu.speed=10;

    InitWindow(width,height,"Ping Pong");
    SetTargetFPS(60);
    while(!WindowShouldClose()){
        ball.update();
        player.update();
        cpu.update(ball.y);

        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{player.x,player.y,player.w,player.h})){
            ball.speed_x*=-1;
            player_score++;
        }
        if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.radius,Rectangle{cpu.x,cpu.y,cpu.w,cpu.h})){
            ball.speed_x*=-1;
            cpu_score++;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        ball.Draw();
        player.Draw();
        cpu.Draw();
        DrawLine(width/2,0,width/2,height,WHITE);
        DrawText(TextFormat("%i",cpu_score),width/4-20,20,80,WHITE);
        DrawText(TextFormat("%i",player_score),3*width/4-20,20,80,WHITE);
        EndDrawing();
    }
    CloseWindow();

}
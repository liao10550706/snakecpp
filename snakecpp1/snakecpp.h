#include <easyx.h>
#include <graphics.h>
#include <queue>

#define WIDTH 100//边界宽度
#define HEIGHT 100//边界高度
#define BLOCKSIZE 10//一个方块的边长

//声明结构体
struct block
{
	int x;//该方块的x坐标
	int y;//该方块的y坐标
};

class Snake 
{
public:

	//bool check_wall();
	//bool check_self();
	//bool check_food();

	void set_direction(int dir);//设置蛇的方向
	void draw_snake();
	void setup_snake();
	struct block move_snake();
	void eat_food();
	int check_food(block position);
	int check_self(block position);
private:
	std::vector<struct block>snake;//贪吃蛇的所有体节
	int snake_direction = 1;//蛇的前进方向，向左（1），向上（2），向右（3），向下（4）
	int save_direction = 1;//记录上一次移动后蛇的方向
};

class Food
{
public:
	void draw_food();
	block create_food();
	int check_snack(block snake_position);
private:
	struct block food;//食物
};

class Game
{
public:
	//Game();
	void run();
private:
	int game_condition = 1;//游戏状态，开始界面（1），游戏运行（2），结束界面（3）
	int score;//分数
	Snake snake;
	Food food;
private:
	void setup_game();
	void game_start();
	void run_game();
	//void game_over();
	void draw_game();
	void game_logic();
	void refresh_food();
};


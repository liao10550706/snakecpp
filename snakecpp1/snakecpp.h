#pragma once

#include <easyx.h>
#include <graphics.h>
#include <queue>

namespace snakecpp
{

	constexpr int WIDTH = 100;      //边界宽度
	constexpr int HEIGHT = 100;     //边界高度
	constexpr int BLOCKSIZE = 10;   //一个方块的边长
	
	//声明结构体
	struct Block
	{
		int x;//该方块的x坐标
		int y;//该方块的y坐标
	};

	class Snake
	{
	public:
		void set_direction(int dir);//设置蛇的方向
		void draw_snake();//绘制蛇
		void setup_snake();//初始化蛇的位置
		struct Block move_snake();//移动蛇，返回蛇头位置
		void eat_food();//吃食物，蛇加长一截
		int check_food(Block position);//检测蛇上是否生成了食物
		int check_self();//检测蛇是否碰到自己
		int check_wall();//检测蛇是否碰到边界
	private:
		std::vector<struct Block>snake;//贪吃蛇的所有体节
		int snake_direction = 1;//蛇的前进方向，向左（1），向上（2），向右（3），向下（4）
		int save_direction = 1;//记录上一次移动后蛇的方向
	};

	class Food
	{
	public:
		virtual void draw_food();//绘制食物
		virtual int get_score_value() const { return 2; }//食物分值默认为1
		Block create_food();//生成食物，返回食物位置
		int check_snack(Block snake_position);//检测食物是否被吃
	protected:
		struct Block food;//食物
	};

	class NormalFood : public Food
	{
	public:
		void draw_food() override;//绘制普通食物
	protected:
		int food_value = 1;//普通食物的分值
	};

	class SpecialFood : public Food
	{
	public:
		void draw_food() override;//绘制特殊食物
		int get_score_value() const override { return 10; }//特殊食物分值为10
	protected:
		int food_value = 5;//特殊食物的分值
	};

	class Game
	{
	public:
		void run();
	private:
		int game_condition = 1;//游戏状态，开始界面（1），游戏运行（2），结束界面（3）
		int score = 0;//分数
		Snake snake;
		std::unique_ptr<Food> food;
	private:
		void setup_game();//初始化游戏
		void game_start();//开始游戏
		void run_game();//运行游戏
		void game_over();//游戏结束
		void draw_game();//绘制游戏
		void game_logic();//更新游戏逻辑
		void refresh_food();//刷新食物位置
	};
}

#include <iostream>
#include "snakecpp.h"

using namespace std;

int main()
{
	initgraph(600, 600);//创建窗口
	srand(time(NULL));//生成随机数种子
	Game game = Game();
	game.run();
}

void Game::run() 
{
	//跟据游戏状态调用不同的函数
	while (1)
	{
		switch (game_condition)
		{
		case 1:
			game_start();
			break;
		case 2:
			run_game();
			break;
		case 3:
			//game_over();
			break;
		}
	}
}

/**************************************************************************
函数名称: // 初始化游戏
描述: // 使各项变量初始化，将贪吃蛇放在边框正中央
被本函数调用函数清单: //
调用本函数函数清单: //
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::setup_game()
{
	//Snake snake = Snake();
	//Food food = Food();
	score = 0;//分数初始化
	snake.setup_snake();//初始化蛇的位置
	refresh_food();//初始化食物的位置
}

void Game::refresh_food() 
{
	block food_position = food.create_food();
	if (snake.check_food(food_position)) 
	{
		refresh_food();
	}
}

/**************************************************************************
函数名称: // 开始游戏
描述: // 显示开始游戏界面，包括游戏标题，“开始游戏”与“退出游戏“按钮
被本函数调用函数清单: //
调用本函数函数清单: //
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::game_start() 
{
	//清空窗口
	cleardevice();

	settextstyle(22, 0, _T("微软雅黑"));//设置字体
	settextcolor(WHITE);//设置字体颜色

	//标题
	outtextxy(270, 50, _T("贪吃蛇"));

	//开始游戏按钮
	setlinecolor(WHITE);
	setfillcolor(BLACK);
	fillrectangle(200, 100, 400, 200);
	outtextxy(270, 140, _T("开始游戏"));

	//结束游戏按钮
	setlinecolor(WHITE);
	setfillcolor(BLACK);
	fillrectangle(200, 300, 400, 400);
	outtextxy(270, 340, _T("结束游戏"));

	//报错信息显示
	clock_t error_time;//报错时间
	int show_error = 0;//是否显示报错

	//检测鼠标点击
	ExMessage msg;
	while (game_condition == 1)//当游戏状态为“开始游戏”时执行该循环
	{
		if (peekmessage(&msg, EM_MOUSE))
		{
			switch (msg.message)
			{
			case WM_LBUTTONDOWN:
				if (msg.x >= 200 && msg.x <= 400 && msg.y >= 100 && msg.y <= 200)
				{
					game_condition = 2;//设置游戏状态为“开始游戏”
					return;
				}
				if (msg.x >= 200 && msg.x <= 400 && msg.y >= 300 && msg.y <= 400)
				{
					exit(0);//退出游戏
				}
				else
				{
					settextcolor(RED);//设置字体颜色
					outtextxy(200, 420, _T("无效输入！请左键点击按钮"));

					error_time = clock();//记录报错时间
					show_error = 1;
				}
				break;
			}
		}

		if (show_error == 1)//如果显示了报错信息
		{
			clock_t current_time = clock();
			if (current_time - error_time > CLOCKS_PER_SEC / 2)//报错信息是否显示超过0.5秒
			{
				//如果是，就用背景色覆盖它
				setlinecolor(BLACK);
				setfillcolor(BLACK);
				fillrectangle(200, 420, 450, 440);

				show_error = 0;
			}
		}
	}
}

/**************************************************************************
函数名称: // 运行游戏
描述: // 运行游戏，并检测键盘输入
被本函数调用函数清单: //
调用本函数函数清单: //
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::run_game()
{
	//设置计时器
	clock_t current_timer = clock();//当前的程序运行时间
	clock_t save_timer = clock(); //记录中的程序运行时间

	//初始化游戏
	setup_game();
	draw_game();

	while (game_condition == 2)//当游戏状态为“运行游戏”时执行该循环
	{
		//程序每运行一段时间，就更新一次游戏逻辑，并重绘游戏
		current_timer = clock();
		if (current_timer - save_timer > CLOCKS_PER_SEC / 2) //当前时间与上次更新的时间相差超过0.5秒时
		{
			game_logic();
			draw_game();
			save_timer = current_timer;//记录本次更新的时间
		}

		//获取键盘输入
		ExMessage msg;
		if (peekmessage(&msg, EM_KEY))
		{
			switch (msg.message)
			{
			case WM_KEYDOWN:
				switch (msg.vkcode)
				{
				case 'W':
				case VK_UP:
					snake.set_direction(2);
					break;
				case 'A':
				case VK_LEFT:
					snake.set_direction(1);
					break;
				case 'S':
				case VK_DOWN:
					snake.set_direction(4);
					break;
				case 'D':
				case VK_RIGHT:
					snake.set_direction(3);
					break;
				default:
					settextcolor(RED);//设置字体颜色
					outtextxy(150, 420, _T("无效输入！请使用WASD或方向键"));
					break;
				}
			}
		}
		Sleep(10);//微小延迟
	}
}

void Game::draw_game() 
{
	//开始批量绘图
	BeginBatchDraw();

	//以下任何绘图操作都将暂时不输出到绘图窗口上
	//清空窗口
	cleardevice();

	//绘制边框
	setlinecolor(WHITE);
	setfillcolor(BLACK);
	fillrectangle(100, 100, WIDTH + 100, HEIGHT + 100);

	//输出得分
	settextcolor(WHITE);//设置字体颜色
	TCHAR str_score[555];
	swprintf_s(str_score, _T("当前得分：%d"), score);
	outtextxy(10, 60, str_score);

	//绘制食物
	food.draw_food();

	//绘制蛇
	snake.draw_snake();

	//结束批量绘图
	EndBatchDraw();
}

void Game::game_logic() 
{
	//如果蛇在移动后，蛇头与食物重合，就执行吃食物
	block snake_head;
	snake_head = snake.move_snake();
	if (food.check_snack(snake_head))
	{
		snake.eat_food();
		refresh_food();
		score++;//加分
	}
	if (snake.check_self(snake_head)) 
	{

	}

}

void Snake::set_direction(int dir)
{
	if (dir - save_direction != 2 && dir - save_direction != -2) 
	{
		snake_direction = dir;

	}
	
}

struct block Snake::move_snake()
{
	//移动蛇身
	int i;
	for (i = snake.size() - 1; i > 0; i--)//从蛇尾开始到蛇头后面一个体节
	{
		//将这个体节的xy坐标修改为前一个体节的xy坐标，使体节依次向前移动
		snake[i].x = snake[i - 1].x;
		snake[i].y = snake[i - 1].y;
	}

	//移动蛇头
	save_direction = snake_direction;//记录蛇的方向
	switch (snake_direction)
	{
	case 1:
		snake[0].x = snake[0].x - BLOCKSIZE;
		break;
	case 2:
		snake[0].y = snake[0].y - BLOCKSIZE;
		break;
	case 3:
		snake[0].x = snake[0].x + BLOCKSIZE;
		break;
	case 4:
		snake[0].y = snake[0].y + BLOCKSIZE;
		break;
	}

	//返回蛇头坐标
	return snake[0];
}

void Snake::setup_snake() 
{
	//清空数组
	snake.clear();

	snake_direction = 1;//蛇的前进方向，向左（1），向上（2），向右（3），向下（4）
	save_direction = 1;//记录上一次移动后蛇的方向

	//蛇位置初始化
	snake.push_back({ (WIDTH / 2 / BLOCKSIZE) * BLOCKSIZE + 100, (HEIGHT / 2 / BLOCKSIZE) * BLOCKSIZE + 100 });
	snake.push_back({ snake[0].x + BLOCKSIZE , snake[0].y });
	snake.push_back({ snake[0].x + 2 * BLOCKSIZE , snake[0].y });
}


void Snake::draw_snake() 
{
	//绘制蛇头
	setlinecolor(GREEN);
	setfillcolor(GREEN);
	fillrectangle(snake[0].x, snake[0].y, snake[0].x + BLOCKSIZE, snake[0].y + BLOCKSIZE);

	//绘制蛇身
	setlinecolor(GREEN);
	setfillcolor(GREEN);
	int i;
	for (i = 1; i < snake.size(); i++)
	{
		fillrectangle(snake[i].x, snake[i].y, snake[i].x + BLOCKSIZE, snake[i].y + BLOCKSIZE);
	}
}

void Snake::eat_food() 
{
	//蛇加长一截
	snake.push_back(snake.back());
}

int Snake::check_food(block position) 
{
	int i;
	for (i = 0; i < snake.size(); i++)
	{
		//如果蛇与食物重合，就重新生成食物
		if (position.x == snake[i].x && position.y == snake[i].y)
		{
			return 1;
		}
	}
	return 0;
}

int Snake::check_self(block position)
{
	int i;
	for (i = 1; i < snake.size(); i++)
	{
		//如果蛇头与蛇身重合，就返回1（发生碰撞）
		if (position.x == snake[i].x && position.y == snake[i].y)
		{
			return 1;
		}
	}
	return 0;
}

int Food::check_snack(block snake_position) 
{
	//如果蛇头与食物重合，就返回1
	if (food.x == snake_position.x && food.y == snake_position.y) 
	{
		return 1;
	}

	//未重合，返回0
	else 
	{
		return 0;
	}
}

block Food::create_food()
{
	//在边框内的随机位置生成食物
	food.x = (rand() % (WIDTH / BLOCKSIZE - 1) + 10) * BLOCKSIZE;//随机x坐标
	food.y = (rand() % (HEIGHT / BLOCKSIZE - 1) + 10) * BLOCKSIZE;//随机y坐标

	return food;
}

void Food::draw_food() 
{
	//绘制食物
	setlinecolor(YELLOW);
	setfillcolor(YELLOW);
	fillrectangle(food.x, food.y, food.x + BLOCKSIZE, food.y + BLOCKSIZE);
}
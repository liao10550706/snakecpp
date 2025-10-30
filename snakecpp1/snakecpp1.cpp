#include <iostream>
#include "snakecpp.h"

using namespace snakecpp;

int main()
{
	initgraph(600, 600);//创建窗口
	srand(time(NULL));//生成随机数种子
	Game game;
	game.run();
}

/**************************************************************************
函数名称: // 运行
描述: // 包括整个游戏，决定游戏当前是哪一个状态
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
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
			game_over();
			break;
		}
	}
}

/**************************************************************************
函数名称: // 初始化游戏
描述: // 使各项变量初始化，将贪吃蛇放在边框正中央
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::setup_game()
{
	score = 0;//分数初始化
	snake.setup_snake();//初始化蛇的位置
	refresh_food();//初始化食物的位置
}

/**************************************************************************
函数名称: // 刷新食物
描述: // 随机生成新的食物位置与类型
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::refresh_food() 
{
	// 先删除旧食物
	food.reset();
	
	//随机生成食物类型
	int random = rand() % 10;
	if (random <= 7) 
	{
		food = std::make_unique<NormalFood>();
	}
	else
	{
		food = std::make_unique<SpecialFood>();
	}
	//生成食物位置，检测是否生成在蛇上
	Block food_position = food->create_food();
	if (snake.check_food(food_position)) 
	{
		refresh_food();
	}
}

/**************************************************************************
函数名称: // 开始游戏
描述: // 显示开始游戏界面，包括游戏标题，“开始游戏”与“退出游戏“按钮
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

/**************************************************************************
函数名称: // 游戏结束
描述: // 显示游戏结束界面，“再次尝试”与“退出游戏“按钮，显示game over并输出得分
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::game_over()
{
	//清空窗口
	cleardevice();

	settextstyle(22, 0, _T("微软雅黑"));//设置字体
	settextcolor(RED);//设置字体颜色

	//标题
	outtextxy(250, 50, _T("GAME OVER"));
	settextcolor(WHITE);//设置字体颜色

	//输出最终得分
	TCHAR str_score[555];
	swprintf_s(str_score, _T("得分：%d"), score);
	outtextxy(260, 70, str_score);

	//开始游戏按钮
	setlinecolor(WHITE);
	setfillcolor(BLACK);
	fillrectangle(200, 100, 400, 200);
	outtextxy(270, 140, _T("再次尝试"));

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
	while (game_condition == 3)//当游戏状态为“结束界面”时执行该循环
	{
		if (peekmessage(&msg, EM_MOUSE))
		{
			switch (msg.message)
			{
			case WM_LBUTTONDOWN:
				if (msg.x >= 200 && msg.x <= 400 && msg.y >= 100 && msg.y <= 200)
				{
					game_condition = 2;//设置游戏状态为“游戏运行”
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
函数名称: // 绘制游戏
描述: // 绘制游戏画面
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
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
	food->draw_food();

	//绘制蛇
	snake.draw_snake();

	//结束批量绘图
	EndBatchDraw();
}

/**************************************************************************
函数名称: // 更新游戏逻辑
描述: // 更新游戏逻辑，包括蛇移动，吃食物，检测碰撞等
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Game::game_logic() 
{
	//如果蛇在移动后，蛇头与食物重合，就执行吃食物
	Block snake_head;
	snake_head = snake.move_snake();
	if (food->check_snack(snake_head))
	{
		snake.eat_food();
		score = score + food->get_score_value();//加分
		refresh_food();//刷新食物位置
	}

	//如果蛇在移动后，蛇头与蛇身重合,或者撞到边界，就结束游戏
	if (snake.check_self() || snake.check_wall())
	{
		game_condition = 3;//设置游戏状态为“游戏结束”
		return;
	}

}

/**************************************************************************
函数名称: // 设置蛇的方向
描述: // 设置蛇新的前进方向
输入参数说明：// int dir：新的方向
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Snake::set_direction(int dir)
{
	if (dir - save_direction != 2 && dir - save_direction != -2) 
	{
		snake_direction = dir;
	}
	
}

/**************************************************************************
函数名称: // 蛇移动
描述: // 使蛇头向当前方向移动一个单位，蛇身跟随蛇头移动
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// snake[0]：蛇头坐标
其它说明: //
**************************************************************************/
struct Block Snake::move_snake()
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

/**************************************************************************
函数名称: // 初始化蛇
描述: // 初始化蛇的位置，前进方向
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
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

/**************************************************************************
函数名称: // 绘制蛇
描述: // 绘制蛇头与蛇身
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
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

/**************************************************************************
函数名称: // 蛇吃食物
描述: // 吃到食物后，蛇加长
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Snake::eat_food() 
{
	//蛇加长一截
	snake.push_back(snake.back());
}

/**************************************************************************
函数名称: // 检测食物
描述: // 检测蛇上是否生成了食物
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 1：生成在蛇上，0：未生成在蛇上
其它说明: //
**************************************************************************/
int Snake::check_food(Block position) 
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

/**************************************************************************
函数名称: // 检测自己
描述: // 检测蛇是否撞到自己
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 1：发生碰撞，0：未碰撞
其它说明: //
**************************************************************************/
int Snake::check_self()
{
	int i;
	for (i = 1; i < snake.size(); i++)
	{
		//如果蛇头与蛇身重合，就返回1（发生碰撞）
		if (snake[0].x == snake[i].x && snake[0].y == snake[i].y)
		{
			return 1;
		}
	}
	return 0;
}

/**************************************************************************
函数名称: // 检测边界
描述: // 检测蛇上是否撞到边界
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 1：发生碰撞，0：未碰撞
其它说明: //
**************************************************************************/
int Snake::check_wall() 
{
	//如果蛇头超出边界，就返回1（发生碰撞）
	if (snake[0].x < 100 || snake[0].x >= 100 + WIDTH
		|| snake[0].y < 100 || snake[0].y >= 100 + HEIGHT)
	{
		return 1;
	}

	//如果未超出边界，返回0
	else 
	{
		return 0;
	}
}

/**************************************************************************
函数名称: // 检测蛇
描述: // 检测蛇头是否接触到食物
输入参数说明：// Block snake_position：蛇头坐标
输出参数说明：// 无输出参数
返回值说明：// 1：吃到食物，0：未吃到食物
其它说明: //
**************************************************************************/
int Food::check_snack(Block snake_position) 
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

/**************************************************************************
函数名称: // 生成食物
描述: // 在边框内的随机位置生成食物
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// food：食物坐标
其它说明: //
**************************************************************************/
Block Food::create_food()
{
	//在边框内的随机位置生成食物
	food.x = (rand() % (WIDTH / BLOCKSIZE - 1) + 10) * BLOCKSIZE;//随机x坐标
	food.y = (rand() % (HEIGHT / BLOCKSIZE - 1) + 10) * BLOCKSIZE;//随机y坐标

	return food;
}

/**************************************************************************
函数名称: // 绘制食物
描述: // 绘制食物
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void Food::draw_food() 
{
	//绘制食物
	setlinecolor(YELLOW);
	setfillcolor(YELLOW);
	fillrectangle(food.x, food.y, food.x + BLOCKSIZE, food.y + BLOCKSIZE);
}

/**************************************************************************
函数名称: // 绘制普通食物
描述: // 在边框内的随机位置生成食物
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void NormalFood::draw_food() 
{
	//绘制普通食物
	setlinecolor(YELLOW);
	setfillcolor(YELLOW);
	fillrectangle(food.x, food.y, food.x + BLOCKSIZE, food.y + BLOCKSIZE);
}

/**************************************************************************
函数名称: // 绘制特殊食物
描述: // 在边框内的随机位置生成食物
输入参数说明：// 无输入参数
输出参数说明：// 无输出参数
返回值说明：// 无返回值
其它说明: //
**************************************************************************/
void SpecialFood::draw_food() 
{
	//绘制特殊食物
	setlinecolor(RED);
	setfillcolor(RED);
	fillrectangle(food.x, food.y, food.x + BLOCKSIZE, food.y + BLOCKSIZE);
}
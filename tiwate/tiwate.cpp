#include <graphics.h>
#include<stdio.h>

#include<math.h>//用到sqrt函数
#include<time.h>//随机数生成，时间戳
#pragma comment(lib,"MSIMG32.LIB")
//链接window库，提供AlphaBlend函数
#pragma comment(lib,"Winmm.lib")//用来加背景音乐


#define WINDOW_WIDTH    1280
#define WINDOW_HEIGHT   720
#define FPS            60

#define PLAYER_WIDTH 80
#define PLAYER_HEIGHT 80
#define PLAYER_SPEED 4
#define SHADOW_WIDTH 32

//玩家动画一共6帧图片
#define PLAYER_ANIM_NUM 6
#define ENEMY_ANIM_NUM  6


//敌人的常量值
#define ENEMY_WIDTH 80
#define ENEMY_HEIGHT 80
#define ENEMY_SPEED 2
#define MAX_ENEMIES 100//敌人最大数量
#define ENEMY_SPAWN_INTERVAL 100//敌人每100帧生成一个
#define ENEMY_HP    20


//子弹的常量
#define     BULLET_COUNT 3
#define     BULLET_RADIUS 15


//定义变量保存游戏状态,0时结束
int running = 1;

/**
 * @brief 绘制带有透明通道(Alpha通道)的图片
 *        使用Windows GDI的AlphaBlend函数实现PNG图片的透明效果
 * @param x   图片绘制的目标X坐标（屏幕左上角为原点）
 * @param y   图片绘制的目标Y坐标（屏幕左上角为原点）
 * @param img 指向IMAGE对象的指针，包含要绘制的图片数据
 */
void putimage_alpha(int x, int y, IMAGE* img)
{
    // 获取图片的宽度（像素）
    int w = img->getwidth();
    // 获取图片的高度（像素）
    int h = img->getheight();
    // 调用Windows API的AlphaBlend函数进行透明混合绘制
    // GetImageHDC(NULL)获取当前绑制窗口的设备上下文（目标DC）
    // GetImageHDC(img)获取源图片的设备上下文（源DC）
    // AC_SRC_OVER表示源图片覆盖在目标上，255表示不透明度为最大
    // AC_SRC_ALPHA表示使用源图片的Alpha通道进行混合
    AlphaBlend(GetImageHDC(NULL), x, y, w, h,
        GetImageHDC(img), 0, 0, w, h, { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA });
}


//定义图集结构体，用于存储一组连续的动画帧图片
//struct  结构体名称
//{
// 变量
// }；

typedef struct atlas
{
    //数组元素类型 数组名称[数组长度]
    IMAGE frames[PLAYER_ANIM_NUM];
    int frame_count;
}Atlas;
//struct atlas a; = Atlas a;

//申明图集变量
Atlas atlas_player_left;

Atlas atlas_player_right;

Atlas atlas_enemy_left;

Atlas atlas_enemy_right;

//player_left_.png
//加载图集的函数
void Atlas_Load(Atlas* atlas, const TCHAR* path_template, int num)
{
    TCHAR path[256];//字符数组（字符串）=>c语言中没有字符串
    atlas->frame_count = num;
    for (int i = 0; i < num; i++)
    {
        //i=0时传"img/player_left_%d.png"=>imgimg/player_left_0.png
        _stprintf_s(path, path_template, i);//拼接字符串
        loadimage(&atlas->frames[i], path);
    }
}
//匿名结构体：没有名称的结构体
typedef struct
{
    //指向图集的指针变量
    Atlas* atlas;
    //计时器
    int timer;
    //显示的图片的索引，第几张图片
    int idx_frame;
    //图片之间间隔时间
    int interval_ms;

}Animation;

//初始化动画结构体
void Animation_Init(Animation* anim, Atlas* atlas, int interval)
{
    anim->atlas = atlas;//哪个图集中的图片生成动画
    anim->timer = 0;
    anim->idx_frame = 0;
    anim->interval_ms = interval;
}
//播放动画
void Animation_play(Animation* anim, int x, int y, int delta)
{
    //累加计时
    anim->timer += delta;
    //判断累加的时间是否达到切换图片的间隔时间
    if (anim->timer >= anim->interval_ms)
    {
        anim->idx_frame = (anim->idx_frame + 1) % anim->atlas->frame_count;
        //重新开始计时
        anim->timer = 0;
    }

    putimage_alpha(x, y, &anim->atlas->frames[anim->idx_frame]);

}

//玩家结构体
typedef struct
{
    int x;
    int y;

    int is_move_up;//是否向上1是，0否
    int is_move_down;
    int is_move_left;
    int is_move_right;

    int facing_left;//脸部是否朝左，1-是，0否；

    Animation anim_left;//向左的动画
    Animation anim_right;//向右的动画

    IMAGE img_shadow;//阴影图片

}Player;

//玩家初始化函数
void Player_Init(Player* player)
{
    player->x = 500;
    player->y = 500;
    player->is_move_up = 0;
    player->is_move_down = 0;
    player->is_move_left = 0;
    player->is_move_right = 0;
    player->facing_left = 0;
    Animation_Init(&player->anim_left, &atlas_player_left, 45);
    Animation_Init(&player->anim_right, &atlas_player_right, 45);

    loadimage(&player->img_shadow, _T("img/shadow_player.png"));

}

//处理键盘按键函数
void Player_ProcessEvent(Player* player, ExMessage* msg)
{
    if (msg->message == WM_KEYDOWN)
    {
        //根据键码处理不同的方向
        switch (msg->vkcode)
        {
        case 'W':

            player->is_move_up = 1;     break;
        case 'S':

            player->is_move_down = 1;   break;
        case 'A':

            player->is_move_left = 1;   break;
        case 'D':

            player->is_move_right = 1;  break;

        }

    }
    else if (msg->message == WM_KEYUP)
    {
        switch (msg->vkcode)
        {
        case 'W':

            player->is_move_up = 0;     break;
        case 'S':

            player->is_move_down = 0;   break;
        case 'A':

            player->is_move_left = 0;   break;
        case 'D':

            player->is_move_right = 0;  break;

        }
    }
}

void Player_Move(Player* player)
{
    //计算方向
    int dir_x = player->is_move_right - player->is_move_left;   //-1为左 0为静止1为右移
    int dir_y = player->is_move_down - player->is_move_up;      //-1为上0为静止1为下

    //计算向量的长度，勾股定理

    double len_dir = sqrt((double)(dir_x * dir_x + dir_y * dir_y));

    //归一化后移动
    //只有len_dir不为0才是在移动
    if (len_dir != 0)
    {
        //实现向量归一化，斜着的方向也是一个单位
        //归一化x方向的向量使得向量的长度为1
        double normalized_x = dir_x / len_dir;
        double normalized_y = dir_y / len_dir;

        player->x += (int)(normalized_x * PLAYER_SPEED);
        player->y += (int)(normalized_y * PLAYER_SPEED);
    }
    // 左移时，强制朝左
    if (player->is_move_left)
    {
        player->facing_left = 1;
    }
    else if (player->is_move_right)
    {
        player->facing_left = 0;
    }
    if (player->x < 0) player->x = 0;
    if (player->x > WINDOW_WIDTH - PLAYER_WIDTH) player->x = WINDOW_WIDTH - PLAYER_WIDTH;
    if (player->y < 0) player->y = 0;
    if (player->y > WINDOW_HEIGHT - PLAYER_HEIGHT) player->y = WINDOW_HEIGHT - PLAYER_HEIGHT;
}

//绘制移动的玩家（角色+阴影)
void Player_Draw(Player* player, int delta)
{
    //绘制阴影
    int pos_shadow_x = player->x + (PLAYER_WIDTH - SHADOW_WIDTH) / 2;
    int pos_shadow_y = player->y + PLAYER_HEIGHT - 8;
    //绘制角色
    putimage_alpha(pos_shadow_x, pos_shadow_y, &player->img_shadow);
    if (player->facing_left)
    {
        Animation_play(&player->anim_left, player->x, player->y, delta);
    }
    else
    {
        Animation_play(&player->anim_right, player->x, player->y, delta);
    }
    setbkmode(TRANSPARENT);        // 文字背景透明
    settextcolor(RGB(255, 200, 0));  // 金黄色
    settextstyle(24, 0, _T("黑体"));
    TCHAR text1[] = _T("1P");
    int tx = player->x + PLAYER_WIDTH / 2 - textwidth(text1) / 2;
    int ty = player->y - 30;
    outtextxy(tx, ty, text1);
}

typedef struct
{
    int x;
    int y;

    int is_move_up;//是否向上1是，0否
    int is_move_down;
    int is_move_left;
    int is_move_right;

    int facing_left;//脸部是否朝左，1-是，0否；

    Animation anim_left;//向左的动画
    Animation anim_right;//向右的动画

    IMAGE img_shadow;//阴影图片

}Player2;

//玩家初始化函数
void Player2_Init(Player2* player2)
{
    player2->x = 400;
    player2->y = 400;
    player2->is_move_up = 0;
    player2->is_move_down = 0;
    player2->is_move_left = 0;
    player2->is_move_right = 0;
    player2->facing_left = 0;
    Animation_Init(&player2->anim_left, &atlas_player_left, 45);
    Animation_Init(&player2->anim_right, &atlas_player_right, 45);

    loadimage(&player2->img_shadow, _T("img/shadow_player.png"));

}

//处理键盘按键函数
void Player2_ProcessEvent(Player2* player2, ExMessage* msg)
{
    if (msg->message == WM_KEYDOWN)
    {
        //根据键码处理不同的方向
        switch (msg->vkcode)
        {

        case VK_UP:
            player2->is_move_up = 1;     break;

        case VK_DOWN:
            player2->is_move_down = 1;   break;

        case VK_LEFT:
            player2->is_move_left = 1;   break;

        case VK_RIGHT:
            player2->is_move_right = 1;  break;

        }

    }
    else if (msg->message == WM_KEYUP)
    {
        switch (msg->vkcode)
        {

        case VK_UP:
            player2->is_move_up = 0;     break;

        case VK_DOWN:
            player2->is_move_down = 0;   break;

        case VK_LEFT:
            player2->is_move_left = 0;   break;

        case VK_RIGHT:
            player2->is_move_right = 0;  break;

        }
    }
}

void Player2_Move(Player2* player2)
{
    //计算方向
    int dir_x = player2->is_move_right - player2->is_move_left;   //-1为左 0为静止1为右移
    int dir_y = player2->is_move_down - player2->is_move_up;      //-1为上0为静止1为下

    //计算向量的长度，勾股定理

    double len_dir = sqrt((double)(dir_x * dir_x + dir_y * dir_y));

    //归一化后移动
    //只有len_dir不为0才是在移动
    if (len_dir != 0)
    {
        //实现向量归一化，斜着的方向也是一个单位
        //归一化x方向的向量使得向量的长度为1
        double normalized_x = dir_x / len_dir;
        double normalized_y = dir_y / len_dir;

        player2->x += (int)(normalized_x * PLAYER_SPEED);
        player2->y += (int)(normalized_y * PLAYER_SPEED);
    }
    if (player2->is_move_left) {
        // 左移时，强制朝左
        player2->facing_left = 1;
    }
    else if (player2->is_move_right) {
        // 右移时，强制朝右
        player2->facing_left = 0;
    }
    if (player2->x < 0) player2->x = 0;
    if (player2->x > WINDOW_WIDTH - PLAYER_WIDTH) player2->x = WINDOW_WIDTH - PLAYER_WIDTH;
    if (player2->y < 0) player2->y = 0;
    if (player2->y > WINDOW_HEIGHT - PLAYER_HEIGHT) player2->y = WINDOW_HEIGHT - PLAYER_HEIGHT;
}
void Player2_Draw(Player2* player2, int delta)
{
    //绘制阴影
    int pos_shadow_x = player2->x + (PLAYER_WIDTH - SHADOW_WIDTH) / 2;
    int pos_shadow_y = player2->y + PLAYER_HEIGHT - 8;
    putimage_alpha(pos_shadow_x, pos_shadow_y, &player2->img_shadow);
    if (player2->facing_left)
    {
        Animation_play(&player2->anim_left, player2->x, player2->y, delta);
    }
    else
    {
        Animation_play(&player2->anim_right, player2->x, player2->y, delta);
    }
    setbkmode(TRANSPARENT);
    settextcolor(RGB(0, 200, 255));  // 天蓝色
    settextstyle(24, 0, _T("黑体"));
    TCHAR text2[] = _T("2P");
    int tx = player2->x + PLAYER_WIDTH / 2 - textwidth(text2) / 2;
    int ty = player2->y - 30;
    outtextxy(tx, ty, text2);
}

//子弹结构体
typedef struct
{
    int x;//子弹中心x坐标
    int y;//子弹中心y坐标

}Bullet;

//子弹数组
Bullet bullets[BULLET_COUNT];
Bullet bullets2[BULLET_COUNT];
//初始化子弹
void Bullets_Init()
{
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        bullets[i].x = 0;
        bullets[i].y = 0;
    }
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        bullets2[i].x = 0;
        bullets2[i].y = 0;
    }
}

//子弹更新函数

void Bullets_Update(Player* player)
{
    //径向速度（脉动速度）
       const double RADIAL_SPEED = 0.0045;
    //切向速度（旋转速度）
       const double TANGENT_SPEED = 0.0055;
    //子弹间隔角度
       double radian_interval = 2 * 3.1415926 / BULLET_COUNT;
       //获取当前时间
      DWORD game_time =  GetTickCount();
    //子弹离玩家中心的半径
       double radius = 100 + 25 * sin(game_time*RADIAL_SPEED);
       //子弹坐标位置，旋转角度
       for (int i = 0; i < BULLET_COUNT; i++)
       {
           //子弹当前角度
           double radian = game_time * TANGENT_SPEED + i * radian_interval;
           //得到子弹的x坐标
           bullets[i].x = player->x + PLAYER_WIDTH / 2 + (int)(radius * sin(radian));
           bullets[i].y = player->y + PLAYER_HEIGHT / 2 + (int)(radius * cos(radian));
       }
}

void Bullets_Update(Player2* player2)
{
    //径向速度（脉动速度）
    const double RADIAL_SPEED = 0.0045;
    //切向速度（旋转速度）
    const double TANGENT_SPEED = 0.0055;
    //子弹间隔角度
    double radian_interval = 2 * 3.1415926 / BULLET_COUNT;
    //获取当前时间
    DWORD game_time = GetTickCount();
    //子弹离玩家中心的半径
    double radius = 100 + 25 * sin(game_time * RADIAL_SPEED);
    //子弹坐标位置，旋转角度
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        //子弹当前角度
        double radian = game_time * TANGENT_SPEED + i * radian_interval;
        //得到子弹的x坐标
        bullets2[i].x = player2->x + PLAYER_WIDTH / 2 + (int)(radius * sin(radian));
        bullets2[i].y = player2->y + PLAYER_HEIGHT / 2 + (int)(radius * cos(radian));
    }
}

void Bullets_Draw()
{
    //设置子弹边框颜色
    setlinecolor(RGB(255, 155, 50));
    //填充颜色
    setfillcolor(RGB(255, 255, 255));
    //遍历子弹数组，绘制子弹
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        fillcircle(bullets[i].x,bullets[i].y,BULLET_RADIUS);
    }

    //设置子弹边框颜色
    setlinecolor(RGB(25, 155, 50));
    //填充颜色
    setfillcolor(RGB(255, 255, 255));
    //遍历子弹数组，绘制子弹
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        fillcircle(bullets2[i].x, bullets2[i].y, BULLET_RADIUS);
    }
}
typedef struct
{
    int x;
    int y;
    int max_HP;
    int HP;
    int alive;//1存活0消灭
    int facing_left;//脸是否朝左
    Animation anim_left;
    Animation anim_right;
}Enemy;

//敌人数组（结构体数组），存储敌人
Enemy enemies[MAX_ENEMIES];
int enemy_count = 0;//一开始敌人数量为0
IMAGE enemy_shadow;

//添加敌人初始化函数
void Enemies_Init()
{
    enemy_count = 0;
    loadimage(&enemy_shadow, _T("img/shadow_enemy.png"));

}

//生成单个敌人(初始状态，出生位置）
void Enemy_Spawn(Enemy* enemy) //地址引用
{
    enemy->alive = 1;
    enemy->facing_left = 1;//初始时候脸部朝左
    enemy->HP = ENEMY_HP;
    enemy->max_HP = ENEMY_HP;

    Animation_Init(&enemy->anim_left, &atlas_enemy_left, 45);
    Animation_Init(&enemy->anim_right, &atlas_enemy_right, 45);


    //随机选择一个边，作为出生地点，边的编号，0为上，1为下，2为左，3为右
#if 1
    int edge = rand() % 4;
    switch (edge)
    {
    case 0:
            enemy->x = rand() % WINDOW_WIDTH;
            enemy->y = -ENEMY_HEIGHT;
            break;
    case 1:
            enemy->x = rand() % WINDOW_WIDTH;
            enemy->y = WINDOW_HEIGHT;
            break;
    case 2:
            enemy->x = -ENEMY_WIDTH;
            enemy->y = rand() % WINDOW_HEIGHT;
            break;
    case 3:
            enemy->x = WINDOW_WIDTH;
            enemy->y = rand() % WINDOW_HEIGHT;
            break;
    }
}
#endif

//尝试生成敌人 按照固定的间隔时间
void Enemies_TryGenerate()
{
    //计数
    static int counter = 0;
    ++counter;  
    if (counter % ENEMY_SPAWN_INTERVAL == 0 && enemy_count<MAX_ENEMIES)
    {
        //到点生成敌人
        Enemy_Spawn(&enemies[enemy_count]);
        enemy_count++;
    }
}

void Enemy_Move_To_Nearest_Player(Enemy* enemy, Player* player1, Player2* player2)
{
    // 1. 计算敌人到玩家1的距离
    int dx1 = player1->x - enemy->x;
    int dy1 = player1->y - enemy->y;
    double dist1 = sqrt((double)(dx1 * dx1 + dy1 * dy1));

    // 2. 计算敌人到玩家2的距离
    int dx2 = player2->x - enemy->x;
    int dy2 = player2->y - enemy->y;
    double dist2 = sqrt((double)(dx2 * dx2 + dy2 * dy2));

    // 3. 选择更近的玩家作为目标
    int target_x, target_y;
    if (dist1 <= dist2)
    {
        // 玩家1更近，目标为玩家1
        target_x = player1->x;
        target_y = player1->y;
    }
    else
    {
        // 玩家2更近，目标为玩家2
        target_x = player2->x;
        target_y = player2->y;
    }

    // 4. 朝目标玩家移动（复用原有的归一化移动逻辑）
    int dir_x = target_x - enemy->x;
    int dir_y = target_y - enemy->y;
    double len_dir = sqrt((double)(dir_x * dir_x + dir_y * dir_y));

    if (len_dir != 0)
    {
        double normalized_x = dir_x / len_dir;
        double normalized_y = dir_y / len_dir;

        enemy->x += (int)(normalized_x * ENEMY_SPEED);
        enemy->y += (int)(normalized_y * ENEMY_SPEED);

        // 确定敌人朝向
        if (normalized_x > 0)
        {
            enemy->facing_left = 0;
        }
        else if (normalized_x < 0)
        {
            enemy->facing_left = 1;
        }
    }
}

void Enemy_Draw(Enemy* enemy, int delta)
{
    //绘制阴影
    int pos_shadow_x = enemy->x + (ENEMY_WIDTH / 2 - 24);

    int pos_shadow_y = enemy->y + ENEMY_HEIGHT - 35;

    putimage_alpha(pos_shadow_x, pos_shadow_y, &enemy_shadow);

    if (enemy->facing_left)
    {
        Animation_play(&enemy->anim_left, enemy->x, enemy->y, delta);
    }
    else
    {
        Animation_play(&enemy->anim_right, enemy->x, enemy->y, delta);
    }

    //绘制血条
    int bar_width = 60;
    int bar_x = enemy->x + (ENEMY_WIDTH - bar_width) / 2;
    int bar_y = enemy->y - 15;

    //绘制矩形边框
    setfillcolor(RGB(50, 50, 50));
    setlinecolor(RGB(30, 200, 30));
    fillrectangle(bar_x,bar_y,bar_x+bar_width,bar_y+8);//画有边框的矩形


    //绘制当前血量
    int hp_width = bar_width * enemy->HP / enemy->max_HP;
    setfillcolor(RGB(50,255,50));
    solidrectangle(bar_x + 1, bar_y + 1, bar_x + 1 + hp_width, bar_y + 7);//画无边框的矩形

}


int Enemy_CheckPlayerCollision(Enemy* enemy, Player* player)
{
    //获取敌人中心点坐标
    int enemy_cx = enemy->x + ENEMY_WIDTH / 2;
    int enemy_cy = enemy->y + ENEMY_HEIGHT / 2;
    //检查敌人中心点x坐标是否在玩家矩形范围内
    int is_overlap_x = enemy_cx >= player->x && enemy_cx <= player->x + PLAYER_WIDTH;
    int is_overlap_y = enemy_cy >= player->y && enemy_cy <= player->y + PLAYER_HEIGHT;
    return is_overlap_x && is_overlap_y;
}
int Enemy_CheckPlayerCollision2(Enemy* enemy, Player2* player2)
{
    //获取敌人中心点坐标
    int enemy_cx = enemy->x + ENEMY_WIDTH / 2;
    int enemy_cy = enemy->y + ENEMY_HEIGHT / 2;
    //检查敌人中心点x坐标是否在玩家矩形范围内
    int is_overlap_x = enemy_cx >= player2->x && enemy_cx <= player2->x + PLAYER_WIDTH;
    int is_overlap_y = enemy_cy >= player2->y && enemy_cy <= player2->y + PLAYER_HEIGHT;
    return is_overlap_x && is_overlap_y;
}

//检测子弹与野猪碰撞
int Enemy_CheckBulletCollision(Enemy* enemy, Bullet* bullet)
{
    int is_overlap_x = bullet->x >= enemy->x && bullet->x <= enemy->x + ENEMY_WIDTH;
    int is_overlap_y = bullet->y >= enemy->y && bullet->y <= enemy->y + ENEMY_HEIGHT;

    return is_overlap_x && is_overlap_y;
}

//敌人掉血

void Enemy_Hurt(Enemy* enemy)
{
    enemy->HP--;
    if (enemy->HP <= 0)
    {
        enemy->alive = 0;
    }
}
//移除血量为零的敌人
int Enemies_RemoveDead()
{
    //记录击杀的敌人个数
    int killed = 0;

    //遍历敌人
    for (int i = 0; i < enemy_count; i++)
    {
        if (enemies[i].alive == 0)
        {
            //把敌人从数组中删除
            enemies[i]=enemies[enemy_count - 1];
            enemy_count--;
            //当前敌人被替换成最后一个，最有一个还没有被遍历，所以要会退一格，重新检查
            i--;
            killed++;
        }
    }
    return killed;
}

//绘制玩家得分

void DrawPlayerScore(int score)
{
    TCHAR text[64];
    _stprintf_s(text, _T("当前玩家的得分：%d"), score);
    //设置文字背景颜色
    setbkmode(TRANSPARENT);
    settextcolor(RGB(255,255,255));
    outtextxy(10, 10, text);
}






int main()
{
    srand((unsigned int )time(NULL));

    HWND hwnd = initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);//窗口大小  hwnd保存创建的窗口的信息，叫窗口句柄
    SetWindowText(hwnd, _T("派蒙之旅"));//窗口名
    //_T 宏函数，用于处理中文编码问题，记住即可

    //加载四种图集

    Atlas_Load(&atlas_player_left, _T("img/player_left_%d.png"), PLAYER_ANIM_NUM);
    Atlas_Load(&atlas_player_right, _T("img/player_right_%d.png"), PLAYER_ANIM_NUM);
    Atlas_Load(&atlas_enemy_left, _T("img/enemy_left_%d.png"), ENEMY_ANIM_NUM);
    Atlas_Load(&atlas_enemy_right, _T("img/enemy_right_%d.png"), ENEMY_ANIM_NUM);
    //加载背景图片
    IMAGE img_background;
    loadimage(&img_background, _T("img/background.png"));//scanf一样的道理

    //加载音乐
    mciSendString(_T("open mus/bgm.mp3 alias bgm"), NULL, 0, NULL);
    mciSendString(_T("open mus/hit.wav alias hit"), NULL, 0, NULL);

    //播放背景音乐,从0开始不停循环
    mciSendString(_T("play bgm repeat from 0"), NULL, 0, NULL);

    //初始化玩家角色
    Player player;
    Player_Init(&player);
    Player2 player2;
    Player2_Init(&player2);

    Enemies_Init();

#if 1
    //加载角色
    IMAGE img_player0;
    loadimage(&img_player0, _T("img/columbia.png"));
    IMAGE img_mage;
    loadimage(&img_mage, _T("img/mage.png"));
    IMAGE img_hutao;
    loadimage(&img_hutao, _T("img/胡桃1.png"));
    IMAGE img_qiqi;
    loadimage(&img_qiqi, _T("img/七七1.png"));
#endif
    //显示图片
    putimage(0, 0, &img_background);


    //保存玩家得分
    int score = 0;

    BeginBatchDraw();//开启双缓冲(避免球体出现闪烁）
#if 1 
    double y1 = 0; int x1 = 0; int direction = 1;
#endif

    while (running)
        //for(y,x;y<WINDOW_HEIGHT-75,x<WINDOW_WIDTH-75;y+=2.5,x+=5)
    {
        //记录开始执行的时间
        DWORD start_time = GetTickCount();

        //循环处理玩家所有按键消息
        ExMessage msg;
        while (peekmessage(&msg))
        {
            Player_ProcessEvent(&player, &msg);
            Player2_ProcessEvent(&player2, &msg);
        }
        //更新玩家位置
        Player_Move(&player);
        Player2_Move(&player2);

        //更新子弹位置
        Bullets_Update(&player);
        Bullets_Update(&player2);

        //生成敌人
        Enemies_TryGenerate();
        for (int i = 0; i < enemy_count; i++)
        {
            Enemy_Move_To_Nearest_Player(&enemies[i], &player, &player2);
           
        }
        //遍历所有敌人，检查敌人是否和玩家碰撞
        for (int i = 0; i < enemy_count; i++)
        {
            int is_overlay = Enemy_CheckPlayerCollision(&enemies[i], &player);
            if (is_overlay == 1)
            {
                //提示框游戏结束
                MessageBox(GetHWnd(), _T("游戏结束🙌"), _T("提示"), MB_OK);
                //结束游戏的循环
                running = 0;
                //跳出循环
                break;
            }
        }

        for (int i = 0; i < enemy_count; i++)
        {
            int is_overlay = Enemy_CheckPlayerCollision2(&enemies[i], &player2);
            if (is_overlay == 1)
            {
                //提示框游戏结束
                MessageBox(GetHWnd(), _T("游戏结束🙌"), _T("提示"), MB_OK);

                running = 0;
                break;
            }
        }


        //遍历所有敌人，检查敌人是否与子弹碰撞
        for (int i = 0; i < enemy_count; i++)
        {
            for (int j = 0; j < BULLET_COUNT; j++)
            {
                //判断子弹是否和敌人碰撞
                int is_overlap = Enemy_CheckBulletCollision(&enemies[i],&bullets[j]);
                int is_overlap2 = Enemy_CheckBulletCollision(&enemies[i], &bullets2[j]);
                if (is_overlap || is_overlap2)
                {
                    //野猪掉血
                    Enemy_Hurt(&enemies[i]);

                    mciSendString(_T("play hit from 0"), NULL, 0, NULL);
                }
            }


        }
        //移除所有血量为零的敌人
       int killed = Enemies_RemoveDead();
       score += killed;
        cleardevice();//清除上次运行内容



        putimage(0, 0, &img_background);
        //绘制移动的玩家

        Player_Draw(&player, 1000 / FPS);
        Player2_Draw(&player2, 1000 / FPS);

        //绘制移动的敌人
        for (int i = 0; i < enemy_count; i++)
        {
            Enemy_Draw(&enemies[i],1000/FPS );
        }

        //绘制子弹
        Bullets_Draw();
        
        DrawPlayerScore(score);

#if 0
        if (y1 < 0 || y1>680 || x1 < 0 || x1>1240)
        {
            direction = -direction;
        }
        y1 += 2.55 * direction;
        x1 += 5 * direction;
#endif
#if 0
        //静态局部变量 
        static Animation player_anim;
        //函数在重复循环的时候只能调用一次，用状态变量
        static int initialized = 0;
        if (!initialized)
        {
            Animation_Init(&player_anim, &atlas_player_right, 45);
            initialized = 1;
        }

        //居中显示角色，播放角色动画
        Animation_play(&player_anim, WINDOW_WIDTH / 2 - 40, WINDOW_HEIGHT / 2 - 40, 1000 / FPS);
#endif
#if 0
        //显示派蒙
        putimage_alpha(100, 100, &img_player0);
        putimage_alpha(WINDOW_WIDTH - 500, WINDOW_HEIGHT - 720, &img_mage);
        putimage_alpha(250, 520, &img_hutao);
        putimage_alpha(350, 520, &img_qiqi);
#endif

        FlushBatchDraw();//刷新显示

        //记录执行结束时间-开始时间 
        DWORD frame_time = GetTickCount() - start_time;

        if (frame_time < 1000 / FPS)
        {
            Sleep(1000 / FPS - frame_time);
        }
        //控制帧率相同


    }
    EndBatchDraw();//关闭双缓冲

    closegraph();
    return 0;
}
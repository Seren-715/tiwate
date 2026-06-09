#include <graphics.h>
#include<stdio.h>

#include<math.h>//用到sqrt函数
#include<time.h>//随机数生成，时间戳
#pragma comment(lib,"MSIMG32.LIB")
//链接window库，提供AlphaBlend函数

#define WINDOW_WIDTH    1280
#define WINDOW_HEIGHT   720
#define FPS            200

#define PLAYER_WIDTH 80
#define PLAYER_HEIGHT 80
#define PLAYER_SPEED 5
#define SHADOW_WIDTH 32

//玩家动画一共6帧图片
#define PLAYER_ANIM_NUM 6
#define ENEMY_ANIM_NUM  6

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
        case VK_UP:
            player->is_move_up = 1;     break;
        case 'S':
        case VK_DOWN:
            player->is_move_down = 1;   break;
        case 'A':
        case VK_LEFT:
            player->is_move_left = 1;   break;
        case 'D':
        case VK_RIGHT:
            player->is_move_right = 1;  break;

        }

    }
    else if (msg->message == WM_KEYUP)
    {
        switch (msg->vkcode)
        {
        case 'W':
        case VK_UP:
            player->is_move_up = 0;     break;
        case 'S':
        case VK_DOWN:
            player->is_move_down = 0;   break;
        case 'A':
        case VK_LEFT:
            player->is_move_left = 0;   break;
        case 'D':
        case VK_RIGHT:
            player->is_move_right = 0;  break;

        }
    }
}

void Player_Move(Player* player)
{
    if (player->is_move_up == 1)
    {
        player->y -= PLAYER_SPEED;
    }
    if (player->is_move_down == 1)
    {
        player->y += PLAYER_SPEED;
    }
    if (player->is_move_left == 1)
    {
        player->x -= PLAYER_SPEED;
    }
    if (player->is_move_right == 1)
    {
        player->x += PLAYER_SPEED;
    }
    if (player->is_move_left) {
        // 左移时，强制朝左
        player->facing_left = 1;
    }
    else if (player->is_move_right) {
        // 右移时，强制朝右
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
    putimage_alpha(pos_shadow_x, pos_shadow_y, &player->img_shadow);
    if (player->facing_left)
    {
        Animation_play(&player->anim_left, player->x, player->y, delta);
    }
    else
    {
        Animation_play(&player->anim_right, player->x, player->y, delta);
    }
}

int main()
{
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


    //初始化玩家角色
    Player player;
    Player_Init(&player);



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

        }
        //更新玩家位置
        Player_Move(&player);


        cleardevice();//清除上次运行内容
        putimage(0, 0, &img_background);
        //绘制移动的玩家

        Player_Draw(&player, 1000 / FPS);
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
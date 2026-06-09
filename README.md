# 派蒙之旅 (Paimon's Journey)

> 🎮 基于 EasyX 图形库的 2D 双人合作生存游戏

## 游戏简介

"派蒙之旅"是一款 Windows 平台的 2D 双人合作小游戏。两个玩家需要在不断涌来的敌人中存活，利用环绕自身的旋转子弹消灭敌人，获得更高的分数！

## 操作方式

| 玩家 | 移动 | 
|------|------|
| **1P** | W/A/S/D |
| **2P** | ↑/↓/←/→ |

- 每个玩家周围有 **3 颗旋转子弹**，自动环绕飞行
- 子弹碰到敌人造成伤害，敌人血量归零被消灭
- **被敌人碰到 → 游戏结束！**

## 技术特点

- **框架**: [EasyX](https://easyx.cn/) 图形库
- **语言**: C++ (Visual Studio 2022)
- **核心系统**:
  - 精灵动画系统（6 帧逐帧动画 + 左右朝向切换）
  - 向量归一化移动（对角线速度一致）
  - 敌人 AI（自动追踪最近玩家）
  - 碰撞检测（玩家-敌人 / 子弹-敌人）
  - 血条 UI + 分数统计
  - 双缓冲渲染（消除闪烁）
  - BGM 背景音乐 + 打击音效

## 项目结构

```
tiwate/
├── tiwate.cpp          # 主游戏代码（双人模式完整版）
├── 源2.cpp              # 单人模式简化版（参考）
├── tiwate.vcxproj       # VS 项目文件
├── tiwate.slnx          # VS 解决方案
├── img/                 # 图片资源
│   ├── player_left_*.png    # 玩家向左动画帧
│   ├── player_right_*.png   # 玩家向右动画帧
│   ├── enemy_left_*.png     # 敌人向左动画帧
│   ├── enemy_right_*.png    # 敌人向右动画帧
│   ├── background.png       # 游戏背景
│   ├── menu.png             # 菜单背景
│   ├── ui_*.png             # UI 按钮
│   ├── shadow_*.png         # 阴影贴图
│   └── *.png                # 角色立绘
├── mus/                 # 音频资源
│   ├── bgm.mp3              # 背景音乐
│   └── hit.wav              # 打击音效
└── .gitignore
```

## 编译运行

1. 安装 [Visual Studio 2022](https://visualstudio.microsoft.com/)（需包含 C++ 桌面开发工作负载）
2. 安装 [EasyX](https://easyx.cn/) 图形库
3. 打开 `tiwate.slnx` 或 `tiwate.vcxproj`
4. 编译运行（Debug x64）

> ⚠️ 需要将 `img/` 和 `mus/` 目录放在可执行文件同级目录下

## 致谢

游戏角色素材来源于《原神》(Genshin Impact) 同人创作。

---

*Made with ❤️ and EasyX*

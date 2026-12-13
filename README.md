# 贪吃蛇（GreedySnake）— Visual Studio 2026 修复版

原项目：<https://github.com/silence1772/GreedySnake>
修复版仓库：<https://github.com/kongxia114/GreedySnake_Fix_version>
（该仓库本身只有 README，完整源码在 Releases 的 `default.zip` / `10.zip` 里，本工程取自最新的 Release 2）

本工程已按 **Windows 11 + Visual Studio 2026** 环境修复，可直接打开、编译、运行。

---

## 一、已修复的内容

### 1. 工程升级到 VS2026
- 解决方案格式升级为 VS2026（`Visual Studio Version 18`）。
- 平台工具集由 `v120`（VS2013，本机未安装）改为 VS2026 自带的 **`v145`**（MSVC 14.52），原工程用 v120 会直接报 `MSB8020`。
- Windows SDK 使用 `10.0`（自动匹配本机 10.0.26100）。
- 原工程只有 `Win32` 配置，现补充 **x64** 配置（VS2026 默认平台），同时保留 Win32。
- 开启 C++17、一致性模式（`/permissive-`）、多处理器编译。

### 2. Windows 11 控制台兼容
- 删除 `system("title ...")`、`system("mode con cols=... lines=...")`。
  Windows 11 默认终端是 **Windows Terminal**（ConPTY），`mode con` 在伪控制台下可能失效或报错。
- 改用控制台 API 设置标题和窗口大小：`SetConsoleTitleW`、`SetConsoleWindowInfo`、`SetConsoleScreenBufferSize`。
- Windows Terminal 会“假装成功”但不真正改变缓冲区大小，因此再发送 xterm 的窗口尺寸序列 **`CSI 8;32;82t`** 让终端自己调整窗口（实测在 Windows Terminal 中生效）。
- 显式设置控制台代码页 936，保证中文显示正常。
- 开始界面的 `system("pause")` 改为 `_getch()`，不再多出一行“请按任意键继续”。

### 3. 源码规范化与小问题修复
- 所有 `.cpp/.h` 统一转为 **UTF-8 带 BOM**，工程增加 `/source-charset:.65001 /execution-charset:.936`，避免 VS2026 下中文注释/字符串乱码。
- 修正 `startinterface.h` 头文件保护宏拼写错误（`STRATINTERFACE_H` → `STARTINTERFACE_H`）。
- `Point::operator==` 增加 `const`。
- `Snake::HitItself()` 去掉不必要的 `new/delete`，逻辑不变。
- 删除发布包里的 `.vs` 缓存、`Debug` 中间文件、旧版 `msvcp120d.dll / msvcr120d.dll` 等与 VS2026 不匹配的产物。

---

## 二、环境要求

- Windows 11（x64）
- Visual Studio 2026，安装 **“使用 C++ 的桌面开发”** 工作负载
- 组件：MSVC v145 生成工具、Windows 11 SDK（10.0.26100 或更高）

---

## 三、打开与编译

### 方式 1：Visual Studio
1. 双击 `贪吃蛇.sln`。
2. 顶部选择 `Release` + `x64`（或 `Debug` + `x64`）。
3. `Ctrl+Shift+B` 生成，`F5` 调试运行。

### 方式 2：命令行
```bat
build.bat
```
或
```bat
"C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" ^
    贪吃蛇.sln /p:Configuration=Release /p:Platform=x64 /m
```

生成结果：
```
bin\x64\Release\贪吃蛇.exe
bin\x64\Debug\贪吃蛇.exe
bin\Win32\Release\贪吃蛇.exe
bin\Win32\Debug\贪吃蛇.exe
```

> 工程已内置一份 `bin\x64\Release\贪吃蛇.exe`，可直接双击运行。

### 发布版本

GitHub Actions 工作流（`.github/workflows/build.yml`）支持两种发版方式：

- **推送 tag**：
  ```bat
  git tag v1.0.0
  git push origin v1.0.0
  ```
- **手动运行**：GitHub → Actions → **Build & Release** → **Run workflow**，在 `version` 里填写版本号（如 `v1.0.0`）。运行完成后会自动创建同名 tag 和 Release，产物命名为
  `GreedySnake-v1.0.0-x64.exe` / `GreedySnake-v1.0.0-Win32.exe`。

---

## 四、玩法

- 方向键：移动
- `Esc`：暂停 / 打开菜单（继续、重新开始、退出）
- 开始界面按任意键进入难度选择，上下键选择，回车确认
- 四种难度：简单 / 普通 / 困难 / 炼狱，速度依次加快
- 吃 `★` 加分；每吃 5 个普通食物出现一个会闪烁的限时食物 `■`，越早吃到分数越高

---

## 五、目录结构

```
GreedySnake_Fix_version/
├─ 贪吃蛇.sln                  解决方案（VS2026）
├─ 贪吃蛇.vcxproj              工程文件（v145，x64/Win32）
├─ 贪吃蛇.vcxproj.filters      VS 筛选器
├─ build.bat                   一键编译 Release x64
├─ src/
│  ├─ main.cpp                 程序入口
│  ├─ core/                    基础工具
│  │  ├─ point.cpp / point.h       坐标点与绘制
│  │  └─ tool.cpp / tools.h        控制台窗口、光标、颜色
│  ├─ game/                    游戏逻辑
│  │  ├─ control.cpp / controller.h     主流程、菜单、计分
│  │  ├─ Snake.cpp / snake.h            蛇的移动、碰撞、吃食物
│  │  ├─ food.cpp / food.h              食物、限时食物、进度条
│  │  └─ map.cpp / map.h                地图
│  └─ ui/                      界面表现
│     └─ startinterface.cpp/.h          开场动画
├─ bin/                        编译输出
└─ obj/                        编译中间文件（可删除）
```

---

## 六、备注

- 如果双击 exe 后窗口大小没有变化，说明所用终端禁用了窗口缩放（个别第三方终端），游戏仍可正常游玩；在 Windows Terminal 或传统控制台（conhost）下会自动调整为 82×32。
- 源码采用 GBK（代码页 936）作为执行字符集输出中文；若你把源码另存为其它编码，请保留 BOM 或同步修改工程中的字符集选项。
- 原项目版权归原作者所有，本仓库仅做 VS2026 / Win11 兼容性修复。

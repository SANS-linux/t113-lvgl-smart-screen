# 全志 T113 智慧屏

基于嵌入式 Linux 和 LVGL 的桌面触屏应用。手机连接后，智慧屏可以播放蓝牙音乐、滚动显示曲名。触屏上还可以设置闹钟、运行多轮番茄钟、连接 Wi-Fi 和查询天气。

**C · Linux · LVGL · pthread · A2DP Sink · AVRCP · CMake**

[主程序](app_demo2/main.c) · [蓝牙页面](app_demo2/page_bluetooth.c) · [运行机制与调试记录](docs/design.md) · [构建与部署](docs/build.md)

<!-- 演示视频：录好后用 GitHub 附件链接替换本行。可展示蓝牙切歌、闹钟、番茄钟和触摸唤醒。 -->

## 从手机切歌到屏幕更新

手机播放的音频由 **A2DP Sink** 接收，曲名来自 **AVRCP** 通知。蓝牙回调只更新共享状态，页面控件由 LVGL 线程操作。这样手机切歌时，即使用户同时返回主页，蓝牙回调也不需要持有页面对象。

```mermaid
flowchart LR
  A["手机"] -->|A2DP| B["板端蓝牙音频服务"]
  B --> C["扬声器"]
  A -->|AVRCP| D["曲目信息回调"]
  B -->|连接状态| E["共享状态与曲名"]
  D --> E
  E -->|加锁复制| F["LVGL 定时器 · 300 ms"]
  F -->|解锁后刷新| G["蓝牙页面"]
```

[蓝牙适配层](component/bt_audio/app_bt_audio.c) 注册连接状态和曲目回调。[蓝牙页面](app_demo2/page_bluetooth.c) 通过 `pthread_mutex_t` 保护共享数据。定时器只在复制状态和曲名时持锁，格式化文本与更新控件均在解锁后进行。断开连接时清空曲名，退出页面时移除定时器。

## 功能与源码入口

| 功能 | 实现要点 | 入口 |
| --- | --- | --- |
| 主界面与屏保 | 初始化显示、触摸和字体，空闲约 10 秒显示时钟覆盖层，触摸后返回 | [main.c](app_demo2/main.c)、[page_main.c](app_demo2/page_main.c) |
| 闹钟与音频 | 区分每天、工作日和周末，同一分钟去重，异步切页，通过队列发送播放指令 | [闹钟页面](app_demo2/page_alarm.c)、[响铃页面](app_demo2/page_alarm_end.c)、[音频线程](app_demo2/play_test.c) |
| 番茄钟 | 配置专注时长、休息时长与轮次，支持暂停、继续和退出确认 | [参数设置](app_demo2/page_tomato.c)、[计时逻辑](app_demo2/page_tomating.c) |
| Wi-Fi 与天气 | 使用连接回调更新状态，联网后触发 NTP 校时，调用 SDK 异步接口查询城市天气 | [联网](app_demo2/page_wifi.c)、[城市设置](app_demo2/page_weather.c) |
| 系统设置 | 通过触摸滑块调整亮度和音量 | [page_setting.c](app_demo2/page_setting.c) |

## 工程范围

项目基于配套开发板 SDK 和教学示例完成，仓库包含 `app_demo2` 应用层源码、蓝牙适配代码和 CMake 配置。显示驱动、LVGL、蓝牙管理库、网络与音频组件由配套 SDK 提供。**编译需要匹配的 T113 SDK 及 ARM 交叉工具链。**

仓库不分发厂商二进制库、完整 SDK、字体、图片、音频或私人配置。[资源清单](docs/resources.txt) 列出了源码引用的文件名。天气功能按需启用，未设置 `WEATHER_API_KEY` 时跳过查询。

## 编译入口

在 Linux 下准备好匹配的应用 SDK，按 [构建说明](docs/build.md) 配置路径，在仓库根目录执行以下命令。脚本会新建一份构建用源码目录，保持现有 SDK 和开发工程不变。

```sh
python3 tools/prepare.py "$SDK" "$WORK/app"
cmake -S "$WORK/app" -B "$WORK/build" -DSIMULATOR_LINUX=OFF \
  -DCMAKE_TOOLCHAIN_FILE="$WORK/app/platform/t113/t113.cmake" \
  -DTOOLCHAIN_PATH="$TOOLCHAIN"
cmake --build "$WORK/build" --target app_demo2 -- -j4
```

**构建验证**　使用配套应用 SDK 在独立目录中执行上述流程，资源清单匹配 34/34，CMake 成功构建目标 `app_demo2`。产物为 32 位 ARM EABI5 动态链接程序。本次验证覆盖准备和交叉编译，未在目标板上重新运行该发布副本。

## 两次板端排查

- **闹钟结束后蓝牙连接正常却没有声音。** 检查闹钟和蓝牙共用的扬声器控制路径，在这块板上将 GPIO34 恢复为低电平后，音乐恢复播放。其他板卡需要根据原理图确认引脚与极性。
- **Wi-Fi 已连接但天气请求失败。** 同一设备切换手机热点后可以请求天气。结合失败网络上的日志，将该次故障定位到域名解析超时。

[查看复现步骤、验证清单和仍需改进的部分](docs/design.md)

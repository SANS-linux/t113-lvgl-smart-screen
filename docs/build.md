# Linux 交叉编译与部署

[返回项目](../README.md) · [板端验证清单](design.md#回归检查清单)

## 依赖

本项目以配套 T113 应用 SDK 为基础，采用 SDK 内的 LVGL 移植层、HAL、Wi-Fi 管理、HTTP、音频播放及蓝牙管理库。仓库中的 [CMakeLists.txt](../CMakeLists.txt) 描述组件之间的依赖。准备 Linux、Python 3、CMake 3.15 或更高版本、Make 和匹配的 ARM 交叉编译器。

```text
app_sdk/
├── platform/t113/t113.cmake
├── lvgl/
├── component/
│   ├── bt_audio/include/   # bt_manager.h、bt_log.h 等
│   ├── bt_audio/lib/       # btmg 等目标板库
│   ├── font/   hal/   net/   osal/
│   └── player/   usb_hid/   wifi/
└── app_demo2/res/
    ├── font/
    ├── image/
    └── music/
```

蓝牙库及其依赖见 [bt_audio/CMakeLists.txt](../component/bt_audio/CMakeLists.txt)。库文件须与目标系统和工具链的 ABI 匹配。完整 SDK、交叉编译器和素材请从已取得使用权限的配套环境准备。

## 创建独立构建目录

以下命令在仓库根目录执行。根据本机安装位置修改 `SDK` 和 `TOOLCHAIN`。工具链目录下应有 `arm-openwrt-linux-gcc` 和 `arm-openwrt-linux-g++`。

```sh
export SDK="$HOME/Downloads/app_sdk_v2/app_sdk"
export TOOLCHAIN="$HOME/Downloads/toolchain-sunxi-glibc-gcc-830/toolchain/bin"
export STAGING_DIR="$TOOLCHAIN"
export WORK="$(mktemp -d "$HOME/t113-build.XXXXXX")"

python3 tools/prepare.py "$SDK" "$WORK/app"
cmake -S "$WORK/app" -B "$WORK/build" \
  -DSIMULATOR_LINUX=OFF \
  -DCMAKE_TOOLCHAIN_FILE="$WORK/app/platform/t113/t113.cmake" \
  -DTOOLCHAIN_PATH="$TOOLCHAIN"
cmake --build "$WORK/build" --target app_demo2 -- -j4
file "$WORK/build/app_demo2/app_demo2"
```

[prepare.py](../tools/prepare.py) 仅向一个新目录写入文件。它复制当前仓库的应用源码、蓝牙适配代码及 CMake 配置，链接到本地 SDK 组件，再从 SDK 复制[清单](resources.txt)内可用的运行素材。SDK 目录需保持可访问。修改本仓库源码后请重新创建工作目录，避免误用上次的副本。

若没有配套素材，脚本会列出缺项。字体、图片和音频是运行时依赖，编译成功无法保证界面完整。可按清单补齐同名且可使用的替代资源，确认大小写和格式匹配。

## 构建验证记录

在已配置的开发虚拟机里，使用项目配套的 T113 工具链和 SDK 测试了独立工作目录。构建输出摘要如下。

```text
Resources found: 34/34
[100%] Built target app_demo2
ELF 32-bit LSB executable, ARM, EABI5 version 1 (SYSV), dynamically linked
```

这个结果依赖本地的 SDK 和资源库。仓库内容不包含交叉编译器、生成的可执行文件或板卡系统镜像。

## 部署到目标板

- 程序生成于 `$WORK/build/app_demo2/app_demo2`。用 `file` 核对产物为 ARM ELF。
- 运行资源位于 `$WORK/build/app_demo2/res/`。按 [res_conf.h](../app_demo2/res/res_conf.h) 的目标板路径，将资源子目录与板端 `/usr/res/font/`、`/usr/res/image/` 和 `/usr/res/music/` 逐一对应。保留原有资源与启动程序备份。
- 使用与 SDK 匹配的系统镜像及动态库。确保显示、输入、音频、Wi-Fi 和蓝牙底层服务已就绪，避免多个图形程序同时占用屏幕。通过开发板现有的部署方式传输程序，在目标系统启动 `./app_demo2` 并观察串口输出。
- 无操作约 10 秒后检查时钟覆盖层与触摸唤醒。进入“蓝牙音箱”开启蓝牙，在手机端查找 `zxyblue`，播放音乐并切歌。

## 可选的天气服务

公开版从目标板进程环境读取 `WEATHER_API_KEY`。未配置时跳过查询。密钥仅在设备本地设置，避免将真实密钥写入 Git、截图或运行日志。先检查 SDK 网络组件的证书校验和日志配置，再启用外部服务。

本项目使用的 SDK 通过 `http_get_weather_async` 发送天气请求。为匹配 SDK 中 `net_obj.path` 的固定容量，组装后路径过长时跳过请求。更换 SDK 时需要复核 [page_main.c](../app_demo2/page_main.c) 中的接口与长度约束。

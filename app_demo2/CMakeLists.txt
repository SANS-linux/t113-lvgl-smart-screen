cmake_minimum_required(VERSION 3.15)

project(app_demo2)

# 添加显式定义，定义宏 SIMULATOR_LINUX,这样才能在代码中识别到该宏
if(SIMULATOR_LINUX)
    add_compile_definitions(SIMULATOR_LINUX)
endif()
# 拷贝res文件夹到build中，方便后续打包
file(COPY res DESTINATION ${PROJECT_BINARY_DIR})

aux_source_directory(. SOURCES)
add_executable(app_demo2 ${SOURCES})
#找库的位置
target_include_directories(app_demo2 PRIVATE
                            #去找.h文件
                                ./
                                res/
                                res/font/
                                res/image/
                                res/music/
                                ${CMAKE_SOURCE_DIR}/component/font
                                ${CMAKE_SOURCE_DIR}/lvgl
                                ${CMAKE_SOURCE_DIR}/component/osal
                                ${CMAKE_SOURCE_DIR}/component/player
                                ${CMAKE_SOURCE_DIR}/component/hal
                                ${CMAKE_SOURCE_DIR}/component/wifi
                                ${CMAKE_SOURCE_DIR}/component/net
                                ${CMAKE_SOURCE_DIR}/component/bt_audio
                                #不会遍历子目录还得自己额外加
                                ${CMAKE_SOURCE_DIR}/component/bt_audio/include
                                )
#因为在外面那层cmake说的名字是这个
target_link_libraries(app_demo2 PRIVATE
                #去链接库,这些库有的需要编译后去找，有的是现成的已经编译好了直接拿

                           lvgl
                           font
                           osal
                           player
                           lvgl_porting
                           wifi

                           curl
                           nghttp2
                           ssl
                           crypto
                           http
                           bt_audio
                           )

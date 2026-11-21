
cmake_minimum_required(VERSION 3.7)

project(wiiu_media_player C)

add_executable(wiiu_media_player
    source/main.c
)

wut_create_rpx(wiiu_media_player)

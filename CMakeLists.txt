cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

idf_build_set_property(MINIMAL_BUILD ON)

project(haystat2)

littlefs_create_partition_image(assets assets FLASH_IN_PROJECT)

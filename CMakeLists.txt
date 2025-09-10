cmake_minimum_required(VERSION 3.31)
project(LinuxProject C)

set(CMAKE_C_STANDARD 11)

add_executable(LinuxProject
        code/small_files.cs.c
        code/large_seq_write.c
        code/metadata_ops.c)

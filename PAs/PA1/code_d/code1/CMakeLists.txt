project(PA1)

include_directories(
     *.h
)

aux_source_directory(
     *.cpp
)

add_executable(
     main.cpp
)
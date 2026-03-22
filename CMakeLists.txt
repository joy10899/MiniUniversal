cmake_minimum_required(VERSION 3.16)
project(MiniUniversal)

set(CMAKE_CXX_STANDARD 17)

# --- SDL2 ---
find_package(SDL2 REQUIRED CONFIG)
# find_package(SDL2_image REQUIRED CONFIG)

# --- ImGui sources ---
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/imgui)
set(IMGUI_SRC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

# --- Executable ---
# add_executable(MiniUniversal [main.cpp](http://_vscodecontentref_/2) ...)

add_executable(MiniUniversal
    main.cpp
    RideQueue.h
    JurassicHeap.h
    LockerHash.h
    ${IMGUI_SRC}
)

# --- Include dirs ---
target_include_directories(MiniUniversal PRIVATE
    ${IMGUI_DIR}
)
target_include_directories(MiniUniversal PRIVATE SDL2)

# --- Link libraries ---
target_link_libraries(MiniUniversal PRIVATE SDL2::SDL2main SDL2::SDL2 SDL2_image opengl32)


 
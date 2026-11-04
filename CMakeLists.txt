cmake_minimum_required(VERSION 3.16)
project(furbulator VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(FURBULATOR_FETCH_SDL2 "Download and build SDL2 when it isn't installed" ON)

if(MSVC)
  add_compile_options(/utf-8 /W3)
  add_compile_definitions(_CRT_SECURE_NO_WARNINGS NOMINMAX)
endif()
if(MINGW)
  # One self-contained .exe: no libstdc++/libgcc/winpthread DLLs to ship.
  add_link_options(-static -static-libgcc -static-libstdc++)
endif()

# ---- emulator core ----
file(GLOB FURBY_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(furby STATIC ${FURBY_SOURCES} third_party/miniz/miniz.c)
target_include_directories(furby PUBLIC include PRIVATE third_party/miniz)
target_compile_definitions(furby PRIVATE MINIZ_NO_ZLIB_COMPATIBLE_NAMES)
if(NOT MSVC)
  target_compile_options(furby PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>)
endif()

# ---- ROM compiler ----
add_executable(furbulator-romc apps/furbulator_romc.cpp)
target_link_libraries(furbulator-romc PRIVATE furby)

# ---- SDL2 (installed, or fetched) ----
find_package(SDL2 CONFIG QUIET)
if(NOT SDL2_FOUND AND FURBULATOR_FETCH_SDL2)
  message(STATUS "SDL2 not installed: downloading and building SDL2 2.30.9")
  include(FetchContent)
  set(SDL_SHARED OFF CACHE BOOL "" FORCE)
  set(SDL_STATIC ON CACHE BOOL "" FORCE)
  set(SDL_TEST OFF CACHE BOOL "" FORCE)
  set(SDL2_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.30.9/SDL2-2.30.9.tar.gz
    URL_HASH SHA256=24b574f71c87a763f50704bbb630cbe38298d544a1f890f099a4696b1d6beba4)
  FetchContent_MakeAvailable(SDL2)
  set(SDL2_FOUND ON)
endif()
if(NOT SDL2_FOUND)
  message(FATAL_ERROR "SDL2 not found (install it, or configure with -DFURBULATOR_FETCH_SDL2=ON)")
endif()
if(TARGET SDL2::SDL2)
  set(FURBULATOR_SDL SDL2::SDL2)
elseif(TARGET SDL2::SDL2-static)
  set(FURBULATOR_SDL SDL2::SDL2-static)
elseif(TARGET SDL2-static)
  set(FURBULATOR_SDL SDL2-static)
else()
  set(FURBULATOR_SDL SDL2)
endif()

# ---- Dear ImGui ----
add_library(imgui STATIC
  third_party/imgui/imgui.cpp
  third_party/imgui/imgui_draw.cpp
  third_party/imgui/imgui_tables.cpp
  third_party/imgui/imgui_widgets.cpp
  third_party/imgui/backends/imgui_impl_sdl2.cpp
  third_party/imgui/backends/imgui_impl_sdlrenderer2.cpp)
target_include_directories(imgui PUBLIC third_party/imgui third_party/imgui/backends)
target_link_libraries(imgui PUBLIC ${FURBULATOR_SDL})

# OpenBSD places its X11 headers in a different place.
if(CMAKE_SYSTEM_NAME STREQUAL "OpenBSD")
    target_include_directories(imgui PRIVATE
        /usr/X11R6/include
    )
endif()

# ---- the emulator ----
add_executable(furbulator WIN32 apps/furbulator.cpp)  # WIN32: a GUI program on Windows (no console)
target_link_libraries(furbulator PRIVATE furby imgui)
if(TARGET SDL2::SDL2main)
  target_link_libraries(furbulator PRIVATE SDL2::SDL2main)
elseif(TARGET SDL2main)
  target_link_libraries(furbulator PRIVATE SDL2main)
endif()
find_package(Threads REQUIRED)
target_link_libraries(furbulator PRIVATE Threads::Threads)
if(NOT MSVC)
  target_compile_options(furbulator PRIVATE -Wall -Wextra)
endif()

# The included ROM pack next to the programs, where furbulator looks first.
if(EXISTS ${CMAKE_SOURCE_DIR}/roms/furby-connect.fcrom)
  add_custom_command(TARGET furbulator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:furbulator>/roms
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/roms/furby-connect.fcrom
            $<TARGET_FILE_DIR:furbulator>/roms/furby-connect.fcrom)
endif()

install(TARGETS furbulator furbulator-romc RUNTIME DESTINATION .)
install(FILES roms/furby-connect.fcrom DESTINATION roms OPTIONAL)
install(FILES README.md LICENSE NOTICE.md DESTINATION .)

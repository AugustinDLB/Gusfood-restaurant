cmake_minimum_required(VERSION 3.16)
project(Restaurant LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(GUSFOOD_BUILD_GAME "Build the game itself (needs raylib)" ON)

# Values used by the view
set(CHARACTER_IMAGES_AMOUNT 8)
set(CHARACTER_PATH "images/character")
set(REVERSED_CHARACTER_PATH "images/character_reversed")
set(CELL_SIZE 20)   # pixels per map cell
set(HUD_HEIGHT 100) # pixels above the map

configure_file(gusfood_config.h.in gusfood_config.h)

# Game rules: no dependency on raylib
add_library(gusfood_model STATIC
  src/entity.cpp
  src/food.cpp
  src/gusfood_model.cpp
  src/map.cpp
  src/observable.cpp
  src/observer.cpp
)
target_include_directories(gusfood_model PUBLIC src)

enable_testing()
add_executable(model_test tests/model_test.cpp)
target_link_libraries(model_test PRIVATE gusfood_model)
add_test(NAME model_test COMMAND model_test)

if(GUSFOOD_BUILD_GAME)
  # raylib: a source folder where it is already compiled, else an installed
  # version, else a download.
  set(RAYLIB_SOURCES "" CACHE PATH "Folder with raylib.h and the compiled raylib")
  if(NOT RAYLIB_SOURCES AND EXISTS "C:/raylib/raylib/src/raylib.h")
    set(RAYLIB_SOURCES "C:/raylib/raylib/src") # Windows installer of raylib
  endif()

  if(NOT RAYLIB_SOURCES)
    find_package(raylib QUIET)
    if(NOT raylib_FOUND)
      message(STATUS "raylib not found: downloading it")
      include(FetchContent)
      set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
      FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
      )
      FetchContent_MakeAvailable(raylib)
    endif()
  endif()

  add_executable(${PROJECT_NAME}
    main.cpp
    src/controller.cpp
    src/key_binding.cpp
    src/view.cpp
  )
  target_include_directories(${PROJECT_NAME} PRIVATE "${PROJECT_BINARY_DIR}")
  target_link_libraries(${PROJECT_NAME} PRIVATE gusfood_model)

  if(RAYLIB_SOURCES)
    target_include_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_SOURCES}")
    target_link_directories(${PROJECT_NAME} PRIVATE "${RAYLIB_SOURCES}")
  endif()
  target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
  if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE gdi32 winmm)
  elseif(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE m dl pthread)
  endif()

  # The game looks for its images next to the executable
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
      "${CMAKE_CURRENT_SOURCE_DIR}/images"
      "$<TARGET_FILE_DIR:${PROJECT_NAME}>/images"
  )
endif()

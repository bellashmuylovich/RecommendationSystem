cmake_minimum_required(VERSION 3.16)
project(RecommendationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# ---- Core library (no main.cpp) ----
add_library(rs_core
  src/Movie.cpp
  src/RSUser.cpp
  src/RecommenderSystem.cpp
  src/RecommenderSystemLoader.cpp
  src/RSUsersLoader.cpp
)
target_include_directories(rs_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ---- Demo executable ----
add_executable(rs_demo src/main.cpp)
target_link_libraries(rs_demo PRIVATE rs_core)

# MinGW console entry fix (prevents WinMain issues on some setups)
if (MINGW)
  target_link_options(rs_demo PRIVATE -Wl,--subsystem,console -Wl,-e,mainCRTStartup)
endif()

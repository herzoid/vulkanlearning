cmake_minimum_required(VERSION 3.15)

project(vklearn)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(Vulkan REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

# --- ImGui ---
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include/external/imgui)

add_library(imgui STATIC
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
  ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp
)

target_include_directories(imgui PUBLIC
  ${IMGUI_DIR}
  ${IMGUI_DIR}/backends
)

target_link_libraries(imgui PUBLIC
  glfw
  Vulkan::Vulkan
)
# --- ImGui ---

# Executable
#file(GLOB SOURCES src/*.cpp)
add_executable(${PROJECT_NAME}
  src/main.cpp
  src/vertex.cpp
  src/application.cpp
  src/model.cpp
  src/camera.cpp
  src/vulkan_context.cpp
  src/swapchain.cpp
  src/renderer.cpp
  src/imgui_layer.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Vulkan_INCLUDE_DIRS}
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
  GLFW_INCLUDE_VULKAN
  GLM_FORCE_RADIANS
  GLM_FORCE_DEPTH_ZERO_TO_ONE
  GLM_ENABLE_EXPERIMENTAL
)

target_link_libraries(${PROJECT_NAME}
  Vulkan::Vulkan
  glfw
  glm
  imgui
)


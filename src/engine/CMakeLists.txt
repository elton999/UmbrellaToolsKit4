cmake_minimum_required(VERSION 3.10)
project(umbrella)

add_subdirectory("core")

add_library(umbrella)
target_sources(umbrella PRIVATE
 "UmbrellaRoot.h"
 "UmbrellaRoot.cpp"
 "resources/ResourceContentIntegration.h"
 "resources/ResourceManager.h"
 "resources/ResourceManager.cpp"
 "resources/TextResource.h"
 "resources/TextResource.cpp"
 "resources/FontResource.h"
 "resources/FontResource.cpp"
 "resources/ContentListResource.h"
 "resources/ContentListResource.cpp"
 "scene/Scene.h"
 "scene/Scene.cpp"
 "scene/SceneManager.h"
 "scene/SceneManager.cpp"
 "scene/GameObject.h"
 "scene/IComponent.h"
 "scene/IComponent.cpp"
 "scene/camera/Camera.h"
 "scene/camera/Camera.cpp"
 "scene/camera/CameraManager.h"
 "scene/camera/CameraManager.cpp"
 "render/RenderManager.cpp"
 "render/RenderManager.h"
 "render/Material.h"
 "render/Material.cpp"
 "render/Shader.h"
 "render/Shader.cpp"
 "render/Mesh.h"
 "render/Mesh.cpp"
 "render/IRenderComponent.h"
 "render/Texture2D.h"
 "render/Texture2D.cpp"
 "render/component/MeshRenderComponent.h"
 "render/component/MeshRenderComponent.cpp"
 "render/component/SquareRenderComponent.h"
 "render/component/SquareRenderComponent.cpp"
 "render/component/SpriteRenderComponent.h"
 "render/component/SpriteRenderComponent.cpp"
 "render/Sprite.h"
 "render/component/TextRenderComponent.h"
 "render/component/TextRenderComponent.cpp"

)

target_include_directories(umbrella PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/")

target_link_libraries(umbrella PUBLIC core glm glfw glad imgui stbi)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
  target_compile_definitions(umbrella PRIVATE BUILD_DEBUG)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
  target_compile_definitions(umbrella PRIVATE BUILD_RELEASE)
else()
  target_compile_definitions(umbrella PRIVATE BUILD_RELEASE)
endif()


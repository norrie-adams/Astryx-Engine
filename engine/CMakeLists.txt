find_package(glfw3 CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

if(ASTRYX_USE_OPENGL_46)
    set(RENDERING_BACKEND_SOURCE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl46/Renderer.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl46/Mesh.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl46/Shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl46/Texture.cpp)
else()
    set(RENDERING_BACKEND_SOURCE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl33/Mesh.cpp    
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl33/Renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl33/Shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/gl33/Texture.cpp)
endif()

set(ENGINE_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/asset/AssetManager.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/asset/ModelLoader.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/asset/TextureLoader.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Application.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Input.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Log.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Helpers.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/core/Settings.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/Component.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/Entity.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/System.hpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/components/Components.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/components/Light.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/components/MeshRenderer.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/components/TextureComponent.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ecs/components/Transform.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/input/InputKeycodes.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/input/InputManager.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/memory/Arena.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/memory/ArenaAllocator.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/Camera.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/Mesh.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/RenderSystem.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/Renderer.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/Shader.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/rendering/Texture.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/scene/Registry.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/stats/ecs/entites.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/stats/renderer/RendererStats.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/ui/UIManager.hpp
)

set(ENGINE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/asset/AssetManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/asset/ModelLoader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/asset/TextureLoader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Application.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Input.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Log.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ecs/System.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/input/InputKeycodes.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/input/InputManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/memory/Arena.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/memory/ArenaAllocator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/Camera.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/rendering/RenderSystem.cpp
    ${RENDERING_BACKEND_SOURCE}
    ${CMAKE_CURRENT_SOURCE_DIR}/src/scene/Registry.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stats/ecs/entites.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stats/renderer/RendererStats.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/UIManager.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/DebugPanel.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_implementation.cpp
)

add_library(Engine STATIC ${ENGINE_HEADERS} ${ENGINE_SOURCES})

if(ASTRYX_USE_OPENGL_46)
    target_compile_definitions(Engine PUBLIC ASTRYX_USE_OPENGL_46)
endif()

target_include_directories(Engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/external
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Engine PUBLIC
    glad
    glfw
    glm::glm
    assimp::assimp
    imgui::imgui
    OpenGL::GL
    nlohmann_json::nlohmann_json
)

file(COPY "${CMAKE_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")


set(LUCID_DRIFT_ROOT
        ${CMAKE_CURRENT_LIST_DIR}/..
)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(IMGUI_COLOR_TEXT_EDITOR_DIR
        "${CMAKE_CURRENT_LIST_DIR}/../ThirdParty/ImGuiColorTextEdit"
)

set(cglTF
        "${CMAKE_CURRENT_LIST_DIR}/../ThirdParty/cgltf"
)

# ============================================================================
# START : libraries
# ============================================================================

# ============================================================================
# Assertion
# ============================================================================

add_library(ASSERT STATIC
        Assertion/Assertions.cpp
)

target_include_directories(ASSERT PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Assertion
)


# ============================================================================
# Vector Position 2D
# ============================================================================

add_library(VECTORS2D STATIC
        EngineLibraries/VecPosition2D/VecPos2D.cpp
)

target_include_directories(VECTORS2D PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/VecPosition2D
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine
        ${LUCID_DRIFT_ROOT}/glad/include
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/System/GUI
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/backends
)

target_link_libraries(VECTORS2D PUBLIC
        ASSERT VecColor ANGLE SHAPE_DATA PWT TRM COMP IMAGE_READER
)


# ============================================================================
# Angle
# ============================================================================

add_library(ANGLE STATIC
        EngineLibraries/Angle/Angle.cpp
)

target_include_directories(ANGLE PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/Angle
)


# ============================================================================
# Vector Color
# ============================================================================

add_library(VecColor STATIC
        EngineLibraries/VecColor/VecCol.cpp
)

target_include_directories(VecColor PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/VecColor
)


# ============================================================================
# Shape Data
# ============================================================================

add_library(SHAPE_DATA STATIC
        EngineLibraries/ShapeData/GeomData.cpp
)

target_include_directories(SHAPE_DATA PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/ShapeData
)

target_link_libraries(SHAPE_DATA PUBLIC
        VecColor VECTORS2D
)

# ============================================================================
# Project Watch Tower
# ===========================================================================

add_library(PWT STATIC
        Engine/SubSystems/ProjectExplorer/ProjectWatchTower.cpp
)

target_include_directories(PWT PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/ProjectExplorer
)

target_link_libraries(PWT PUBLIC
        ASSERT FUNCTIONS
)

# ============================================================================
# functions
# ============================================================================

add_library(FUNCTIONS STATIC
        Engine/Functions/functions.cpp
)

target_include_directories(FUNCTIONS PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/Functions
)

target_link_libraries(FUNCTIONS PUBLIC
        ASSERT VECTORS2D
)

# ============================================================================
# GUI SYSTEM
# ============================================================================

add_library(GUI STATIC
        Engine/System/GUI/GUI.cpp
)

target_include_directories(GUI PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/System/GUI

        # GUI SubSystems
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/GraphicalUserInterfaceWindowHandler

        # Third-party libraries
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/backends
        ${LUCID_DRIFT_ROOT}/glad/include
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/WR_SettingSystem
)

target_link_libraries(GUI PUBLIC
        ASSERT
        PWT
        VECTORS2D
        VecColor
        ANGLE
        SHAPE_DATA
        COMP
        CODE_PATHFINDER
        exc
)
# ============================================================================
# Transform System
# ============================================================================

add_library(TRM STATIC
        Engine/SubSystems/Transformer/Transformer.cpp
)

target_include_directories(TRM PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/Transformer
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine
        ${LUCID_DRIFT_ROOT}/glad/include
)

target_link_libraries(TRM PUBLIC
        VECTORS2D
        VecColor
        SHAPE_DATA
        ASSERT
        FUNCTIONS
        GUI
        stb_image
)

# ============================================================================
# Engine API
# ============================================================================

add_library(ENG_API STATIC
        Engine/API/EngineAPI.cpp
)

target_include_directories(ENG_API PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/API
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/WR_SettingSystem
)

target_link_libraries(ENG_API PUBLIC
        PWT FUNCTIONS GUI
)

# ============================================================================
# Compile System
# ============================================================================

add_library(COMP STATIC
        Engine/System/Compilation/Compile.cpp
)

target_include_directories(COMP PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/System/Compilation
)

target_link_libraries(COMP PUBLIC
        PWT GUI logger
)

# ============================================================================
# Write and Read Engine Setting System
# ============================================================================

add_library(WRSS STATIC
        Engine/SubSystems/WR_SettingSystem/WR_SettingSystem.cpp
)

target_include_directories(WRSS PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/WR_SettingSystem
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/VecPosition2D
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/VecColor
)

target_link_libraries(WRSS PUBLIC PWT ANGLE SHAPE_DATA exc)

# ============================================================================
# Code Pathfinder system
# ============================================================================

add_library(CODE_PATHFINDER STATIC
        Engine/System/CodePathfinder/CodePathfinder.cpp
)

target_include_directories(CODE_PATHFINDER PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/System/CodePathfinder
)

# ============================================================================
# stb image reader
# ============================================================================

add_library(stb_image INTERFACE)

target_include_directories(stb_image INTERFACE
        ${LUCID_DRIFT_ROOT}/ThirdParty/stb
)

# ============================================================================
# image reader sub system
# ============================================================================

add_library(IMAGE_READER STATIC
        Engine/SubSystems/image_reader/ImageReader.cpp
)

target_include_directories(IMAGE_READER PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/image_reader
)

target_link_libraries(IMAGE_READER PUBLIC stb_image)

# ============================================================================
# vec position 3d
# ============================================================================

add_library(VEC_POS_3D STATIC
        EngineLibraries/VecPosition3D/VecPos3D.cpp
)

target_include_directories(VEC_POS_3D PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/EngineLibraries/VecPosition3D
)

target_link_libraries(VEC_POS_3D PUBLIC ASSERT)

# ============================================================================
# Logger
# ============================================================================

add_library(logger STATIC
        Engine/SubSystems/Logger/Logger.cpp
)

target_include_directories( logger PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/SubSystems/Logger
)

# ============================================================================
# Exception
# ============================================================================

add_library(exc STATIC
        ErrorException/Except.cpp
)

target_include_directories(exc PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/ErrorException
)

# ============================================================================
# END : libraries
# ============================================================================

if (WIN32)
    include(FetchContent)

    # --- GLFW ---
    find_package(glfw3 QUIET)
    if (NOT glfw3_FOUND)
        FetchContent_Declare(glfw
                GIT_REPOSITORY https://github.com/glfw/glfw.git
                GIT_TAG 3.4
        )
        set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(glfw)
    endif ()

    # --- fmt ---
    find_package(fmt QUIET)
    if (NOT fmt_FOUND)
        FetchContent_Declare(fmt
                GIT_REPOSITORY https://github.com/fmtlib/fmt.git
                GIT_TAG 11.0.2
        )
        FetchContent_MakeAvailable(fmt)
    endif ()

    # --- nlohmann_json ---
    find_package(nlohmann_json QUIET)
    if (NOT nlohmann_json_FOUND)
        FetchContent_Declare(nlohmann_json
                GIT_REPOSITORY https://github.com/nlohmann/json.git
                GIT_TAG v3.11.3
        )
        FetchContent_MakeAvailable(nlohmann_json)
    endif ()
else ()
    find_package(glm CONFIG REQUIRED)
    find_package(glfw3 REQUIRED)
    find_package(fmt REQUIRED)
    find_package(nlohmann_json CONFIG REQUIRED)
endif ()

add_subdirectory(
        ${LUCID_DRIFT_ROOT}/ThirdParty/vector_data_struct
        ${CMAKE_CURRENT_BINARY_DIR}/vector_data_struct
)

add_library(Engine SHARED

        # glad - OpenGL
        ${LUCID_DRIFT_ROOT}/glad.c

        # System - input
        Engine/System/Input/input.cpp
        Engine/System/Input/input.h

        # System - Window
        Engine/System/Window/Window.cpp
        Engine/System/Window/Window.h

        # Renderer
        Engine/Renderer/ShapeRender/ShapeRender.cpp
        Engine/Renderer/ShapeRender/ShapeRender.h

        # Triangulation
        Engine/System/Triangulation/Triangulation.cpp
        Engine/System/Triangulation/Triangulation.h

        # Point Hit Testing
        Engine/SubSystems/PointHitTesting/PointHitTesting.cpp
        Engine/SubSystems/PointHitTesting/PointHitTesting.h

        # Dear ImGui
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/imgui.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/imgui_draw.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/imgui_tables.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/imgui_widgets.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/imgui_demo.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/backends/imgui_impl_glfw.cpp
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/backends/imgui_impl_opengl3.cpp

        # Graphical User Interface System
        Engine/System/GUI/GUI.cpp
        Engine/System/GUI/GUI.h

        # Engine Core - System
        Engine/System/Core/Core.cpp
        Engine/System/Core/Core.h

        # Scene - System
        Engine/System/Scene/Scene.cpp
        Engine/System/Scene/Scene.h

        # Engine API
        Engine/API/EngineAPI.h
        Engine/API/EngineAPI.cpp

        # Write and Read Setting System
        Engine/SubSystems/WR_SettingSystem/WR_SettingSystem.cpp
        Engine/SubSystems/WR_SettingSystem/WR_SettingSystem.h

        # cmera - system
        Engine/System/Camera/Camera.cpp
        Engine/System/Camera/Camera.h

        # Texture render - system
        Engine/Renderer/TextureRender/TextureRender.cpp
        Engine/Renderer/TextureRender/TextureRender.h

        # main renderer - system
        Engine/Renderer/Communicator/MainRenderer.cpp
        Engine/Renderer/Communicator/MainRenderer.h

        # scene manager - system
        Engine/System/SceneManager/MainSceneManager/SceneManager.cpp
        Engine/System/SceneManager/MainSceneManager/SceneManager.h

        # scene animation - system
        Engine/System/SceneManager/SceneChangeAnimation/SceneAnimation.cpp
        Engine/System/SceneManager/SceneChangeAnimation/SceneAnimation.h

        # vec position 3d
        EngineLibraries/VecPosition3D/VecPos3D.cpp
        EngineLibraries/VecPosition3D/VecPos3D.h

        # logger - sub system
        Engine/SubSystems/Logger/Logger.cpp
        Engine/SubSystems/Logger/Logger.h

        # entity - system
        Engine/System/ECS/EntityComponentSystem.cpp
        Engine/System/ECS/EntityComponentSystem.h

        # collider component
        Engine/Components/ColliderComponent/CMP_Collider.cpp
        Engine/Components/ColliderComponent/CMP_Collider.h

        # transform component
        Engine/Components/TransComponent/CMP_Transform.cpp
        Engine/Components/TransComponent/CMP_Transform.h

        # id generator - sub system
        Engine/SubSystems/ID_Generator/IDGenerator.cpp
        Engine/SubSystems/ID_Generator/IDGenerator.h

        # geometry component
        Engine/Components/GeometryComponent/CMP_Geometry.cpp
        Engine/Components/GeometryComponent/CMP_Geometry.h

        # render component
        Engine/Components/SRenderComponent/CMP_SRender.cpp
        Engine/Components/SRenderComponent/CMP_SRender.h

        # frame buffer object - glfw - system
        Engine/Renderer/FrameBufferObject/FrameBufferObject.cpp
        Engine/Renderer/FrameBufferObject/FrameBufferObject.h

        # texture component
        Engine/Components/TextureComponent/CMP_Texture.cpp
        Engine/Components/TextureComponent/CMP_Texture.h

        # texture render component
        Engine/Components/TRenderComponent/CMP_TRender.cpp
        Engine/Components/TRenderComponent/CMP_TRender.h

        # automatic u, v texture detection - sub system
        Engine/SubSystems/Auto_UV_TextureDetection/AutomaticUVTextureDetection.cpp
        Engine/SubSystems/Auto_UV_TextureDetection/AutomaticUVTextureDetection.h

        # entity shader source manager - system
        Engine/System/EntityShaderSourceManager/EntityShaderSourceManager.cpp
        Engine/System/EntityShaderSourceManager/EntityShaderSourceManager.h

        # collision detection - system
        Engine/System/CollisionDetection/CollisionDetection.cpp
        Engine/System/CollisionDetection/CollisionDetection.h

        # world filtering - subsystem
        Engine/SubSystems/WorldFiltering/WorldFiltering.cpp
        Engine/SubSystems/WorldFiltering/WorldFiltering.h

        # audio player - system
        Engine/System/Audio/Audio.cpp
        Engine/System/Audio/Audio.h
)

target_include_directories(Engine PUBLIC
        ${LUCID_DRIFT_ROOT}/glad/include
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui
        ${LUCID_DRIFT_ROOT}/ThirdParty/imgui/backends
        ${CMAKE_CURRENT_LIST_DIR}/Engine
        ${CMAKE_CURRENT_LIST_DIR}/Engine/API
        ${CMAKE_CURRENT_SOURCE_DIR}/ErrorException
)

target_link_libraries(Engine PUBLIC
        ASSERT VECTORS2D ANGLE
        VecColor glfw SHAPE_DATA
        PWT FUNCTIONS GUI
        TRM COMP ENG_API
        CODE_PATHFINDER
        WRSS IMAGE_READER stb_image
        VEC_POS_3D logger exc
        CVECTOR
)

if (WIN32)
    target_link_libraries(Engine PUBLIC opengl32)
endif ()

target_include_directories(GUI PUBLIC
        "${IMGUI_COLOR_TEXT_EDITOR_DIR}"
)

target_sources(GUI PRIVATE
        "${IMGUI_COLOR_TEXT_EDITOR_DIR}/TextEditor.cpp"
)

target_include_directories(Engine PUBLIC
        "${cglTF}"
)

target_sources(Engine PRIVATE
        "${cglTF}/loader.c"
)

target_link_libraries(GUI PRIVATE
        nlohmann_json::nlohmann_json
)

target_link_libraries(Engine PRIVATE glm::glm)

target_link_libraries(Engine
        PRIVATE
        nlohmann_json::nlohmann_json
)
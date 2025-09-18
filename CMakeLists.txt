cmake_minimum_required(VERSION 4.0)
project(MyGameEngine)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY GameEngine)
#SDL
find_package(SDL3 REQUIRED PATHS ThirdPart/SDL3-3.2.20)
#GLAD
set(GLAD_INCLUDE ThirdPart/glad/include)
file(GLOB_RECURSE GLAD_SOURCE ThirdPart/glad/src/*.c)
#glm
set(GLM_BUILD_LIBRARY 0)
add_subdirectory(ThirdPart/glm)
#imgui
set(IMGUI_INCLUDE ThirdPart/imgui)
file(GLOB IMGUI_SOURCE ThirdPart/imgui/*.cpp ThirdPart/imgui/backends/imgui_impl_opengl3.cpp ThirdPart/imgui/backends/imgui_impl_sdl3.cpp)
#Assimp
set(ASSIMP_INCLUDE ThirdPart/Assimp/include)
file(GLOB_RECURSE ASSIMP_LIBRARY ThirdPart/Assimp/lib/x64/*.a)
file(GLOB_RECURSE ASSIMP_SHARD_LIBRARY ThirdPart/Assimp/bin/x64/*.dll)
#Protobuf
set(absl_DIR ${CMAKE_SOURCE_DIR}/ThirdPart/protobuf/lib/cmake/absl)
set(protobuf_DIR ${CMAKE_SOURCE_DIR}/ThirdPart/protobuf/lib/cmake/protobuf)
set(ZLIB_ROOT ${CMAKE_SOURCE_DIR}/ThirdPart/zlib)  # 指向 zlib 的根目录
set(ZLIB_INCLUDE_DIR ${ZLIB_ROOT}/include)
set(ZLIB_LIBRARY ${ZLIB_ROOT}/lib/libzlibstatic.a)
find_package(ZLIB REQUIRED)
find_package(absl REQUIRED CONFIG)
find_package(protobuf REQUIRED CONFIG)
#Engine
file(GLOB_RECURSE EngineSource Src/*.cpp Src/Protobuf/*.cc)
add_executable(MyGameEngine main.cpp ${EngineSource} ${GLAD_SOURCE} ${IMGUI_SOURCE})
target_link_libraries(MyGameEngine ${SDL3_LIBRARIES} glm::glm ${ASSIMP_LIBRARY} protobuf::libprotobuf absl::any)
target_include_directories(MyGameEngine PRIVATE ${GLAD_INCLUDE} Src ThirdPart ${IMGUI_INCLUDE} ${ASSIMP_INCLUDE} ThirdPart/protobuf/include)
##复制Shader
#file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Shader")
#file(GLOB_RECURSE ShaderFiles Shader/*.vert Shader/*.frag)
#add_custom_target(CopyShaders ALL
#        COMMAND ${CMAKE_COMMAND} -E copy
#        ${ShaderFiles}
#        ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Shader
#        COMMENT "Copying shader files..."
#)
#add_dependencies(MyGameEngine CopyShaders)
#复制Asset
file(GLOB_RECURSE ASSET_FILES Asset/*.*)
foreach(ASSET_FILE ${ASSET_FILES})
    # 获取相对于Asset目录的路径
    get_filename_component(ASSET_FILE_DIR ${ASSET_FILE} DIRECTORY)
    get_filename_component(ASSET_FILE_NAME ${ASSET_FILE} NAME)
    file(RELATIVE_PATH RELATIVE_PATH ${CMAKE_SOURCE_DIR} ${ASSET_FILE_DIR})

    # 获取目标文件的完整路径
    get_filename_component(TARGET_PATH "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${RELATIVE_PATH}" DIRECTORY)
    message("创建文件夹${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${RELATIVE_PATH}")
    # 创建目标目录（如果不存在）
    add_custom_command(
            TARGET MyGameEngine
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${TARGET_PATH}"
    )

    # 复制文件
    add_custom_command(
            TARGET MyGameEngine
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${ASSET_FILE}"
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${RELATIVE_PATH}/${ASSET_FILE_NAME}"
    )
endforeach()
#复制dll
if (SDL3_FOUND)
    message("成功找到SDL3!")
    get_target_property(SDL3_SHARED_LIB SDL3::SDL3-shared LOCATION)
    message(STATUS "SDL3 shared library path: ${SDL3_SHARED_LIB}")
    add_custom_command(
            TARGET MyGameEngine
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${SDL3_SHARED_LIB}
            ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
    )
endif ()
add_custom_command(
        TARGET MyGameEngine
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${ASSIMP_SHARD_LIBRARY}
        ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)
#复制c++必要的库
get_filename_component(COMPILER_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
message(STATUS "Compiler Directory: ${COMPILER_DIR}")
file(GLOB CPP_LIBRARY ${COMPILER_DIR}/*.dll)
add_custom_command(
        TARGET MyGameEngine
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CPP_LIBRARY}
        ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)
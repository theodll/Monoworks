cmake_policy(SET CMP0100 NEW)

set(CMAKE_AUTOMOC ON) 
set(CMAKE_AUTOUIC ON) 
set(CMAKE_AUTORCC ON)

if(NOT Qt6_DIR)
    find_path(Qt6_DIR
        NAMES Qt6Config.cmake
        PATHS
            "$ENV{HOME}/Qt"
            "C:/Qt"
            "/opt/Qt"
        PATH_SUFFIXES
            "6.11.1/macos/lib/cmake/Qt6"
            "6.11.1/msvc2022_64/lib/cmake/Qt6"
            "6.11.1/gcc_64/lib/cmake/Qt6"
        NO_DEFAULT_PATH
    )
endif()

find_package(Qt6 6.11 REQUIRED COMPONENTS
    Core Gui Qml Quick Widgets OpenGLWidgets
)

add_subdirectory(thirdparty/KDDockWidgets)

add_executable(MonoEditor "source/core/MonoEditor.hh" "source/core/MonoEditor.cc" "source/rhi/specific/vulkan/VulkanQtPresenter.hh" ${QRC_RESOURCEN}  "source/widgets/ViewportWidget.cc" "source/widgets/ViewportWidget.hh" "source/core/EngineManager.hh" "source/core/EngineManager.cc" "source/rhi/specific/vulkan/VulkanQtPresenter.cc" "source/common/QOpenGLExternalObjectsExtraFunctions.hh" "source/common/QOpenGLExternalObjectsExtraFunctions.cc")

target_link_libraries(MonoEditor PRIVATE
    MonoEngine
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick 
    Qt6::Widgets
    Qt6::OpenGLWidgets
    KDAB::kddockwidgets
)


target_include_directories(MonoEditor PRIVATE "source/" "specific/")

if (WIN32)
    target_compile_definitions(MonoEditor PRIVATE MW_PLATFORM_WINDOWS VK_USE_PLATFORM_WIN32_KHR WIN32_LEAN_AND_MEAN )
elseif (UNIX AND NOT APPLE)                       
    target_compile_definitions(MonoEditor PRIVATE MW_PLATFORM_LINUX)
elseif (APPLE)                                    
    target_compile_definitions(MonoEditor PRIVATE MW_PLATFORM_OSX)
endif()


if (MSVC)
    target_compile_options(MonoEditor PRIVATE
        /W4
       # /WX
    )
else()
target_compile_options(MonoEditor PRIVATE
    -Wall
    -Wextra
  #  -Werror
)
endif()

target_compile_definitions(MonoEditor PRIVATE MW_EDITOR)
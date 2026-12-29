
add_executable(MonoCrashReporter "source/core/MonoCrashReporter.hh" "source/core/Utils.hh" "source/core/Utils.cc" "source/core/MonoCrashReporter.cpp"
    source/core/ReportPopup.cc)

if(WIN32)
    # set_target_properties(MonoCrashReporter PROPERTIES WIN32_EXECUTABLE TRUE )
    target_sources(MonoCrashReporter PRIVATE "source/core/win32/MonoCrashReporterWin32.cc" "source/core/win32/UtilsWin32.cc" "source/core/win32/main.cpp")
    target_link_libraries(MonoCrashReporter PRIVATE DbgHelp)

    list(APPEND CMAKE_PREFIX_PATH "C:/Qt/6.11.1/msvc2022_64")
    set(CMAKE_PREFIX_PATH "C:/Qt/6.11.1/msvc2022_64")
    
elseif(APPLE)
    find_program(QT_HOST_PATH_EXECUTABLE
        NAMES qmake6 qmake
        HINTS
            "/opt/homebrew/opt/qt/bin"
            "$ENV{HOME}/Qt/6.11.1/macos/bin"
    )

    if(QT_HOST_PATH_EXECUTABLE)
        get_filename_component(QT_BIN_DIR "${QT_HOST_PATH_EXECUTABLE}" DIRECTORY)
        get_filename_component(QT_PREFIX_PATH "${QT_BIN_DIR}" DIRECTORY)
        list(APPEND CMAKE_PREFIX_PATH "${QT_PREFIX_PATH}")
    endif()
    target_sources( MonoCrashReporter PRIVATE "source/core/dummy/main.cpp" "source/core/dummy/MonoCrashReporterDummy.cc"  )

else()
    target_sources( MonoCrashReporter PRIVATE "source/core/dummy/main.cpp" "source/core/dummy/MonoCrashReporterDummy.cc"  )
endif()
target_include_directories(MonoCrashReporter PRIVATE "source/" "../" "../extern/tomlplusplus/include/" "../extern/libzip/" "../extern/libzip/xcode/")

target_link_libraries(MonoCrashReporter PRIVATE Boost::headers tomlplusplus::tomlplusplus zip)

if(MSVC)
    target_compile_options(MonoCrashReporter PRIVATE
        /W4
        /WX
        /EHsc
    )
else()
    target_compile_options(MonoCrashReporter PRIVATE
        -Wall
        -Wextra
        -Werror
    )
endif()

if(WIN32)
    target_compile_definitions(MonoCrashReporter PRIVATE MW_PLATFORM_WINDOWS)
elseif(UNIX AND NOT APPLE)
    target_compile_definitions(MonoCrashReporter PRIVATE MW_PLATFORM_LINUX)
elseif(APPLE)
    target_compile_definitions(MonoCrashReporter PRIVATE MW_PLATFORM_OSX)
endif()

target_compile_definitions(MonoCrashReporter PRIVATE MW_CRASH_REPORTER TRACY_ENABLE)


find_package(Qt6 6.11 REQUIRED COMPONENTS
    Core Gui Widgets
)

target_link_libraries(MonoCrashReporter PRIVATE
    Qt6::Core
    Qt6::Gui 
    Qt6::Widgets
)
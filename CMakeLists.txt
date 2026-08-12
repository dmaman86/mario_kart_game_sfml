cmake_minimum_required(VERSION 3.15)
project(test_mario_kart)

set (CMAKE_CXX_STANDARD 20)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)
if (MSVC)
    add_compile_options (/W4 /permissive- /Zc:externConstexpr /Zc:inline)
endif ()

add_executable(test_mario_kart)

add_subdirectory (include)
add_subdirectory (src)
add_subdirectory(resources)
add_subdirectory(external)


if( APPLE )
    #this is for macos=======================
    find_package(SFML 3 COMPONENTS System Window Graphics Network Audio REQUIRED)
    target_link_libraries(test_mario_kart SFML::Window SFML::Graphics SFML::Audio SFML::Network)
    #=========================================
else()
    #this is for windows, still pinned to SFML 2.5.1 - update alongside the macOS branch
    #==============================
    set (SFML_STATIC_LIBRARIES TRUE)
    set (SFML_DIR "C:/SFML/SFML-2.5.1/lib/cmake/SFML")
    
    find_package (SFML 2.5 COMPONENTS graphics audio network REQUIRED)

    set_target_properties (sfml-main sfml-system sfml-window sfml-graphics sfml-audio sfml-network PROPERTIES MAP_IMPORTED_CONFIG_RELWITHDEBINFO RELEASE)

    target_link_libraries (test_mario_kart sfml-graphics sfml-audio sfml-network sfml-main)

    configure_file (C:/SFML/SFML-2.5.1/bin/openal32.dll ${CMAKE_BINARY_DIR} COPYONLY)
    #=========================================
endif()
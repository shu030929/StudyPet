
cmake_minimum_required(VERSION 3.16)

project(StudyPet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(
    StudyPet
    MACOSX_BUNDLE
    WIN32
    main.cpp
    Model.h
)

# 픽셀 폰트를 실행 파일 내부에 포함
qt_add_resources(
    StudyPet pixel_fonts
    PREFIX "/"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/fonts/Galmuri11.ttf"
)

target_link_libraries(
    StudyPet
    PRIVATE
    Qt6::Widgets
)

set_target_properties(
    StudyPet
    PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME "Study Pet"
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.studypet.app"
)

if(MSVC)
    target_compile_options(
        StudyPet
        PRIVATE
        /utf-8
    )
endif()

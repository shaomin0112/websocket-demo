set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(Qt6_DIR "C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
find_package(Crow REQUIRED)

add_executable(server
    src/main.cpp
    src/serverwindow.cpp
    include/serverwindow.h
)

target_include_directories(server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(server PRIVATE Qt6::Core Qt6::Widgets Crow::Crow)

# Auto-deploy Qt DLLs after build
if(WIN32)
    add_custom_command(TARGET server POST_BUILD
        COMMAND "C:/Qt/6.8.3/msvc2022_64/bin/windeployqt.exe" "$<TARGET_FILE:server>"
        COMMENT "Deploying Qt DLLs..."
    )
endif()

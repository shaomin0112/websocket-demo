set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(Qt6_DIR "C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Core Quick QuickControls2 QuickLayouts)
find_package(Crow REQUIRED)

add_executable(server
    src/main.cpp
    src/serverbackend.cpp
    include/serverbackend.h
    server.qrc
)

target_include_directories(server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(server PRIVATE Qt6::Core Qt6::Quick Qt6::QuickControls2 Qt6::QuickLayouts Crow::Crow)

# Auto-deploy Qt DLLs after build
if(WIN32)
    add_custom_command(TARGET server POST_BUILD
        COMMAND "C:/Qt/6.8.3/msvc2022_64/bin/windeployqt.exe" "$<TARGET_FILE:server>" --qmldir "${CMAKE_CURRENT_SOURCE_DIR}/qml"
        COMMENT "Deploying Qt DLLs and QML modules..."
    )
endif()
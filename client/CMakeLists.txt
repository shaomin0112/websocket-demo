set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(Qt6_DIR "C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Core Quick QuickControls2 QuickLayouts WebSockets)

add_executable(client
    src/main.cpp
    src/clientbackend.cpp
    src/websocketclient.cpp
    include/clientbackend.h
    include/websocketclient.h
    client.qrc
)

target_include_directories(client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(client PRIVATE Qt6::Core Qt6::Quick Qt6::QuickControls2 Qt6::QuickLayouts Qt6::WebSockets)

# Auto-deploy Qt DLLs after build
if(WIN32)
    add_custom_command(TARGET client POST_BUILD
        COMMAND "C:/Qt/6.8.3/msvc2022_64/bin/windeployqt.exe" "$<TARGET_FILE:client>" --qmldir "${CMAKE_CURRENT_SOURCE_DIR}/qml"
        COMMENT "Deploying Qt DLLs and QML modules..."
    )
endif()
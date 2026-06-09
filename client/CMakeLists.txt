set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(Qt6_DIR "C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets WebSockets)

add_executable(client
    src/main.cpp
    src/mainwindow.cpp
    src/websocketclient.cpp
    include/mainwindow.h
    include/websocketclient.h
)

target_include_directories(client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(client PRIVATE Qt6::Core Qt6::Widgets Qt6::WebSockets)

# Auto-deploy Qt DLLs after build
if(WIN32)
    add_custom_command(TARGET client POST_BUILD
        COMMAND "C:/Qt/6.8.3/msvc2022_64/bin/windeployqt.exe" "$<TARGET_FILE:client>"
        COMMENT "Deploying Qt DLLs..."
    )
endif()

cmake_minimum_required(VERSION 3.20)
project(Lacaille LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Crow CONFIG REQUIRED)
find_package(NekoFunction CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

set(SOURCE_FILES
    "src/main.cpp"
    "src/core/server.cpp"
    "src/filesystem/file.cpp"
    "src/network/ipAddress.cpp"
)

add_executable(${PROJECT_NAME}
    ${SOURCE_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Crow::Crow
    Neko::Function
    nlohmann_json::nlohmann_json
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/src/web
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/web
)
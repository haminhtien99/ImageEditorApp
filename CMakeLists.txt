cmake_minimum_required(VERSION 3.10)

project(ImageEditorApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/ImageEditor.cpp
    src/CropSelectionWidget.cpp
    src/ImageView.cpp
    src/CropDialog.cpp
    src/ReplaceDialog.cpp
    src/TransparentDialog.cpp
)

set(HEADERS
    include/MainWindow.h
    include/ImageEditor.h
    include/CropSelectionWidget.h
    include/ImageView.h
    include/ReplaceDialog.h
    include/CropDialog.h
    include/TransparentDialog.h
)

set(RESOURCES
    ${CMAKE_SOURCE_DIR}/resources/resources.qrc
)


qt5_add_resources(RESOURCE_SOURCES ${RESOURCES})

add_executable(${PROJECT_NAME}
    ${SOURCES}
    ${HEADERS}
    ${RESOURCE_SOURCES}
)

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
)

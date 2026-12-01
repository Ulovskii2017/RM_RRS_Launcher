cmake_minimum_required(VERSION 3.21)
project(RRSLauncher VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.12 REQUIRED COMPONENTS Widgets Gui OpenGL OpenGLWidgets Xml Network Concurrent)
qt_standard_project_setup()

# Launcher icon resource. The 3D preview uses OpenGL.
set(RRS_QRC "${CMAKE_CURRENT_BINARY_DIR}/rrs_launcher.qrc")
file(WRITE "${RRS_QRC}" "<RCC>\n")
file(APPEND "${RRS_QRC}" " <qresource prefix=\"/icons\"><file alias=\"rrs_launcher.png\">${CMAKE_CURRENT_SOURCE_DIR}/rrs_launcher.png</file></qresource>\n")
file(APPEND "${RRS_QRC}" "</RCC>\n")

qt_add_executable(RRSLauncher WIN32
  main.cpp
  SimulatorContentScanner.cpp
  ConfigXml.cpp
  SimulatorContentScanner.h
  ConfigXml.h
  "${RRS_QRC}"
  rrs_launcher.rc
)
set_target_properties(RRSLauncher PROPERTIES AUTORCC ON)
target_link_libraries(RRSLauncher PRIVATE
  Qt6::Widgets Qt6::Gui Qt6::OpenGL Qt6::OpenGLWidgets Qt6::Xml Qt6::Network Qt6::Concurrent
  dxgi Version Crypt32
)
qt_import_plugins(RRSLauncher INCLUDE_BY_TYPE platforms Qt6::QWindowsIntegrationPlugin)
target_link_options(RRSLauncher PRIVATE -static -static-libgcc -static-libstdc++ $<$<CONFIG:Release>:-s>)
set_target_properties(RRSLauncher PROPERTIES
  WIN32_EXECUTABLE TRUE
  OUTPUT_NAME "RRS Launcher"
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/single-exe"
)

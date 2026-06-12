cmake_minimum_required(VERSION 3.5)

project(FFT VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS
  Core
  Gui
  Widgets
)

if(NOT TARGET Qt::Core)
  add_library(Qt::Core INTERFACE IMPORTED)
  target_link_libraries(Qt::Core INTERFACE Qt6::Core)
endif()

find_package(Qt6 REQUIRED COMPONENTS Charts)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(QT_NO_CREATE_VERSIONLESS_TARGETS ON)
set(CMAKE_PREFIX_PATH "/usr/lib/x86_64-linux-gnu/cmake/Qt6")


set(PROJECT_SOURCES
  main.cpp
  mainwindow.cpp
  mainwindow.h
)

add_executable(FFT
  ${PROJECT_SOURCES}
  rsg.h rsg.cpp
  constants.h
)


target_link_libraries(FFT PRIVATE Qt6::Widgets Qt6::Charts Qt6::Gui)

include(GNUInstallDirs)
install(TARGETS FFT
  BUNDLE DESTINATION .
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(FFT)
endif()

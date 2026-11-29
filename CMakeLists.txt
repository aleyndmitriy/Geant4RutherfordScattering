cmake_minimum_required(VERSION 3.31.0)
set(appl RutherfordScattering)
project(${appl} VERSION 1.0.0 LANGUAGES CXX)

set(DETECTOR_LIB_NAME detector)
set(MAIN_NAME rutherford_scattering)

if(WIN32)
	set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
	message("Running on Windows")
elseif(LINUX)
	message("Running on Linux")
endif()

find_package(Geant4 CONFIG REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

add_subdirectory(DetectorConstruction)
add_subdirectory(Application)



message("Module ${DETECTOR_LIB_NAME}")


add_library(${DETECTOR_LIB_NAME} SHARED)

# Добавляем псевдоним (alias) для использования внутри монорепозиториев
add_library(${DETECTOR_LIB_NAME}::${DETECTOR_LIB_NAME} ALIAS ${DETECTOR_LIB_NAME})

target_sources(${DETECTOR_LIB_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/DetectorConstruction.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/DetectorConstruction.hpp
)

target_include_directories(${DETECTOR_LIB_NAME} PRIVATE ${Geant4_INCLUDE_DIR})
target_include_directories(${DETECTOR_LIB_NAME} PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(${DETECTOR_LIB_NAME} PRIVATE ${Geant4_LIBRARIES})
target_compile_features(${DETECTOR_LIB_NAME} PUBLIC cxx_std_23)

set_target_properties(${DETECTOR_LIB_NAME} PROPERTIES
 LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
 RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
)

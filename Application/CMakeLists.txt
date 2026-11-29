message("Module ${MAIN_NAME}")



add_executable(${MAIN_NAME})
target_sources(${MAIN_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)


target_include_directories(${MAIN_NAME} PRIVATE ${Geant4_INCLUDE_DIR})


target_link_libraries(${MAIN_NAME} PRIVATE ${DETECTOR_LIB_NAME} ${Geant4_LIBRARIES})
target_compile_features(${MAIN_NAME} PUBLIC cxx_std_23)

set_target_properties(${MAIN_NAME} PROPERTIES
 RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
)


set(RUTHERFORD_SCRIPTS
  vis.mac
  )

foreach(_script ${RUTHERFORD_SCRIPTS})
  add_custom_command(
    TARGET ${MAIN_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      "${CMAKE_CURRENT_SOURCE_DIR}/${_script}"
      "$<TARGET_FILE_DIR:${MAIN_NAME}>/${_script}"
    COMMENT "Copying ${_script} to target directory"
  )
endforeach()

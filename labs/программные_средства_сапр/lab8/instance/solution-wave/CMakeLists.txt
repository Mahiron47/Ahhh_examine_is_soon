add_executable(solution-wave main.cpp)
target_link_libraries(solution-wave PRIVATE engine_lib)
if(MINGW)
    target_link_options(solution-wave PRIVATE -municode -static)
endif()

set(field "${PROJECT_SOURCE_DIR}/res/field.txt")
set_property(TARGET solution-wave APPEND PROPERTY LINK_DEPENDS "${field}")
add_custom_command(TARGET solution-wave POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:GLUT::GLUT>" "${field}" "$<TARGET_FILE_DIR:solution-wave>"
    VERBATIM)

set(WAVE_OUTPUT_FILE "result.txt" CACHE STRING "Имя или путь к файлу с результатом")

# Кнопка запуска CMake Tools показывает только исполняемые цели.
get_filename_component(output_path "${WAVE_OUTPUT_FILE}" ABSOLUTE BASE_DIR "${PROJECT_SOURCE_DIR}")
configure_file(save.cpp.in save.cpp @ONLY)
add_executable(solution-wave-save "${CMAKE_CURRENT_BINARY_DIR}/save.cpp")
add_dependencies(solution-wave-save solution-wave)
if(MINGW)
    target_link_options(solution-wave-save PRIVATE -municode -static)
endif()

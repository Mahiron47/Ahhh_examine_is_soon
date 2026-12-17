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

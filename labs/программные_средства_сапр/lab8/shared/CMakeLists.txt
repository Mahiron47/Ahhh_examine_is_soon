add_library(engine_lib STATIC 3d_engine.cpp)
target_include_directories(engine_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(engine_lib PRIVATE GLUT::GLUT)

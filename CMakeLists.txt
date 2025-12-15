cmake_minimum_required(VERSION 3.20)
project(onbapi CXX)

set(ONB_CLIENT_SOURCES_DIR $ENV{ONB_CLIENT_SOURCES_DIR})
set(ONB_CLIENT_BINARY_DIR  $ENV{ONB_CLIENT_BINARY_DIR})

message(INFO ${ONB_CLIENT_SOURCES_DIR})

set(PYTHON_MODULE_NAME pyonb)

find_package(Qt5Core REQUIRED)
find_package(Qt5Network REQUIRED)

add_library(onbapi INTERFACE)
target_link_libraries(onbapi INTERFACE 
  ${ONB_CLIENT_BINARY_DIR}/libonbApiClient.a
  Qt5::Core
  Qt5::Network
)
target_include_directories(onbapi INTERFACE
  ${ONB_CLIENT_SOURCES_DIR}
)

add_executable(main main.cpp)
target_link_libraries(main PUBLIC onbapi)

# Bindings
add_subdirectory(pybind11)

pybind11_add_module(${PYTHON_MODULE_NAME} pyonb.cpp)
target_link_libraries(${PYTHON_MODULE_NAME} PUBLIC onbapi)
target_compile_definitions(${PYTHON_MODULE_NAME} PUBLIC 
  PYTHON_MODULE_NAME=${PYTHON_MODULE_NAME}
)

execute_process(COMMAND python3 -c "import site; print(site.getsitepackages()[0])" OUTPUT_VARIABLE PYTHON3_SITEDIR OUTPUT_STRIP_TRAILING_WHITESPACE)
message(STATUS " Python site-packages directory: ${PYTHON3_SITEDIR}")
install(TARGETS ${PYTHON_MODULE_NAME} DESTINATION ${PYTHON3_SITEDIR})
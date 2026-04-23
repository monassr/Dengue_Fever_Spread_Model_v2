add_executable(${PROJECT_NAME} main.cpp)
set(CADMIUM_DIR $ENV{CADMIUM})
target_include_directories(${PROJECT_NAME} PUBLIC
    "."
    "include"
    ${CADMIUM_DIR}
    "${CADMIUM_DIR}/../json/include"
)
target_compile_options(${PROJECT_NAME} PUBLIC -std=gnu++2b)

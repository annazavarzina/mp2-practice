set(target ${MP2_TESTS})

file(GLOB hdrs "*.h*")
file(GLOB srcs "*.cpp")

add_executable(${target} ${srcs} ${hdrs})

target_include_directories(${target} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../gtest"
    "${MP2_INCLUDE}"
)

target_link_libraries(${target} gtest ${MP2_LIBRARY})
